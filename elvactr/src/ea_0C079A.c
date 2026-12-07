/* ROM 0x0C079A: collision test for the two ship-body probe points. It stages
 * the frame origin (D2 = A4+0xA0, D3 = 0xFA + A4+0xA4) and tests the point
 * (A4+0x92 + D2, A4+0x94 + D3): free means return, otherwise the mirrored
 * point (A4+0x8E/A4+0x90) is tested and, when that is blocked as well, the
 * routine continues in the shared 0x0C071A block - the map probe plus the
 * bounce integration at A4+0xA0/A4+0xA4 and the +0x86 state word. */
#include "ea_auto.h"

/* ---- 0x0BD516/0x0BD546 map probe, as verified in ea_0C05A2.c ---- */

/* BFTST <mem>{Do:w}: ext word 0x0801 is Do=1 (bit offset from D0, the caller's
 * x cell) with the low 5 bits 1 = width 1 (the field holds the width itself,
 * as the verified EEPROM bitfields in src/auto/eeprom_block.h show). Bit
 * strings count from the MSB of the addressed byte, so offset >= 8 walks on
 * in the tile bitmap. Returns non-zero when the bit is set (Z clear, which
 * `sne.b` turns into 0xFF). */
static int ea_bftest(const f3mem_t *m, uint32_t addr, uint32_t offset, unsigned width)
{
    for (unsigned i = 0; i < width; i++) {
        uint32_t o = offset + i;
        if ((rd8(m, addr + (o >> 3)) & (0x80u >> (o & 7u))) != 0u)
            return 1;
    }
    return 0;
}

/* CMP2 range test: the ROM's cmp2.w compares the value with the bounds word
 * pair as SIGNED integers, inclusive at both ends; C (bcs) means outside. */
static int ea_cmp2(uint16_t v, uint16_t lo, uint16_t hi)
{
    return (int16_t)v >= (int16_t)lo && (int16_t)v <= (int16_t)hi;
}

/* 0x0BD546 (with 0x0BD516 inlined): solid map test for the point (D0.w,D1.w).
 * Returns the Z flag the ROM leaves on return: 1 = free, 0 = blocked. The
 * callee's final D0 (moveq #0/#1/#2, or the untouched input) is written back. */
static int ea_bd546(const f3mem_t *m, uint32_t d0in, uint32_t d1in, uint32_t *d0out,
                    uint32_t *a0io)
{
    uint16_t x = (uint16_t)d0in, y = (uint16_t)d1in;
    int16_t sx, sy;
    uint32_t a0;
    uint16_t count, i;

    /* 0x0BD516: map cell bit for the scaled point */
    sx = (int16_t)(uint16_t)(x - rd16(m, 0x408998u));        /* 0x0BD516 sub.w */
    sx = (int16_t)(sx >> 2);                                 /* 0x0BD51A asr.w #2 */
    if ((uint16_t)sx >= rd16(m, 0x40899Cu))                  /* 0x0BD51C bcc */
        goto free;
    sy = (int16_t)(uint16_t)(y - rd16(m, 0x40899Au));        /* 0x0BD522 */
    sy = (int16_t)(sy >> 1);                                 /* 0x0BD526 asr.w #1 */
    if ((uint16_t)sy >= rd16(m, 0x40899Eu))                  /* 0x0BD528 bcc */
        goto free;
    a0 = rd32(m, 0x408994u);                                 /* 0x0BD530 */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)sy * 2u);
    *a0io = a0;                                              /* 0x0BD534 leaves A0 on the map row */
    /* 0x0BD538 bftst (a0){D0:1}: the x cell picks the bit */
    if (!ea_bftest(m, a0, (uint16_t)sx, 1u))
        goto free;
    /* 0x0BD54C movem.w (a7)+,d0-d1 : on the 68020 a word MOVEM load
     * sign-extends into the whole data register, Z=0 */
    *d0out = (uint32_t)(int32_t)(int16_t)d0in;
    return 0;

free:
    if ((int16_t)rd16(m, 0x41B818u) < 0) {                    /* 0x0BD552 bmi */
        *d0out = 0u;
        return 1;                                            /* 0x0BD59A moveq #0 */
    }
    count = rd16(m, 0x41B818u);                              /* 0x0BD55E */
    a0 = 0u;
    for (i = count; ; i--) {                                 /* 0x0BD56A dbra */
        uint32_t rec = rd32(m, 0x41B81Cu + (uint32_t)(count - i) * 4u); /* (a1)+ */
        *a0io = rec;                                                 /* 0x0BD56A movea.l (a1)+,a0 */
        if (ea_cmp2(x, rd16(m, rec + 0x34u), rd16(m, rec + 0x36u))) {   /* 0x0BD56C */
            if (ea_cmp2(y, rd16(m, rec + 0x3Cu), rd16(m, rec + 0x3Eu))) { /* 0x0BD574 */
                *d0out = 1u;
                return 0;                                    /* 0x0BD5A6 moveq #1 */
            }
        }
        if (rd32(m, rec + 0x24u) != 0u) {                    /* 0x0BD57C */
            if (ea_cmp2(x, rd16(m, rec + 0x24u), rd16(m, rec + 0x26u))) { /* 0x0BD582 */
                if (ea_cmp2(y, rd16(m, rec + 0x2Cu), rd16(m, rec + 0x2Eu))) { /* 0x0BD58A */
                    *d0out = 2u;
                    return 0;                                /* 0x0BD59E moveq #2 */
                }
            }
        }
        if (i == 0u)
            break;
    }
    *d0out = 0u;
    return 1;                                                /* 0x0BD59A moveq #0 */
}


