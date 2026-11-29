/* ROM 0x0BFB20: player state handler -- runs the per-object script hook of the
 * current frame entry, swaps in the next frame, decodes the animation frame
 * (0x0BFA46/0x0BFA96), then calls the collision (0x0C019E) and hit box
 * (0x0C04A2) updaters. Returns D0 = 0xFF, or 0 when it bails out early. */
#include "ea_auto.h"

static uint32_t Sub_C2A0C(const f3mem_t *m, uint32_t a4);
static uint32_t Sub_C2A16(const f3mem_t *m, uint32_t a4);
static uint32_t Sub_C2A68(const f3mem_t *m, uint32_t a4);

/* bftst (addr){off:1}: bit off counted from the MSB of the byte at addr. */
static uint32_t BitTest(const f3mem_t *m, uint32_t addr, unsigned off)
{
    return (uint32_t)((rd8(m, addr + (off >> 3)) >> (7u - (off & 7u))) & 1u);
}

/* cmp2.w (ea),Dn: 1 when the word is outside the signed {lo, hi} pair. */
static int OutsideBounds(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0BFA46: frame lookup. A0 = the object, D2.w = direction (0..3), D1.w =
 * flip. Returns the frame's X offset and its height in the caller's two
 * argument slots. */
static void Sub_BFA46(const f3mem_t *m, uint32_t obj, uint32_t dir, uint32_t flip,
                      uint32_t *pout0, uint32_t *pout1)
{
    uint32_t d0 = 0u, d1 = 0u, d2 = dir;

    if ((int16_t)(uint16_t)d2 >= 0) {                /* 0x0BFA56 bmi 0x0BFA72 */
        if ((uint16_t)d2 <= 3u) {                    /* 0x0BFA58 bhi 0x0BFA68 */
            if ((uint16_t)flip != 0u)                /* 0x0BFA5E beq */
                d2 = set_word(d2, (uint16_t)((uint16_t)d2 ^ 1u)); /* 0x0BFA64 */
        }
        /* 0x0BFA68 move.w $a(a0,d2.w),d1 */
        d1 = set_word(d1, rd16(m, obj + 0x000Au + 2u * (uint16_t)d2));
        /* 0x0BFA6C bfexts d1{16:8},d0 : register bit 0 is the MSB, so offset
         * 16 is bit 15 and the field is the HIGH byte of the word in D1.w. */
        d0 = (uint32_t)(int32_t)(int8_t)(uint8_t)((d1 >> 8) & 0xFFu);
        d1 = set_word(d1, (uint16_t)(int16_t)(int8_t)(uint8_t)d1); /* 0x0BFA70 */
    }
    if ((uint16_t)flip != 0u) {                      /* 0x0BFA72 tst.w 0x1a(a7) */
        uint32_t p = rd32(m, obj);                   /* 0x0BFA7A move.w ([a0],$2) */
        uint16_t h = rd16(m, p + 0x0002u);

        d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));   /* 0x0BFA78 neg.w */
        h = (uint16_t)(h + 1u);                      /* 0x0BFA80 */
        h = (uint16_t)(h << 4);                      /* 0x0BFA82 lsl.w #4 */
        h = (uint16_t)(h - 1u);                      /* 0x0BFA84 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + h)); /* 0x0BFA86 */
    }
    *pout0 = d0;                                     /* 0x0BFA88 */
    *pout1 = d1;                                     /* 0x0BFA8C */
}

/* 0x0BFA96: decode the five frame heights of the object in A4+0x9C into
 * A4+0xD2..0xE4 when A4+0x80 is armed. */
static void Sub_BFA96(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    static const uint16_t off[5] = { 0x00D2u, 0x00D6u, 0x00DAu, 0x00DEu, 0x00E2u };
    uint32_t d3, d4;

    if (rd16(m, a4 + 0x0080u) == 0u)                 /* 0x0BFA96 beq 0x0BFB1E */
        return;
    d3 = rd32(m, a4 + 0x009Cu);                      /* 0x0BFA9E */
    d4 = set_word(0u, rd16(m, a4 + 0x006Au));        /* 0x0BFAA2 */
    for (unsigned i = 0; i < 5; ++i) {
        uint32_t o0, o1;

        push_word(m, r, (uint16_t)d4);               /* 0x0BFAA6/0x0BFABE/... */
        push_word(m, r, (uint16_t)i);                /* direction 0..4 */
        push_long(m, r, d3);
        Sub_BFA46(m, d3, i, (uint16_t)d4, &o0, &o1); /* 0x0BFA46 call */
        r->a[7] += 8u;                               /* (a7)+ twice + addq.l #4 */
        wr16(m, a4 + off[i], (uint16_t)o0);          /* 0x0BFAB4/0x0BFACC/... */
        wr16(m, a4 + off[i] + 2u, (uint16_t)o1);     /* 0x0BFAB8/0x0BFAD0/... */
    }
    /* 0x0BFB1E rts: D3 = the frame record and D4 = the A4+0x6A flip word are
     * left behind (0x0BFB20's 0x0C04A2 call reads that D4). */
    r->d[3] = d3;
    r->d[4] = set_word(r->d[4], (uint16_t)d4);
}

/* 0x0C0068: the "on a lift" hook -- 0x0C2A68 when A4+0x106 is positive. */
static uint32_t Sub_C0068(const f3mem_t *m, uint32_t a4)
{
    return (int16_t)rd16(m, a4 + 0x0106u) > 0 ? Sub_C2A68(m, a4) : 0u;
}

/* 0x0C0074: the same 0x0C2A68 body behind two extra bit tests at A4+0x9C+0x20. */
static uint32_t Sub_C0074(const f3mem_t *m, uint32_t a4)
{
    if ((int16_t)rd16(m, a4 + 0x0106u) <= 0)         /* 0x0C0074 bgt 0x0C2A48 */
        return 0u;                                   /* 0x0C007C moveq #0,d0 */
    if (rd16(m, a4 + 0x0080u) != 0u &&               /* 0x0C2A48 beq 0x0C2A68 */
        BitTest(m, rd32(m, a4 + 0x009Cu) + 0x20u, 9u) != 0u) { /* 0x0C2A4E */
        if (BitTest(m, rd32(m, a4 + 0x009Cu) + 0x20u, 12u) != 0u) /* 0x0C2A5A */
            return 0u;                               /* 0x0C2A64 bne 0x0C28E4 */
    }
    return Sub_C2A68(m, a4);                         /* 0x0C2A68 */
}

/* 0x0BFED0: A4+0x846 armed -> "A4+0x38 is zero", else 0. */
static uint32_t Sub_BFED0(const f3mem_t *m, uint32_t a4)
{
    return rd16(m, a4 + 0x0846u) != 0u ? Sub_C2A0C(m, a4) : 0u; /* 0x0BFED4 beq */
}

/* 0x0C0080: 0xFF when the A4+0x3A word is zero. */
static uint32_t Sub_C0080(const f3mem_t *m, uint32_t a4)
{
    return rd16(m, a4 + 0x003Au) == 0u ? 0xFFu : 0u; /* seq.b ; ext.w */
}

