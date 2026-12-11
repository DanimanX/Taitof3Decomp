/* ROM 0x04436E: spawn/appear state machine of a small effect object. With the
 * timer D1 (A4+0xC) above 0x10 it only scales the sprite through 0x00A6C2 /
 * 0x04B638 and stores the result at A4+0x88. Otherwise it arms state 0x443CA,
 * counts A4+0x68 up to 0x7F8, and once the A4+0x62 delay expires it trails
 * three copies of A4+8/0xC (0x00AFA4 + 0x03C830), moving on to state 0x4447C
 * which trails two more. Tail: jsr ([$7C,a4]) then 0x0445EA. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);

    r->a[0] = 0x00009F76u;                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E62 andi.w #$ff,d0 ; 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);

    r->a[0] = 0x00009EF6u;                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E52 andi.w #$ff,d0 ; 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                     /* 0x009E5C rts */
}

/* ROM 0x03C830: build one sprite record: frame via 0x03C61C, then the two
 * A1+0x14/0x18 offsets from the 0x3C59C table entry scaled by sin/cos of D5.
 * A zero A5-0x34EF kills the record (long 0xFFFFFFFF at (a1), a1 = 0). */
static int sub_3C830(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x03C834u);                        /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0)
        return -1;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(r->d[4] & 0x0003u); /* 0x03C834 andi.w #$3,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((r->d[4] & 0xFFFFu) << 4); /* 0x03C838 lsl.w #$4,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)((r->d[4] & 0xFFFFu) + rd16(m, r->a[5] - 0x5CF0u)); /* 0x03C83A add.w -$5cf0(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, 0x0003C59Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[4] * 2u); /* 0x03C83E move.w $fd5c(pc,d4.w*2),d4 */
    if (rd8(m, r->a[5] - 0x34EFu) == 0u) {             /* 0x03C844 tst.b -$34ef(a5) ; 0x03C848 beq.w $3c87a */
        wr32(m, r->a[1], 0xFFFFFFFFu);                 /* 0x03C87A move.l #$ffffffff,(a1) */
        r->a[1] = 0u;                                  /* 0x03C880 suba.l a1,a1 */
        r->a[7] += 4u;                                 /* 0x03C884 rts */
        return 0;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu); /* 0x03C84C move.b d5,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x03C84E move.b d0,d1 */
    push_long(m, r, 0x03C856u);                        /* 0x03C850 jsr $9e5e.l */
    sub_9E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)(uint16_t)r->d[4]); /* 0x03C856 muls.w d4,d0 */
    r->d[0] = r->d[0] << 6;                            /* 0x03C858 asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);       /* 0x03C85A swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x03C85C ext.l d0 */
    wr32(m, r->a[1] + 0x14u, r->d[0]);                 /* 0x03C85E move.l d0,$14(a1) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu); /* 0x03C862 move.b d1,d0 */
    push_long(m, r, 0x03C86Au);                        /* 0x03C864 jsr $9e4e.l */
    sub_9E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)(uint16_t)r->d[4]); /* 0x03C86A muls.w d4,d0 */
    r->d[0] = r->d[0] << 6;                            /* 0x03C86C asl.l #$6,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);       /* 0x03C86E swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x03C870 ext.l d0 */
    wr32(m, r->a[1] + 0x18u, r->d[0]);                 /* 0x03C872 move.l d0,$18(a1) */
    r->a[7] += 4u;                                     /* 0x03C878 rts (after tst.l a1) */
    return 0;
}

/* ROM 0x04447C: the second spawn state (A4+4 == 0x4447C). The captures enter
 * 0x04436E with A4+4 already past it, so this body is transcribed but no
 * capture reaches it yet (not counted). */
static int sub_4447C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x04447C subq.w #$1,$62(a4) ; 0x044480 bpl.b $444d4 */
    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);
    wr16(m, a4 + 0x62u, w);
    if ((int16_t)w >= 0)
        return 0;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x78u); /* 0x044482 move.b $78(a4),d5 */
    r->d[0] = rd32(m, a4 + 0x80u);                     /* 0x044486 movem.l $80(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x84u);
    r->d[0] = r->d[0] - 0x00000600u;                   /* 0x04448C subi.l #$600,d0 */
    r->d[4] = 0x00070002u;                             /* 0x044492 move.l #$70002,d4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) - 9u); /* 0x044498 subi.b #$9,d5 */
    r->a[0] = a4 + 0x08u;                              /* 0x04449C lea.l $8(a4),a0 */
    push_long(m, r, 0x0444A6u);                        /* 0x0444A0 jsr $3c830.l */
    if (sub_3C830(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x80u);                     /* 0x0444A6 movem.l $80(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x84u);
    r->d[0] = r->d[0] + 0x00000600u;                   /* 0x0444AC addi.l #$600,d0 */
    r->d[4] = 0x00070002u;                             /* 0x0444B2 move.l #$70002,d4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) + 0x12u); /* 0x0444B8 addi.b #$12,d5 */
    r->a[0] = a4 + 0x08u;                              /* 0x0444BC lea.l $8(a4),a0 */
    push_long(m, r, 0x0444C6u);                        /* 0x0444C0 jsr $3c830.l */
    if (sub_3C830(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x04u, 0x000443CAu);                  /* 0x0444C6 move.l #$443ca,$4(a4) */
    wr16(m, a4 + 0x62u, 0x0019u);                      /* 0x0444CE move.w #$19,$62(a4) */
    return 0;
}

/* ---- 0x0445EA tail, copied from the accepted gl_0445EA.c so that the two
 * extra limb dispatches (A4+0x94 / A4+0xC4) can use the Z==0 paths that the
 * accepted static helpers skip. ---- */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

/* 0x025676 (no capture reaches it yet, not counted) */
static int sGl_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                               /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                                     /* 0x02567A bra.w $25930 */
}

