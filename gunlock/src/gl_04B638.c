/* ROM 0x04B638: D1 and D3 scaled by signed 16-bit table entries (0x9EF6/0x9F76) indexed by the low bytes of D0/D2, each product reduced to a sign-extended 16-bit field. */
#include "gl_auto.h"

/* 0x009E4E: A0 = $9EF6 ; D0 = sign-extended word of the entry at ($9EF6 + (D0&$FF)*2) */
static void sub_09E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx;
    uint16_t w;

    r->a[0] = 0x00009EF6u;                                        /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x000000FFu);  /* 0x009E52 andi.w #$ff,d0 */
    idx = r->d[0] & 0xFFu;
    w = rd16(m, 0x00009EF6u + idx * 2u);                          /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)w;                      /* 0x009E5A ext.l d0 (sign-extends bit 15) */
    r->a[7] += 4u;                                                /* 0x009E5C rts */
}

/* 0x009E5E: A0 = $9F76 ; D0 = sign-extended word of the entry at ($9F76 + (D0&$FF)*2) */
static void sub_09E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx;
    uint16_t w;

    r->a[0] = 0x00009F76u;                                        /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x000000FFu);  /* 0x009E62 andi.w #$ff,d0 */
    idx = r->d[0] & 0xFFu;
    w = rd16(m, 0x00009F76u + idx * 2u);                          /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)w;                      /* 0x009E6A ext.l d0 (sign-extends bit 15) */
    r->a[7] += 4u;                                                /* 0x009E6C rts */
}

/* MULS.W: the FULL 32-bit signed product of the two signed words (not truncated) */
static uint32_t muls_w(uint32_t a, uint32_t b)
{
    return (uint32_t)((int32_t)(int16_t)a * (int32_t)(int16_t)b);
}

static uint32_t swap_l(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

/* EXT.L: sign-extend the low WORD (bit 15) to 32 bits */
static uint32_t ext_l(uint32_t v)
{
    return (uint32_t)(int32_t)(int16_t)(v & 0xFFFFu);
}

int Gl_04B638(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[2] = r->d[0] & 0x000000FFu;              /* 0x04B638 move.b d0,d2 */
    r->d[3] = r->d[1] & 0x0000FFFFu;              /* 0x04B63A move.w d1,d3 */

    push_long(m, r, 0x04B642u);                   /* 0x04B63C jsr $9e4e.l */
    sub_09E4E(m, r);

    r->d[1] = muls_w(r->d[0], r->d[1]);           /* 0x04B642 muls.w d0,d1 */
    r->d[1] <<= 2;                                /* 0x04B644 asl.l #$2,d1 */
    r->d[1] = swap_l(r->d[1]);                    /* 0x04B646 swap d1 */
    r->d[1] = ext_l(r->d[1]);                     /* 0x04B648 ext.l d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu); /* 0x04B64A move.b d2,d0 */

    push_long(m, r, 0x04B652u);                   /* 0x04B64C jsr $9e5e.l */
    sub_09E5E(m, r);

    r->d[0] = muls_w(r->d[3], r->d[0]);           /* 0x04B652 muls.w d3,d0 */
    r->d[0] <<= 2;                                /* 0x04B654 asl.l #$2,d0 */
    r->d[0] = swap_l(r->d[0]);                    /* 0x04B656 swap d0 */
    r->d[0] = ext_l(r->d[0]);                     /* 0x04B658 ext.l d0 */

    r->a[7] = sp + 4u;                            /* 0x04B65A rts */
    return 0;
}
