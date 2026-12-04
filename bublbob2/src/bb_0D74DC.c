/* ROM 0x0D74DC: spawn an enemy of type 0x13 (object block at A6) through
 * 0x01BC70, initialise state, sprite id 0x8388, the 0x0C95AA parameter
 * timers and mode 4 via 0x01BE54; a failed allocation clears (A6). */
#include "bb_auto.h"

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


int Bb_0D74DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint16_t d0;

    wr32(m, sp - 4u, r->d[0]);           /* 0x0D74DC movem.l d0,-(a7) */
    r->a[7] = sp - 4u;
    r->a[7] -= 4u; wr32(m, r->a[7], 0x0D75BCu); /* 0x0D74E0 pea */
    r->a[7] -= 2u; wr16(m, r->a[7], 0x13u);     /* 0x0D74E4 move.w #0x13 */
    push_long(m, r, 0x0D74EEu);                 /* 0x0D74E8 jsr 01BC70 */
    if (cached_palette(m, r) < 0) return -1;
    d0 = rd16(m, r->a[7]);                      /* 0x0D74EE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 6u;                              /* 0x0D74F0 */
    if (d0 == 0u) {                             /* 0x0D74F4 */
        wr32(m, a6, 0u);                        /* 0x0D74FA clr.l (a6) */
    } else {
        wr8(m, a6 + 0x0Eu, (uint8_t)d0);        /* 0x0D7500 */
        wr8(m, a6 + 0x5Eu, (uint8_t)d0);        /* 0x0D7504 */
        wr16(m, a6 + 0x04u, 0x14u);             /* 0x0D7508 */
        wr16(m, a6 + 0x10u, 0u);                /* 0x0D750E */
        wr16(m, a6 + 0x12u, 0x100u);            /* 0x0D7514 */
        wr8(m, a6 + 0x0Eu, 0u);                 /* 0x0D751A */
        wr16(m, a6 + 0x18u, 0x8388u);           /* 0x0D7520 */
        d0 = (uint16_t)(rd16(m, a5 + 0x6E7Au) & 0x3Fu); /* 0x0D7526 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + d0)); /* 0x0D752E */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(rd16(m, a5 + 0x6E7Au) + 2u)); /* 0x0D7532 */
        push_long(m, r, 0x0D753Cu);             /* 0x0D7536 jsr 0C95AA */
        enemy_parameters(m, r);
        wr16(m, a6 + 0x76u, 0u);                /* 0x0D753C */
        wr8(m, a6 + 0x60u, 0u);                 /* 0x0D7540 */
        wr8(m, a6 + 0x61u, 0u);                 /* 0x0D7544 */
        wr8(m, a6 + 0x62u, 0u);                 /* 0x0D7548 */
        wr8(m, a6 + 0x63u, 0u);                 /* 0x0D754C */
        wr8(m, a6 + 0x64u, 0u);                 /* 0x0D7550 */
        wr8(m, a6 + 0x65u, 0u);                 /* 0x0D7554 */
        wr8(m, a6 + 0x66u, 0u);                 /* 0x0D7558 */
        wr8(m, a6 + 0x6Cu, 0u);                 /* 0x0D755C */
        wr8(m, a6 + 0x6Du, 0u);                 /* 0x0D7560 */
        wr8(m, a6 + 0x6Eu, 0u);                 /* 0x0D7564 */
        r->a[7] -= 4u; wr32(m, r->a[7], a6);    /* 0x0D7568 pea (a6) */
        r->a[7] -= 2u; wr16(m, r->a[7], 4u);    /* 0x0D756A move.w #4 */
        push_long(m, r, 0x0D7574u);             /* 0x0D756E jsr 01BE54 */
        if (Bb_01BE54(m, r) < 0) return -1;
        r->a[7] += 6u;                          /* 0x0D7574 */
        wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) | 4u)); /* 0x0D7578 bset #2 */
        wr8(m, a6 + 0x60u, 0x94u);              /* 0x0D757E */
        if (rd8(m, a6) & 2u)                    /* 0x0D7584 btst #1,(a6) */
            wr8(m, a6 + 0x60u, 0xECu);          /* 0x0D758A */
        wr8(m, a6 + 0x66u, 0xFFu);              /* 0x0D7590 */
        wr8(m, a6 + 0x62u, rd8(m, a6 + 0x60u)); /* 0x0D7596 */
        wr8(m, a6 + 0x65u, rd8(m, a6 + 0x60u)); /* 0x0D759C */
        wr8(m, a6 + 0x61u, 0u);                 /* 0x0D75A2 */
        wr8(m, a6 + 0x67u, 0u);                 /* 0x0D75A6 */
        wr16(m, a6 + 0x68u, rd16(m, a6 + 0x7Au)); /* 0x0D75AA */
        wr16(m, a6 + 0x6Au, 0x4Bu);             /* 0x0D75B0 */
    }
    r->d[0] = rd32(m, sp - 4u);                 /* 0x0D75B6 movem.l (a7)+ */
    r->a[7] = sp + 4u;                          /* 0x0D75BA rts */
    return 0;
}