/* ROM 0x03A8EA: pick player target slot into A1. */
static int sGl_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint8_t active = rd8(m, a5 - 0x34EEu);
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 12u);
    B8(r->d[4], active);
    if ((active & 2u) == 0u) {
        r->a[1] = a5 - 0x34ECu;
    } else {
        r->a[1] = a5 - 0x33ECu;
        if (active & 1u) {
            push_long(m, r, r->d[1]);
            push_long(m, r, r->d[0]);
            r->d[2] = rd32(m, a5 - 0x34E4u);
            r->d[3] = rd32(m, a5 - 0x34E0u);
            push_long(m, r, 0x0003A912u);
            if (Gl_00B7B6(m, r) < 0) return -1;
            W16(r->d[4], r->d[1]);
            r->d[0] = rd32(m, r->a[7]);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[2] = rd32(m, a5 - 0x33E4u);
            r->d[3] = rd32(m, a5 - 0x33E0u);
            push_long(m, r, 0x0003A924u);
            if (Gl_00B7B6(m, r) < 0) return -1;
            if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
                W16(r->d[1], r->d[4]);
                r->a[1] = a5 - 0x34ECu;
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0464F4: limb 0x138 tick (airborne path). */
static int sGl_0464F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x174u) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x160u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x164u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x168u);
    wr32(m, a4 + 0x148u, r->d[0]); wr32(m, a4 + 0x14Cu, r->d[1]); wr32(m, a4 + 0x150u, r->d[2]);
    if (rd32(m, a4 + 0x150u) == 0u) return -1;
    r->a[0] = a4 + 0x16Cu;
    push_long(m, r, 0x00046614u);
    if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x13Au, w);
            if ((int16_t)w < 0) return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x140u) < 0) wr16(m, a4 + 0x140u, 1u);
    }
    r->a[0] = 0x000C144Au;
    r->d[3] = 0x0030u;
    if ((int16_t)rd16(m, a4 + 0x140u) >= 0 && boss_dec(m, a4 + 0x140u) >= 0) r->d[3] = 2u;
    r->d[5] = rd8(m, a4 + 0x142u) == 0u ? 0u : 1u;
    r->d[2] = rd32(m, a4 + 0x150u);
    r->d[0] = rd32(m, a4 + 0x148u); r->d[1] = rd32(m, a4 + 0x14Cu);
    push_long(m, r, 0x0004667Eu);
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x144u, (uint16_t)r->d[0]); wr16(m, a4 + 0x146u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x143u, (uint8_t)r->d[4]);
    W16(r->d[2], rd16(m, a4 + 0x13Au));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x16Cu;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x144u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
    r->d[5] = rd32(m, a4 + 0x148u); r->d[6] = rd32(m, a4 + 0x14Cu); r->d[7] = rd32(m, a4 + 0x150u);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + 0x143u));
    return Gl_030446(m, r);
}

/* ROM 0x0474E8: limb 0x1E0 tick (airborne path). */
static int sGl_0474E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x20Eu) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) - 0x2800u;
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x1F0u, r->d[0]); wr32(m, a4 + 0x1F4u, r->d[1]); wr32(m, a4 + 0x1F8u, r->d[2]);
    r->a[0] = a4 + 0x208u;
    push_long(m, r, 0x00047542u);
    if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x1E2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x1E2u, w);
            if ((int16_t)w < 0) return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x1E8u) < 0) wr16(m, a4 + 0x1E8u, 1u);
    }
    r->d[3] = 0x002Au;
    if ((int16_t)rd16(m, a4 + 0x1E8u) >= 0 && boss_dec(m, a4 + 0x1E8u) >= 0) r->d[3] = 2u;
    r->a[0] = 0x000C1400u;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1600u; r->d[1] = rd32(m, a4 + 0x1F4u) + 0x600u; r->d[2] = rd32(m, a4 + 0x1F8u) - 0x1800u;
    push_long(m, r, 0x00047598u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1400u; r->d[1] = rd32(m, a4 + 0x1F4u) + 0x400u; r->d[2] = rd32(m, a4 + 0x1F8u) - 0x1000u;
    push_long(m, r, 0x000475B6u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1200u; r->d[1] = rd32(m, a4 + 0x1F4u) + 0x200u; r->d[2] = rd32(m, a4 + 0x1F8u) - 0x0800u;
    push_long(m, r, 0x000475D4u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) + 0x2800u; r->d[1] = rd32(m, a4 + 0x1F4u); r->d[2] = rd32(m, a4 + 0x1F8u);
    r->a[0] = 0x000C13F2u;
    push_long(m, r, 0x000475ECu); if (Gl_029B14(m, r) < 0) return -1;
    wr8(m, a4 + 0x1EBu, (uint8_t)r->d[4]);
    W16(r->d[4], (uint16_t)(((uint16_t)r->d[4] & 0x00FFu) << 6));
    W16(r->d[0], (uint16_t)r->d[0] - rd16(m, 0x00035050u + 0x0Au + (uint32_t)(int16_t)(uint16_t)r->d[4]));
    wr16(m, a4 + 0x1ECu, (uint16_t)r->d[0]); wr16(m, a4 + 0x1EEu, (uint16_t)r->d[1]);
    W16(r->d[2], rd16(m, a4 + 0x1E2u));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x208u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1ECu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1EEu);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 4u);
    B8(r->d[4], rd8(m, a4 + 0x1EBu));
    r->d[5] = rd32(m, a4 + 0x1F0u); r->d[6] = rd32(m, a4 + 0x1F4u); r->d[7] = rd32(m, a4 + 0x1F8u);
    push_long(m, r, 0x00047630u);
    if (Gl_030446(m, r) < 0) return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047764: limb 0x210 tick (airborne path). */