/* 0x0C76EA: take a slot in the A5+0x1B1C ring (index at A5+0x1CAC) and store
 * the pointer in the A5+0x1ADC list. D0 = the new count, 0 when full. */
static uint32_t Sub_C76EA(const f3mem_t *m, uint32_t a5)
{
    const uint32_t base = a5 + 0x1B1Cu;              /* 0x0C76F0 */
    uint16_t d0 = 0x0Fu;
    uint16_t d1;

    for (;;) {
        d1 = (uint16_t)((uint16_t)(rd16(m, a5 + 0x1CACu) + 4u) & 0x003Cu); /* 0x0C76F4 */
        if (rd16(m, base + (uint32_t)d1) == 0u)      /* 0x0C76FE beq 0x0C7710 */
            break;
        d0 = (uint16_t)(d0 - 1u);                    /* 0x0C7704 dbra d0 */
        if (d0 == 0xFFFFu)
            return 0u;                               /* 0x0C770C moveq #0,d0 */
    }
    wr16(m, a5 + 0x1CACu, d1);                       /* 0x0C7710 */
    wr16(m, a5 + 0x1CAEu,                            /* 0x0C7718 */
         (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u));
    d0 = rd16(m, a5 + 0x1CAEu);                      /* 0x0C771C */
    wr32(m, a5 + 0x1ADCu + 4u * (uint32_t)d0,        /* 0x0C7724 */
         base + (uint32_t)d1);                       /* 0x0C7714 lea (a0,d1.w) */
    return d0;
}

/* 0x0C2904: 0xFFFF when the A4+0x30 word is positive, 0 otherwise. */
static uint32_t Sub_C2904(const f3mem_t *m, uint32_t a4)
{
    return (int16_t)rd16(m, a4 + 0x0030u) >= 0 ? 0xFFFFu : 0u; /* spl.b ; ext.w */
}

/* 0x0C1D48: publish the hit offset (D0) into the A5 scroll shadow words. */
static void Sub_C1D48(const f3mem_t *m, uint32_t a5, uint32_t *pd0)
{
    uint32_t d0 = *pd0, d1;

    d0 -= rd32(m, a5 + 0x1BACu);                     /* 0x0C1D48 sub.l */
    d1 = d0 & 0x0001FFFFu;                           /* 0x0C1D4E */
    wr32(m, a5 + 0x1BB0u, d1);                       /* 0x0C1D54 */
    d0 &= 0xFFFE0000u;                               /* 0x0C1D58 */
    wr32(m, a5 + 0x1BDCu, d0);                       /* 0x0C1D5E */
    wr32(m, a5 + 0x1BE0u, 0x00020000u);              /* 0x0C1D62 */
    *pd0 = d0;
}

/* 0x0C2A68: the shared "on a lift" body -- scan the A4+0xE tile flags around
 * the player cell. D0 = 0xFF when the cell is a lift tile, 0 otherwise. */
static uint32_t Sub_C2A68(const f3mem_t *m, uint32_t a4)
{
    uint32_t d0, d1;

    d0 = rd32(m, a4 + 0x0038u);                      /* 0x0C2A68 */
    if (d0 == 0u)                                    /* 0x0C2A6C beq 0x0C28E8 */
        return 0xFFu;                                /* 0x0C28E8 moveq #$ff,d0 */
    if ((uint16_t)d0 == 0u) {                        /* 0x0C2A70 beq 0x0C2A9E */
        d1 = 0xFFFCu;                                /* 0x0C2A9E moveq #$fc,d1 */
        for (;;) {
            uint16_t x = rd16(m, a4 + 0x000Cu);      /* 0x0C2AA0 */

            x = (uint16_t)(x + (uint16_t)d1);        /* 0x0C2AA4 */
            x = (uint16_t)(x & 0x001Eu);             /* 0x0C2AA6 */
            if ((rd8(m, a4 + 0x000Eu + x) & 0x10u) != 0u) /* 0x0C2AAA btst #4 */
                return 0xFFu;                        /* 0x0C2AAE bne 0x0C28E8 */
            d1 = (uint16_t)(d1 + 2u);                /* 0x0C2AB4 */
            if ((int16_t)d1 > 0)                     /* 0x0C2AB8 ble 0x0C2AA6 */
                return 0u;                           /* 0x0C2ABA moveq #0,d0 */
        }
    }
    d0 = (d0 << 16) | (d0 >> 16);                    /* 0x0C2A76 swap d0 */
    if ((uint16_t)d0 != 0u)                          /* 0x0C2A7A bne 0x0C28E4 */
        return 0u;                                   /* 0x0C28E4 moveq #0,d0 */
    d1 = 0xFFFCu;                                    /* 0x0C2A7E moveq #$fc,d1 */
    for (;;) {
        uint16_t x = rd16(m, a4 + 0x000Cu);          /* 0x0C2A80 */

        x = (uint16_t)(x + (uint16_t)d1);            /* 0x0C2A84 */
        x = (uint16_t)(x & 0x001Eu);                 /* 0x0C2A86 */
        if ((rd8(m, a4 + 0x000Eu + x) & 0x20u) != 0u) /* 0x0C2A8A btst #5 */
            return 0xFFu;                            /* 0x0C2A90 bne 0x0C28E8 */
        d1 = (uint16_t)(d1 + 2u);                    /* 0x0C2A94 */
        if ((int16_t)d1 > 0)                         /* 0x0C2A98 ble 0x0C2A86 */
            return 0u;                               /* 0x0C2A9A moveq #0,d0 */
    }
}

/* 0x0C2904..0x0C292C: the small A4 state predicates the frame hooks test. */
static uint32_t Sub_C29xx(const f3mem_t *m, uint32_t a4, uint32_t tgt)
{
    uint16_t w = rd16(m, a4 + (tgt >= 0x0C2918u ? 0x0032u : 0x0030u));

    switch (tgt) {
    case 0x0C2904u: return (int16_t)w >= 0 ? 0xFFFFu : 0u;       /* spl.b */
    case 0x0C2912u: return (int16_t)w < 0 ? 0xFFFFu : 0u;        /* smi.b */
    case 0x0C2918u: return w == 0u ? 0xFFFFu : 0u;               /* seq.b */
    case 0x0C2922u: return (int16_t)w >= 0 ? 0xFFFFu : 0u;       /* spl.b */
    case 0x0C292Cu: return (int16_t)w < 0 ? 0xFFFFu : 0u;        /* smi.b */
    default: return 0xFFFFFFFFu;
    }
}

/* Z flag (CCR bit 2) the last Sub_C29D8 call left behind: 0x0BFB54 branches on
 * the callee's condition codes, not on D0. */
static int Sub_C29D8_z;

