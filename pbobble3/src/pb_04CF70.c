/* ROM 0x04CF70: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; calls ROM data table 0x12BFE4): format status string into A5+0x2F2A via sub_04D032, compute centered X in D3.w, and call 0x12BFE4. */
#include "pb_auto.h"

/* Helper 0x04D032 (unverified): format free-play/credit string via Pb_002838, Pb_04D05C, and Pb_005AB0. */
static int sub_04D032(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d5w;
    int rc;

    push_long(m, r, 0x0004D038u);                   /* 0x04D032 jsr $2838.l */
    if ((rc = Pb_002838(m, r)) < 0) {
        return rc;
    }

    d5w = (uint16_t)(int16_t)(int8_t)r->d[0];       /* 0x04D038..0x04D03A move.b d0, d5 ; ext.w d5 */
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x2408u)); /* 0x04D03C move.w -$2408(a5), d6 */

    push_long(m, r, 0x0004D044u);                   /* 0x04D040 bsr.w $4d05c */
    if ((rc = Pb_04D05C(m, r)) < 0) {
        return rc;
    }

    push_word(m, r, 0x0000u);                       /* 0x04D044 clr.w -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x04D046 move.l a0, -(a7) */
    push_long(m, r, 0x0012EA88u);                   /* 0x04D048 move.l #$12ea88, -(a7) */
    push_long(m, r, 0x0004D054u);                   /* 0x04D04E jsr $5ab0.l */
    if ((rc = Pb_005AB0(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 10u;                                 /* 0x04D054 lea.l $a(a7), a7 */
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + (uint16_t)r->d[0])); /* 0x04D058 add.w d0, d3 */
    r->a[7] += 4u;                                  /* 0x04D05A rts */
    return 0;
}

int Pb_04CF70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3w;
    int rc;

    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x2F28u)); /* 0x04CF70 move.w $2f28(a5), d2 */
    r->d[3] = 0u;                                   /* 0x04CF74 moveq #$0, d3 */
    r->a[0] = a5 + 0x2F2Au;                         /* 0x04CF76 lea.l $2f2a(a5), a0 */

    push_long(m, r, 0x0004CF7Eu);                   /* 0x04CF7A bsr.w $4d032 */
    if ((rc = sub_04D032(m, r)) < 0) {
        return rc;
    }

    d3w = (uint16_t)(0u - (uint16_t)r->d[3]);       /* 0x04CF7E neg.w d3 */
    d3w = (uint16_t)(d3w + 0x0028u);                /* 0x04CF80 addi.w #$28, d3 */
    d3w = (uint16_t)(d3w << 3);                     /* 0x04CF84 lsl.w #$3, d3 */
    d3w = (uint16_t)(d3w >> 1);                     /* 0x04CF86 lsr.w #$1, d3 */
    r->d[3] = set_word(r->d[3], d3w);

    r->a[0] = a5 + 0x2F2Au;                         /* 0x04CF88 lea.l $2f2a(a5), a0 */
    r->d[0] = set_word(r->d[0], d3w);               /* 0x04CF8C move.w d3, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[2]); /* 0x04CF8E move.w d2, d1 */
    r->d[2] = set_word(r->d[2], 0x0126u);           /* 0x04CF90 move.w #$126, d2 */

    push_long(m, r, 0x0004CF9Au);                   /* 0x04CF94 jsr $12bfe4.l */
    r->pc = 0x0012BFE4u;                            /* 0x12BFE4 holds ROM data table (0420 0003 0006 0088...) */
    return 0;

    r->a[7] += 4u;                                  /* 0x04CF9A rts */
    return 0;
}
