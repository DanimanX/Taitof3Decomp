/* ROM 0x093FCC: animate and draw object A4, integrate velocity ($10/$14) into ($8/$C), clamp X at 0x60 ($28!=0) or 0xE0 ($28==0) and transition (A6) to state 94020 with timer 0x3B. */
#include "pb_auto.h"

int Pb_093FCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t d1w;
    int16_t x;
    int rc;

    push_long(m, r, a4);                            /* 0x093FCC move.l a4, -(a7) */
    push_long(m, r, 0x00093FD4u);                   /* 0x093FCE jsr $8a436.l */
    if ((rc = Pb_08A436(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093FD4 addq.w #$4, a7 */

    push_long(m, r, 0x00093FDAu);                   /* 0x093FD6 bsr.w $93db0 */
    if ((rc = Pb_093DB0(m, r)) < 0) return rc;

    d0 = rd32(m, a4 + 0x10u);                       /* 0x093FDA move.l $10(a4), d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);  /* 0x093FDE add.l d0, $8(a4) */
    d0 = rd32(m, a4 + 0x14u);                       /* 0x093FE2 move.l $14(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);  /* 0x093FE6 add.l d0, $c(a4) */

    x = (int16_t)rd16(m, a4 + 0x08u);
    if (rd8(m, a4 + 0x28u) != 0u) {                 /* 0x093FEA..0x093FEE tst.b $28(a4) ; beq.b $93ffe */
        d1w = 0x0060u;                              /* 0x093FF0 move.w #$60, d1 */
        /* 0x093FF4..0x093FFA cmpi.w #$60, $8(a4) ; sge.b d0 */
        d0 = (d0 & 0xFFFFFF00u) | ((x >= 0x0060) ? 0xFFu : 0x00u);
    } else {                                        /* 0x093FFC bra.b $9400a */
        d1w = 0x00E0u;                              /* 0x093FFE move.w #$e0, d1 */
        /* 0x094002..0x094008 cmpi.w #$e0, $8(a4) ; sle.b d0 */
        d0 = (d0 & 0xFFFFFF00u) | ((x <= 0x00E0) ? 0xFFu : 0x00u);
    }
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);

    if ((uint8_t)d0 == 0u) {                        /* 0x09400A..0x09400C tst.b d0 ; beq.b $93fc4 */
        /* Tail of 0x093FBE at 0x093FC4..0x093FCA (not counted here) */
        wr32(m, r->a[6], 0x00093FCCu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a4 + 0x08u, d1w);                       /* 0x09400E move.w d1, $8(a4) */
    wr16(m, a4 + 0x2Au, 0x003Bu);                   /* 0x094012 move.w #$3b, $2a(a4) */
    wr32(m, r->a[6], 0x00094020u);                  /* 0x094018 move.l #$94020, (a6) */
    r->a[7] += 4u;                                  /* 0x09401E rts */
    return 0;
}