/* 0x0C29D8: scan the A4+0xE tile flags around the player cell. D0 = 0xFF when
 * one of the tested bits is set, else the last cell index it computed.
 *
 * The caller's `beq 0x0BFB46` tests the flags the rts leaves, so this returns
 * the Z bit separately: 0x0C28E4 `moveq #0,d0` sets Z, 0x0C28E8 `moveq #-1,d0`
 * clears it, and the normal loop exit at 0x0C2A06 leaves Z SET because the last
 * `addq.w #2,d1` at 0x0C2A02 makes D1 zero (D1 starts at 0xFFE8 and steps by 2,
 * so the exit is always at D1 == 0) even though D0 is then a non-zero cell
 * index. Testing D0 == 0 instead (the old model) stopped the 0x0BFB20 hook scan
 * one frame entry too early. */
static uint32_t Sub_C29D8(const f3mem_t *m, uint32_t a4)
{
    uint32_t d0, d1 = 0xFFFFFFE8u, d2;

    d0 = rd16(m, a4 + 0x006Au) != 0u ? 0x00FFu : 0u; /* 0x0C29D8 sne.b ; ext.w */
    if (rd16(m, a4 + 0x0036u + 2u * d0) != 0u) {    /* 0x0C29E0 bne 0x0C28E4 */
        Sub_C29D8_z = 1;                             /* 0x0C28E4 moveq #0,d0: Z */
        return 0u;
    }
    d2 = 3u + d0;                                    /* 0x0C29E8/0x0C29EA */
    for (;;) {
        uint32_t cell = ((uint32_t)(uint16_t)rd16(m, a4 + 0x000Cu) +
                         (uint32_t)(uint16_t)d1) & 0x001Eu; /* 0x0C29F2/0x0C29F4 */

        if (((rd8(m, a4 + 0x000Eu + cell) >> (d2 & 7u)) & 1u) != 0u) { /* 0x0C29F8 */
            Sub_C29D8_z = 0;                         /* 0x0C28E8 moveq #-1,d0: NZ */
            return 0xFFu;                            /* 0x0C29FC bne 0x0C28E8 */
        }
        cell = (uint16_t)(cell + 2u);                /* 0x0C2A00 addq.w #2,d0 */
        d0 = set_word(0u, (uint16_t)cell);
        d1 = (uint32_t)((uint16_t)d1 + 2u);          /* 0x0C2A02 */
        if ((int16_t)(uint16_t)d1 >= 0) {            /* 0x0C2A04 bmi 0x0C29F4 */
            Sub_C29D8_z = 1;                         /* D1 just became 0: Z set */
            return d0;                               /* 0x0C2A06 rts */
        }
    }
}

/* 0x0C1BDC: the "step onto the lift" hook -- locate the lift cell under the
 * player, then publish the ride state into A4 and the A5 object lists. D0 =
 * 0xFF when it engages. Runs on the register file directly, as the ROM does. */
static uint32_t Sub_C1BDC(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)          /* 0x0C1BDC bmi 0x0C1C4C */
        return 0u;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x00F4u)); /* 0x0C1BE2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] +
                                           rd16(m, a4 + 0x00A4u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* 0x0C1BEA */
    if ((uint16_t)r->d[0] != rd16(m, a4 + 0x0066u))  /* 0x0C1BEC bne 0x0C1C4C */
        return 0u;
    r->d[0] = Sub_C2904(m, a4);                      /* 0x0C1BF4 jsr 0x0C2904 */
    if (r->d[0] == 0u)                               /* 0x0C1BFA beq 0x0C1C4C */
        return 0u;
    if ((int16_t)rd16(m, 0x41D920u) < 0)             /* 0x0C1BFC bmi 0x0C1C4C */
        return 0u;
    r->a[1] = 0x41D924u;                             /* 0x0C1C04 lea */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x00A4u)); /* 0x0C1C0A */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] +
                                           rd16(m, a4 + 0x00DCu)));
    r->d[0] = set_word(r->d[0], rd16(m, 0x41D920u)); /* the record count */
    for (;;) {
        r->a[0] = rd32(m, r->a[1]);                  /* 0x0C1C12 movea.l (a1)+,a0 */
        r->a[1] += 4u;
        if ((int8_t)rd8(m, r->a[0]) < 0) {           /* 0x0C1C14 bpl 0x0C1C48 */
            r->d[1] = set_word(r->d[1],             /* 0x0C1C18 */
                               rd16(m, rd32(m, r->a[0] + 0x0012u) - 6u));
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] +
                                                   rd16(m, r->a[0] + 0x000Cu)));
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] -
                                                   (uint16_t)r->d[2]));
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 2u));
            if ((uint16_t)r->d[1] == 0u) {           /* 0x0C1C28 bne 0x0C1C48 */
                r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x00A0u)); /* 0x0C1C2C */
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] +
                                                       rd16(m, a4 + 0x00E2u)));
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] -
                                    rd16(m, rd32(m, r->a[0] + 0x0012u) - 0x0Cu)));
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] -
                                                       rd16(m, r->a[0] + 0x000Au)));
                if (!OutsideBounds(m, 0x0C1BD6u, (uint16_t)r->d[1])) /* 0x0C1C40 */
                    break;                           /* 0x0C1C50: lift found */
            }
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* dbra */
        if ((uint16_t)r->d[0] == 0xFFFFu)
            return 0u;                               /* 0x0C1C4C moveq #0,d0 */
    }
    /* 0x0C1C50 */
    wr8(m, r->a[0], (uint8_t)(rd8(m, r->a[0]) & 0x03u)); /* 0x0C1C50 andi.b #3 */
    if ((int16_t)rd16(m, r->a[0] + 0x0008u) < 2)     /* 0x0C1C54 blt 0x0C1C9C */
        goto engage;
    wr16(m, a5 + 0x1C22u, 0u);                       /* 0x0C1C5C */
    wr16(m, a5 + 0x1C14u, 0u);                       /* 0x0C1C60 */
    if (rd16(m, r->a[0] + 0x0008u) == 3u)            /* 0x0C1C64 bne 0x0C1C70 */
        wr8(m, a5 + 0x1BC2u, 0xFFu);                 /* 0x0C1C6C st.b */
    {
        uint16_t idx = rd16(m, a5 - 0x6104u);        /* 0x0C1C70 move.w -$6104(a5) */
        uint32_t p = rd32(m, 0x0C1CF0u + 4u * (uint32_t)idx); /* 0x0C1C78 */

        if (p == 0u)                                 /* 0x0C1C7C beq 0x0C1C9C */
            goto engage;
        r->a[1] = p;                                 /* 0x0C1C7E */
        for (;;) {
            r->d[0] = rd32(m, r->a[1]);              /* 0x0C1C98 move.l (a1)+,d0 */
            r->a[1] += 4u;
            if ((int32_t)r->d[0] < 0)                /* 0x0C1C9A bge 0x0C1C84 */
                break;
            if ((uint16_t)r->d[0] != rd16(m, a5 + 0x1C02u)) /* 0x0C1C84 bne */
                continue;
            r->d[0] = set_word(r->d[0], 0u);         /* 0x0C1C8A clr.w d0 */
            if ((int32_t)r->d[0] < (int32_t)rd32(m, a5 + 0x1BACu)) /* 0x0C1C8C */
                continue;
            Sub_C1D48(m, a5, &r->d[0]);              /* 0x0C1C92 bsr 0x0C1D48 */
            break;
        }
    }
