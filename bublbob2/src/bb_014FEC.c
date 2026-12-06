/* ROM 0x014FEC: map collision pass over the object groups listed at
 * 0x016614 (count-1 word, then per group: base long, stride word, count-1
 * word): each live object (bit 7) gets the wrap-around 0x015048 and, unless
 * it ignores the map (bit 6 of +2), cleared hit flags and the collision
 * test 0x0150E4. d0-d6/a0/a6 are saved and restored (A4 is left at the
 * last hit box).
 * Fixed (round 3): 0x015048 pushes d0 (move.l d0,-(a7)) and pops it at its
 * rts, which is now written and restored. */
#include "bb_auto.h"

/* 0x015048 (only captured without a wrap, not counted): vertical
 * wrap-around of the object A6 (unless bit 6 of +3): y leaving the top or
 * the bottom moves y and the previous y by 0x100 lines and sets bit 5 of +3;
 * for the player groups (D4 = 0x404948 / 0x4049C8) the counter A5+0x6A77
 * counts up (0x005FC6). */
static void count(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t b;

    if (r->d[4] != 0x00404948u && r->d[4] != 0x004049C8u) /* cmpi.l #$404948,d4 / #$4049c8 */
        return;
    /* 0x005FC6 (pea $6a77(a5)): saturating increment in the 2-player mode */
    if (rd8(m, a5 - 0x326Bu) == 2u) {
        b = rd8(m, a5 + 0x6A77u);
        if (b != 0xFFu)
            wr8(m, a5 + 0x6A77u, (uint8_t)(b + 1u));
    }
}

static int h_015048(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], d0;

    push_long(m, r, r->d[0]);                  /* 0x015048 move.l d0,-(a7) */
    if (rd8(m, a6 + 3u) & 0x40u)               /* 0x01504A */
        goto out;
    wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x20u)); /* 0x015054 */
    d0 = rd32(m, a6 + 0x0Au);                  /* 0x01505A */
    if (d0 == rd32(m, a6 + 0x1Eu))             /* 0x01505E */
        goto out;
    if (((d0 - rd32(m, a6 + 0x1Eu)) & 0x80000000u) && ((d0 - 0xFFF00000u) & 0x80000000u)) { /* 0x015064 bpl ; 0x015066 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + 0x01000000u); /* 0x01506E */
        wr32(m, a6 + 0x1Eu, rd32(m, a6 + 0x1Eu) + 0x01000000u); /* 0x015076 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x20u)); /* 0x01507E */
        count(m, r);                           /* 0x015084-0x01509E */
    } else if (!((d0 - 0x00F00000u) & 0x80000000u)) { /* 0x0150A4 cmpi.l #$f00000 ; bmi */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) - 0x01000000u); /* 0x0150AC */
        wr32(m, a6 + 0x1Eu, rd32(m, a6 + 0x1Eu) - 0x01000000u); /* 0x0150B4 */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 0x20u)); /* 0x0150BC */
        count(m, r);                           /* 0x0150C2-0x0150DC */
    }
out:
    r->d[0] = rd32(m, r->a[7]);                /* 0x0150E0 move.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                             /* rts */
    return 0;
}

static int s_014FEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv[9] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4], r->d[5], r->d[6], r->a[0], r->a[6] };
    uint32_t a0 = 0x00016614u, a6;
    uint16_t d0, d1, d2;

    d0 = rd16(m, a0); a0 += 2u;                /* 0x014FF0-0x014FF4 */
    for (;;) {
        a6 = rd32(m, a0); d1 = rd16(m, a0 + 4u); d2 = rd16(m, a0 + 6u); a0 += 8u; /* 0x014FF6-0x014FFA */
        r->d[4] = a6;                          /* 0x014FFC move.l a6,d4 */
        for (;;) {
            r->a[6] = a6;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0; r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2; r->a[0] = a0;
            if (rd8(m, a6) & 0x80u) {          /* 0x014FFE */
                push_long(m, r, 0x00015008u);  /* 0x015004 bsr.w 0x015048 */
                h_015048(m, r);
                if (!(rd8(m, a6 + 2u) & 0x40u)) { /* 0x015008 */
                    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x0Fu)); /* 0x015010-0x01502E */
                    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x03u));
                    push_long(m, r, 0x00015038u); /* 0x015034 bsr.w 0x0150E4 */
                    if (Bb_0150E4(m, r) < 0)
                        return -1;
                }
            }
            a6 += (uint32_t)(int32_t)(int16_t)d1; /* 0x015038 adda.w d1,a6 */
            if (d2-- == 0u)                    /* 0x01503A dbra d2 */
                break;
        }
        if (d0-- == 0u)                        /* 0x01503E dbra d0 */
            break;
    }
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3]; r->d[4] = sv[4];
    r->d[5] = sv[5]; r->d[6] = sv[6]; r->a[0] = sv[7]; r->a[6] = sv[8]; /* 0x015042 movem.l (a7)+ */
    r->a[7] += 4u;                             /* 0x015046 rts */
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0-d6/a0/a6 at entry (movem.l d0-d6/a0/a6,-(a7))
 * and pops it before the rts; the body is s_014FEC (unchanged translation). */
int Bb_014FEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0x24u;                    /* movem.l d0-d6/a0/a6,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->d[2]);
    wr32(m, r->a[7] + 0x0Cu, r->d[3]);
    wr32(m, r->a[7] + 0x10u, r->d[4]);
    wr32(m, r->a[7] + 0x14u, r->d[5]);
    wr32(m, r->a[7] + 0x18u, r->d[6]);
    wr32(m, r->a[7] + 0x1Cu, r->a[0]);
    wr32(m, r->a[7] + 0x20u, r->a[6]);
    rc = s_014FEC(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
