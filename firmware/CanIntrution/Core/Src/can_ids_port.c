/*
 * USB <-> PC replay port for the STM32F407G-DISC1, WITHOUT any USB-serial adapter.
 * The F407 itself shows up on the PC as a COM port through its own USB connector
 * (micro-USB CN5, USB OTG FS configured as "USB_DEVICE / CDC Virtual Port Com").
 *
 * Replaces can_ids_port.c (same functions: can_ids_port_start / can_ids_port_poll).
 * Same protocol as before, so replay_can.py is unchanged:
 *   PC -> board : 0xA5 0x5A | id(u16) | dlc(u8) | data[8] | dt_us(u32) | label(u8)
 *   board -> PC : "W,<n>,<score*1000>,<pred>,<label>\n" per inference
 *                 "ready\n" every second until the first frame arrives (test 5a)
 *
 * One edit is needed in USB_DEVICE/App/usbd_cdc_if.c, function CDC_Receive_FS:
 *     /- USER CODE BEGIN 6 -/
 *     if (can_ids_usb_rx(Buf, *Len)) {
 *         USBD_CDC_SetRxBuffer(&hUsbDeviceFS, &Buf[0]);
 *         USBD_CDC_ReceivePacket(&hUsbDeviceFS);
 *     }
 *     return (USBD_OK);
 *     /- USER CODE END 6 -/
 * and, in the USER CODE BEGIN PFP / PV zone of that file:
 *     int can_ids_usb_rx(const uint8_t *buf, uint32_t len);
 *
 * Flow control: when the ring buffer is almost full the board stops accepting USB
 * packets; the PC then simply waits. No frame can be lost, whatever the replay speed.
 *
 * LEDs (DISC1): red  PD14 = current window predicted as attack
 *               orange PD13 toggles at every inference (activity)
 */
#include "can_ids.h"
#include "main.h"
#include "usb_device.h"
#include "usbd_cdc_if.h"
#include <stdio.h>
#include <string.h>

extern USBD_HandleTypeDef hUsbDeviceFS;

#define RX_BUF_SIZE 4096u          /* power of two */
#define USB_PKT     64u            /* full-speed bulk packet */
#define PAYLOAD_LEN 16u

typedef struct {
    uint32_t frames, windows, tp, fp, tn, fn, errors;
    float    last_score;
    uint8_t  last_pred;
} can_ids_stats_t;

static can_ids_stats_t st;
static uint8_t rx[RX_BUF_SIZE];
static volatile uint32_t rx_head;   /* written by the USB interrupt only */
static volatile uint32_t rx_tail;   /* written by the main loop only     */
static volatile uint8_t  rx_paused;

/* Override in your own code if you want. */
__weak void can_ids_ui(const can_ids_stats_t *s) { (void)s; }
__weak void can_ids_alert(float score)           { (void)score; }

/* ------------------------------------------------------------ USB receive */
/* Called from CDC_Receive_FS (USB interrupt). Returns 1 if the next USB packet
 * may be accepted now, 0 if reception must wait (buffer almost full). */
int can_ids_usb_rx(const uint8_t *buf, uint32_t len)
{
    uint32_t head = rx_head;
    for (uint32_t i = 0; i < len; i++)
        rx[(head + i) & (RX_BUF_SIZE - 1u)] = buf[i];
    __DMB();
    rx_head = head + len;
    if (RX_BUF_SIZE - (rx_head - rx_tail) < USB_PKT) {
        rx_paused = 1;
        return 0;
    }
    return 1;
}

/* ----------------------------------------------------------- USB transmit */
static int usb_ready(void)
{
    return hUsbDeviceFS.dev_state == USBD_STATE_CONFIGURED;
}

/* Two alternating buffers: CDC_Transmit_FS sends asynchronously, so a buffer
 * must not be rewritten while it is still being sent. */
static void usb_send(const char *s, uint16_t n)
{
    static uint8_t txbuf[2][64];
    static uint8_t which;
    if (!usb_ready() || n == 0 || n > sizeof txbuf[0]) return;
    memcpy(txbuf[which], s, n);
    uint32_t t0 = HAL_GetTick();
    while (CDC_Transmit_FS(txbuf[which], n) == USBD_BUSY) {
        if (HAL_GetTick() - t0 > 50u) return;   /* PC not reading: drop the line */
    }
    which ^= 1u;
}

/* ---------------------------------------------------------------- frames */
static void handle_frame(const uint8_t *p)
{
    can_frame_t f;
    f.id    = (uint16_t)(p[0] | (p[1] << 8));
    f.dlc   = p[2];
    memcpy(f.data, &p[3], 8);
    f.dt_us = (uint32_t)p[11] | ((uint32_t)p[12] << 8) |
              ((uint32_t)p[13] << 16) | ((uint32_t)p[14] << 24);
    f.label = p[15];
    if (f.id > 0x7FF || f.dlc > 8) return;          /* false sync */

    st.frames++;
    float score; uint8_t lab;
    int r = can_ids_push(&f, &score, &lab);
    if (r < 0) {                                    /* ai_network_run failed */
        if ((st.errors++ & 0xFFu) == 0) usb_send("ERR,infer\n", 10);
        return;
    }
    if (r != 1) return;

    uint8_t pred = (score > CANIDS_THRESHOLD);
    st.windows++;
    if (lab && pred) st.tp++; else if (!lab && pred) st.fp++;
    else if (!lab && !pred) st.tn++; else st.fn++;

    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_14, pred ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
    if (pred && !st.last_pred) {                    /* rising edge only */
        char a[24];
        int k = snprintf(a, sizeof a, "ALERT,%d\n", (int)(score * 1000.0f));
        usb_send(a, (uint16_t)k);
        can_ids_alert(score);
    }
    st.last_pred = pred; st.last_score = score;

    char line[48];
    int n = snprintf(line, sizeof line, "W,%lu,%d,%u,%u\n",
                     (unsigned long)st.windows, (int)(score * 1000.0f), pred, lab);
    usb_send(line, (uint16_t)n);

    if ((st.windows & 0x3F) == 0) can_ids_ui(&st);
}

void can_ids_port_start(void)
{
    rx_head = rx_tail = 0;
    rx_paused = 0;
    memset(&st, 0, sizeof st);
}

/* Call from the main loop as often as possible. */
void can_ids_port_poll(void)
{
    static uint8_t  buf[PAYLOAD_LEN];
    static uint32_t state;          /* 0: want A5, 1: want 5A, 2..: payload */
    static uint32_t last_ready;

    if (st.frames == 0 && HAL_GetTick() - last_ready >= 1000u) {   /* test 5a */
        last_ready = HAL_GetTick();
        usb_send("ready\n", 6);
    }

    uint32_t head = rx_head;
    __DMB();
    while (rx_tail != head) {
        uint8_t b = rx[rx_tail & (RX_BUF_SIZE - 1u)];
        rx_tail = rx_tail + 1u;
        if (state == 0)       state = (b == 0xA5) ? 1 : 0;
        else if (state == 1)  state = (b == 0x5A) ? 2 : ((b == 0xA5) ? 1 : 0);
        else {
            buf[state - 2] = b;
            if (++state == 2 + PAYLOAD_LEN) { handle_frame(buf); state = 0; }
        }
    }

    /* buffer has room again: accept the next USB packet */
    if (rx_paused && RX_BUF_SIZE - (rx_head - rx_tail) >= USB_PKT) {
        __disable_irq();
        rx_paused = 0;
        USBD_CDC_ReceivePacket(&hUsbDeviceFS);
        __enable_irq();
    }
}