static int sGl_047764(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x23Eu) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) + 0x2800u;
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x220u, r->d[0]); wr32(m, a4 + 0x224u, r->d[1]); wr32(m, a4 + 0x228u, r->d[2]);
    r->a[0] = a4 + 0x238u;
    push_long(m, r, 0x000477BEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x212u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x212u, w);
            if ((int16_t)w < 0) return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x218u) < 0) wr16(m, a4 + 0x218u, 1u);
    }
    r->d[3] = 0x002Au;
    if ((int16_t)rd16(m, a4 + 0x218u) >= 0 && boss_dec(m, a4 + 0x218u) >= 0) r->d[3] = 2u;
    r->a[0] = 0x000C1414u;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1600u; r->d[1] = rd32(m, a4 + 0x224u) + 0x600u; r->d[2] = rd32(m, a4 + 0x228u) - 0x1800u;
    push_long(m, r, 0x00047814u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1400u; r->d[1] = rd32(m, a4 + 0x224u) + 0x400u; r->d[2] = rd32(m, a4 + 0x228u) - 0x1000u;
    push_long(m, r, 0x00047832u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1200u; r->d[1] = rd32(m, a4 + 0x224u) + 0x200u; r->d[2] = rd32(m, a4 + 0x228u) - 0x0800u;
    push_long(m, r, 0x00047850u); if (Gl_029AB2(m, r) < 0) return -1;
    r->d[0] = rd32(m, a4 + 0x220u) - 0x2800u; r->d[1] = rd32(m, a4 + 0x224u); r->d[2] = rd32(m, a4 + 0x228u);
    r->a[0] = 0x000C1406u;
    push_long(m, r, 0x00047868u); if (Gl_029B14(m, r) < 0) return -1;
    wr8(m, a4 + 0x21Bu, (uint8_t)r->d[4]);
    W16(r->d[4], (uint16_t)(((uint16_t)r->d[4] & 0x00FFu) << 6));
    W16(r->d[0], (uint16_t)r->d[0] + rd16(m, 0x00035050u + 0x0Au + (uint32_t)(int16_t)(uint16_t)r->d[4]));
    wr16(m, a4 + 0x21Cu, (uint16_t)r->d[0]); wr16(m, a4 + 0x21Eu, (uint16_t)r->d[1]);
    W16(r->d[2], rd16(m, a4 + 0x212u));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x238u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x21Cu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x21Eu);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 4u);
    B8(r->d[4], rd8(m, a4 + 0x21Bu));
    r->d[5] = rd32(m, a4 + 0x220u); r->d[6] = rd32(m, a4 + 0x224u); r->d[7] = rd32(m, a4 + 0x228u);
    push_long(m, r, 0x000478ACu);
    if (Gl_030446(m, r) < 0) return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047A70: claw 0x90 tick (airborne path). */
static int sGl_047A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xB4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xB8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);
    wr32(m, a4 + 0x9Cu, r->d[0]); wr32(m, a4 + 0xA0u, r->d[1]); wr32(m, a4 + 0xA4u, r->d[2]);
    if (rd32(m, a4 + 0xA4u) == 0u) return -1;
    r->d[3] = 0x0030u;
    r->a[0] = 0x000C13DAu;
    r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x98u) >= 0 && boss_dec(m, a4 + 0x98u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0x9Cu) + 0x2000u;
    r->d[1] = rd32(m, a4 + 0xA0u);
    r->d[2] = rd32(m, a4 + 0xA4u);
    return Gl_029BD8(m, r);
}

/* ROM 0x047C96: claw 0xC0 tick (airborne path). */
static int sGl_047C96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xE4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]); wr32(m, a4 + 0xD0u, r->d[1]); wr32(m, a4 + 0xD4u, r->d[2]);
    if (rd32(m, a4 + 0xD4u) == 0u) return -1;
    r->d[3] = 0x0030u;
    r->a[0] = 0x000C13E6u;
    r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC8u) >= 0 && boss_dec(m, a4 + 0xC8u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0xCCu) - 0x2000u;
    r->d[1] = rd32(m, a4 + 0xD0u);
    r->d[2] = rd32(m, a4 + 0xD4u);
    return Gl_029BD8(m, r);
}

