/* ROM 0x048690: draw HUD bar/gauge foreground and background sprite pieces for A2/A4 via bounds-checked helper 0x04DBB6 -> Kk_003E3C. */
#include "kk_auto.h"

int Kk_048690(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint16_t a2_w4 = rd16(m, a2 + 4u);
    uint16_t d2w, d6w, d7w, d0w;
    uint32_t d4;

    d2w = (uint16_t)(r->d[2] + a2_w4);                             /* 0x048690 add.w $4(a2),d2 */
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x0004869Au);                                  /* 0x048694 jsr $4dbb6.l */
    if (Kk_04DBB6(m, r) < 0) {
        return -1;
    }

    d2w = (uint16_t)(r->d[2] - a2_w4 - 8u);                        /* 0x04869A..0x04869E sub.w $4(a2),d2 ; subq.w #$8,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d6w = (uint16_t)(r->d[6] - 6u);                                /* 0x0486A0 subq.w #$6,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    d7w = (uint16_t)(r->d[7] - 0x0010u);                           /* 0x0486A2 subi.w #$10,d7 */
    r->d[7] = set_word(r->d[7], d7w);
    if ((int16_t)(d7w + 0x0010u) <= 0x0010) {                                       /* 0x0486A6 ble.b $486d6 */
        r->a[7] += 4u;                                             /* 0x0486D6 rts */
        return 0;
    }
    /* 0x0486A8 (not run in this copy, not counted here: validated in another file) */
    if ((int16_t)d6w >= 0x00A0) {
        r->a[7] += 4u;
        return 0;
    }

    d4 = 0u;
    r->d[4] = d4;
    d0w = (uint16_t)(d6w - d7w);
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {
        r->a[7] += 4u;
        return 0;
    }

    d0w = (uint16_t)(d0w + d0w);
    d4 = ((uint32_t)(uint8_t)d0w) << 16;
    r->d[4] = d4;

    d0w = (uint16_t)(rd16(m, a4 + 0x12u) + rd16(m, a2 + 2u));
    r->d[0] = set_word(r->d[0], d0w);
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x10u));
    d2w = (uint16_t)(d2w - 8u + a2_w4);
    r->d[2] = set_word(r->d[2], d2w);
    return Kk_04DBB6(m, r);
}
