/* ROM 0x0B983A: pick the terrain marker of the current level that the player
 * is standing on, from the level's 0x10-byte entry list. The five 0x0B986A
 * handlers differ only in how they accept an entry (all reject a negative first
 * word, compare A5-0x1BC4 camera-relative X against the screen window
 * [0,0x140] at 0x0B99F0 and step A1 by 0x10):
 *
 *   0B983A  D1 == 0 -> D0 must be >= 0x0B4, else >= 0x168, else return -1
 *   0B9850  D0 = w[A5-0x6104] (level) ; A1 = long[0x0B973C + D0*4]
 *           D2 = w[A0+0x66] ; D1 = w[A5-0x6104] ; jmp long[0x0B986A + D1*4]
 *   0B9942  no more entries: step back one and look at it anyway
 *   0B9948  found: random 1..8 neighbour walk, then publish the entry words
 *           0x0B99A2 into A5-0x60C6/-0x60C4/-0x60C0/-0x60C2 and run 0x003E90
 *   0B99EA  give up with D0 = -1 ; 0B99E4 done with D0 = 0 */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 68020 bit field read at a 32-bit bit offset from the MSB of (EA). */
static uint32_t bf_get(const f3mem_t *m, uint32_t ea, int32_t off, unsigned width)
{
    uint32_t addr = ea + (uint32_t)(off >= 0 ? off / 8 : -((7 - off) / 8));
    unsigned o = (unsigned)((uint32_t)off % 8u);
    unsigned n = (o + width + 7u) / 8u, i;
    uint64_t acc = 0u;

    for (i = 0; i < n; i++)
        acc = (acc << 8) | rd8(m, addr + i);
    return (uint32_t)((acc >> (n * 8u - o - width)) & ((1u << width) - 1u));
}

/* cmp2.w (d16,PC),D1 against the [0,0x140] window: C is set outside the bounds. */
static int in_bounds(const f3mem_t *m, uint32_t v)
{
    uint16_t lo = rd16(m, 0x000B99F0u), hi = rd16(m, 0x000B99F2u);

    return v >= lo && v <= hi;
}