/* ROM 0x046B56 (right=0) / 0x047140 (right=1): shoulder limb tick (airborne path). */
static int sGl_shoulder_tick(const f3mem_t *m, f3regs_t *r, int right)
{
    uint32_t a4 = r->a[4];
    uint32_t base = right ? 0x1B0u : 0x180u;
    uint32_t pos = right ? 0x1C0u : 0x190u;
    uint32_t hit = right ? 0x1D8u : 0x1A8u;
    uint32_t flag = right ? 0x23Fu : 0x20Fu;
    uint32_t yoff = right ? 0x2D4u : 0x2D0u;
    int32_t xoff = right ? 0x4400 : -0x4400;
    uint16_t w;
    uint32_t d0, d1, d2;

    if (rd8(m, a4 + flag) != 0u) return -1;
    d0 = rd32(m, a4 + 8u) + (uint32_t)xoff;
    d1 = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + yoff);
    d2 = rd32(m, a4 + 0x10u) - 0x2000u;
    wr32(m, a4 + pos, d0);
    wr32(m, a4 + pos + 4u, d1);
    wr32(m, a4 + pos + 8u, d2);
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
    if ((int16_t)rd16(m, a4 + base + 2u) >= 0) {
        if (d2 == 0u) return -1;
        r->a[0] = a4 + hit;
        push_long(m, r, right ? 0x00047264u : 0x00046C7Au);
        if (Gl_0307F8(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            if (rd8(m, a4 + 0x6Fu) == 0u) {
                W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + base + 2u) - (uint16_t)r->d[0]);
                wr16(m, a4 + base + 2u, w);
                if ((int16_t)w < 0) return -1;
            }
            if ((int16_t)rd16(m, a4 + base + 8u) < 0)
                wr16(m, a4 + base + 8u, 1u);
        }
    }
    r->d[3] = rd32(m, a4 + pos + 8u) == 0u ? 0x002Au : 0x0030u;
    if ((int16_t)rd16(m, a4 + base + 8u) >= 0 && boss_dec(m, a4 + base + 8u) >= 0)
        r->d[3] = 2u;
    r->a[0] = right ? 0x000C1438u : 0x000C1432u;
    r->d[0] = rd32(m, a4 + pos);
    r->d[1] = rd32(m, a4 + pos + 4u);
    r->d[2] = rd32(m, a4 + pos + 8u);
    if (r->d[2] == 0u) return -1;
    push_long(m, r, right ? 0x000472BEu : 0x00046CD4u);
    if (Gl_029AB2(m, r) < 0) return -1;
    r->a[0] = right ? 0x000C1426u : 0x000C141Au;
    r->d[5] = rd8(m, a4 + base + 0x0Au) == 0u ? 0u : 1u;
    r->d[0] = rd32(m, a4 + pos);
    r->d[1] = rd32(m, a4 + pos + 4u);
    r->d[2] = rd32(m, a4 + pos + 8u) + 0x100u;
    push_long(m, r, right ? 0x000472EEu : 0x00046D04u);
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + base + 0x0Cu, (uint16_t)r->d[0]);
    wr16(m, a4 + base + 0x0Eu, (uint16_t)r->d[1]);
    wr8(m, a4 + base + 0x0Bu, (uint8_t)r->d[4]);
    W16(r->d[2], rd16(m, a4 + base + 2u));
    if ((int16_t)(uint16_t)r->d[2] < 0) {
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] = a4 + hit;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + base + 0x0Cu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + base + 0x0Eu);
    r->d[5] = rd32(m, a4 + pos);
    r->d[6] = rd32(m, a4 + pos + 4u);
    r->d[7] = rd32(m, a4 + pos + 8u);
    if (r->d[7] == 0u) return -1;
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + base + 0x0Bu));
    return Gl_030446(m, r);
}


/* ROM 0x047A70: the Z==0 path (the object sits exactly on the ground plane):
 * 0x047A88 sends every non-zero Z to the sprite tail at 0x047B30, and only the
 * zero-Z case runs the 0x047A90/0x047ADA hit tests. The tail at 0x047B30 picks
 * frame 0x2A (or 0x30) and hands off to 0x02DB44 when the Z is zero. Note the
 * accepted sGl_047A70 above only models the Z!=0 case, hence this copy. */
static int s2_47A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xB4u);   /* 0x047A70 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xB8u);   /* 0x047A76/0x047A7A */
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);   /* 0x047A7E */
    wr32(m, a4 + 0x9Cu, r->d[0]);                          /* 0x047A82 movem.l d0-d2,$9c(a4) */
    wr32(m, a4 + 0xA0u, r->d[1]);
    wr32(m, a4 + 0xA4u, r->d[2]);
    if (r->d[2] != 0u)                                     /* 0x047A88 tst.l $a4(a4) ; 0x047A8C bne.w $47b30 */
        goto common;
    if ((int16_t)rd16(m, a4 + 0x36u) < 0)                  /* 0x047A90 tst.w $36(a4) ; 0x047A94 bmi.w $47b30 */
        goto common;
    if ((int16_t)rd16(m, a4 + 0x92u) < 0)                  /* 0x047A98 tst.w $92(a4) ; 0x047A9C bmi.b $47ada */
        goto hand;

    /* 0x047A9E..0x047AD8: wide hit box against the body */
    r->d[2] = rd32(m, a4 + 0x9Cu);
    r->d[4] = rd32(m, a4 + 0xA0u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00002000u;
    r->d[5] += 0x00002000u;
    push_long(m, r, 0x047AC8u);                            /* 0x047AC2 jsr $25676.l */
    if (sGl_025676(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x047AC8 move.w d1,d0 ; 0x047ACA beq.b $47b30 */
    if ((uint16_t)r->d[0] == 0u)
        goto common;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x3FFFu); /* 0x047ACC andi.w #$3fff,d0 */
    w = (uint16_t)(rd16(m, a4 + 0x92u) - (uint16_t)r->d[0]); /* 0x047AD0 sub.w d0,$92(a4) */
    wr16(m, a4 + 0x92u, w);
    if ((w & 0x8000u) != 0u)
        return -1;                                         /* 0x047AD4 bmi.w $47b7e (0x047B7E path not translated) */
    goto tail_24;

hand:
    /* 0x047ADA..0x047B1C: small hit box against the hand */
    r->d[2] = rd32(m, a4 + 0x9Cu);
    r->d[4] = rd32(m, a4 + 0xA0u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00000800u;
    r->d[5] += 0x00002000u;
    push_long(m, r, 0x047B04u);                            /* 0x047AFE jsr $25676.l */
    if (sGl_025676(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x047B04 move.w d1,d0 ; 0x047B06 beq.b $47b30 */
    if ((uint16_t)r->d[0] == 0u)
        goto common;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x3FFFu); /* 0x047B08 andi.w #$3fff,d0 */
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]); /* 0x047B0C sub.w d0,$36(a4) */
    wr16(m, a4 + 0x36u, w);
    if ((w & 0x8000u) == 0u) {                             /* 0x047B10 bpl.b $47b18 */
        /* 0x047B12 move.w #$0,$36(a4) */
    } else {
        wr16(m, a4 + 0x36u, 0u);
    }
    if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                  /* 0x047B18 tst.w $3a(a4) ; 0x047B1C bpl.b $47b24 */
        wr16(m, a4 + 0x3Au, 1u);                           /* 0x047B1E move.w #$1,$3a(a4) */

tail_24:
    if ((int16_t)rd16(m, a4 + 0x98u) < 0)                  /* 0x047B24 tst.w $98(a4) ; 0x047B28 bpl.b $47b30 */
        wr16(m, a4 + 0x98u, 1u);                           /* 0x047B2A move.w #$1,$98(a4) */

common:
    r->d[3] = 0x0000002Au;                                 /* 0x047B30 moveq #$2a,d3 */
    if (rd32(m, a4 + 0xA4u) != 0u)                         /* 0x047B32 tst.l $a4(a4) ; 0x047B36 beq.b $47b3a */
        r->d[3] = 0x00000030u;                             /* 0x047B38 moveq #$30,d3 */
    r->a[0] = 0x000C13DAu;                                 /* 0x047B3A lea.l $c13da.l,a0 */
    if ((int16_t)rd16(m, a4 + 0x92u) < 0) {                /* 0x047B40 tst.w $92(a4) ; 0x047B44 bmi.b $47b58 */
        r->d[5] = 0x00000001u;                             /* 0x047B58 moveq #$1,d5 */
        if (rd16(m, a4 + 0x3Au) == 0u)                     /* 0x047B5A tst.w $3a(a4) ; 0x047B5E bne.b $47b62 */
            r->d[3] = 0x00000002u;                         /* 0x047B60 moveq #$2,d3 */
    } else {
        r->d[5] = 0u;                                      /* 0x047B46 moveq #$0,d5 */
        if ((int16_t)rd16(m, a4 + 0x98u) >= 0) {           /* 0x047B48 tst.w $98(a4) ; 0x047B4C bmi.b $47b62 */
            w = (uint16_t)(rd16(m, a4 + 0x98u) - 1u);      /* 0x047B4E subq.w #$1,$98(a4) */
            wr16(m, a4 + 0x98u, w);
            if ((w & 0x8000u) == 0u)                       /* 0x047B52 bmi.b $47b62 */
                r->d[3] = 0x00000002u;                     /* 0x047B54 moveq #$2,d3 */
        }
    }
    r->d[0] = rd32(m, a4 + 0x9Cu);                         /* 0x047B62 movem.l $9c(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0xA0u);
    r->d[0] += 0x00002000u;                                /* 0x047B68 addi.l #$2000,d0 */
    r->d[2] = rd32(m, a4 + 0xA4u);                         /* 0x047B6E move.l $a4(a4),d2 */
    if (r->d[2] == 0u)                                     /* 0x047B72 beq.l $2db44 */
        return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);                                /* 0x047B78 jmp $29bd8.l */
}

