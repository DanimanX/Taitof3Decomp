/* ROM 0x0C6084: step a scroll ramp at A5+0x1BB0/0x1BDC/0x1BE0 - apply the
 * per-frame delta +0x1BE0 once while the remaining count +0x1BDC lasts - then
 * walk the counter at A5+0x1C12 toward zero by 1 (2 when it lies outside the
 * bounds word pair at 0xC60C2, i.e. cmp2.w picks the sign of the step). */
#include "ea_auto.h"

int Ea_0C6084(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    wr32(m, a5 + 0x1BE6u, 0u);                     /* 0x0C6084 clr.l $1be6(a5) */
    d0 = rd32(m, a5 + 0x1BDCu);                    /* 0x0C6088 move.l $1bdc(a5),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                /* 0x0C608C beq.b $c60a4 */
        d0 = rd32(m, a5 + 0x1BE0u);                /* 0x0C608E move.l $1be0(a5),d0 */
        r->d[0] = d0;
        wr32(m, a5 + 0x1BB0u, rd32(m, a5 + 0x1BB0u) + d0); /* 0x0C6092 add.l */
        wr32(m, a5 + 0x1BE6u, d0);                 /* 0x0C6096 move.l d0,$1be6(a5) */
        wr32(m, a5 + 0x1BDCu, rd32(m, a5 + 0x1BDCu) - d0); /* 0x0C609A sub.l */
        /* 0x0C609E bne.w $c60a4 / 0x0C60A2 nop: both ends lead to 0x0C60A4 */
    }

    d0 = set_word(d0, rd16(m, a5 + 0x1C12u));      /* 0x0C60A4 move.w $1c12(a5),d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 == 0u)                        /* 0x0C60A8 beq.b $c60c2 */
        goto done;

    d1 = set_word(r->d[1], (uint16_t)d0);          /* 0x0C60AA move.w d0,d1 */
    r->d[1] = d1;
    /* 0x0C60AC smi.b uses the N flag left by the move.w above */
    d0 = set_word(d0, ((int16_t)(uint16_t)d1 < 0) ? 0xFFFFu : 0x0000u);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0C60B0 add.w d0,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));           /* 0x0C60B2 addq.w #1 */
    /* 0x0C60B4 cmp2.w $c60c2(pc),d1: the PC base of a cmp2 is its displacement
     * word, so the bounds are the words at 0xC60C4/0xC60C6 = {-1, 1}; C is set
     * when d1 is outside them and bcc skips the doubling. */
    {
        int16_t lo = (int16_t)rd16(m, 0x000C60C4u);
        int16_t hi = (int16_t)rd16(m, 0x000C60C6u);
        int16_t v = (int16_t)(uint16_t)d1;

        if (v < lo || v > hi)                      /* 0x0C60BA bcc.b $c60be */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0)); /* 0x0C60BC */
    }
    wr16(m, a5 + 0x1C12u,                          /* 0x0C60BE sub.w d0,$1c12(a5) */
         (uint16_t)(rd16(m, a5 + 0x1C12u) - (uint16_t)d0));
    r->d[0] = d0;

done:
    r->a[7] += 4u;                                 /* 0x0C60C2 rts */
    return 0;
}
