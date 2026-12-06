/* ROM 0x0D67D0: spawn an enemy of type 8 (object block at A6) through
 * Fixed: D6 - CAS.B copies the destination byte into Dc (D6) when the compare fails.
 * 0x01BC70, initialise state, sprite id 0x8588, timers via 0x0C95AA and
 * mode 1 via 0x01BE54; a failed allocation clears (A6). The entry sits in a
 * data table, so two CAS.B and an ORI.B run before the real prologue. */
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

int Bb_0D67D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint8_t du = (uint8_t)(r->d[0] & 0xFFu);
    uint32_t saved0 = (r->d[0] & 0xFFFFFF00u) | 0xFFu; /* 0x0D67D8 ori.b #$ff,d0 */
    uint16_t d0;

    /* 0x0D67D0 / 0x0D67D4: CAS.B D6,D0,-(a4) and -(a5), leftover data words.
     * CAS copies D0 into the destination when it equals D6, otherwise it loads
     * D6 (the compare register) from the destination byte. */
    r->a[4] -= 1u;
    if (rd8(m, r->a[4]) == (uint8_t)r->d[6])
        wr8(m, r->a[4], du);
    else
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[4]);
    r->a[5] -= 1u;
    if (rd8(m, r->a[5]) == (uint8_t)r->d[6])
        wr8(m, r->a[5], du);
    else
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[5]);
    a5 = r->a[5];
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)saved0;

    wr32(m, sp - 4u, saved0);            /* 0x0D67DC movem.l d0,-(a7) */
    r->a[7] = sp - 4u;
    r->a[7] -= 4u; wr32(m, r->a[7], 0x0D689Cu); /* 0x0D67E0 pea */
    r->a[7] -= 2u; wr16(m, r->a[7], 8u);        /* 0x0D67E4 move.w #8 */
    push_long(m, r, 0x0D67EEu);                 /* 0x0D67E8 jsr 01BC70 */
    if (cached_palette(m, r) < 0) return -1;
    d0 = rd16(m, r->a[7]);                      /* 0x0D67EE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 6u;                              /* 0x0D67F0 */
    if (d0 == 0u) {                             /* 0x0D67F4 */
        wr32(m, a6, 0u);                        /* 0x0D67FA clr.l (a6) */
    } else {
        wr8(m, a6 + 0x0Eu, (uint8_t)d0);        /* 0x0D6800 */
        wr8(m, a6 + 0x5Eu, (uint8_t)d0);        /* 0x0D6804 */
        wr16(m, a6 + 0x04u, 0x14u);             /* 0x0D6808 */
        wr16(m, a6 + 0x10u, 0u);                /* 0x0D680E */
        wr16(m, a6 + 0x12u, 0x100u);            /* 0x0D6814 */
        wr8(m, a6 + 0x0Eu, 0u);                 /* 0x0D681A */
        wr16(m, a6 + 0x18u, 0x8588u);           /* 0x0D6820 */
        d0 = (uint16_t)(rd16(m, a5 + 0x6E7Au) & 0x3Fu); /* 0x0D6826 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + d0)); /* 0x0D682E */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(rd16(m, a5 + 0x6E7Au) + 2u)); /* 0x0D6832 */
        push_long(m, r, 0x0D683Cu);             /* 0x0D6836 jsr 0C95AA */
        enemy_parameters(m, r);
        wr16(m, a6 + 0x76u, 0u);                /* 0x0D683C */
        wr8(m, a6 + 0x60u, 0u);                 /* 0x0D6840 */
        wr8(m, a6 + 0x61u, 0u);                 /* 0x0D6844 */
        wr8(m, a6 + 0x62u, 0u);                 /* 0x0D6848 */
        wr8(m, a6 + 0x63u, 0u);                 /* 0x0D684C */
        wr16(m, a6 + 0x64u, 0u);                /* 0x0D6850 */
        wr16(m, a6 + 0x66u, 0u);                /* 0x0D6854 */
        wr8(m, a6 + 0x60u, 0u);                 /* 0x0D6858 */
        if (rd8(m, a6) & 2u)                    /* 0x0D685C btst #1,(a6) */
            wr8(m, a6 + 0x60u, 1u);             /* 0x0D6862 */
        wr8(m, a6 + 0x61u, 0u);                 /* 0x0D6868 */
        wr8(m, a6 + 0x63u, 0u);                 /* 0x0D686C */
        wr8(m, a6 + 0x62u, 0u);                 /* 0x0D6870 */
        wr8(m, a6 + 0x6Cu, 0u);                 /* 0x0D6874 */
        wr16(m, a6 + 0x68u, 0u);                /* 0x0D6878 */
        wr16(m, a6 + 0x6Au, 0x258u);            /* 0x0D687C */
        wr8(m, a6 + 0x6Du, 0u);                 /* 0x0D6882 */
        r->a[7] -= 4u; wr32(m, r->a[7], a6);    /* 0x0D6886 pea (a6) */
        r->a[7] -= 2u; wr16(m, r->a[7], 1u);    /* 0x0D6888 */
        push_long(m, r, 0x0D6892u);             /* 0x0D688C jsr 01BE54 */
        if (Bb_01BE54(m, r) < 0) return -1;
        r->a[7] += 6u;                          /* 0x0D6892 */
    }
    r->d[0] = saved0;                           /* 0x0D6896 movem.l (a7)+ */
    r->a[7] = sp + 4u;                          /* 0x0D689A rts */
    return 0;
}
