/* ROM 0x02FDDE: AI decision loop dispatching via Kk_030326, D6 bit 12, optional Kk_02A770 (via Kk_02AE04), and weighted table 0x02FE3A. */
#include "kk_auto.h"

int Kk_02FDDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w, d1w, d4w, tbl;

    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x02FDDE movea.l $120(a2), a7 */
    push_long(m, r, 0x0002FDE6u);                                  /* 0x02FDE2 jsr $30326(pc) */
    if (Kk_030326(m, r) < 0) {
        return -1;
    }
    if ((r->d[0] & 0xFFFFu) == 0u) {                               /* 0x02FDE6 beq.w $304ca */
        return 0;
    }
    if ((r->d[6] & 0x1000u) != 0u) {                               /* 0x02FDEA..0x02FDEE btst #$c, d6 ; bne.w $30230 */
        return 0;
    }

    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x02FDF2 move.b #$ff, $67(a2) */
    push_long(m, r, 0x0002FDFEu);                                  /* 0x02FDF8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((r->d[0] & 0xFFFFu) != 0u) {                               /* 0x02FDFE beq.b $2fe06 */
        push_long(m, r, 0x0002FE06u);                              /* 0x02FE00 jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
    }

    push_long(m, r, 0x0002FE0Au);                                  /* 0x02FE06 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x02FE0A andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = 0x0002FE3Au;                                         /* 0x02FE0E lea.l $2fe3a(pc), a0 */

    d1w = rd16(m, r->a[5] + 0x13BEu);                              /* 0x02FE12 move.w $13be(a5), d1 */
    d1w = (uint16_t)((int16_t)d1w >> 3);                           /* 0x02FE16 asr.w #$3, d1 */
    d1w &= 0x0003u;                                                /* 0x02FE18 andi.w #$3, d1 */
    d4w = rd16(m, r->a[5] + 0x13BCu);                              /* 0x02FE1C move.w $13bc(a5), d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x02FE20 add.w d4, d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x02FE22 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], d4w);
    d1w = (uint16_t)(d1w + d4w);                                   /* 0x02FE24 add.w d4, d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x02FE26 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        tbl = rd16(m, (uint32_t)((int32_t)r->a[0] + (int32_t)(int16_t)d1w)); /* 0x02FE28 sub.w (a0, d1.w), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(d0w - tbl));
        if (d0w < tbl) {                                           /* 0x02FE2C bcs.b $2fe34 */
            break;
        }
        d0w = (uint16_t)(d0w - tbl);
        r->a[0] += 0x24u;                                          /* 0x02FE2E lea.l $24(a0), a0 */
    }                                                              /* 0x02FE32 bra.b $2fe28 */

    r->a[0] = rd32(m, r->a[0] + 0x20u);                            /* 0x02FE34 movea.l $20(a0), a0 */
    return 0;                                                      /* 0x02FE38 jmp (a0) */
}