engage:                                              /* 0x0C1C9C */
    if (rd16(m, r->a[0] + 0x0008u) == 3u)            /* 0x0C1CA2 beq 0x0C1C4C */
        return 0u;
    wr32(m, a4 + 0x003Eu, r->a[0]);                  /* 0x0C1CA4 */
    wr32(m, a4 + 0x0042u, 0u);                       /* 0x0C1CA8 */
    wr16(m, a4 + 0x0046u, 0u);                       /* 0x0C1CAC */
    wr16(m, a4 + 0x0048u, 0u);                       /* 0x0C1CB0 */
    wr16(m, a4 + 0x004Au, 0u);                       /* 0x0C1CB4 */
    wr32(m, a4 + 0x00C2u, 0u);                       /* 0x0C1CB8 */
    wr32(m, a4 + 0x00C6u, 0u);                       /* 0x0C1CBC */
    if (rd16(m, a4 + 0x0004u) != 0u) {               /* 0x0C1CC0 bne 0x0C1CDA */
        if (Sub_C76EA(m, a5) != 0u) {                /* 0x0C1CDA beq 0x0C1CEC */
            wr16(m, r->a[0] + 0x0002u, 0x00C8u);     /* 0x0C1CE2 */
            wr16(m, r->a[0], 0x0001u);               /* 0x0C1CE8 */
        }
    } else if (Sub_C76EA(m, a5) != 0u) {             /* 0x0C1CC6 beq 0x0C1CD8 */
        wr16(m, r->a[0] + 0x0002u, 0x0072u);         /* 0x0C1CCE */
        wr16(m, r->a[0], 0x0001u);                   /* 0x0C1CD4 */
    }
    return 0xFFu;                                    /* 0x0C1CEC moveq #$ff,d0 */
}

/* 0x0C2A0C / 0x0C2A16: "A4+0x38 is zero" / "A4+0x38 is positive" probes. */
static uint32_t Sub_C2A0C(const f3mem_t *m, uint32_t a4)
{
    return rd16(m, a4 + 0x0038u) == 0u ? 0xFFu : 0u;  /* seq.b ; ext.w */
}
static uint32_t Sub_C2A16(const f3mem_t *m, uint32_t a4)
{
    return (int16_t)rd16(m, a4 + 0x0038u) >= 0 ? 0xFFu : 0u; /* spl.b ; ext.w */
}

/* 0x0C2936 / 0x0C2948 / 0x0C295A / 0x0C29AE: test the A4+0x36/+0x38 word
 * the A4+0x6A flag selects (equal 0 / positive / negative) and return 0xFFFF
 * when it holds. */
static uint32_t Sub_C29xA(const f3mem_t *m, uint32_t a4, uint32_t tgt)
{
    uint32_t d0 = rd16(m, a4 + 0x006Au) != 0u ? 0x00FFu : 0u; /* sne.b ; ext.w */
    uint16_t w = rd16(m, a4 + 0x0036u + 2u * d0);
    int test;

    if (tgt == 0x0C2936u)
        test = w == 0u;                              /* seq.b */
    else if (tgt == 0x0C2948u || tgt == 0x0C29AEu)
        test = (int16_t)w >= 0;                      /* spl.b */
    else
        test = (int16_t)w < 0;                       /* smi.b */
    return test ? 0xFFFFu : 0u;
}

/* 0x0C29AE: 0xFF when the selected A4+0x36/+0x38 word is positive. */
static uint32_t Sub_C29AE(const f3mem_t *m, uint32_t a4)
{
    return Sub_C29xA(m, a4, 0x0C29AEu);
}

/* 0x0BD516: probe the floor grid at D0.w/D1.w. Both coordinates are biased
 * and shifted, range checked against the A5 grid limits, then used to walk the
 * per-row offset table at A5+0x994; the row is a bit map whose column is the
 * bit offset (0x0BD538 bftst (a0){D0:2}). Returns 1 when the Z flag it leaves
 * makes the caller's 0x0BD550 bne fall through (grid cell free). */
static int Sub_BD516(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                     uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1;
    uint16_t x = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
    int z;

    x = (uint16_t)((int16_t)x >> 2);                 /* 0x0BD51A asr.w #2 */
    d0 = set_word(d0, x);
    if (x >= rd16(m, a5 + 0x099Cu)) {                /* 0x0BD51C bcc 0x0BD542 */
        d0 = 0u;                                     /* 0x0BD542 moveq #0,d0 */
        z = 1;
    } else {
        uint16_t y = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));

        y = (uint16_t)((int16_t)y >> 1);             /* 0x0BD526 asr.w #1 */
        d1 = set_word(d1, y);
        if (y >= rd16(m, a5 + 0x099Eu)) {            /* 0x0BD52C bcc 0x0BD542 */
            d0 = 0u;
            z = 1;
        } else {
            uint32_t a0 = rd32(m, a5 + 0x0994u);     /* 0x0BD530 */
            int32_t off = (int32_t)(int16_t)x;
            uint32_t bits = 0u;

            /* 0x0BD534 adda.w (a0, d1.w * 2), a0 */
            a0 += (uint32_t)(int32_t)(int16_t)
                  rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)y);
            /* 0x0BD538 bftst (a0){D0:1}: the extension word 0x0801 has DOFF
             * set (bit 11) with D0 as the offset and 1 as the width, so the
             * row's column is the bit offset. 0x0BD53C sne.b ; 0x0BD53E ext.w. */
            for (int i = 0; i < 1; ++i) {
                int32_t bit = off + i;

                bits |= (uint32_t)((rd8(m, a0 + (uint32_t)(bit >> 3)) >>
                                    (7u - (unsigned)(bit & 7))) & 1u);
            }
            d0 = set_word(d0, bits != 0u ? 0xFFFFu : 0x0000u);
            *pa0 = a0;
            z = bits == 0u;
        }
    }
    *pd0 = d0;
    *pd1 = d1;
    r->a[7] += 4u;                                   /* 0x0BD540 rts */
    return z;
}

/* 0x0BD546: region lookup over the count at 0x41B818 and the record pointers
 * at 0x41B81C (each record: box 1 = +0x34..+0x3E, optional box 2 =
 * +0x24..+0x2E). D0 = 1 first box, 2 second box, 0 no hit; A0 = the record
 * (or the row pointer when 0x0BD516 short-circuits).
 * Returns the flags it leaves for the caller's bgt/bne:
 *   0 = no record (moveq #0,d0: Z set),
 *   1 = record found (moveq #1/#2,d0: Z clear, N clear),
 *   2 = grid bit set (0x0BD516's ext.w left 0xFFFF: Z clear, N set). */
