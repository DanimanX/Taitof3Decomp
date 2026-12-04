/* ROM 0x0D3558: spawn an enemy of type 6 through the palette/object allocator
 * 0x01BC70 and initialize its object block at A6 (state/timer/animation
 * fields, enemy parameter tables 0x0C95AA, mode 1 via 0x01BE54). */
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

int Bb_0D3558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t sp = r->a[7];
    uint32_t saved0 = r->d[0] | 0xFFu;   /* 0x0D3568 ori.b #$ff,d0 */
    uint16_t d0;

    /* 0x0D3558-0x0D3564: four btst on (0xA,An,d0.w) - reads only. */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 = (uint16_t)saved0);
    (void)d0;
    wr32(m, sp - 4u, saved0);            /* 0x0D356C movem.l d0,-(a7) */
    r->a[7] = sp - 4u;
    r->a[7] -= 4u; wr32(m, r->a[7], 0x0D3630u); /* 0x0D3570 pea */
    r->a[7] -= 2u; wr16(m, r->a[7], 6u);        /* 0x0D3574 move.w #6 */
    push_long(m, r, 0x0D357Eu);                 /* 0x0D3578 jsr 01BC70 */
    if (cached_palette(m, r) < 0) return -1;
    d0 = rd16(m, r->a[7]);                      /* 0x0D357E move.w (a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 6u;                              /* 0x0D3580 */
    if (d0 == 0u) {                             /* 0x0D3584 tst.w ; bne */
        wr32(m, a6, 0u);                        /* 0x0D358A clr.l (a6) */
    } else {
        wr8(m, a6 + 0x0Eu, (uint8_t)d0);        /* 0x0D3590 */
        wr8(m, a6 + 0x5Eu, (uint8_t)d0);        /* 0x0D3594 */
        wr16(m, a6 + 0x04u, 0x14u);             /* 0x0D3598 */
        wr16(m, a6 + 0x10u, 0u);                /* 0x0D359E */
        wr16(m, a6 + 0x12u, 0x100u);            /* 0x0D35A4 */
        wr16(m, a6 + 0x18u, 0x7F81u);           /* 0x0D35AA */
        d0 = (uint16_t)(rd16(m, a5 + 0x6E7Au) & 0x3Fu); /* 0x0D35B0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + d0)); /* 0x0D35B8 */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(rd16(m, a5 + 0x6E7Au) + 2u)); /* 0x0D35BC */
        push_long(m, r, 0x0D35C6u);             /* 0x0D35C0 jsr 0C95AA */
        enemy_parameters(m, r);
        wr16(m, a6 + 0x76u, 0u);                /* 0x0D35C6 */
        wr16(m, a6 + 0x60u, 0u);                /* 0x0D35CA */
        wr8(m, a6 + 0x62u, 0u);                 /* 0x0D35CE */
        wr8(m, a6 + 0x63u, 0u);                 /* 0x0D35D2 */
        wr8(m, a6 + 0x64u, 0u);                 /* 0x0D35D6 */
        wr8(m, a6 + 0x65u, 0u);                 /* 0x0D35DA */
        wr16(m, a6 + 0x66u, 0u);                /* 0x0D35DE */
        wr8(m, a6 + 0x68u, 0u);                 /* 0x0D35E2 */
        wr8(m, a6 + 0x69u, 0u);                 /* 0x0D35E6 */
        wr8(m, a6 + 0x6Eu, 0u);                 /* 0x0D35EA */
        r->a[7] -= 4u; wr32(m, r->a[7], a6);    /* 0x0D35EE pea (a6) */
        r->a[7] -= 2u; wr16(m, r->a[7], 1u);    /* 0x0D35F0 */
        push_long(m, r, 0x0D35FAu);             /* 0x0D35F4 jsr 01BE54 */
        if (Bb_01BE54(m, r) < 0) return -1;
        r->a[7] += 6u;                          /* 0x0D35FA */
        wr8(m, a6 + 0x62u, 0u);                 /* 0x0D35FE */
        if (rd8(m, a6) & 2u)                    /* 0x0D3602 btst #1,(a6) */
            wr8(m, a6 + 0x62u, 1u);             /* 0x0D3608 */
        wr8(m, a6 + 0x64u, 0u);                 /* 0x0D360E */
        wr8(m, a6 + 0x65u, 0u);                 /* 0x0D3612 */
        wr8(m, a6 + 0x63u, 0u);                 /* 0x0D3616 */
        wr8(m, a6 + 0x69u, 0u);                 /* 0x0D361A */
        wr16(m, a6 + 0x6Cu, rd16(m, a6 + 0x78u)); /* 0x0D361E */
        wr8(m, a6 + 0x6Fu, 0x7Fu);              /* 0x0D3624 */
    }
    r->d[0] = saved0;                           /* 0x0D362A movem.l (a7)+ */
    r->a[7] = sp + 4u;                          /* 0x0D362E rts */
    return 0;
}
