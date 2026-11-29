/* ROM 0x1433D6: apply the A1 effect's two velocity longs to its own position
 * (A1+0xE/A1+0x12), integrate gravity into A1+0x1A with a 0x60000 terminal
 * speed, and when the A1+0x12 depth word reaches 0x3F0 start the splash: the
 * A1 state words are re-armed, A4+0x1E is raised by 0x8000, the bit of the
 * A4+0x23 flags named by D0 is cleared, and two 0x143580 records are queued
 * at A4+0xA-0x18 and A4+0xA+0x40.
 *
 *   1433D6  D1 = (A1+0x16).l ; D2 = (A1+0x1A).l
 *   1433DE  A1+0xE += D1 ; A1+0x12 += D2
 *   1433E6  A1+0x1A += 0x2000, clamped to 0x60000
 *   143402  cmp.w #0x3F0,(A1+0x12) ; blt -> rts
 *   14340C  bclr.b D0(A4+0x23) ; A1+8 = 2, A1+0xA = 1, A1+0xC = 4,
 *           A1+0x12 = 0x3F0, A4+0x1E += 0x8000
 *   143438  queue 0x143580(A4+0xA-0x18, 1) and 0x143580(A4+0xA+0x40, 0) */
#include "ea_auto.h"

/* 0x143580: allocate an entry in the 16-slot, 10-byte record array at A4+0x60
 * (word 0 = 0 means free) and fill it with {1, 4, arg0, (A5+0x1C9E)-0x20,
 * arg1}; the first argument is at A6+8, the second at A6+0xA. The rts pops the
 * caller's return address. */
static void sub_143580(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0 = r->d[0], a0 = r->a[0];
    uint32_t a6;
    uint16_t cnt = 0x000Fu;

    r->a[7] -= 4u;                                   /* 0x143580 link a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    a6 = r->a[7];
    r->a[7] -= 8u;                                   /* 0x143584 movem.l d0/a0 */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, a0);

    a0 = a4 + 0x0060u;                               /* 0x143588 lea */
    d0 = 0x0000000Fu;                                /* 0x14358C move.w #$f,d0 */
    for (;;) {
        if (rd16(m, a0) == 0u) {                      /* 0x143590 tst.w (a0) ; bne */
            wr16(m, a0 + 0u, 1u);                     /* 0x143596 */
            wr16(m, a0 + 2u, 4u);                     /* 0x14359A */
            wr16(m, a0 + 4u, rd16(m, a6 + 8u));       /* 0x1435A0 arg0 */
            d0 = set_word(d0, (uint16_t)(rd16(m, a5 + 0x1C9Eu) - 0x20u)); /* 0x1435A6 */
            wr16(m, a0 + 6u, (uint16_t)d0);           /* 0x1435AE */
            wr16(m, a0 + 8u, rd16(m, a6 + 0x0Au));    /* 0x1435B2 arg1 */
            break;
        }
        a0 += 0x0Au;                                 /* 0x1435BC lea $a(a0),a0 */
        cnt = (uint16_t)(cnt - 1u);                   /* 0x1435C0 dbra d0 */
        if (cnt == 0xFFFFu)
            break;
    }

    d0 = rd32(m, r->a[7] + 0u);                      /* 0x1435C4 movem.l (a7)+ */
    a0 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[6] = rd32(m, r->a[7]);                      /* 0x1435C8 unlk a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                   /* 0x1435CA rts pops the PC */
    r->d[0] = d0;
    r->a[0] = a0;
}

int Ea_1433D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a1 = r->a[1], a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t v;

    /* 0x1433D6..0x1433E2: move by the effect's own velocity */
    d1 = rd32(m, a1 + 0x0016u);
    d2 = rd32(m, a1 + 0x001Au);
    wr32(m, a1 + 0x000Eu, rd32(m, a1 + 0x000Eu) + d1);
    wr32(m, a1 + 0x0012u, rd32(m, a1 + 0x0012u) + d2);

    /* 0x1433E6..0x143400: gravity, terminal speed 0x60000 */
    v = rd32(m, a1 + 0x001Au) + 0x2000u;
    wr32(m, a1 + 0x001Au, v);
    if ((int32_t)v > 0x60000)                        /* ble 0x143402 */
        wr32(m, a1 + 0x001Au, 0x00060000u);

    /* 0x143402: nothing to do until the depth word reaches the surface */
    if ((int16_t)rd16(m, a1 + 0x0012u) < (int16_t)0x03F0) /* blt 0x143458 */
        goto done;

    /* 0x14340C: flag byte bit D0 off, splash state armed */
    {
        uint8_t b = rd8(m, a4 + 0x0023u);
        uint8_t mask = (uint8_t)(1u << (d0 & 7u));

        wr8(m, a4 + 0x0023u, (uint8_t)(b & (uint8_t)~mask));
    }
    wr16(m, a1 + 0x0008u, 2u);                       /* 0x143410 */
    wr16(m, a1 + 0x000Au, 1u);                       /* 0x143416 */
    wr16(m, a1 + 0x000Cu, 4u);                       /* 0x14341C */
    wr16(m, a1 + 0x0012u, 0x03F0u);                  /* 0x143422 */
    wr32(m, a4 + 0x001Eu, rd32(m, a4 + 0x001Eu) + 0x8000u); /* 0x143428 */

    /* 0x143430..0x143442: queue the splash at A4+0xA-0x18 */
    d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x000Au) + 0xFFE8u));
    push_word(m, r, 1u);                             /* 0x143438 */
    push_word(m, r, (uint16_t)d0);                   /* 0x14343C */
    push_long(m, r, 0x143442u);                      /* 0x14343E bsr 0x143580 */
    sub_143580(m, r);
    r->a[7] += 4u;                                   /* 0x143442 addq.w #$4,a7 */

    /* 0x143444..0x143456: and the second one at A4+0xA+0x40 */
    d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x000Au) + 0x0040u));
    push_word(m, r, 0u);                             /* 0x14344C */
    push_word(m, r, (uint16_t)d0);                   /* 0x143450 */
    push_long(m, r, 0x143456u);                      /* 0x143452 bsr 0x143580 */
    sub_143580(m, r);
    r->a[7] += 4u;                                   /* 0x143456 addq.w #$4,a7 */

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] = sp + 4u;                               /* 0x143458 rts pops the PC */
    return 0;
}