/* ROM 0x047C96: same as 0x047A70 for the mirrored hand (A4+0xCC..0xD4). */
static int s2_47C96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xE4u);   /* 0x047C96 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]);                          /* 0x047CA8 movem.l d0-d2,$cc(a4) */
    wr32(m, a4 + 0xD0u, r->d[1]);
    wr32(m, a4 + 0xD4u, r->d[2]);
    if (r->d[2] != 0u)                                     /* 0x047CAE tst.l $d4(a4) ; 0x047CB2 bne.w $47d56 */
        goto common;
    if ((int16_t)rd16(m, a4 + 0x36u) < 0)                  /* 0x047CB6 tst.w $36(a4) ; 0x047CBA bmi.w $47d56 */
        goto common;
    if ((int16_t)rd16(m, a4 + 0xC2u) < 0)                  /* 0x047CBE tst.w $c2(a4) ; 0x047CC2 bmi.b $47d00 */
        goto hand;

    r->d[2] = rd32(m, a4 + 0xCCu);                         /* 0x047CC4 */
    r->d[4] = rd32(m, a4 + 0xD0u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00002000u;
    r->d[5] += 0x00002000u;
    push_long(m, r, 0x047CEEu);                            /* 0x047CE8 jsr $25676.l */
    if (sGl_025676(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x047CEE move.w d1,d0 ; 0x047CF0 beq.b $47d56 */
    if ((uint16_t)r->d[0] == 0u)
        goto common;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x3FFFu); /* 0x047CF2 andi.w #$3fff,d0 */
    w = (uint16_t)(rd16(m, a4 + 0xC2u) - (uint16_t)r->d[0]); /* 0x047CF6 sub.w d0,$c2(a4) */
    wr16(m, a4 + 0xC2u, w);
    if ((w & 0x8000u) != 0u)
        return -1;                                         /* 0x047CFA bmi.w $47da4 (0x047DA4 path not translated) */
    goto tail_4a;

hand:
    r->d[2] = rd32(m, a4 + 0xCCu);                         /* 0x047D00 */
    r->d[4] = rd32(m, a4 + 0xD0u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00000800u;
    r->d[5] += 0x00002000u;
    push_long(m, r, 0x047D2Au);                            /* 0x047D24 jsr $25676.l */
    if (sGl_025676(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x047D2A move.w d1,d0 ; 0x047D2C beq.b $47d56 */
    if ((uint16_t)r->d[0] == 0u)
        goto common;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x3FFFu); /* 0x047D2E andi.w #$3fff,d0 */
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]); /* 0x047D32 sub.w d0,$36(a4) */
    wr16(m, a4 + 0x36u, w);
    if ((w & 0x8000u) == 0u) {
        /* 0x047D36 bpl.b $47d3e */
    } else {
        wr16(m, a4 + 0x36u, 0u);                           /* 0x047D38 move.w #$0,$36(a4) */
    }
    if ((int16_t)rd16(m, a4 + 0x3Au) < 0)                  /* 0x047D3E tst.w $3a(a4) ; 0x047D42 bpl.b $47d4a */
        wr16(m, a4 + 0x3Au, 1u);                           /* 0x047D44 move.w #$1,$3a(a4) */

tail_4a:
    if ((int16_t)rd16(m, a4 + 0xC8u) < 0)                  /* 0x047D4A tst.w $c8(a4) ; 0x047D4E bpl.b $47d56 */
        wr16(m, a4 + 0xC8u, 1u);                           /* 0x047D50 move.w #$1,$c8(a4) */

common:
    r->d[3] = 0x0000002Au;                                 /* 0x047D56 moveq #$2a,d3 */
    if (rd32(m, a4 + 0xD4u) != 0u)                         /* 0x047D58 tst.l $d4(a4) ; 0x047D5C beq.b $47d60 */
        r->d[3] = 0x00000030u;                             /* 0x047D5E moveq #$30,d3 */
    r->a[0] = 0x000C13E6u;                                 /* 0x047D60 lea.l $c13e6.l,a0 */
    if ((int16_t)rd16(m, a4 + 0xC2u) < 0) {                /* 0x047D66 tst.w $c2(a4) ; 0x047D6A bmi.b $47d7e */
        r->d[5] = 0x00000001u;                             /* 0x047D7E moveq #$1,d5 */
        if (rd16(m, a4 + 0x3Au) == 0u)                     /* 0x047D80 tst.w $3a(a4) ; 0x047D84 bne.b $47d88 */
            r->d[3] = 0x00000002u;                         /* 0x047D86 moveq #$2,d3 */
    } else {
        r->d[5] = 0u;                                      /* 0x047D6C moveq #$0,d5 */
        if ((int16_t)rd16(m, a4 + 0xC8u) >= 0) {           /* 0x047D6E tst.w $c8(a4) ; 0x047D72 bmi.b $47d88 */
            w = (uint16_t)(rd16(m, a4 + 0xC8u) - 1u);      /* 0x047D74 subq.w #$1,$c8(a4) */
            wr16(m, a4 + 0xC8u, w);
            if ((w & 0x8000u) == 0u)                       /* 0x047D78 bmi.b $47d88 */
                r->d[3] = 0x00000002u;                     /* 0x047D7A moveq #$2,d3 */
        }
    }
    r->d[0] = rd32(m, a4 + 0xCCu);                         /* 0x047D88 movem.l $cc(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0xD0u);
    r->d[0] -= 0x00002000u;                                /* 0x047D8E subi.l #$2000,d0 */
    r->d[2] = rd32(m, a4 + 0xD4u);                         /* 0x047D94 move.l $d4(a4),d2 */
    if (r->d[2] == 0u)                                     /* 0x047D98 beq.l $2db44 */
        return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);                                /* 0x047D9E jmp $29bd8.l */
}