static int Sub_BD546(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                     uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, d2 = r->d[2];
    uint32_t a0 = *pa0, a1 = r->a[1];
    uint16_t d2w;
    int z, res = 0;

    r->a[7] -= 4u;                                   /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 0u, (uint16_t)d0);
    wr16(m, r->a[7] + 2u, (uint16_t)d1);
    push_long(m, r, 0x0BD54Cu);                      /* 0x0BD54A bsr 0x0BD516 */
    z = Sub_BD516(m, r, a5, &d0, &d1, &a0);
    d0 = set_word(d0, rd16(m, r->a[7] + 0u));        /* 0x0BD54C movem.w (a7)+ */
    d1 = set_word(d1, rd16(m, r->a[7] + 2u));
    r->a[7] += 4u;
    *pd0 = d0;
    *pd1 = d1;
    if (!z) {                                        /* 0x0BD550 bne 0x0BD59C */
        *pa0 = a0;
        r->a[7] += 4u;                               /* rts */
        return 2;
    }
    *pa0 = a0;
    if ((int16_t)rd16(m, 0x41B818u) < 0) {           /* 0x0BD552 bmi 0x0BD59A */
        *pd0 = 0u;                                   /* moveq #0,d0 */
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, a1);                             /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, d2);
    d2 = set_word(d2, rd16(m, 0x41B818u));           /* 0x0BD55E */
    a1 = 0x41B81Cu;                                  /* 0x0BD564 lea */
    d2w = (uint16_t)d2;
    for (;;) {
        a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!OutsideBounds(m, a0 + 0x0034u, (uint16_t)d0) &&
            !OutsideBounds(m, a0 + 0x003Cu, (uint16_t)d1)) {
            res = 1;                                 /* 0x0BD574 bcc 0x0BD5A6 */
            break;
        }
        /* 0x0BD57C: the optional second box */
        if (rd32(m, a0 + 0x0024u) != 0u &&
            !OutsideBounds(m, a0 + 0x0024u, (uint16_t)d0) &&
            !OutsideBounds(m, a0 + 0x002Cu, (uint16_t)d1)) {
            res = 2;                                 /* 0x0BD58A bcc 0x0BD59E */
            break;
        }
        d2w = (uint16_t)(d2w - 1u);                  /* 0x0BD592 dbra d2 */
        if (d2w == 0xFFFFu)
            break;                                   /* 0x0BD596 */
    }
    a1 = rd32(m, r->a[7] + 4u);                      /* movem.l (a7)+,d2/a1 */
    d2 = rd32(m, r->a[7] + 0u);
    r->a[7] += 8u;
    r->d[2] = d2;
    r->a[1] = a1;
    *pa0 = a0;                                       /* the last record scanned */
    if (res == 0) {
        *pd0 = 0u;                                   /* 0x0BD59A moveq #0,d0 */
        r->a[7] += 4u;
        return 0;
    }
    *pd0 = (uint32_t)res;                            /* 0x0BD5A2/0x0BD5AA moveq */
    r->a[7] += 4u;
    return 1;
}

/* 0x0C2776: three region probes around the lift cell the A4 fields describe.
 * D0 = 0xFF when any of them reports a record. */
static uint32_t Sub_C2776(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    uint32_t d0, d1, d2, d3, a0 = r->a[0];

    d2 = set_word(0u, rd16(m, a4 + 0x00E2u));        /* 0x0C2776 */
    d3 = set_word(0u, rd16(m, a4 + 0x004Eu));        /* 0x0C277A */
    /* 0x0C277E move.w $c2770(pc,d3.w),d3 */
    d3 = set_word(d3, rd16(m, 0x0C2770u +
                              2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d3));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d3)); /* 0x0C2782 */
    if (rd16(m, a4 + 0x006Au) != 0u) {               /* 0x0C2784 beq 0x0C278E */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d3)); /* 0x0C278A */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d3)); /* 0x0C278C */
    }
    d3 = set_word(0u, rd16(m, a4 + 0x00DCu));        /* 0x0C278E */
    if ((int16_t)(uint16_t)d3 < (int16_t)rd16(m, a4 + 0x00E0u)) /* 0x0C2792 bge */
        d3 = set_word(d3, rd16(m, a4 + 0x00E0u));    /* 0x0C2798 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a4 + 0x00A0u))); /* 0x0C279C */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a4 + 0x00A4u))); /* 0x0C27A0 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x0C27A4 */
    d1 = set_word(0u, (uint16_t)d3);                 /* 0x0C27A6 */
    d0 = set_word(0u, (uint16_t)d2);                 /* 0x0C27A8 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x0C27AA */
    push_long(m, r, 0x0C27B2u);                      /* 0x0C27AC jsr 0x0BD546 */
    if (Sub_BD546(m, r, a5, &d0, &d1, &a0) != 0)
        return 0xFFu;                                /* 0x0C27B2 bne 0x0C27C4 */
    d1 = set_word(0u, (uint16_t)d3);                 /* 0x0C27B4 */
    d0 = set_word(0u, (uint16_t)d2);                 /* 0x0C27B6 */
    push_long(m, r, 0x0C27BEu);                      /* 0x0C27B8 jsr 0x0BD546 */
    if (Sub_BD546(m, r, a5, &d0, &d1, &a0) != 0)
        return 0xFFu;                                /* 0x0C27C0 moveq #$ff,d0 */
    d1 = set_word(0u, (uint16_t)d3);                 /* 0x0C27C8 */
    d0 = set_word(0u, (uint16_t)d2);                 /* 0x0C27CA */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 2u)); /* 0x0C27CC addq.w #2,d1 */
    push_long(m, r, 0x0C27D4u);                      /* 0x0C27CE jsr 0x0BD546 */
    if (Sub_BD546(m, r, a5, &d0, &d1, &a0) != 0)
        return 0xFFu;                                /* 0x0C27D8 moveq #$ff,d0 */
    return 0u;                                       /* 0x0C27DC moveq #0,d0 */
}

/* 0x0C273C: the "can step here" hook -- 0xFF when 0x0C2776 reports a record
 * and the A4+0x36 cell word is positive, else 0. */
static uint32_t Sub_C273C(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    if (Sub_C29AE(m, a4) == 0u)                      /* 0x0C273C beq 0x0C274C */
        return 0u;                                   /* 0x0C274C moveq #0,d0 */
    return Sub_C2776(m, r, a4, a5);                  /* 0x0C2744 jsr 0x0C2776 */
}

/* The frame-entry hooks at 0x0BFF10..0x0BFF86, selected by the long the caller
 * finds at A3. Each reads the object in A4 and the entry table around A3 and
 * returns 1 (keep this entry) or 0 (try the next one). None writes memory. */
