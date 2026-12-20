/* ROM 0x028608: region-gated (ROM 0x1FFFFE == 1) logo/banner animation task; on this ROM (0x1FFFFE == 3) it immediately calls 0x000CFE to exit the task. */
#include "kk_auto.h"

int Kk_028608(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4, a6;
    uint16_t d0w, d2w, d7w;

    switch (r->pc) {
    case 0x028608u:
    case 0u:
        break;
    case 0x02862Au:
    case 0x028666u:
    case 0x028684u:
    case 0x0286C0u:
        /* 0x02862A/0x028666/0x028684/0x0286C0 (no capture reaches it yet, not counted) */
        return -1;
    default:
        return -1;
    }

    if (rd16(m, 0x001FFFFEu) != 0x0001u) {                         /* 0x028608..0x028610 cmpi.w #$1, $1ffffe.l ; bne.w $286ce */
        push_long(m, r, 0x000286D2u);                              /* 0x0286CE jsr $cfe.w */
        r->pc = 0x000CFEu;
        return 0;
    }

    /* 0x028614..0x0286CA (no capture reaches it yet, not counted: ROM 0x1FFFFE is 0x0003) */
    a4 = 0x0002872Cu;                                              /* lea.l $2872c(pc), a4 */
    r->a[4] = a4;
    push_long(m, r, r->a[6]);                                      /* link.w a6, #$ff80 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 0x80u;

    d0w = rd16(m, a4); a4 += 2u;                                   /* move.w (a4)+, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[4] = a4;
    if ((int16_t)d0w < 0) {
        push_long(m, r, 0x000286D2u);
        r->pc = 0x000CFEu;
        return 0;
    }
    if (d0w != 0u) {
        push_word(m, r, d0w);
        push_long(m, r, 0x0002862Au);
        r->pc = 0x000A86u;
        return 0;
    }
    (void)d2w; (void)d7w;
    return -1;
}
