/* Touch state is independent of physical devices. Caller holds g_pad_mu. */
#ifndef TOTK_TOUCH_PAD_H
#define TOTK_TOUCH_PAD_H
#include <stdint.h>
#include <string.h>

typedef struct {
    uint64_t held, edges;
    int32_t axes[4];
} TouchPad;

static inline void touch_pad_clear(TouchPad *p) {
    memset(p, 0, sizeof *p);
}

static inline void touch_pad_update(TouchPad *p, uint64_t buttons, const int32_t axes[4]) {
    buttons &= UINT64_C(0xffff);
    p->edges |= buttons & ~p->held;
    p->held = buttons;
    memcpy(p->axes, axes, sizeof p->axes);
}

static inline uint64_t touch_pad_read(TouchPad *p) {
    uint64_t buttons = p->held | p->edges;
    p->edges = 0;
    return buttons;
}

/* A moved virtual stick wins; a centered/idle one leaves the hardware axis intact. */
static inline void touch_pad_axes(const TouchPad *p, int32_t axes[4]) {
    for (int i = 0; i < 4; i += 2) {
        if (p->axes[i] || p->axes[i + 1]) {
            axes[i] = p->axes[i];
            axes[i + 1] = p->axes[i + 1];
        }
    }
}
#endif
