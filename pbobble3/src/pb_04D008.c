/* ROM 0x04D008: UNVERIFIED (dead code in unver_ok.tsv, inj.py gives 0 pairs; calls mid-instruction 0x00280E): check threshold via 0x00280E, format status via Pb_04D05C and Pb_005AB0, and add D0.w to D3.w. */
#include "pb_auto.h"

int Pb_04D008(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0004D00Eu);                   /* 0x04D008 jsr $280e.l */
    r->pc = 0x0000280Eu;                            /* 0x00280E is mid-instruction ($dbf2) of 0x00280C move.w -$240e(a5), d0 */
    return 0;

    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x04D00E move.b d0, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)(int8_t)r->d[5]); /* 0x04D010 ext.w d5 */
    r->d[6] = set_word(r->d[6], rd16(m, r->a[5] - 0x240Cu)); /* 0x04D012 move.w -$240c(a5), d6 */

    push_long(m, r, 0x0004D01Au);                   /* 0x04D016 bsr.w $4d05c */
    rc = Pb_04D05C(m, r);
    if (rc < 0) {
        return rc;
    }

    push_word(m, r, 0x0000u);                       /* 0x04D01A clr.w -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x04D01C move.l a0, -(a7) */
    push_long(m, r, 0x0012EAA3u);                   /* 0x04D01E move.l #$12eaa3, -(a7) */
    push_long(m, r, 0x0004D02Au);                   /* 0x04D024 jsr $5ab0.l */
    rc = Pb_005AB0(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 10u;                                 /* 0x04D02A lea.l $a(a7), a7 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x04D02E add.w d0, d3 */

    r->a[7] += 4u;                                  /* 0x04D030 rts */
    return 0;
}