static int dispatch_limb(const f3mem_t *m, f3regs_t *r, uint32_t pc)
{
    switch (pc) {
    case 0x04536Eu: return Gl_04536E(m, r);
    case 0x0453C2u: return Gl_0453C2(m, r);
    case 0x0453E0u: return Gl_0453E0(m, r);
    case 0x0454D0u: return Gl_0454D0(m, r);
    case 0x045524u: return Gl_045524(m, r);
    case 0x045542u: return Gl_045542(m, r);
    case 0x045632u: return Gl_045632(m, r);
    case 0x04567Cu: return Gl_04567C(m, r);
    case 0x04569Au: return Gl_04569A(m, r);
    case 0x04578Au: return Gl_04578A(m, r);
    case 0x0457D4u: return Gl_0457D4(m, r);
    case 0x0457F2u: return Gl_0457F2(m, r);
    case 0x04589Au: return Gl_04589A(m, r);
    case 0x045944u: return Gl_045944(m, r);
    case 0x045968u: return Gl_045968(m, r);
    case 0x045CF8u: return Gl_045CF8(m, r);
    case 0x046134u: return Gl_046134(m, r);
    case 0x046158u: return Gl_046158(m, r);
    case 0x0464F4u: return sGl_0464F4(m, r);
    case 0x046AE4u: return Gl_046AE4(m, r);
    case 0x046B56u: return sGl_shoulder_tick(m, r, 0);
    case 0x046F06u: return Gl_046F06(m, r);
    case 0x046F2Au: return Gl_046F2A(m, r);
    case 0x0470CEu: return Gl_0470CE(m, r);
    case 0x047140u: return sGl_shoulder_tick(m, r, 1);
    case 0x0474E8u: return sGl_0474E8(m, r);
    case 0x047764u: return sGl_047764(m, r);
    case 0x047A70u: return s2_47A70(m, r);
    case 0x047C96u: return s2_47C96(m, r);
    default: return -1;
    }
}

