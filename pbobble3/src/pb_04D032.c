/* ROM 0x04D032: UNVERIFIED (dead code in unver_ok.tsv; inj.py causes reset/pairs=0 because Pb_002838 unmasks interrupts before Pb_04D05C/Pb_005AB0 run 65536-iteration loops): deduct credits via Pb_002838, format status via Pb_04D05C and Pb_005AB0, and add D0.w to D3.w. */
#include "pb_auto.h"

int Pb_04D032(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0004D038u);                   /* 0x04D032 jsr $2838.l */
    if ((rc = Pb_002838(m, r)) < 0) return rc;

    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x04D038 move.b d0, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)(int8_t)r->d[5]); /* 0x04D03A ext.w d5 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] - 0x2408u)); /* 0x04D03C move.w -$2408(a5), d6 */

    push_long(m, r, 0x0004D044u);                   /* 0x04D040 bsr.w $4d05c */
    if ((rc = Pb_04D05C(m, r)) < 0) return rc;

    push_word(m, r, 0x0000u);                       /* 0x04D044 clr.w -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x04D046 move.l a0, -(a7) */
    push_long(m, r, 0x0012EA88u);                   /* 0x04D048 move.l #$12ea88, -(a7) */
    push_long(m, r, 0x0004D054u);                   /* 0x04D04E jsr $5ab0.l */
    if ((rc = Pb_005AB0(m, r)) < 0) return rc;

    r->a[7] += 10u;                                 /* 0x04D054 lea.l $a(a7), a7 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x04D058 add.w d0, d3 */

    r->a[7] += 4u;                                  /* 0x04D05A rts */
    return 0;
}
