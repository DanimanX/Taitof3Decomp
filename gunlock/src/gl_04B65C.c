/* ROM 0x04B65C: two-axis fixed-point scale: look up a signed 8-bit table value for
 * the low byte of D0, multiply it (muls.w, full 32-bit product) by D1's word and
 * arithmetic-shift right 6, then repeat for the low byte of D2 against D3's word. */
#include "gl_auto.h"

/* 0x009E4E: lea.l $9EF6(pc),A0 ; D0 = ext.l(table1[D0 & 0xFF]) ; rts */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;
    int16_t v = (int16_t)rd16(m, 0x009EF6u + idx * 2u);

    r->a[0] = 0x009EF6u;                    /* 0x009E4E lea.l $9EF6(pc),A0 */
    r->d[0] = (uint32_t)(int32_t)v;         /* 0x009E52 andi.w #$ff / 0x009E56 move.w (A0,D0*2) / 0x009E5A ext.l */
    r->a[7] += 4u;                          /* 0x009E5C rts pops the pushed return address */
}

/* 0x009E5E: lea.l $9F76(pc),A0 ; D0 = ext.l(table2[D0 & 0xFF]) ; rts */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;
    int16_t v = (int16_t)rd16(m, 0x009F76u + idx * 2u);

    r->a[0] = 0x009F76u;                    /* 0x009E5E lea.l $9F76(pc),A0 */
    r->d[0] = (uint32_t)(int32_t)v;         /* 0x009E62 andi.w #$ff / 0x009E66 move.w (A0,D0*2) / 0x009E6A ext.l */
    r->a[7] += 4u;                          /* 0x009E6C rts pops the pushed return address */
}

int Gl_04B65C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);    /* 0x04B65C move.b d0,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);  /* 0x04B65E move.w d1,d3 */

    push_long(m, r, 0x04B666u);                                /* 0x04B660 jsr $9E4E */
    sub_009E4E(m, r);

    /* 0x04B666 muls.w d0,d1 : signed word * signed word -> full 32-bit product in D1 */
    r->d[1] = (uint32_t)((int32_t)(int16_t)r->d[1] * (int32_t)(int16_t)r->d[0]);
    r->d[1] = (uint32_t)(((int32_t)r->d[1]) >> 6);             /* 0x04B668 asr.l #$6,d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu);     /* 0x04B66A move.b d2,d0 */

    push_long(m, r, 0x04B672u);                                /* 0x04B66C jsr $9E5E */
    sub_009E5E(m, r);

    /* 0x04B672 muls.w d3,d0 : signed word * signed word -> full 32-bit product in D0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)r->d[3]);
    r->d[0] = (uint32_t)(((int32_t)r->d[0]) >> 6);             /* 0x04B674 asr.l #$6,d0 */

    r->a[7] = sp + 4u;                                         /* 0x04B676 rts pops the caller's PC */
    return 0;
}
