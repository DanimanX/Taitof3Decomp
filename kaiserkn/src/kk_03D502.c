/* ROM 0x03D502: draw four edges of a w x h box at (D0.hi, D1.hi) with attr D4.b using A0 sprite cursor. */
#include "kk_auto.h"

int Kk_03D502(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x03D502 subq.w #1,d0 */
    if ((int16_t)(uint16_t)r->d[0] < 0) goto L_03D532;                  /* 0x03D504 bmi $3d532 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x0001u)); /* 0x03D506 subq.w #1,d1 */
    if ((int16_t)(uint16_t)r->d[1] < 0) goto L_03D532;                  /* 0x03D508 bmi $3d532 */
    push_long(m, r, r->d[5]);                                           /* 0x03D50A move.l d5,-(a7) */
    push_word(m, r, (uint16_t)r->d[0]);                                 /* 0x03D50C move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                                 /* 0x03D50E move.w d1,-(a7) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x03D510 swap d0 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                        /* 0x03D512 swap d1 */
    r->d[4] = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] & 0x00FFu)); /* 0x03D514 andi.w #$ff,d4 */
    push_long(m, r, 0x0003D51Cu); if (Kk_03D534(m, r) < 0) return -1;  /* 0x03D518 jsr $3d534(pc) */
    push_long(m, r, 0x0003D520u); if (Kk_03D58A(m, r) < 0) return -1;  /* 0x03D51C jsr $3d58a(pc) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, r->a[7]))); /* 0x03D520 add.w (a7),d1 */
    push_long(m, r, 0x0003D526u); if (Kk_03D534(m, r) < 0) return -1;  /* 0x03D522 jsr $3d534(pc) */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, r->a[7]))); r->a[7] += 2u; /* 0x03D526 sub.w (a7)+,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, r->a[7]))); /* 0x03D528 add.w (a7),d0 */
    push_long(m, r, 0x0003D52Eu); if (Kk_03D58A(m, r) < 0) return -1;  /* 0x03D52A jsr $3d58a(pc) */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[7]))); r->a[7] += 2u; /* 0x03D52E sub.w (a7)+,d0 */
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x03D530 move.l (a7)+,d5 */
L_03D532:
    r->a[7] += 4u; return 0;                                            /* 0x03D532 rts */
}