static uint32_t Sub_BFF(const f3mem_t *m, uint32_t a4, uint32_t a3, uint32_t tgt)
{
    uint32_t d0;

    switch (tgt) {
    case 0x000BFF10u:                                /* 0x0BFF10 */
        if (Sub_C2904(m, a4) == 0u)                  /* 0x0BFF16 beq 0x0BFF9A */
            return 0u;
        /* falls through to 0x0BFF1A */
        if (rd16(m, a4 + 0x00B2u) != 1u)             /* 0x0BFF1A bne 0x0BFF9A */
            return 0u;
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)  /* 0x0BFF22 bge 0x0BFF9A */
            return 0u;
        return Sub_C2A16(m, a4);                     /* 0x0BFF2A jmp 0x0C2A16 */
    case 0x000BFF1Au:                                /* 0x0BFF1A */
        if (rd16(m, a4 + 0x00B2u) != 1u)
            return 0u;
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)
            return 0u;
        return Sub_C2A16(m, a4);
    case 0x000BFF30u:                                /* 0x0BFF30 */
        if (rd16(m, a4 + 0x00B2u) != 0u)             /* 0x0BFF34 bne 0x0BFF46 */
            return 0u;
        d0 = rd32(m, a4 + 0x0076u);                  /* 0x0BFF36 */
        if (d0 == rd32(m, a3 + 0x0018u) ||           /* 0x0BFF3A beq 0x0BFF4A */
            d0 == rd32(m, a3 + 0x002Cu))             /* 0x0BFF40 beq 0x0BFF4A */
            return 0xFFu;                            /* 0x0BFF4A moveq #$ff,d0 */
        return 0u;
    case 0x000BFF4Eu:                                /* 0x0BFF4E */
        if (rd16(m, a4 + 0x00B2u) != 0u)
            return 0u;
        d0 = rd32(m, a4 + 0x0076u);                  /* 0x0BFF54 */
        if (d0 == rd32(m, a3 + 0x000Eu) ||           /* 0x0BFF58 beq 0x0BFF68 */
            d0 == rd32(m, a3 + 0x0018u))             /* 0x0BFF5E beq 0x0BFF68 */
            return 0xFFu;
        return 0u;
    case 0x000BFF6Cu:                                /* 0x0BFF6C */
        if (rd16(m, a4 + 0x00B2u) != 2u)             /* 0x0BFF72 bne 0x0BFF9A */
            return 0u;
        /* falls through to 0x0BFF74 */
        if (Sub_C2904(m, a4) == 0u)                  /* 0x0BFF7A beq 0x0BFF9A */
            return 0u;
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)  /* 0x0BFF8C bge 0x0BFF9A */
            return 0u;
        return Sub_C2A0C(m, a4) != 0u ? 0xFFu : 0u;  /* 0x0BFF8E..0x0BFF96 */
    case 0x000BFF74u:                                /* 0x0BFF74 */
        if (Sub_C2904(m, a4) == 0u)
            return 0u;
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)
            return 0u;
        return Sub_C2A0C(m, a4) != 0u ? 0xFFu : 0u;
    case 0x000BFF86u:                                /* 0x0BFF86 */
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)  /* 0x0BFF8C bge 0x0BFF9A */
            return 0u;
        return Sub_C2A0C(m, a4) != 0u ? 0xFFu : 0u;  /* 0x0BFF8E..0x0BFF96 */
    case 0x000BFF7Eu:                                /* 0x0BFF7E */
        if (rd16(m, a4 + 0x00B2u) != 2u)             /* 0x0BFF84 bne 0x0BFF9A */
            return 0u;
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)  /* 0x0BFF8C bge 0x0BFF9A */
            return 0u;
        return Sub_C2A0C(m, a4) != 0u ? 0xFFu : 0u;  /* 0x0BFF8E..0x0BFF96 */
    default:
        return 0xFFFFFFFFu;                          /* hook not decompiled */
    }
}

/* 0x0C04A2: publish the hit box of the frame in A4+0x9C (a different path when
 * the A4+0x72 frame entry's +0xC word is set). */
static void Sub_C04A2(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint32_t a0, d0, d1, d2, d3, d4;

    if (rd16(m, rd32(m, a4 + 0x0072u) + 0x000Cu) != 0u) { /* 0x0C04A2 beq */
        a0 = rd32(m, a4 + 0x009Cu) + 0x1Cu;          /* 0x0C04AC */
        d0 = set_word(0u, (uint16_t)(int16_t)(int8_t)rd8(m, a0)); /* 0x0C04B4 */
        d1 = set_word(0u, (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u)); /* 0x0C04B6 */
        d2 = set_word(0u, rd16(m, a0 + 2u));         /* 0x0C04B8 */
        d2 = set_word(d2, (uint16_t)(int16_t)(int8_t)(uint8_t)d2); /* 0x0C04BE ext.w */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x0C04C0 */
        d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 1));  /* 0x0C04C2 */
        if (rd16(m, a4 + 0x006Au) != 0u) {           /* 0x0C04C4 beq 0x0C04DE */
            uint32_t p = rd32(m, rd32(m, a4 + 0x009Cu)); /* 0x0C04CA */
            uint16_t h = rd16(m, p + 0x0002u);       /* 0x0C04D0 */

            h = (uint16_t)(h + 1u);                  /* 0x0C04D4 */
            h = (uint16_t)(h << 4);                  /* 0x0C04D6 */
            h = (uint16_t)(h - 1u);                  /* 0x0C04D8 */
            d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0)); /* 0x0C04DA neg.w */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + h));  /* 0x0C04DC */
        }
        wr16(m, a4 + 0x008Eu, (uint16_t)d0);         /* 0x0C04DE */
        wr16(m, a4 + 0x0090u, (uint16_t)d2);         /* 0x0C04E2 */
        wr16(m, a4 + 0x0092u, (uint16_t)d0);         /* 0x0C04E6 */
        wr16(m, a4 + 0x0094u, (uint16_t)d2);         /* 0x0C04EA */
        /* 0x0C04EE rts: D0/D1/D2 are not saved by this helper */
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        r->d[1] = set_word(r->d[1], (uint16_t)d1);
        r->d[2] = set_word(r->d[2], (uint16_t)d2);
        return;
    }

    /* 0x0C04F0: clamp the frame offset pair against the A4+0xE6..0xF0 limits */
    d3 = set_word(0u, rd16(m, rd32(m, a4 + 0x009Cu) + 0x0008u)); /* 0x0C04F0 */
    if ((uint16_t)d3 <= 3u && rd16(m, a4 + 0x006Au) != 0u) /* 0x0C04F8..0x0C0502 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 ^ 1u)); /* 0x0C0504 */
    push_word(m, r, rd16(m, a4 + 0x006Au));          /* 0x0C0508 */
    push_word(m, r, (uint16_t)d3);                   /* 0x0C050C */
    push_long(m, r, rd32(m, a4 + 0x009Cu));          /* 0x0C050E */
    Sub_BFA46(m, rd32(m, a4 + 0x009Cu), (uint16_t)d3, rd16(m, a4 + 0x006Au),
              &r->d[0], &r->d[1]);                   /* 0x0C0512 */
    d0 = set_word(0u, (uint16_t)r->d[0]);            /* 0x0C0518 move.w (a7)+,d0 */
    d1 = set_word(0u, (uint16_t)r->d[1]);            /* 0x0C051A */
    r->a[7] += 8u;                                   /* 0x0C051C (a7)+ twice + addq */
    d2 = set_word(0u, rd16(m, a4 + 0x00E6u));        /* 0x0C051E */
    if ((int16_t)(uint16_t)d2 > (int16_t)rd16(m, a4 + 0x00EEu)) /* 0x0C0522 ble */
        d2 = set_word(d2, rd16(m, a4 + 0x00EEu));    /* 0x0C0528 */
    if ((int16_t)(uint16_t)d0 < (int16_t)(uint16_t)d2) /* 0x0C052C bge */
        d0 = set_word(d0, (uint16_t)d2);             /* 0x0C0530 */
    d2 = set_word(0u, rd16(m, a4 + 0x00E8u));        /* 0x0C0532 */
    if ((int16_t)(uint16_t)d2 < (int16_t)rd16(m, a4 + 0x00F0u)) /* 0x0C0536 bge */
        d2 = set_word(d2, rd16(m, a4 + 0x00F0u));    /* 0x0C053C */
    if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d2) /* 0x0C0540 ble */
        d0 = set_word(d0, (uint16_t)d2);             /* 0x0C0544 */
    wr16(m, a4 + 0x008Eu, (uint16_t)d0);             /* 0x0C0546 */
    wr16(m, a4 + 0x0090u, (uint16_t)d1);             /* 0x0C054A */
    /* 0x0C054E cmpi.w #3,d4 tests the live D4. Between 0x0BFBEA and here the
     * only writer is 0x0BFA96 (0x0BFAA2 `move.w $6a(a4),d4`), so D4 is the
     * A4+0x6A flip word; reading A4+0x84 (the frame timer) picked the wrong
     * tile side whenever the two differed. */
    d4 = set_word(0u, (uint16_t)r->d[4]);
    if ((uint16_t)d4 <= 3u) {                        /* 0x0C054E bhi 0x0C0598 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 ^ 1u)); /* 0x0C0556 */
        push_word(m, r, rd16(m, a4 + 0x006Au));      /* 0x0C055A */
        push_word(m, r, (uint16_t)d4);               /* 0x0C055E */
        push_long(m, r, rd32(m, a4 + 0x009Cu));      /* 0x0C0560 */
        Sub_BFA46(m, rd32(m, a4 + 0x009Cu), (uint16_t)d4, rd16(m, a4 + 0x006Au),
                  &d0, &d1);                         /* 0x0C0564 */
        d0 = set_word(0u, (uint16_t)d0);             /* 0x0C056A move.w (a7)+,d0 */
        d1 = set_word(0u, (uint16_t)d1);             /* 0x0C056C */
        r->a[7] += 8u;                               /* 0x0C056E (a7)+ twice + addq */
        d2 = set_word(0u, rd16(m, a4 + 0x00E6u));    /* 0x0C0570 */
        if ((int16_t)(uint16_t)d2 > (int16_t)rd16(m, a4 + 0x00EEu))
            d2 = set_word(d2, rd16(m, a4 + 0x00EEu)); /* 0x0C057A */
        if ((int16_t)(uint16_t)d0 < (int16_t)(uint16_t)d2)
            d0 = set_word(d0, (uint16_t)d2);         /* 0x0C0582 */
        d2 = set_word(0u, rd16(m, a4 + 0x00E8u));    /* 0x0C0584 */
        if ((int16_t)(uint16_t)d2 < (int16_t)rd16(m, a4 + 0x00F0u))
            d2 = set_word(d2, rd16(m, a4 + 0x00F0u)); /* 0x0C058E */
        if ((int16_t)(uint16_t)d0 > (int16_t)(uint16_t)d2)
            d0 = set_word(d0, (uint16_t)d2);         /* 0x0C0596 */
    }
    wr16(m, a4 + 0x0092u, (uint16_t)d0);             /* 0x0C0598 */
    wr16(m, a4 + 0x0094u, (uint16_t)d1);             /* 0x0C059C */
    /* 0x0C05A0 rts: D0/D1/D2/D3 are left behind by this helper */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    r->d[1] = set_word(r->d[1], (uint16_t)d1);
    r->d[2] = set_word(r->d[2], (uint16_t)d2);
    r->d[3] = set_word(r->d[3], (uint16_t)d3);
}