int Ea_0B983A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn;

    if ((int16_t)r->d[1] != 0) {                 /* 0x0B983A tst.w d1 ; beq */
        if ((int16_t)r->d[0] < 0x0168)           /* 0x0B983E cmpi.w #$168 ; blt.w */
            goto fail;
    } else {
        if ((int16_t)r->d[0] < 0x00B4)           /* 0x0B9848 cmpi.w #$b4 ; blt.w */
            goto fail;
    }

    r->d[0] = wset(r->d[0], rd16(m, a5 - 0x6104u));        /* 0x0B9850 */
    /* 0x0B9854 movea.l $fede(pc,d0.w*4),a1: PC = the extension word 0x0B9856,
     * the displacement 0xFEDE is signed, so the table sits at 0x0B973C. */
    r->a[1] = rd32(m, 0x000B9856u - 0x0122u
                   + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u);
    r->d[2] = wset(r->d[2], rd16(m, r->a[0] + 0x66u));      /* 0x0B985A */
    r->d[1] = wset(r->d[1], rd16(m, a5 - 0x6104u));         /* 0x0B985E */
    /* 0x0B9862 jmp ([$b986a,pc,d1.w*4]): PC = the extension word 0x0B9864 */
    fn = rd32(m, 0x000B986Au
              + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 4u);

    switch (fn) {
    case 0x000B9882u:                            /* handler 0 */
        for (;;) {
            r->d[0] = wset(r->d[0], (uint16_t)r->d[2]);           /* 0x0B9882 */
            if ((int16_t)rd16(m, r->a[1]) < 0)                /* 0x0B9884 blt.w */
                goto prev;
            r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0]
                                               - rd16(m, r->a[1] + 4u)));  /* 0x0B988A */
            if ((int16_t)(uint16_t)r->d[0] <= 0)              /* 0x0B988E bgt */
                goto act;
            if ((int16_t)(uint16_t)r->d[0] <= 8)              /* 0x0B9898 ble.w */
                goto act;
            r->a[1] += 0x10u;                                 /* 0x0B989C */
        }

    case 0x000B98A2u:                            /* handlers 1 and 3 */
        for (;;) {
            r->d[0] = wset(r->d[0], (uint16_t)r->d[2]);           /* 0x0B98A2 */
            if ((int16_t)rd16(m, r->a[1]) < 0)                /* 0x0B98A6 blt.w */
                goto prev;
            r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0]
                                               - rd16(m, r->a[1] + 4u)));  /* 0x0B98AA */
            if ((int16_t)(uint16_t)r->d[0] >= 0) {            /* 0x0B98AE blt.b */
                r->d[1] = wset(r->d[1], (uint16_t)(rd16(m, r->a[1] + 2u)
                                                   - rd16(m, a5 + 0x1BC4u))); /* 0x0B98B0 */
                if (in_bounds(m, (uint16_t)r->d[1]))          /* 0x0B98B8 bcs.b */
                    goto act;
            }
            r->d[0] = wset(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x0B98C4 neg.w */
            if ((int16_t)(uint16_t)r->d[0] > 8) {             /* 0x0B98CA bgt.b */
                r->a[1] += 0x10u;                             /* 0x0B98DE */
                continue;
            }
            r->d[1] = wset(r->d[1], (uint16_t)(rd16(m, r->a[1] + 2u)
                                               - rd16(m, a5 + 0x1BC4u))); /* 0x0B98CC */
            if (in_bounds(m, (uint16_t)r->d[1]))              /* 0x0B98D4 bcs.b */
                goto act;
            r->a[1] += 0x10u;                                 /* 0x0B98DE */
        }

    case 0x000B98E4u:                            /* handlers 2 and 4 */
        for (;;) {
            r->d[0] = wset(r->d[0], (uint16_t)r->d[2]);           /* 0x0B98E4 */
            if ((int16_t)rd16(m, r->a[1]) < 0)                /* 0x0B98E6 blt.b */
                goto prev;
            if ((int16_t)(uint16_t)r->d[0] < 0x0350) {        /* 0x0B98EA bge.b */
                r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0]
                                                   - rd16(m, r->a[1] + 4u))); /* 0x0B98F0 */
                if ((int16_t)(uint16_t)r->d[0] < 0)           /* 0x0B98F4 bge.b */
                    r->d[0] = wset(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x0B98F6 */
                if ((int16_t)(uint16_t)r->d[0] > 8) {         /* 0x0B98F8 bgt.b */
                    r->a[1] += 0x10u;                         /* 0x0B9910 */
                    continue;
                }
            }
            r->d[1] = wset(r->d[1], (uint16_t)(rd16(m, r->a[1] + 2u)
                                               - rd16(m, a5 + 0x1BC4u))); /* 0x0B98FE */
            if (in_bounds(m, (uint16_t)r->d[1]))              /* 0x0B9906 bcs.b */
                goto act;
            r->a[1] += 0x10u;                                 /* 0x0B9910 */
        }

    case 0x000B9916u:                            /* handler 5 */
        for (;;) {
            r->d[0] = wset(r->d[0], (uint16_t)r->d[2]);           /* 0x0B9916 */
            if ((int16_t)rd16(m, r->a[1]) < 0)                /* 0x0B9918 blt.b */
                goto prev;
            r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0]
                                               - rd16(m, r->a[1] + 4u))); /* 0x0B991C */
            if ((int16_t)(uint16_t)r->d[0] < 0)               /* 0x0B9920 bge.b */
                r->d[0] = wset(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x0B9922 */
            if ((int16_t)(uint16_t)r->d[0] > 8) {             /* 0x0B9924 bgt.b */
                r->a[1] += 0x10u;                             /* 0x0B993C */
                continue;
            }
            r->d[1] = wset(r->d[1], (uint16_t)(rd16(m, r->a[1] + 2u)
                                               - rd16(m, a5 + 0x1BC4u))); /* 0x0B992A */
            if (in_bounds(m, (uint16_t)r->d[1]))              /* 0x0B9932 bcs.b */
                goto act;
            r->a[1] += 0x10u;                                 /* 0x0B993C */
        }

    default:                                     /* not a code pointer of the table */
        return -1;
    }

prev:
    r->a[1] -= 0x10u;                            /* 0x0B9942 lea.l -$10(a1),a1 */
    goto at_entry;                               /* 0x0B9946 bra.b */

