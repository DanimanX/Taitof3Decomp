/* ROM 0x0D7B6C: spawn an enemy of type 1 (object block at A6) through
 * 0x01BC70, initialise state, sprite id 0x8082, the parameter timers of
 * 0x0C95AA and mode 1 via 0x01BE54; a failed allocation clears (A6). The
 * entry point lies in the parameter table before 0x0D7BC0, so BCLR.B words
 * run first (they leave the return address on the stack untouched). */
#include "bb_auto.h"

static void bclr_byte(const f3mem_t *m, uint32_t addr, uint32_t bit)
{
    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~(1u << (bit & 7u))));
}

/* ROM 0x01BC70: return the cached palette slot or zero when the pool is full. */
static int cached_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int32_t group = (int16_t)rd16(m, sp + 4u);                /* 0x01BC70-0x01BC74 */
    uint8_t slot = rd8(m, r->a[5] + 0x32Bu + (uint32_t)group); /* 0x01BC78 */

    if (slot != 0u) {                                          /* 0x01BC7E */
        wr16(m, sp + 4u, (uint16_t)((r->d[2] & 0xFF00u) | slot)); /* 0x01BCCA-0x01BCCE */
    } else if ((uint8_t)(rd8(m, r->a[5] + 0x32Au) - 8u) & 0x80u) { /* 0x01BC80-0x01BC8A */
        return -1;                                             /* 0x01BC8C-0x01BCC8 Line-A palette load */
    } else {
        wr16(m, sp + 4u, 0u);                                  /* 0x01BCD0 */
    }
    r->a[7] += 4u;                                             /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: advance the two enemy parameter sequences into A6+0x7A/+0x78. */
static void enemy_parameters(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t first = rd8(m, a5 + 0x6EC8u);
    uint8_t second = rd8(m, a5 + 0x6EC9u);
    uint16_t a, b;

    if ((int8_t)first > 0x14) first = 0u;                      /* 0x0C95B2-0x0C95BA */
    if ((int8_t)second > 0x14) second = 0u;                    /* 0x0C95BE-0x0C95C6 */
    a = rd16(m, 0x0C94F4u + 2u * first);                       /* 0x0C95CA-0x0C95CE */
    b = rd16(m, 0x0C951Eu + 2u * second);                      /* 0x0C95E4-0x0C95E8 */
    if (a & 0x0080u) { a = rd16(m, 0x0C94F4u); first = 0u; }    /* 0x0C95D4-0x0C95DC */
    wr16(m, a6 + 0x7Au, a);                                    /* 0x0C95E0 */
    if (b & 0x0080u) { b = rd16(m, 0x0C951Eu); second = 0u; }   /* 0x0C95EE-0x0C95F6 */
    wr16(m, a6 + 0x78u, b);                                    /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, (uint8_t)(first + 1u));               /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, (uint8_t)(second + 1u));              /* 0x0C9602 */
    r->a[7] += 4u;                                             /* 0x0C9606-0x0C960A */
}


