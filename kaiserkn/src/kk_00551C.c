/* ROM 0x00551C: flash/blink effect task: for 30 frames (D7=0x1D..0), alternate spawning tile 0x13F0 on even frames and toggling palette/text via Kk_0027B4 / Kk_0027FA, yielding each frame via 0x000A86. */
#include "kk_auto.h"

int Kk_00551C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w;

    switch (r->pc) {
    case 0x0000551Cu: goto L_00551C;
    case 0x00005548u: goto L_005548;
    default: return -1;
    }

L_00551C:
    r->d[7] = set_word(r->d[7], 0x001Du);                          /* 0x00551C move.w #$1d, d7 */

L_005520:
    if ((r->d[7] & 0x01u) == 0u) {                                 /* 0x005520..0x005524 btst #$0, d7 ; bne $5540 */
        r->d[0] = set_word(r->d[0], 0x13F0u);                      /* 0x005526 move.w #$13f0, d0 */
        r->d[2] = set_word(r->d[2], 0x00A0u);                      /* 0x00552A move.w #$a0, d2 */
        r->d[3] = set_word(r->d[3], 0x0088u);                      /* 0x00552E move.w #$88, d3 */
        r->d[4] = 0x00000000u;                                     /* 0x005532 moveq #$0, d4 */
        r->d[4] = set_word(r->d[4], 0x007Fu);                      /* 0x005534 move.w #$7f, d4 */
        r->d[5] = set_word(r->d[5], 0x0362u);                      /* 0x005538 move.w #$362, d5 */
        push_long(m, r, 0x00005540u);                              /* 0x00553C jsr $3e3c.w */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
    }
    push_word(m, r, 0x0001u);                                      /* 0x005540 move.w #$1, -(a7) */
    push_long(m, r, 0x00005548u);                                  /* 0x005544 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_005548:
    r->a[7] += 2u;                                                 /* 0x005548 addq.l #$2, a7 */
    if ((r->d[7] & 0x02u) == 0u) {                                 /* 0x00554A..0x00554E btst #$1, d7 ; bne $555c */
        r->d[0] = 0x1620001Fu;                                     /* 0x005550 move.l #$1620001f, d0 */
        push_long(m, r, 0x0000555Au);                              /* 0x005556 jsr $27b4.w */
        if (Kk_0027B4(m, r) < 0) {
            return -1;
        }
    } else {
        r->d[0] = 0x1620001Fu;                                     /* 0x00555C move.l #$1620001f, d0 */
        r->a[0] = 0x00005572u;                                     /* 0x005562 lea.l $5572(pc), a0 */
        push_long(m, r, 0x0000556Au);                              /* 0x005566 jsr $27fa.w */
        if (Kk_0027FA(m, r) < 0) {
            return -1;
        }
    }
    d7w = (uint16_t)(r->d[7] - 1u);                                /* 0x00556A dbra d7, $5520 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_005520;
    }
    /* 0x00556E (no capture reaches it yet, not counted) */
    return -1;
}