static int sub_445EA(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t limb_offsets[6] = { 0x0F0u, 0x138u, 0x180u, 0x1B0u, 0x1E0u, 0x210u };
    static const uint32_t return_pcs[6]   = { 0x0447EEu, 0x0447FAu, 0x044806u, 0x044812u, 0x04481Eu, 0x04482Au };
    static const uint16_t wing_flag[5]    = { 0x2C0u, 0x240u, 0x260u, 0x280u, 0x2A0u };
    static const uint16_t wing_fn[5]      = { 0x2C8u, 0x248u, 0x268u, 0x288u, 0x2A8u };
    static const uint32_t wing_ret[5]     = { 0x00044844u, 0x00044852u, 0x00044860u, 0x0004486Eu, 0x0004487Cu };
    uint32_t a4 = r->a[4];
    uint32_t height;

    if (rd32(m, a4 + 0x10u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) { /* 0x0445EA..0x0445F6 */
        /* 0x0445FA..0x0446A2 */
        push_long(m, r, 0x00044600u);                           /* 0x0445FA jsr $25632.l */
        if (Gl_025632(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;
            W16(r->d[0], dmg);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) return -1;                              /* 0x04460C bmi.w $4487e */
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }
        r->d[2] = rd32(m, a4 + 8u) - 0x1800u;
        r->d[3] = rd32(m, a4 + 8u) - 0x0800u;
        r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u;
        r->d[5] = rd32(m, a4 + 0x0Cu) - 0x2000u;
        push_long(m, r, 0x00044646u);                           /* 0x044640 jsr $25676.l */
        if (sGl_025676(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;
            W16(r->d[0], dmg);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) return -1;                              /* 0x044652 bmi.w $4487e */
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }
        r->d[2] = rd32(m, a4 + 8u) + 0x0800u;
        r->d[3] = rd32(m, a4 + 8u) + 0x1800u;
        r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u;
        r->d[5] = rd32(m, a4 + 0x0Cu) - 0x2000u;
        push_long(m, r, 0x0004468Cu);                           /* 0x044686 jsr $25676.l */
        if (sGl_025676(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)r->d[1] & 0x3FFFu;
            W16(r->d[0], dmg);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
            wr16(m, a4 + 0x36u, (uint16_t)hp);
            if (hp < 0) return -1;                              /* 0x044698 bmi.w $4487e */
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
        }
    }

    r->a[0] = a4 + 0x3Cu;                                       /* 0x0446A8 jsr $307f4.l */
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
            if (rd32(m, a4 + 0x10u) == 0u)
                damage >>= 2;
            W16(r->d[0], damage);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - damage);
            wr16(m, a4 + 0x36u, hp < 0x7BB ? 0x7BBu : (uint16_t)hp);
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    push_long(m, r, 0x000446EAu);                               /* 0x0446E4 jsr $3a8ea.l */
    if (sGl_03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x74u, r->a[1]);                               /* 0x0446EA */
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));  /* 0x0446EE */
    height = rd32(m, a4 + 0x10u);
    r->d[3] = height == 0u ? 0x2Au : 0x30u;                     /* 0x0446F2..0x0446FA */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0 && boss_dec(m, a4 + 0x3Au) >= 0)
        r->d[3] = 2u;                                           /* 0x044708 */

    if (height != 0u) {                                         /* 0x04470A tst.l $10(a4) ; beq.b $4474c */
        for (unsigned side = 0; side < 2u; ++side) {
            W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = side == 0u ? 0x000C13B6u : 0x000C13C2u;
            r->d[2] = height;
            push_long(m, r, side == 0u ? 0x0004472Cu : 0x00044748u);
            if (Gl_029BD8(m, r) < 0) return -1;
        }
    } else {
        if (rd8(m, a4 + 0x6Du) != 0u && (rd8(m, a4 + 0x61u) & 2u) != 0u) { /* 0x04474C..0x044758 */
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = 0x000C13CEu;
            push_long(m, r, 0x0004476Cu);
            if (Gl_02D904(m, r) < 0) return -1;
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = 0x000C13D4u;
            push_long(m, r, 0x0004477Eu);
            if (Gl_02D904(m, r) < 0) return -1;
        }
        for (unsigned side = 0; side < 2u; ++side) {
            W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = side == 0u ? 0x000C13B6u : 0x000C13C2u;
            push_long(m, r, side == 0u ? 0x0004479Au : 0x000447B6u);
            if (Gl_02DB44(m, r) < 0) return -1;
        }
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                     /* 0x0447B6 movem.w d0-d1, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);                     /* 0x0447BC move.w d4, $44(a4) */
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {                    /* 0x0447C0 */
        if (rd32(m, a4 + 0x10u) == 0u) {                        /* 0x0447C6 */
            push_long(m, r, 0x000447D2u);
            if (Gl_030738(m, r) < 0) return -1;
        } else {
            B8(r->d[4], rd8(m, a4 + 0x44u));                    /* 0x0447D4 */
            W16(r->d[2], 6u);                                   /* 0x0447D8 */
            push_long(m, r, 0x000447E2u);                       /* 0x0447DC */
            if (Gl_03058A(m, r) < 0) return -1;
        }
    }

    for (unsigned i = 0; i < 6u; ++i) {                         /* 0x0447E2..0x04482A */
        uint32_t limb = a4 + limb_offsets[i];
        if (rd16(m, limb) != 0u) {
            push_long(m, r, return_pcs[i]);
            if (dispatch_limb(m, r, rd32(m, limb + 4u)) < 0)
                return -1;
        }
    }
    push_long(m, r, 0x00044830u);                               /* 0x04482A */
    if (dispatch_limb(m, r, rd32(m, a4 + 0x94u)) < 0) return -1;
    push_long(m, r, 0x00044836u);                               /* 0x044830 */
    if (dispatch_limb(m, r, rd32(m, a4 + 0xC4u)) < 0) return -1;

    for (int i = 0; i < 5; ++i) {                               /* 0x044836..0x04487C */
        if (rd16(m, a4 + wing_flag[i]) != 0u) {
            push_long(m, r, wing_ret[i]);
            if (dispatch_limb(m, r, rd32(m, a4 + wing_fn[i])) < 0)
                return -1;
        }
    }

    r->a[7] += 4u;                                              /* 0x04487C rts */
    return 0;
}