int Ea_0BFB20(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t a0 = r->a[0], a3 = r->a[3];

    push_movem(m, r, 0x0901u);   /* mask 0x8090 reversed (predecrement): D0, A0, A3 */                       /* 0x0BFB20 movem.l d0/a0/a3,-(a7) */

    if ((int32_t)rd32(m, a4 + 0x009Cu) <= 0)         /* 0x0BFB24 ble 0x0BFC4E */
        goto ret_zero;

    a3 = rd32(m, a4 + 0x0072u) + 4u;                 /* 0x0BFB2C lea ([$72,a4],$4) */
    if (rd16(m, a4 + 0x007Au) != 0u) {               /* 0x0BFB34 beq 0x0BFB46 */
        if (BitTest(m, rd32(m, a4 + 0x009Cu) + 0x20u, 11u) != 0u) /* 0x0BFB3A */
            goto handoff;                            /* 0x0BFB44 bne 0x0BFB7A */
    }
    for (;;) {
        uint32_t tgt;

        a3 += 0x0Au;                                 /* 0x0BFB46 lea $a(a3),a3 */
        if ((int16_t)rd16(m, a3) < 0)                /* 0x0BFB4A bmi 0x0BFC4E */
            goto ret_zero;
        /* 0x0BFB50 jsr (a3): the per-object script hook of this frame entry */
        tgt = rd32(m, a3);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        r->a[3] = a3;
        if (tgt == 0x000C1BDCu)
            d0 = Sub_C1BDC(m, r, a4, a5);
        else if (tgt == 0x000C0068u)
            d0 = Sub_C0068(m, a4);
        else if (tgt == 0x000C273Cu) {
            d0 = Sub_C273C(m, r, a4, a5);
        } else if (tgt == 0x000C0074u) {
            d0 = Sub_C0074(m, a4);
        } else if (tgt == 0x000BFED0u) {
            d0 = Sub_BFED0(m, a4);
        } else if (tgt == 0x000C0080u) {
            d0 = Sub_C0080(m, a4);
        } else if (tgt == 0x000C2936u || tgt == 0x000C2948u ||
                   tgt == 0x000C295Au) {
            d0 = Sub_C29xA(m, a4, tgt);
        } else if (tgt == 0x000C29D8u) {
            d0 = Sub_C29D8(m, a4);
        } else if (tgt >= 0x000C2904u && tgt <= 0x000C292Cu) {
            d0 = Sub_C29xx(m, a4, tgt);
            if (d0 == 0xFFFFFFFFu)
                return -1;                           /* hook not decompiled */
        } else {
            d0 = Sub_BFF(m, a4, a3, tgt);
            if (d0 == 0xFFFFFFFFu)
                return -1;                           /* hook not decompiled */
        }
        d1 = r->d[1];
        d2 = r->d[2];
        a0 = r->a[0];
        /* 0x0BFB54 beq 0x0BFB46 branches on the condition codes the hook left.
         * Every hook in these chains ends in `moveq #0,d0` / `moveq #-1,d0`,
         * where Z == (D0.w == 0); 0x0C29D8 also leaves Z set on its non-zero
         * loop exit, so its Z bit is taken from the helper. */
        if (tgt == 0x000C29D8u ? Sub_C29D8_z != 0
                               : (uint16_t)d0 == 0u)
            continue;
        break;
    }

    wr32(m, a4 + 0x0076u, rd32(m, a3 + 0x0004u));    /* 0x0BFB56 */
    wr16(m, a4 + 0x007Au, 0xFFFFu);                  /* 0x0BFB5C */
    d0 = set_word(d0, rd16(m, a3 + 0x0008u));        /* 0x0BFB62 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x0002u)); /* 0x0BFB66 andi.w #2 */
    if ((uint16_t)d0 != 0u)                          /* 0x0BFB6A bne 0x0BFB7A */
        goto handoff;
    if (BitTest(m, rd32(m, a4 + 0x009Cu) + 0x20u, 11u) == 0u) /* 0x0BFB6C beq */
        goto ret_zero;                               /* 0x0BFB76 beq 0x0BFC4E */

handoff:                                             /* 0x0BFB7A */
    wr16(m, a4 + 0x00A8u, rd16(m, a4 + 0x006Au));    /* 0x0BFB7A */
    wr32(m, a4 + 0x00AAu, rd32(m, a4 + 0x009Cu));    /* 0x0BFB80 */
    if (rd16(m, a4 + 0x007Cu) != 0u)                 /* 0x0BFB86 beq 0x0BFB92 */
        wr16(m, a4 + 0x006Au,                        /* 0x0BFB8C eori.w #1 */
             (uint16_t)(rd16(m, a4 + 0x006Au) ^ 1u));
    wr16(m, a4 + 0x007Cu, 0u);                       /* 0x0BFB92 */
    wr16(m, a4 + 0x0080u, 0xFFFFu);                  /* 0x0BFB96 */
    a0 = rd32(m, a4 + 0x0076u);                      /* 0x0BFB9C */
    wr32(m, a4 + 0x0072u, a0);                       /* 0x0BFBA0 */
    wr32(m, a4 + 0x0076u, rd32(m, a0 + 0x0008u));    /* 0x0BFBA4 */
    wr16(m, a4 + 0x0082u, 0u);                       /* 0x0BFBAA */
    a0 = rd32(m, rd32(m, a4 + 0x0072u));              /* 0x0BFBAE movea.l ([$72,a4]),a0 (indirect) */
    wr16(m, a4 + 0x007Eu, 0xFFFFu);                  /* 0x0BFBB4 */
    wr16(m, a4 + 0x0834u, 0u);                       /* 0x0BFBBA */
    wr16(m, a4 + 0x007Au, 0u);                       /* 0x0BFBBE */
    wr32(m, a4 + 0x00AEu, a0);                       /* 0x0BFBC2 */
    d1 = set_word(d1, rd16(m, a4 + 0x00B2u));        /* 0x0BFBC6 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 2)); /* 0x0BFBCA lsl.w #2 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1); /* 0x0BFBCC */
    wr32(m, a4 + 0x009Cu, a0);                       /* 0x0BFBD0 */
    /* 0x0BFBD4 bftst $20(a0){10:1} ; sne.b ; andi.w #1 */
    d0 = set_word(d0, BitTest(m, a0 + 0x20u, 10u) != 0u ? 0x01u : 0x00u);
    wr16(m, a4 + 0x007Cu,                            /* 0x0BFBE0 or.w d0,$7c(a4) */
         (uint16_t)(rd16(m, a4 + 0x007Cu) | (uint16_t)d0));
    wr16(m, a4 + 0x0084u, rd16(m, a0 + 0x0004u));    /* 0x0BFBE4 */
    d4 = set_word(d4, rd16(m, rd32(m, a4 + 0x009Cu) + 0x0008u)); /* 0x0BFBEA */
    if ((uint16_t)d4 <= 3u &&                         /* 0x0BFBF2 bhi 0x0BFC02 */
        rd16(m, a4 + 0x006Au) != 0u)                  /* 0x0BFBF8 beq */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 ^ 1u)); /* 0x0BFBFE */
    push_word(m, r, rd16(m, a4 + 0x00A8u));          /* 0x0BFC02 */
    push_word(m, r, (uint16_t)d4);                   /* 0x0BFC06 */
    push_long(m, r, rd32(m, a4 + 0x00AAu));          /* 0x0BFC08 */
    Sub_BFA46(m, rd32(m, a4 + 0x00AAu), (uint16_t)d4, rd16(m, a4 + 0x00A8u),
              &d0, &d1);                             /* 0x0BFC0C jsr 0x0BFA46 */
    d0 = set_word(0u, (uint16_t)d0);                 /* 0x0BFC12 move.w (a7)+,d0 */
    d1 = set_word(0u, (uint16_t)d1);                 /* 0x0BFC14 */
    r->a[7] += 8u;                                   /* 0x0BFC16 (a7)+ twice + addq */
    push_word(m, r, rd16(m, a4 + 0x006Au));          /* 0x0BFC18 */
    push_word(m, r, (uint16_t)d4);                   /* 0x0BFC1C */
    push_long(m, r, rd32(m, a4 + 0x009Cu));          /* 0x0BFC1E */
    Sub_BFA46(m, rd32(m, a4 + 0x009Cu), (uint16_t)d4, rd16(m, a4 + 0x006Au),
              &d2, &d3);                             /* 0x0BFC22 jsr 0x0BFA46 */
    d2 = set_word(0u, (uint16_t)d2);                 /* 0x0BFC28 move.w (a7)+,d2 */
    d3 = set_word(d3, (uint16_t)d3);                 /* 0x0BFC2A move.w (a7)+,d3 */
    r->a[7] += 8u;                                   /* 0x0BFC2C (a7)+ twice + addq */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - (uint16_t)d2)); /* 0x0BFC2E */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - (uint16_t)d3)); /* 0x0BFC30 */
    wr16(m, a4 + 0x00A0u,                            /* 0x0BFC32 */
         (uint16_t)(rd16(m, a4 + 0x00A0u) + (uint16_t)d0));
    wr16(m, a4 + 0x00A4u,                            /* 0x0BFC36 */
         (uint16_t)(rd16(m, a4 + 0x00A4u) + (uint16_t)d1));
    push_long(m, r, 0x0BFC3Eu);                      /* 0x0BFC3A bsr 0x0BFA96 */
    r->d[0] = d0;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    Sub_BFA96(m, r, a4);
    r->a[7] += 4u;
    push_long(m, r, 0x0BFC42u);                      /* 0x0BFC3E bsr 0x0C019E */
    Ea_0C019E(m, r);
    push_long(m, r, 0x0BFC46u);                      /* 0x0BFC42 bsr 0x0C04A2 */
    Sub_C04A2(m, r, a4);
    r->a[7] += 4u;

    d0 = 0xFFu;                                      /* 0x0BFC46 moveq #$ff,d0 */
    goto restore;

ret_zero:
    d0 = 0u;                                         /* 0x0BFC4E moveq #0,d0 */
restore:
    r->d[0] = rd32(m, sp - 12u);                     /* 0x0BFC48 movem.l (a7)+ */
    r->a[0] = rd32(m, sp - 8u);
    r->a[3] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                               /* the rts pops the PC */
    return 0;
}
