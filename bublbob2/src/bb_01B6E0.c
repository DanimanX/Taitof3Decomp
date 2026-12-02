/* ROM 0x01B6E0: run the 16 enemies (A5-0x3EB8, 0x80 apart; status longs
 * A5+0x2E8, 4 apart): live ones that are not frozen by a hit while A5+0x1F9
 * is set get their speed +0x4C (-1 while A5+0x1FD, 7 when angry bit 4 of
 * +1, else the round speed A5+0x1C8) and the physics step 0x01BEAC; in a
 * normal walk state their colour +0xE is the angry red 0x98 or the base
 * +0x5E (unless bit 7 of +3); then the hit flash 0x01B788. d0-d1/a0-a1 are
 * saved and restored. */
#include "bb_auto.h"

#define BF(v, o, w) (((v) >> (32 - (o) - (w))) & ((1u << (w)) - 1u))
#define BFI(v, o, w, x) (((v) & ~(((1u << (w)) - 1u) << (32 - (o) - (w)))) | (((x) & ((1u << (w)) - 1u)) << (32 - (o) - (w))))

/* ROM 0x01B788: hit flash of enemy A0 with its status long (A1): byte 0
 * counts flashes; field {14:6} is the on time (colour 0xB2), {26:6} the off
 * time, both reloaded from {8:6}/{20:6} for the next flash. Cleared when
 * the enemy is not hit (+0x3E == 0). */
static void h_01B788(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], v, d0;

    if (rd16(m, a0 + 0x3Eu) == 0u) {           /* 0x01B788 */
        wr8(m, a1, 0u);                        /* 0x01B7CC */
        goto out;
    }
    if (rd8(m, a1) == 0u)                      /* 0x01B790 */
        goto out;
    for (;;) {
        v = rd32(m, a1);
        d0 = BF(v, 14, 6);                     /* 0x01B794 bfextu (a1){14:6} */
        r->d[0] = d0;
        if (d0 != 0u) {
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x01B79A subq.w #1 */
            r->d[0] = d0;
            wr32(m, a1, BFI(v, 14, 6, d0));    /* 0x01B79C */
            wr8(m, a0 + 0x0Eu, 0xB2u);         /* 0x01B7A0 */
            goto out;
        }
        d0 = BF(v, 26, 6);                     /* 0x01B7A8 bfextu (a1){26:6} */
        r->d[0] = d0;
        if (d0 != 0u) {
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u);
            r->d[0] = d0;
            wr32(m, a1, BFI(v, 26, 6, d0));    /* 0x01B7B0 */
            goto out;
        }
        wr8(m, a1, (uint8_t)(rd8(m, a1) - 1u)); /* 0x01B7B6 subq.b #1,(a1) */
        if (rd8(m, a1) == 0u)
            goto out;
        v = rd32(m, a1);
        v = BFI(v, 14, 6, BF(v, 8, 6));        /* 0x01B7BA-0x01B7BE */
        r->d[0] = BF(v, 20, 6);
        v = BFI(v, 26, 6, BF(v, 20, 6));       /* 0x01B7C2-0x01B7C6 */
        wr32(m, a1, v);
    }
out:
    r->a[7] += 4u;                             /* 0x01B7D0 rts */
}

int Bb_01B6E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], a0 = a5 - 0x3EB8u, a1 = a5 + 0x2E8u;
    uint32_t sv[4] = { r->d[0], r->d[1], r->a[0], r->a[1] };
    int i, k;

    for (k = 0; k < 4; k++)                    /* 0x01B6E0 movem.l d0-d1/a0-a1,-(a7) */
        wr32(m, sp - 16u + 4u * (uint32_t)k, sv[k]);
    r->a[7] = sp - 16u;
    for (i = 0x0F; i >= 0; i--) {              /* 0x01B6EC move.w #$f,d1 ... dbra */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)i;
        r->a[0] = a0; r->a[1] = a1;
        if (rd8(m, a0) & 0x80u) {              /* 0x01B6F0 */
            if (rd8(m, a5 + 0x1F9u) == 0u || rd16(m, a0 + 0x3Eu) == 0u) { /* 0x01B6F6-0x01B6FC */
                uint16_t spd;

                if (rd8(m, a5 + 0x1FDu) != 0u) /* 0x01B702 */
                    spd = 0xFFFFu;             /* 0x01B708 */
                else if (rd8(m, a0 + 1u) & 0x10u) /* 0x01B710 */
                    spd = 7u;                  /* 0x01B718 */
                else
                    spd = rd16(m, a5 + 0x1C8u); /* 0x01B720 */
                wr16(m, a0 + 0x4Cu, spd);
                r->a[7] -= 4u; wr32(m, r->a[7], a0); /* 0x01B726 pea (a0) */
                push_long(m, r, 0x0001B72Eu);  /* 0x01B728 jsr 0x01BEAC */
                if (Bb_01BEAC(m, r) < 0)
                    return -1;
                r->a[7] += 4u;                 /* 0x01B72E */
            }
            {
                uint16_t s58 = rd16(m, a0 + 0x58u);

                if (rd16(m, a0 + 0x3Eu) == 0u && (s58 == 0u || s58 == 1u || s58 == 5u) && /* 0x01B732-0x01B74A */
                    !(rd8(m, a0 + 3u) & 0x80u)) { /* 0x01B754 */
                    r->d[0] = (rd8(m, a0 + 1u) >> 4) & 1u; /* 0x01B75C bfextu $1(a0){3:1} */
                    wr8(m, a0 + 0x0Eu, r->d[0] ? 0x98u : rd8(m, a0 + 0x5Eu)); /* 0x01B764 / 0x01B76C */
                }
            }
        }
        push_long(m, r, 0x0001B776u);          /* 0x01B772 bsr.w 0x01B788 */
        h_01B788(m, r);
        a0 += 0x80u;                           /* 0x01B776 */
        a1 += 4u;                              /* 0x01B77A */
    }
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->a[0] = sv[2]; r->a[1] = sv[3]; /* 0x01B782 movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x01B786 rts */
    return 0;
}
