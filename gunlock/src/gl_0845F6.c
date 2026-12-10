/* ROM 0x0845F6: ease the object's +0x18/+0x1C fields toward two D6-indexed signed
 * table deltas (tables 0x9F76 via 0x9E5E and 0x9EF6 via 0x9E4E, scaled by D2) and
 * add the resulting steps into the +0x08/+0x0C fields. */
#include "gl_auto.h"

/* 0x009E5E: lea.l $9f76(pc),a0 ; andi.w #$ff,d0 ; move.w (a0,d0.w*2),d0 ; ext.l d0 ; rts */
static void sub_009E5E(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t idx;
    int16_t v;

    push_long(m, r, ret);                              /* 0x009E58 jsr pushes the return PC */
    r->a[0] = 0x00009F76u;                             /* 0x009E5E lea.l $9f76(pc),a0 */
    idx = r->d[0] & 0xFFu;                             /* 0x009E62 andi.w #$ff,d0 */
    v = (int16_t)rd16(m, 0x00009F76u + idx * 2u);      /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)v;                    /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                     /* 0x009E6C rts */
}

/* 0x009E4E: lea.l $9ef6(pc),a0 ; andi.w #$ff,d0 ; move.w (a0,d0.w*2),d0 ; ext.l d0 ; rts */
static void sub_009E4E(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t idx;
    int16_t v;

    push_long(m, r, ret);                              /* 0x009E58 jsr pushes the return PC */
    r->a[0] = 0x00009EF6u;                             /* 0x009E4E lea.l $9ef6(pc),a0 */
    idx = r->d[0] & 0xFFu;                             /* 0x009E52 andi.w #$ff,d0 */
    v = (int16_t)rd16(m, 0x00009EF6u + idx * 2u);      /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)v;                    /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                     /* 0x009E5C rts */
}

int Gl_0845F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d3, t;
    int32_t prod;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[6] & 0xFFu); /* 0x0845F6 move.b d6,d0 */
    sub_009E5E(m, r, 0x0845FEu);                           /* 0x0845F8 jsr $9e5e.l */

    t = r->d[0] << 6;                                 /* 0x0845FE asl.l #$6,d0 */
    t = (t << 16) | (t >> 16);                        /* 0x084600 swap d0 */
    /* 0x084602 muls.w d2,d0 : the LOW word of the swapped D0 (the original HIGH word)
     * is the multiplicand; the 32-bit product replaces all of D0. */
    prod = (int32_t)(int16_t)(t & 0xFFFFu) * (int32_t)(int16_t)r->d[2];
    d0 = (uint32_t)(prod >> 4);                       /* 0x084604 asr.l #$4,d0 */
    d0 -= rd32(m, a4 + 0x18u);                        /* 0x084606 sub.l $18(a4),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);                /* 0x08460A asr.l #$5,d0 */
    d3 = (uint32_t)((int32_t)d0 >> 2);                /* 0x08460C move.l d0,d3 ; 0x08460E asr.l #$2,d3 */
    d0 += d3;                                         /* 0x084610 add.l d3,d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0);    /* 0x084612 add.l d0,$18(a4) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[6] & 0xFFu); /* 0x084616 move.b d6,d0 */
    sub_009E4E(m, r, 0x08461Eu);                           /* 0x084618 jsr $9e4e.l */

    t = r->d[0] << 6;                                 /* 0x08461E asl.l #$6,d0 */
    t = (t << 16) | (t >> 16);                        /* 0x084620 swap d0 */
    prod = (int32_t)(int16_t)(t & 0xFFFFu) * (int32_t)(int16_t)r->d[2]; /* 0x084622 muls.w d2,d0 */
    d0 = (uint32_t)(prod >> 4);                       /* 0x084624 asr.l #$4,d0 */
    d0 -= rd32(m, a4 + 0x1Cu);                        /* 0x084626 sub.l $1c(a4),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);                /* 0x08462A asr.l #$5,d0 */
    d3 = (uint32_t)((int32_t)d0 >> 2);                /* 0x08462C move.l d0,d3 ; 0x08462E asr.l #$2,d3 */
    d0 += d3;                                         /* 0x084630 add.l d3,d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d0);    /* 0x084632 add.l d0,$1c(a4) */

    d0 = rd32(m, a4 + 0x18u);                         /* 0x084636 move.l $18(a4),d0 */
    d1 = rd32(m, a4 + 0x1Cu);                         /* 0x08463A move.l $1c(a4),d1 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0);    /* 0x08463E add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d1);    /* 0x084642 add.l d1,$c(a4) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[3] = d3;
    r->a[7] += 4u;                                    /* 0x084646 rts */
    return 0;
}
