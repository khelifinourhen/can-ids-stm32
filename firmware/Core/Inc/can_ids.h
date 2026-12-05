#ifndef CAN_IDS_H
#define CAN_IDS_H

#include <stdint.h>

/* Must match train_can_ids.py (--window / --stride) */
#define CANIDS_WINDOW     32
#define CANIDS_STRIDE     8
#define CANIDS_NFEAT      21      /* 11 ID bits + DLC + 8 data bytes + dt */
#define CANIDS_THRESHOLD  0.35f     /* best_val_threshold (config.json) */

typedef struct {
    uint16_t id;        /* 11-bit CAN ID                         */
    uint8_t  dlc;       /* 0..8                                  */
    uint8_t  data[8];   /* zero padded beyond dlc                */
    uint32_t dt_us;     /* time since previous frame, microsec.  */
    uint8_t  label;     /* 0 = normal, 1 = attack (ground truth, optional) */
} can_frame_t;

/* Float features, identical to load_frames() in train_can_ids.py */
void can_ids_features(const can_frame_t *f, float out[CANIDS_NFEAT]);

/* Create/initialise the X-CUBE-AI network (no-op in host tests) */
int  can_ids_init(void);

/* Push one frame. Returns 1 if an inference ran (score and win_label set),
 * 0 if not yet, -1 on inference error. */
int  can_ids_push(const can_frame_t *f, float *score, uint8_t *win_label);

#endif
