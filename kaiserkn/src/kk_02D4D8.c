/* ROM 0x02D4D8: AI decision loop dispatching via Kk_02DAD0, D6 bit 12, optional Kk_02A770 (via Kk_02AE04), and weighted table 0x02D534. */
#include "kk_auto.h"

int Kk_02D4D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w, d1w, d4w, tbl;

    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x02D4D8 movea.l $120(a2), a7 */
    push_long(m, r, 0x0002D4E0u);                                  /* 0x02D4DC jsr $2dad0(pc) */
    if (Kk_02DAD0(m, r) < 0) {
        return -1;
    }
    if ((r->d[0] & 0xFFFFu) == 0u) {                               /* 0x02D4E0 beq.w $2dc58 */
        return 0;
    }
    if ((r->d[6] & 0x1000u) != 0u) {                               /* 0x02D4E4..0x02D4E8 btst #$c, d6 ; bne.w $2d9da */
        return 0;
    }

    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x02D4EC move.b #$ff, $67(a2) */
    push_long(m, r, 0x0002D4F8u);                                  /* 0x02D4F2 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((r->d[0] & 0xFFFFu) != 0u) {                               /* 0x02D4F8 beq.b $2d500 */
        push_long(m, r, 0x0002D500u);                              /* 0x02D4FA jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
    }

    push_long(m, r, 0x0002D504u);                                  /* 0x02D500 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x02D504 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = 0x0002D534u;                                         /* 0x02D508 lea.l $2d534(pc), a0 */

    d1w = rd16(m, r->a[5] + 0x13BEu);                              /* 0x02D50C move.w $13be(a5), d1 */
    d1w = (uint16_t)((int16_t)d1w >> 3);                           /* 0x02D510 asr.w #$3, d1 */
    d1w &= 0x0003u;                                                /* 0x02D512 andi.w #$3, d1 */
    d4w = rd16(m, r->a[5] + 0x13BCu);                              /* 0x02D516 move.w $13bc(a5), d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x02D51A add.w d4, d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x02D51C add.w d4, d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d1w = (uint16_t)(d1w + d4w);                                   /* 0x02D51E add.w d4, d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x02D520 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        tbl = rd16(m, (uint32_t)((int32_t)r->a[0] + (int32_t)(int16_t)d1w)); /* 0x02D522 sub.w (a0, d1.w), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(d0w - tbl));
        if (d0w < tbl) {                                           /* 0x02D526 bcs.b $2d52e */
            break;
        }
        d0w = (uint16_t)(d0w - tbl);
        r->a[0] += 0x24u;                                          /* 0x02D528 lea.l $24(a0), a0 */
    }                                                              /* 0x02D52C bra.b $2d522 */

    r->a[0] = rd32(m, r->a[0] + 0x20u);                            /* 0x02D52E movea.l $20(a0), a0 */
    return 0;                                                      /* 0x02D532 jmp (a0) */
}
