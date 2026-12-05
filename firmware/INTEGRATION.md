# Integrating the IDS into a CubeIDE project (STM32F407G-DISC1)

Frames come in and results go out over the micro-USB port **CN5** (USB CDC).

## Files

| File | Copy to | Role |
|---|---|---|
| `Core/Src/can_ids.c` | `<project>/Core/Src/` | features, 32-frame window, model call; also enables the CRC clock X-CUBE-AI needs |
| `Core/Src/can_ids_port_usb.c` | `<project>/Core/Src/` | receives frames over USB, sends result lines back |
| `Core/Inc/can_ids.h` | `<project>/Core/Inc/` | window 32, stride 8, threshold 0.35 |
| `Core/Inc/can_ids_quant.h` | `<project>/Core/Inc/` | quantization parameters of the trained model |

Remove any older `can_ids_port.c` (UART version) from `Core/Src`.

## One-time project settings

1. In the `.ioc` file:
   - USB_HOST = Disable; USB_OTG_FS = Device_Only
   - USB_DEVICE = Communication Device Class (Virtual Port Com)
   - Computing → CRC = Activated
   - X-CUBE-AI: add `can_ids_int8.tflite`, network name `network`
   - Project Manager → Linker Settings: Stack 0x2000, Heap 0x1000
2. `USB_DEVICE/App/usbd_cdc_if.c`
   - under `/* USER CODE BEGIN PV */`:
     ```c
     int can_ids_usb_rx(const uint8_t *buf, uint32_t len);
     ```
   - in `CDC_Receive_FS`, between `USER CODE BEGIN 6` and `END 6`:
     ```c
     if (can_ids_usb_rx(Buf, *Len)) {
         USBD_CDC_SetRxBuffer(&hUsbDeviceFS, &Buf[0]);
         USBD_CDC_ReceivePacket(&hUsbDeviceFS);
     }
     return (USBD_OK);
     ```
3. `main.c`
   ```c
   /* USER CODE BEGIN Includes */
   #include <stdio.h>
   #include "can_ids.h"
   void can_ids_port_start(void);
   void can_ids_port_poll(void);

   /* USER CODE BEGIN 2 */
   if (can_ids_init() != 0) Error_Handler();
   can_ids_port_start();

   /* USER CODE BEGIN 3 */
   can_ids_port_poll();
   ```
4. Clean → Build → Run, then `python tools/diag_usb.py --port COMx`. You should see `ready`, then 9 `W` lines for 100 frames.

## Troubleshooting

- **`network.h` not found:** keep only one network in X-CUBE-AI, named `network`, and generate the code again.
- **Board freezes at the first inference:** the CRC clock is off, or the stack is too small (use 0x2000).
- **`ready` but no `W` lines:** the `CDC_Receive_FS` hook is missing.
- **COM port "access denied":** another serial terminal is already using the port.