act:
    push_long(m, r, 0x000B994Eu);                /* 0x0B9948 jsr $1338.l */
    (void)Ea_001338(m, r);
    r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] & 7u));   /* 0x0B994E andi.w #$7 */
    r->d[1] = wset(r->d[1], 0u);                 /* 0x0B9952 clr.w d1 */
    /* 0x0B9954 bra.b $b9974 -> enters the dbra, which decrements first */
    for (;;) {
        uint32_t d2;

        r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));   /* 0x0B9974 dbra */
        if ((uint16_t)r->d[0] == 0xFFFFu)
            break;
        d2 = 0x10u;                              /* 0x0B9956 move.w #$10,d2 */
        if ((uint16_t)r->d[1] != 0u)             /* 0x0B995A tst.w d1 ; beq */
            d2 = 0xFFFFFFF0u;                    /* 0x0B995E neg.w d2 */
        r->d[2] = wset(r->d[2], (uint16_t)d2);
        r->d[3] = wset(r->d[3], rd16(m, r->a[1] + 4u));        /* 0x0B9960 */
        if (rd16(m, r->a[1] + 4u + (uint32_t)(int32_t)(int16_t)(uint16_t)d2)
            == (uint16_t)r->d[3])                /* 0x0B9964 cmp.w $4(a1,d2.w),d3 ; beq */
            r->a[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)d2;   /* 0x0B9970 lea (a1,d2.w),a1 */
        else
            r->d[1] = wset(r->d[1], (uint16_t)((uint16_t)r->d[1] ^ 1u)); /* 0x0B996A bchg.b #$0 */
    }

at_entry:
    r->d[0] = 0u;                                /* 0x0B9978 moveq #$0,d0 */
    r->d[0] = wset(r->d[0], rd16(m, r->a[1] + 0x0Eu));     /* 0x0B997A move.w $e(a1),d0 */
    if (bf_get(m, a5 - 0xA7Cu, (int32_t)(uint16_t)r->d[0], 1) != 0u)  /* 0x0B997E bne.b */
        goto publish;
    r->d[0] = wset(r->d[0], 0x0010u);            /* 0x0B9986 move.w #$10,d0 */
    if ((int16_t)rd16(m, r->a[1] + 0x10u) < 0)   /* 0x0B998A tst.w $10(a1) ; bge */
        r->d[0] = wset(r->d[0], 0xFFF0u);        /* 0x0B9990 neg.w d0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];  /* 0x0B9992 lea (a1,d0.w),a1 */
    r->d[0] = wset(r->d[0], rd16(m, r->a[1] + 0x0Eu));     /* 0x0B9996 */
    if (bf_get(m, a5 - 0xA7Cu, (int32_t)(uint16_t)r->d[0], 1) == 0u)  /* 0x0B999A beq */
        goto done;

publish:
    if ((int16_t)rd16(m, a5 - 0x60D6u) >= 6)     /* 0x0B99A2 cmpi.w #$6 ; bge.b */
        goto fail;
    wr16(m, a5 - 0x60C6u, rd16(m, r->a[1] + 2u));          /* 0x0B99AA */
    wr16(m, a5 - 0x60C4u, rd16(m, r->a[1] + 4u));          /* 0x0B99B0 */
    wr16(m, a5 - 0x60C0u, rd16(m, r->a[1] + 0x0Au));       /* 0x0B99B6 */
    push_long(m, r, 0x000B99C2u);                /* 0x0B99BC jsr $1338.l */
    (void)Ea_001338(m, r);
    r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x000Fu)); /* 0x0B99C2 andi.w #$f */
    r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 1));      /* 0x0B99C6 lsr.w #$1 */
    r->d[1] = wset(r->d[1], rd16(m, r->a[1] + 0x0Cu));     /* 0x0B99C8 move.w $c(a1),d1 */
    r->a[0] = 0x000B9CDEu;                                  /* 0x0B99CC lea.l $b9cde(pc),a0 */
    r->a[0] = rd32(m, 0x000B9CDEu                          /* 0x0B99D2 movea.l (a0,d1.w*4),a0 */
                   + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 4u);
    r->d[0] = wset(r->d[0], rd16(m, r->a[0]               /* 0x0B99D6 move.w (a0,d0.w*2),d0 */
                                 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u));
    wr16(m, a5 - 0x60C2u, (uint16_t)r->d[0]);              /* 0x0B99DA */
    push_long(m, r, 0x000B99E4u);                /* 0x0B99DE jsr $3e90.l */
    if (Ea_003E90(m, r) != 0) return -1;

done:
    r->d[0] = wset(r->d[0], 0u);                 /* 0x0B99E4 move.w #$0,d0 */
    r->a[7] += 4u;                               /* 0x0B99E8 rts */
    return 0;

fail:
    r->d[0] = wset(r->d[0], 0xFFFFu);            /* 0x0B99EA move.w #$ffff,d0 */
    r->a[7] += 4u;                               /* 0x0B99EE rts */
    return 0;
}