int Gl_04436E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t base;
    uint32_t target;
    uint16_t w;

    r->d[0] = rd32(m, a4 + 0x08u);                     /* 0x04436E movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = 0u;                                      /* 0x044374 moveq #$0,d2 */
    r->d[3] = 0x00002800u;                             /* 0x044376 move.l #$2800,d3 */
    push_long(m, r, 0x044382u);                        /* 0x04437C jsr $a6c2.l */
    if (Gl_00A6C2(m, r) < 0)
        return -1;
    if ((int16_t)(uint16_t)r->d[1] <= 0x10)            /* 0x044382 cmpi.w #$10,d1 ; 0x044386 ble.b $443b6 */
        goto appear;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((r->d[1] & 0xFFFFu) << 2); /* 0x044388 lsl.w #$2,d1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x04438A move.w d1,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[2]); /* 0x04438C add.w d2,d2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[1]); /* 0x04438E add.w d2,d1 */
    if ((uint16_t)r->d[1] > 0x0200u) {                 /* 0x044390 cmpi.w #$200,d1 ; 0x044394 bls.b $4439c */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;   /* 0x044396 move.w #$200,d1 */
    } else if ((uint16_t)r->d[1] < 0x0180u) {          /* 0x04439C cmpi.w #$180,d1 ; 0x0443A0 bcc.b $443a6 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0180u;   /* 0x0443A2 move.w #$180,d1 */
    }
    push_long(m, r, 0x0443ACu);                        /* 0x0443A6 jsr $4b638.l */
    if (Gl_04B638(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x88u, r->d[0]);                      /* 0x0443AC movem.l d0-d1,$88(a4) */
    wr32(m, a4 + 0x8Cu, r->d[1]);
    goto tail;

appear:
    wr32(m, a4 + 0x04u, 0x000443CAu);                  /* 0x0443B6 move.l #$443ca,$4(a4) */
    wr32(m, a4 + 0x7Cu, 0x00044580u);                  /* 0x0443BE move.l #$44580,$7c(a4) */
    wr16(m, a4 + 0x62u, 0u);                           /* 0x0443C6 clr.w $62(a4) */
    /* 0x0443CA */
    w = (uint16_t)(rd16(m, a4 + 0x68u) + 1u);          /* 0x0443CA addq.w #$1,$68(a4) */
    wr16(m, a4 + 0x68u, w);
    if (w > 0x07F8u) {                                 /* 0x0443CE cmpi.w #$7f8,$68(a4) ; 0x0443D4 bls.b $443e4 */
        if (rd8(m, r->a[5] - 0x34EFu) != 0u)
            return -1;                                 /* 0x0443D6 tst.b -$34ef(a5) ; 0x0443DA bne.w $44896 */
        wr16(m, a4 + 0x68u, 0x07F8u);                  /* 0x0443DE move.w #$7f8,$68(a4) */
    }
    /* 0x0443E4 */
    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);          /* 0x0443E4 subq.w #$1,$62(a4) */
    wr16(m, a4 + 0x62u, w);
    if ((int16_t)w >= 0)                               /* 0x0443E8 bpl.w $444d4 */
        goto tail;

    r->d[0] = rd32(m, a4 + 0x08u);                     /* 0x0443EC movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu) - 0x00001500u;       /* 0x0443F2 subi.l #$1500,d1 */
    wr32(m, a4 + 0x80u, r->d[0]);                      /* 0x0443F8 movem.l d0-d1,$80(a4) */
    wr32(m, a4 + 0x84u, r->d[1]);
    base = rd32(m, a4 + 0x74u);                        /* 0x0443FE movem.l ([$74,a4],$8),d2-d3 */
    r->d[2] = rd32(m, base + 0x08u);
    r->d[3] = rd32(m, base + 0x0Cu);
    push_long(m, r, 0x04440Eu);                        /* 0x044408 jsr $afa4.l */
    if (Gl_00AFA4(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x78u, (uint8_t)r->d[0]);              /* 0x04440E move.b d0,$78(a4) */
    wr32(m, a4 + 0x04u, 0x0004447Cu);                  /* 0x044412 move.l #$4447c,$4(a4) */
    wr16(m, a4 + 0x62u, 6u);                           /* 0x04441A move.w #$6,$62(a4) */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x78u); /* 0x044420 move.b $78(a4),d5 */

    r->d[0] = rd32(m, a4 + 0x80u);                     /* 0x044424 movem.l $80(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x84u);
    r->d[4] = 0x00070001u;                             /* 0x04442A move.l #$70001,d4 */
    r->a[0] = a4 + 0x08u;                              /* 0x044430 lea.l $8(a4),a0 */
    push_long(m, r, 0x04443Au);                        /* 0x044434 jsr $3c830.l */
    if (sub_3C830(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x80u);                     /* 0x04443A movem.l $80(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x84u);
    r->d[0] = r->d[0] - 0x00000C00u;                   /* 0x044440 subi.l #$c00,d0 */
    r->d[4] = 0x00070001u;                             /* 0x044446 move.l #$70001,d4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) - 0x12u); /* 0x04444C subi.b #$12,d5 */
    r->a[0] = a4 + 0x08u;                              /* 0x044450 lea.l $8(a4),a0 */
    push_long(m, r, 0x04445Au);                        /* 0x044454 jsr $3c830.l */
    if (sub_3C830(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x80u);                     /* 0x04445A movem.l $80(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x84u);
    r->d[0] = r->d[0] + 0x00000C00u;                   /* 0x044460 addi.l #$c00,d0 */
    r->d[4] = 0x00070001u;                             /* 0x044466 move.l #$70001,d4 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)((r->d[5] & 0xFFu) + 0x24u); /* 0x04446C addi.b #$24,d5 */
    r->a[0] = a4 + 0x08u;                              /* 0x044470 lea.l $8(a4),a0 */
    push_long(m, r, 0x04447Au);                        /* 0x044474 jsr $3c830.l */
    if (sub_3C830(m, r) < 0)
        return -1;
    goto tail;

tail:
    /* 0x0444D4 jsr ([$7c,a4]) ; 0x0444DA bra.w $445ea */
    target = rd32(m, a4 + 0x7Cu);
    if (target == 0x00044560u) {                       /* the captured frames keep 0x044560 armed */
        push_long(m, r, 0x0444DAu);
        if (Gl_044560(m, r) < 0)
            return -1;
    } else if (target == 0x00044580u) {
        push_long(m, r, 0x0444DAu);
        if (Gl_044580(m, r) < 0)
            return -1;
    } else {
        return -1;                                     /* other A4+0x7C targets (no capture reaches them yet, not counted) */
    }
    return sub_445EA(m, r);                            /* 0x0445EA tail */
}