int Ea_0C079A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0];
    int z;

    wr16(m, a4 + 0x0086u, 0u);                       /* 0x0C079A clr.w $86(a4) */
    d3 = 0xFFFFFFFAu;                                /* 0x0C079E moveq #$fa */
    d2 = set_word(d2, rd16(m, a4 + 0x00A0u));        /* 0x0C07A0 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a4 + 0x00A4u))); /* 0x0C07A4 */
    d1 = set_word(d1, rd16(m, a4 + 0x0094u));        /* 0x0C07A8 */
    d0 = set_word(d0, rd16(m, a4 + 0x0092u));        /* 0x0C07AC */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d2)); /* 0x0C07B0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d3)); /* 0x0C07B2 */
    z = ea_bd546(m, d0, d1, &d0, &a0);               /* 0x0C07B4 jsr $bd546.l */
    if (z)
        goto Lout;                                   /* 0x0C07BA beq.w $c07d4 */

    d1 = set_word(d1, rd16(m, a4 + 0x0090u));        /* 0x0C07BE */
    d0 = set_word(d0, rd16(m, a4 + 0x008Eu));        /* 0x0C07C2 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d2)); /* 0x0C07C6 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d3)); /* 0x0C07C8 */
    z = ea_bd546(m, d0, d1, &d0, &a0);               /* 0x0C07CA jsr $bd546.l */
    if (!z)
        goto L071A;                                  /* 0x0C07D0 bne.w $c071a */

Lout:                                                /* 0x0C07D4 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;

/* 0x0C071A: shared blocked-branch tail of the enclosing routine - bounce the
 * object off the map and arm the +0x86 state word. */
L071A:
    /* 0x0C071A move.l ([$ae,a4],$c),d0 ; 0x0C0722 andi.l #$400,d0 ;
     * 0x0C0728 beq.b $c0766 */
    d0 = rd32(m, rd32(m, a4 + 0x00AEu) + 0x0Cu) & 0x400u;
    if (d0 != 0u) {
        d2 = set_word(d2, rd16(m, a4 + 0x00A0u));    /* 0x0C072A */
        d3 = set_word(d3, rd16(m, a4 + 0x00A4u));    /* 0x0C072E */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a4 + 0x008Eu))); /* 0x0C0732 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a4 + 0x0090u))); /* 0x0C0736 */
        d1 = set_word(d1, (uint16_t)d3);             /* 0x0C073A */
        d0 = set_word(d0, (uint16_t)d2);             /* 0x0C073C */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 2u)); /* 0x0C073E */
        z = ea_bd546(m, d0, d1, &d0, &a0);           /* 0x0C0740 jsr $bd546.l */
        if (!z)
            goto L0760;                              /* 0x0C0746 bne.b $c0760 */
        d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x00A0u) + rd16(m, a4 + 0x0092u))); /* 0x0C0748 */
        d1 = set_word(d1, (uint16_t)d3);             /* 0x0C0750 */
        d0 = set_word(d0, (uint16_t)d2);             /* 0x0C0752 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 2u)); /* 0x0C0754 */
        z = ea_bd546(m, d0, d1, &d0, &a0);           /* 0x0C0756 jsr $bd546.l */
        if (!z)
            goto L0760;                              /* 0x0C075C bne.b $c0760 */
    }

    /* 0x0C0766 bftst ([$9c,a4],$20){15:1}: the low bit of that word */
    if ((rd16(m, rd32(m, a4 + 0x009Cu) + 0x20u) & 1u) == 0u) {
        d0 = rd32(m, a4 + 0x00C2u);                  /* 0x0C0772 */
        wr32(m, a4 + 0x00A0u, rd32(m, a4 + 0x00A0u) + d0); /* 0x0C0776 */
        wr32(m, a4 + 0x00C6u, rd32(m, a4 + 0x00C6u) + 0x2000u); /* 0x0C077A */
        d0 = rd32(m, a4 + 0x00C6u);                  /* 0x0C0782 */
        wr32(m, a4 + 0x00A4u, rd32(m, a4 + 0x00A4u) + d0); /* 0x0C0786 */
    }
    wr16(m, a4 + 0x0086u, 0xFFFFu);                  /* 0x0C078A */
    goto Lout;                                       /* 0x0C0790 rts */

L0760:
    wr16(m, a4 + 0x0086u, 0u);                       /* 0x0C0760 clr.w $86(a4) */
    goto Lout;                                       /* 0x0C0764 rts */
}
