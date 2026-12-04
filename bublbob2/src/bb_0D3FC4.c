/* ROM 0x0D3FC4: spawn an enemy of type 6 (object block at A6) through
 * 0x01BC70 and initialise state, sprite id 0x8081, timers (0x0C95AA) and
 * mode 1 (0x01BE54); a failed allocation clears (A6). */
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

int Bb_0D3FC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t saved0 = r->d[0] | 0xFFu;   /* 0x0D3FD0 ori.b #$ff,d0 */
    uint16_t d0;

    /* 0x0D3FC4-0x0D3FCC: bset.b #0,(a2)/(a3)/(a4) on the entry path. */
    wr8(m, r->a[2], (uint8_t)(rd8(m, r->a[2]) | 1u));
    wr8(m, r->a[3], (uint8_t)(rd8(m, r->a[3]) | 1u));
    wr8(m, r->a[4], (uint8_t)(rd8(m, r->a[4]) | 1u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)saved0;

    wr32(m, sp - 8u, saved0); wr32(m, sp - 4u, r->d[1]); /* 0x0D3FD4 movem.l d0-d1,-(a7) */
    r->a[7] = sp - 8u;
    r->a[7] -= 4u; wr32(m, r->a[7], 0x0D40C8u);  /* 0x0D3FD8 pea */
    r->a[7] -= 2u; wr16(m, r->a[7], 6u);         /* 0x0D3FDC move.w #6 */
    push_long(m, r, 0x0D3FE6u);                  /* 0x0D3FE0 jsr 01BC70 */
    if (cached_palette(m, r) < 0) return -1;
    d0 = rd16(m, r->a[7]);                       /* 0x0D3FE6 move.w (a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 6u;                               /* 0x0D3FE8 */
    if (d0 == 0u) {                              /* 0x0D3FEC tst.w ; bne */
        wr32(m, a6, 0u);                         /* 0x0D3FF2 clr.l (a6) */
    } else {
        wr8(m, a6 + 0x0Eu, (uint8_t)d0);         /* 0x0D3FF8 */
        wr8(m, a6 + 0x5Eu, (uint8_t)d0);         /* 0x0D3FFC */
        wr16(m, a6 + 0x04u, 0x14u);              /* 0x0D4000 */
        wr16(m, a6 + 0x10u, 0u);                 /* 0x0D4006 */
        wr16(m, a6 + 0x12u, 0x100u);             /* 0x0D400C */
        wr8(m, a6 + 0x0Eu, 0u);                  /* 0x0D4012 */
        wr16(m, a6 + 0x18u, 0x8081u);            /* 0x0D4018 */
        d0 = (uint16_t)(rd16(m, a5 + 0x6E7Au) & 0x3Fu); /* 0x0D401E */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + d0)); /* 0x0D4026 */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(rd16(m, a5 + 0x6E7Au) + 2u)); /* 0x0D402A */
        push_long(m, r, 0x0D4034u);              /* 0x0D402E jsr 0C95AA */
        enemy_parameters(m, r);
        wr16(m, a6 + 0x76u, 0u);                 /* 0x0D4034 */
        wr16(m, a6 + 0x60u, 0u);                 /* 0x0D4038 */
        wr16(m, a6 + 0x62u, 0u);                 /* 0x0D403C */
        wr8(m, a6 + 0x64u, 0u);                  /* 0x0D4040 */
        wr8(m, a6 + 0x65u, 0u);                  /* 0x0D4044 */
        wr8(m, a6 + 0x66u, 0u);                  /* 0x0D4048 */
        wr8(m, a6 + 0x67u, 0u);                  /* 0x0D404C */
        wr8(m, a6 + 0x68u, 0u);                  /* 0x0D4050 */
        wr8(m, a6 + 0x69u, 0u);                  /* 0x0D4054 */
        wr8(m, a6 + 0x6Au, 0u);                  /* 0x0D4058 */
        wr8(m, a6 + 0x6Bu, 0u);                  /* 0x0D405C */
        wr8(m, a6 + 0x6Cu, 0u);                  /* 0x0D4060 */
        wr8(m, a6 + 0x6Du, 0u);                  /* 0x0D4064 */
        wr8(m, a6 + 0x67u, 0u);                  /* 0x0D4068 */
        wr16(m, a6 + 0x62u, 0u);                 /* 0x0D406E */
        wr8(m, a6 + 0x64u, 0u);                  /* 0x0D4072 */
        wr8(m, a6 + 0x65u, 0x40u);               /* 0x0D4076 */
        wr8(m, a6 + 0x68u, 0x10u);               /* 0x0D407C */
        wr8(m, a6 + 0x69u, 0u);                  /* 0x0D4082 */
        wr8(m, a6 + 0x6Au, 0u);                  /* 0x0D4086 */
        wr8(m, a6 + 0x6Cu, 0u);                  /* 0x0D408A */
        d0 = (uint16_t)(rd16(m, a6 + 0x7Au) << 2); /* 0x0D408E lsl.w #2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr16(m, a6 + 0x60u, d0);                 /* 0x0D4094 */
        d0 = (uint16_t)(rd16(m, a6 + 0x7Au) >> 1); /* 0x0D4098 lsr.w #1 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr16(m, a6 + 0x6Eu, d0);                 /* 0x0D409E */
        wr8(m, a6 + 0x66u, 0u);                  /* 0x0D40A2 */
        if (rd8(m, a6) & 2u)                     /* 0x0D40A6 btst #1,(a6) */
            wr8(m, a6 + 0x66u, 1u);              /* 0x0D40AC */
        r->a[7] -= 4u; wr32(m, r->a[7], a6);     /* 0x0D40B2 pea (a6) */
        r->a[7] -= 2u; wr16(m, r->a[7], 1u);     /* 0x0D40B4 */
        push_long(m, r, 0x0D40BEu);              /* 0x0D40B8 jsr 01BE54 */
        if (Bb_01BE54(m, r) < 0) return -1;
        r->a[7] += 6u;                           /* 0x0D40BE */
    }
    r->d[0] = saved0; r->d[1] = rd32(m, sp - 4u); /* 0x0D40C2 movem.l (a7)+ */
    r->a[7] = sp + 4u;                           /* 0x0D40C6 rts */
    return 0;
}