int Bb_0D7B6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t idx = (uint32_t)(int32_t)(int16_t)r->d[0];
    uint32_t sv0 = (r->d[0] & 0xFFFFFF00u) | 0xFFu; /* 0x0D7B7C/0x0D7B90 ori.b #$ff,d0 */
    uint16_t d0;

    /* 0x0D7B6C-0x0D7BBC: BCLR.B d5,<ea> words of the entry data table. */
    bclr_byte(m, sp + 3u, r->d[5]);
    bclr_byte(m, (uint32_t)(r->a[0] + 3u + idx), r->d[5]);
    bclr_byte(m, (uint32_t)(r->a[1] + 3u + idx), r->d[5]);
    bclr_byte(m, (uint32_t)(r->a[2] + 3u + idx), r->d[5]);
    bclr_byte(m, (uint32_t)(r->a[5] + 8u + idx), r->d[5]);
    bclr_byte(m, (uint32_t)(r->a[6] + 8u + idx), r->d[5]);
    bclr_byte(m, (uint32_t)(sp + 8u + idx), r->d[5]);
    bclr_byte(m, (uint32_t)(r->a[6] + 8u + idx), r->d[5]);
    bclr_byte(m, r->a[1] + 0x0Au, r->d[5]);
    bclr_byte(m, r->a[2] + 0x0Au, r->d[5]);
    bclr_byte(m, r->a[3] + 8u, r->d[5]);
    bclr_byte(m, r->a[4] + 8u, r->d[5]);
    bclr_byte(m, r->a[5] + 8u, r->d[5]);
    bclr_byte(m, r->a[6] + 8u, r->d[5]);
    bclr_byte(m, (uint32_t)(r->a[3] + 8u + idx), r->d[5]);
    bclr_byte(m, (uint32_t)(r->a[4] + 8u + idx), r->d[5]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)sv0;

    wr32(m, sp - 8u, sv0); wr32(m, sp - 4u, r->d[1]); /* 0x0D7BC0 movem.l d0-d1,-(a7) */
    r->a[7] = sp - 8u;
    r->a[7] -= 4u; wr32(m, r->a[7], 0x0D7CB8u); /* 0x0D7BC4 pea */
    r->a[7] -= 2u; wr16(m, r->a[7], 1u);        /* 0x0D7BC8 move.w #1 */
    push_long(m, r, 0x0D7BD2u);                 /* 0x0D7BCC jsr 01BC70 */
    if (cached_palette(m, r) < 0) return -1;
    d0 = rd16(m, r->a[7]);                      /* 0x0D7BD2 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 6u;                              /* 0x0D7BD4 */
    if (d0 == 0u) {                             /* 0x0D7BD8 */
        wr32(m, a6, 0u);                        /* 0x0D7BDE clr.l (a6) */
    } else {
        wr8(m, a6 + 0x0Eu, (uint8_t)d0);        /* 0x0D7BE4 */
        wr8(m, a6 + 0x5Eu, (uint8_t)d0);        /* 0x0D7BE8 */
        wr16(m, a6 + 0x04u, 0x14u);             /* 0x0D7BEC */
        wr16(m, a6 + 0x10u, 0u);                /* 0x0D7BF2 */
        wr16(m, a6 + 0x12u, 0x100u);            /* 0x0D7BF8 */
        wr8(m, a6 + 0x0Eu, 0u);                 /* 0x0D7BFE */
        wr16(m, a6 + 0x18u, 0x8082u);           /* 0x0D7C04 */
        d0 = (uint16_t)(rd16(m, a5 + 0x6E7Au) & 0x3Fu); /* 0x0D7C0A */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + d0)); /* 0x0D7C12 */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(rd16(m, a5 + 0x6E7Au) + 2u)); /* 0x0D7C16 */
        push_long(m, r, 0x0D7C20u);             /* 0x0D7C1A jsr 0C95AA */
        enemy_parameters(m, r);
        wr16(m, a6 + 0x76u, 0u);                /* 0x0D7C20 */
        wr16(m, a6 + 0x60u, 0u);                /* 0x0D7C24 */
        wr16(m, a6 + 0x62u, 0u);                /* 0x0D7C28 */
        wr8(m, a6 + 0x64u, 0u);                 /* 0x0D7C2C */
        wr8(m, a6 + 0x65u, 0u);                 /* 0x0D7C30 */
        wr8(m, a6 + 0x66u, 0u);                 /* 0x0D7C34 */
        wr8(m, a6 + 0x67u, 0u);                 /* 0x0D7C38 */
        wr8(m, a6 + 0x68u, 0u);                 /* 0x0D7C3C */
        wr8(m, a6 + 0x69u, 0u);                 /* 0x0D7C40 */
        wr8(m, a6 + 0x6Au, 0u);                 /* 0x0D7C44 */
        wr8(m, a6 + 0x6Bu, 0u);                 /* 0x0D7C48 */
        wr8(m, a6 + 0x6Cu, 0u);                 /* 0x0D7C4C */
        wr8(m, a6 + 0x6Du, 0u);                 /* 0x0D7C50 */
        wr8(m, a6 + 0x6Eu, 0u);                 /* 0x0D7C54 */
        wr8(m, a6 + 0x72u, 0u);                 /* 0x0D7C58 */
        wr8(m, a6 + 0x67u, 0u);                 /* 0x0D7C5C */
        wr16(m, a6 + 0x62u, 0u);                /* 0x0D7C62 */
        wr8(m, a6 + 0x64u, 0u);                 /* 0x0D7C66 */
        wr8(m, a6 + 0x65u, 0x40u);              /* 0x0D7C6A */
        wr8(m, a6 + 0x68u, 0x10u);              /* 0x0D7C70 */
        wr8(m, a6 + 0x69u, 0u);                 /* 0x0D7C76 */
        wr8(m, a6 + 0x6Au, 0u);                 /* 0x0D7C7A */
        wr8(m, a6 + 0x6Cu, 0u);                 /* 0x0D7C7E */
        d0 = (uint16_t)(rd16(m, a6 + 0x7Au) << 2); /* 0x0D7C82 lsl.w #2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr16(m, a6 + 0x60u, d0);                /* 0x0D7C88 */
        wr16(m, a6 + 0x70u, rd16(m, a6 + 0x7Au)); /* 0x0D7C8C */
        wr8(m, a6 + 0x66u, 0u);                 /* 0x0D7C92 */
        if (rd8(m, a6) & 2u)                    /* 0x0D7C96 btst #1,(a6) */
            wr8(m, a6 + 0x66u, 1u);             /* 0x0D7C9C */
        r->a[7] -= 4u; wr32(m, r->a[7], a6);    /* 0x0D7CA2 pea (a6) */
        r->a[7] -= 2u; wr16(m, r->a[7], 1u);    /* 0x0D7CA4 */
        push_long(m, r, 0x0D7CAEu);             /* 0x0D7CA8 jsr 01BE54 */
        if (Bb_01BE54(m, r) < 0) return -1;
        r->a[7] += 6u;                          /* 0x0D7CAE */
    }
    r->d[0] = sv0; r->d[1] = rd32(m, sp - 4u);  /* 0x0D7CB2 movem.l (a7)+ */
    r->a[7] = sp + 4u;                          /* 0x0D7CB6 rts */
    return 0;
}
