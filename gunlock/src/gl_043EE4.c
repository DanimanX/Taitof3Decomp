/* ROM 0x043EE4: stage-3 boss twin angled spread fire, then 0x043E50/0x04418A/0x044304 boss tick. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

/* ROM 0x009E4E: D0 = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    r->a[0] = 0x00009EF6u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

/* ROM 0x009E5E: D0 = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);
    r->a[0] = 0x00009F76u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint32_t)idx * 2u);
    r->a[7] += 4u;
}

/* ROM 0x03C830: spawn one 0x24-byte effect sprite at (D0,D1) around A0 with angle D5.b. */
static int sGl_03C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, d4;

    push_long(m, r, 0x0003C834u);
    if (Gl_03C61C(m, r) < 0)
        return -1;
    a1 = r->a[1];
    d4 = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] & 3u));
    W16(d4, (uint16_t)((uint16_t)d4 << 4));
    W16(d4, (uint16_t)((uint16_t)d4 + rd16(m, a5 - 0x5CF0u)));
    d4 = set_word(d4, rd16(m, 0x0003C59Cu + (uint32_t)(int16_t)(uint16_t)d4 * 2u));
    if (rd8(m, a5 - 0x34EFu) == 0u) {
        /* 0x03C87A (no capture reaches it yet, not counted) */
        wr32(m, a1, 0xFFFFFFFFu);
        r->a[1] = 0u;
        r->d[4] = d4;
        r->a[7] += 4u;
        return 0;
    }
    B8(r->d[0], (uint8_t)r->d[5]);
    B8(r->d[1], (uint8_t)r->d[0]);
    push_long(m, r, 0x0003C856u);
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)(uint16_t)d4);
    r->d[0] <<= 6;
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)((r->d[0] >> 16) & 0xFFFFu);
    wr32(m, a1 + 0x14u, r->d[0]);
    B8(r->d[0], (uint8_t)r->d[1]);
    push_long(m, r, 0x0003C86Au);
    sGl_009E4E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)(uint16_t)d4);
    r->d[0] <<= 6;
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)((r->d[0] >> 16) & 0xFFFFu);
    wr32(m, a1 + 0x18u, r->d[0]);
    r->d[4] = d4;
    r->a[1] = a1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x025676: push continuation and tail-call 0x025930 after 0x0256AA. */
static int sGl_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);
}

/* ROM 0x049E5C: clear (A3) flag, set 1(A3) = D0.b and clear 2(A3). */
static void sGl_049E5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    wr8(m, a3, 0u);                                      /* 0x049E5C sf.b (a3) */
    wr8(m, a3 + 1u, (uint8_t)r->d[0]);                   /* 0x049E5E move.b d0,$1(a3) */
    wr16(m, a3 + 2u, 0u);                                /* 0x049E62 clr.w $2(a3) */
    r->a[7] += 4u;                                       /* 0x049E66 rts */
}

/* ROM 0x049E78: draw boss thruster/flare sprite sequence at A3. */
static int sGl_049E78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint8_t cnt;

    r->d[7] = 2u;                                        /* 0x049E78 moveq #$2,d7 */
    if ((int8_t)rd8(m, a3 + 1u) < 0) {                   /* 0x049E88 tst.b $1(a3) ; 0x049E8C bmi */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 - 0x34EFu) == 0u || rd8(m, a5 - 0x5CE4u) != 0u) {
        wr16(m, a3 + 1u, 0xFFFFu);                       /* 0x049E80 move.w #$ffff,$1(a3) */
        r->a[7] += 4u;
        return 0;
    }
    cnt = (uint8_t)(rd8(m, a3 + 1u) - 1u);               /* 0x049E9A subq.b #$1,$1(a3) */
    wr8(m, a3 + 1u, cnt);
    if ((int8_t)cnt < 0) {                               /* 0x049E9E bmi */
        r->a[7] += 4u;
        return 0;
    }
    r->d[3] = 0x0000000Cu;                               /* 0x049EA0 moveq #$c,d3 */
    {
        uint16_t d5w = cnt;                              /* 0x049EA2..049EA4 */
        if (d5w > 0x11u)                                 /* 0x049EA8..049EB2 */
            d5w = (uint16_t)((d5w & 1u) + 0x12u);
        d5w = rd16(m, 0x00049F26u + (uint32_t)d5w * 2u); /* 0x049EB6 move.w $6e(pc,d5.w*2),d5 */
        r->d[5] = set_word(r->d[5], d5w);
    }
    r->a[0] = rd32(m, 0x00049F1Au + (uint32_t)(int16_t)r->d[7] * 4u); /* 0x049EBC */
    {
        uint16_t w = (uint16_t)(rd16(m, a3 + 2u) + 1u);  /* 0x049EC2 addq.w #$1,$2(a3) */
        if (w >= 0x000Au)                                /* 0x049EC6 cmpi.w #$a ; 0x049ECC bcs */
            w = 0u;                                      /* 0x049ECE clr.w $2(a3) */
        wr16(m, a3 + 2u, w);
    }
    if (rd8(m, a3) == 0u) {                              /* 0x049ED2 tst.b (a3) ; 0x049ED4 bne */
        push_long(m, r, r->d[1]);                        /* 0x049ED6 movem.l d0-d1,-(a7) */
        push_long(m, r, r->d[0]);
        push_long(m, r, 0x00049EE0u);                    /* 0x049EDA jsr $2d184.l */
        if (Gl_02D184(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, r->a[7]);                      /* 0x049EE0 movem.l (a7)+,d0-d1 */
        r->a[7] += 4u;
        r->d[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[3] = 0x0000000Cu;                           /* 0x049EE4 moveq #$c,d3 */
        r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a3 + 2u) >> 1)); /* 0x049EE6..049EEA */
        r->a[0] = 0x000C0BF6u;                           /* 0x049EEC lea.l $c0bf6.l,a0 */
        return Gl_02D184(m, r);                          /* 0x049EF2 jmp $2d184.l */
    }
    push_long(m, r, r->d[1]);                            /* 0x049EF8 */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x00049F02u);
    if (Gl_02DD84(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = 0x0000000Cu;
    r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a3 + 2u) >> 1));
    r->a[0] = 0x000C0BF6u;
    return Gl_02DD84(m, r);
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
            if (Gl_00B7B6(m, r) < 0)
                return -1;
            W16(r->d[4], r->d[1]);
            r->d[0] = rd32(m, r->a[7]);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[2] = rd32(m, a5 - 0x33E4u);
            r->d[3] = rd32(m, a5 - 0x33E0u);
            push_long(m, r, 0x0003A924u);
            if (Gl_00B7B6(m, r) < 0)
                return -1;
            if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
                W16(r->d[1], r->d[4]);
                r->a[1] = a5 - 0x34ECu;
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0464F4: boss center-pod limb update. */
static int sGl_0464F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    uint32_t z;
    if (rd8(m, a4 + 0x174u) != 0u)
        return -1;
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x160u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x164u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x168u);
    wr32(m, a4 + 0x148u, r->d[0]);
    wr32(m, a4 + 0x14Cu, r->d[1]);
    wr32(m, a4 + 0x150u, r->d[2]);
    z = r->d[2];
    if (z == 0u && (int16_t)rd16(m, a4 + 0x13Au) >= 0) {
        /* 0x046514..0x04660E (no capture reaches Z==0 center-pod hitboxes yet, not counted) */
        return -1;
    }
    r->a[0] = a4 + 0x16Cu;
    push_long(m, r, 0x00046614u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x13Au, w);
            if ((int16_t)w < 0)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x140u) < 0)
            wr16(m, a4 + 0x140u, 1u);
    }
    r->a[0] = 0x000C144Au;
    r->d[3] = z == 0u ? 0x002Au : 0x0030u;
    if ((int16_t)rd16(m, a4 + 0x140u) >= 0 && boss_dec(m, a4 + 0x140u) >= 0)
        r->d[3] = 2u;
    r->d[5] = rd8(m, a4 + 0x142u) == 0u ? 0u : 1u;
    r->d[2] = z;
    r->d[0] = rd32(m, a4 + 0x148u);
    r->d[1] = rd32(m, a4 + 0x14Cu);
    if (z == 0u) {
        push_long(m, r, 0x0004667Eu);
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x0004667Eu);
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }
    wr16(m, a4 + 0x144u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x146u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x143u, (uint8_t)r->d[4]);
    W16(r->d[2], rd16(m, a4 + 0x13Au));
    if ((int16_t)(uint16_t)r->d[2] < 0) {
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] = a4 + 0x16Cu;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x144u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
    r->d[5] = rd32(m, a4 + 0x148u);
    r->d[6] = rd32(m, a4 + 0x14Cu);
    r->d[7] = rd32(m, a4 + 0x150u);
    if (r->d[7] == 0u)
        return Gl_0306E6(m, r);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + 0x143u));
    return Gl_030446(m, r);
}

/* ROM 0x0474E8: boss left-arm limb update. */
static int sGl_0474E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x20Eu) != 0u)
        return -1;
    r->d[0] = rd32(m, a4 + 0x08u) - 0x2800u;
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x1F0u, r->d[0]);
    wr32(m, a4 + 0x1F4u, r->d[1]);
    wr32(m, a4 + 0x1F8u, r->d[2]);
    r->a[0] = a4 + 0x208u;
    push_long(m, r, 0x00047542u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x1E2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x1E2u, w);
            if ((int16_t)w < 0)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x1E8u) < 0)
            wr16(m, a4 + 0x1E8u, 1u);
    }
    r->d[3] = 0x002Au;
    if ((int16_t)rd16(m, a4 + 0x1E8u) >= 0 && boss_dec(m, a4 + 0x1E8u) >= 0)
        r->d[3] = 2u;
    r->a[0] = 0x000C1400u;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1600u;
    r->d[1] = rd32(m, a4 + 0x1F4u) + 0x600u;
    r->d[2] = rd32(m, a4 + 0x1F8u) - 0x1800u;
    push_long(m, r, 0x00047598u);
    if (Gl_029AB2(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1400u;
    r->d[1] = rd32(m, a4 + 0x1F4u) + 0x400u;
    r->d[2] = rd32(m, a4 + 0x1F8u) - 0x1000u;
    push_long(m, r, 0x000475B6u);
    if (Gl_029AB2(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) - 0x1200u;
    r->d[1] = rd32(m, a4 + 0x1F4u) + 0x200u;
    r->d[2] = rd32(m, a4 + 0x1F8u) - 0x0800u;
    push_long(m, r, 0x000475D4u);
    if (Gl_029AB2(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x1F0u) + 0x2800u;
    r->d[1] = rd32(m, a4 + 0x1F4u);
    r->d[2] = rd32(m, a4 + 0x1F8u);
    r->a[0] = 0x000C13F2u;
    push_long(m, r, 0x000475ECu);
    if (Gl_029B14(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x1EBu, (uint8_t)r->d[4]);
    W16(r->d[4], (uint16_t)(((uint16_t)r->d[4] & 0x00FFu) << 6));
    W16(r->d[0], (uint16_t)r->d[0] - rd16(m, 0x00035050u + 0x0Au + (uint32_t)(int16_t)(uint16_t)r->d[4]));
    wr16(m, a4 + 0x1ECu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x1EEu, (uint16_t)r->d[1]);
    W16(r->d[2], rd16(m, a4 + 0x1E2u));
    if ((int16_t)(uint16_t)r->d[2] < 0) {
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] = a4 + 0x208u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1ECu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1EEu);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 4u);
    B8(r->d[4], rd8(m, a4 + 0x1EBu));
    r->d[5] = rd32(m, a4 + 0x1F0u);
    r->d[6] = rd32(m, a4 + 0x1F4u);
    r->d[7] = rd32(m, a4 + 0x1F8u);
    push_long(m, r, 0x00047630u);
    if (Gl_030446(m, r) < 0)
        return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047764: boss right-arm limb update. */
static int sGl_047764(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x23Eu) != 0u)
        return -1;
    r->d[0] = rd32(m, a4 + 0x08u) + 0x2800u;
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x220u, r->d[0]);
    wr32(m, a4 + 0x224u, r->d[1]);
    wr32(m, a4 + 0x228u, r->d[2]);
    r->a[0] = a4 + 0x238u;
    push_long(m, r, 0x000477BEu);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x212u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x212u, w);
            if ((int16_t)w < 0)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x218u) < 0)
            wr16(m, a4 + 0x218u, 1u);
    }
    r->d[3] = 0x002Au;
    if ((int16_t)rd16(m, a4 + 0x218u) >= 0 && boss_dec(m, a4 + 0x218u) >= 0)
        r->d[3] = 2u;
    r->a[0] = 0x000C1414u;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1600u;
    r->d[1] = rd32(m, a4 + 0x224u) + 0x600u;
    r->d[2] = rd32(m, a4 + 0x228u) - 0x1800u;
    push_long(m, r, 0x00047814u);
    if (Gl_029AB2(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1400u;
    r->d[1] = rd32(m, a4 + 0x224u) + 0x400u;
    r->d[2] = rd32(m, a4 + 0x228u) - 0x1000u;
    push_long(m, r, 0x00047832u);
    if (Gl_029AB2(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x220u) + 0x1200u;
    r->d[1] = rd32(m, a4 + 0x224u) + 0x200u;
    r->d[2] = rd32(m, a4 + 0x228u) - 0x0800u;
    push_long(m, r, 0x00047850u);
    if (Gl_029AB2(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, a4 + 0x220u) - 0x2800u;
    r->d[1] = rd32(m, a4 + 0x224u);
    r->d[2] = rd32(m, a4 + 0x228u);
    r->a[0] = 0x000C1406u;
    push_long(m, r, 0x00047868u);
    if (Gl_029B14(m, r) < 0)
        return -1;
    wr8(m, a4 + 0x21Bu, (uint8_t)r->d[4]);
    W16(r->d[4], (uint16_t)(((uint16_t)r->d[4] & 0x00FFu) << 6));
    W16(r->d[0], (uint16_t)r->d[0] + rd16(m, 0x00035050u + 0x0Au + (uint32_t)(int16_t)(uint16_t)r->d[4]));
    wr16(m, a4 + 0x21Cu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x21Eu, (uint16_t)r->d[1]);
    W16(r->d[2], rd16(m, a4 + 0x212u));
    if ((int16_t)(uint16_t)r->d[2] < 0) {
        r->a[7] += 4u;
        return 0;
    }
    r->a[0] = a4 + 0x238u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x21Cu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x21Eu);
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 4u);
    B8(r->d[4], rd8(m, a4 + 0x21Bu));
    r->d[5] = rd32(m, a4 + 0x220u);
    r->d[6] = rd32(m, a4 + 0x224u);
    r->d[7] = rd32(m, a4 + 0x228u);
    push_long(m, r, 0x000478ACu);
    if (Gl_030446(m, r) < 0)
        return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047A70: boss thruster left update. */
static int sGl_047A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t z;
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xB4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xB8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);
    wr32(m, a4 + 0x9Cu, r->d[0]);
    wr32(m, a4 + 0xA0u, r->d[1]);
    wr32(m, a4 + 0xA4u, r->d[2]);
    z = r->d[2];
    if (z == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x2000u;
            r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047AC8u);
            if (sGl_025676(m, r) < 0)
                return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
                uint16_t w = (uint16_t)(rd16(m, a4 + 0x92u) - dmg);
                W16(r->d[0], dmg);
                wr16(m, a4 + 0x92u, w);
                if ((int16_t)w < 0)
                    return -1;
                if ((int16_t)rd16(m, a4 + 0x98u) < 0)
                    wr16(m, a4 + 0x98u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x0800u;
            r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047B04u);
            if (sGl_025676(m, r) < 0)
                return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
                int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
                W16(r->d[0], dmg);
                wr16(m, a4 + 0x36u, hp < 0 ? 0u : (uint16_t)hp);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
                    wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0x98u) < 0)
                    wr16(m, a4 + 0x98u, 1u);
            }
        }
    }
    r->d[3] = z == 0u ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13DAu;
    if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
        r->d[5] = 0u;
        if ((int16_t)rd16(m, a4 + 0x98u) >= 0 && boss_dec(m, a4 + 0x98u) >= 0)
            r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u)
            r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0x9Cu) + 0x2000u;
    r->d[1] = rd32(m, a4 + 0xA0u);
    r->d[2] = rd32(m, a4 + 0xA4u);
    if (r->d[2] == 0u)
        return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

/* ROM 0x047C96: boss thruster right update. */
static int sGl_047C96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t z;
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xE4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]);
    wr32(m, a4 + 0xD0u, r->d[1]);
    wr32(m, a4 + 0xD4u, r->d[2]);
    z = r->d[2];
    if (z == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x2000u;
            r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047CEEu);
            if (sGl_025676(m, r) < 0)
                return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
                uint16_t w = (uint16_t)(rd16(m, a4 + 0xC2u) - dmg);
                W16(r->d[0], dmg);
                wr16(m, a4 + 0xC2u, w);
                if ((int16_t)w < 0)
                    return -1;
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0)
                    wr16(m, a4 + 0xC8u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x0800u;
            r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047D2Au);
            if (sGl_025676(m, r) < 0)
                return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
                int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - dmg);
                W16(r->d[0], dmg);
                wr16(m, a4 + 0x36u, hp < 0 ? 0u : (uint16_t)hp);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
                    wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0)
                    wr16(m, a4 + 0xC8u, 1u);
            }
        }
    }
    r->d[3] = z == 0u ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13E6u;
    if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
        r->d[5] = 0u;
        if ((int16_t)rd16(m, a4 + 0xC8u) >= 0 && boss_dec(m, a4 + 0xC8u) >= 0)
            r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u)
            r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0xCCu) - 0x2000u;
    r->d[1] = rd32(m, a4 + 0xD0u);
    r->d[2] = rd32(m, a4 + 0xD4u);
    if (r->d[2] == 0u)
        return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

/* ROM 0x044304..0x044860: shared boss tick tail. */
static int boss_finish(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    uint32_t height;
    uint32_t move_cb;

    wr16(m, a4 + 0x068u, (uint16_t)(rd16(m, a4 + 0x068u) + 1u));    /* 0x044304 addq.w #1,$68(a4) */
    push_long(m, r, 0x0004430Cu);                                    /* 0x044308 jsr $444de(pc) */
    if (Gl_0444DE(m, r) < 0)
        return -1;
    w = (uint16_t)r->d[0] & 0x00C0u;                                 /* 0x04430C andi.w #$c0,d0 */
    W16(r->d[0], w);
    if (w != 0u) {
        w = (uint16_t)((w >> 6) - 1u);
        W16(r->d[0], w);
        r->a[0] = 0x00044326u;
        wr32(m, a4 + 4u, rd32(m, r->a[0] + (uint32_t)(int16_t)w * 4u));
    }

    move_cb = rd32(m, a4 + 0x7Cu);                                   /* 0x0444D4 jsr ([$7c,a4]) */
    if (move_cb == 0x00044580u) {
        push_long(m, r, 0x000444DAu);
        if (Gl_044580(m, r) < 0)
            return -1;
    } else {
        return -1;
    }

    if (rd32(m, a4 + 0x10u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        push_long(m, r, 0x00044600u);                                /* 0x0445FA jsr $25632.l */
        if (Gl_025632(m, r) < 0)
            return -1;
        W16(r->d[0], (uint16_t)r->d[1]);                             /* 0x044600 move.w d1,d0 */
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - dmg);
            W16(r->d[0], dmg);
            wr16(m, a4 + 0x36u, hp);
            if ((int16_t)hp < 0)
                return -1;
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
                wr16(m, a4 + 0x3Au, 1u);
        }

        r->d[2] = rd32(m, a4 + 8u) - 0x1800u;                        /* 0x04461C..0x04463A */
        r->d[3] = rd32(m, a4 + 8u) - 0x0800u;
        r->d[4] = rd32(m, a4 + 12u) - 0x4800u;
        r->d[5] = rd32(m, a4 + 12u) - 0x2000u;
        push_long(m, r, 0x00044646u);                                /* 0x044640 jsr $25676.l */
        if (sGl_025676(m, r) < 0)
            return -1;
        W16(r->d[0], (uint16_t)r->d[1]);
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - dmg);
            W16(r->d[0], dmg);
            wr16(m, a4 + 0x36u, hp);
            if ((int16_t)hp < 0)
                return -1;
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
                wr16(m, a4 + 0x3Au, 1u);
        }

        r->d[2] = rd32(m, a4 + 8u) + 0x0800u;                        /* 0x044662..0x044680 */
        r->d[3] = rd32(m, a4 + 8u) + 0x1800u;
        r->d[4] = rd32(m, a4 + 12u) - 0x4800u;
        r->d[5] = rd32(m, a4 + 12u) - 0x2000u;
        push_long(m, r, 0x0004468Cu);                                /* 0x044686 jsr $25676.l */
        if (sGl_025676(m, r) < 0)
            return -1;
        W16(r->d[0], (uint16_t)r->d[1]);
        if ((uint16_t)r->d[1] != 0u) {
            uint16_t dmg = (uint16_t)(r->d[0] & 0x3FFFu);
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - dmg);
            W16(r->d[0], dmg);
            wr16(m, a4 + 0x36u, hp);
            if ((int16_t)hp < 0)
                return -1;
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
                wr16(m, a4 + 0x3Au, 1u);
        }
    }

    r->a[0] = a4 + 0x3Cu;                                            /* 0x0446A8 jsr $307f4.l */
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                                   /* 0x0446AE beq.b $446e4 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {
            uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
            if (rd32(m, a4 + 0x10u) == 0u)
                damage >>= 2;                                        /* 0x0446C4 lsr.w #$2,d0 */
            W16(r->d[0], damage);
            int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - damage);
            wr16(m, a4 + 0x36u, hp < 0x7BB ? 0x7BBu : (uint16_t)hp);
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    push_long(m, r, 0x000446EAu);                                    /* 0x0446E4 jsr $3a8ea.l */
    if (sGl_03A8EA(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x74u, r->a[1]);
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));
    height = rd32(m, a4 + 0x10u);
    r->d[3] = height == 0u ? 0x2Au : 0x30u;
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0 && boss_dec(m, a4 + 0x3Au) >= 0)
        r->d[3] = 2u;

    if (height != 0u) {                                              /* 0x04470A tst.l $10(a4) ; 0x04470E beq $4474c */
        for (unsigned side = 0; side < 2u; ++side) {
            W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = side == 0u ? 0x0C13B6u : 0x0C13C2u;
            r->d[2] = height;
            push_long(m, r, side == 0u ? 0x04472Cu : 0x044748u);
            if (Gl_029BD8(m, r) < 0)
                return -1;
        }
    } else {
        if (rd8(m, a4 + 0x6Du) != 0u && (rd8(m, a4 + 0x61u) & 2u) != 0u) { /* 0x04474C..0x044758 */
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = 0x000C13CEu;
            push_long(m, r, 0x0004476Cu);
            if (Gl_02D904(m, r) < 0)
                return -1;
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = 0x000C13D4u;
            push_long(m, r, 0x0004477Eu);
            if (Gl_02D904(m, r) < 0)
                return -1;
        }
        for (unsigned side = 0; side < 2u; ++side) {
            W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
            r->d[0] = rd32(m, a4 + 8u);
            r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = side == 0u ? 0x0C13B6u : 0x0C13C2u;
            push_long(m, r, side == 0u ? 0x04479Au : 0x0447B6u);
            if (Gl_02DB44(m, r) < 0)
                return -1;
        }
    }

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if (height == 0u) {
            push_long(m, r, 0x000447E2u);                            /* 0x0447CC jsr $30738.l */
            if (Gl_030738(m, r) < 0)
                return -1;
        } else {
            B8(r->d[4], rd8(m, a4 + 0x44u));
            W16(r->d[2], 6u);
            push_long(m, r, 0x000447E2u);
            if (Gl_03058A(m, r) < 0)
                return -1;
        }
    }

    if (rd16(m, a4 + 0x0F0u) != 0u) { push_long(m, r, 0x000447EEu); if (Gl_045CF8(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x138u) != 0u) { push_long(m, r, 0x000447FAu); if (sGl_0464F4(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x180u) != 0u) { push_long(m, r, 0x00044806u); if (Gl_046AE4(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x1B0u) != 0u) { push_long(m, r, 0x00044812u); if (Gl_0470CE(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x1E0u) != 0u) { push_long(m, r, 0x0004481Eu); if (sGl_0474E8(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x210u) != 0u) { push_long(m, r, 0x0004482Au); if (sGl_047764(m, r) < 0) return -1; }
    push_long(m, r, 0x00044830u);
    if (sGl_047A70(m, r) < 0)
        return -1;
    push_long(m, r, 0x00044836u);
    if (sGl_047C96(m, r) < 0)
        return -1;

    if (rd16(m, a4 + 0x2C0u) != 0u) {
        uint32_t pc = rd32(m, a4 + 0x2C8u);
        push_long(m, r, 0x00044844u);
        if (pc == 0x00045072u) {
            if (Gl_045072(m, r) < 0)
                return -1;
        } else if (pc == 0x0004508Cu) {
            if (rd8(m, a4 + 0x6Du) != 0u)
                return -1;
            wr32(m, a4 + 0x2C8u, 0x000450A2u);
            wr16(m, a4 + 0x2C2u, 0u);
            wr16(m, a4 + 0x2C4u, 0u);
            if (Gl_0450A2(m, r) < 0)
                return -1;
        } else if (pc == 0x000450A2u) {
            if (Gl_0450A2(m, r) < 0)
                return -1;
        } else {
            return -1;
        }
    }
    if (rd16(m, a4 + 0x240u) | rd16(m, a4 + 0x260u) | rd16(m, a4 + 0x280u) | rd16(m, a4 + 0x2A0u))
        return -1;
    r->a[7] += 4u;
    return 0;
}

int Gl_043EE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d6 = 0x00003500u;
    uint32_t d7 = 0x00001F00u;
    uint16_t d0w;

    wr16(m, a4 + 0x78u, 0x90F0u);                        /* 0x043EE4 move.w #$90f0,$78(a4) */
    r->d[6] = d6;                                        /* 0x043EEA move.l #$3500,d6 */
    r->d[7] = d7;                                        /* 0x043EF0 move.l #$1f00,d7 */

    r->d[0] = rd32(m, a4 + 8u) - d6;                     /* 0x043EF6..043EFC */
    r->d[1] = rd32(m, a4 + 12u) - d7;                    /* 0x043EFE sub.l d7,d1 */
    r->d[4] = 0x00070001u;                               /* 0x043F00 move.l #$70001,d4 */
    r->d[5] = rd8(m, a4 + 0x78u);                        /* 0x043F06..043F08 */
    if ((rd8(m, a4 + 0x6Eu) & 0x04u) == 0u)              /* 0x043F0C btst.b #$2,$6e(a4) ; 0x043F12 bne */
        B8(r->d[5], (uint8_t)r->d[5] - 8u);              /* 0x043F14 subi.b #$8,d5 */
    r->a[0] = a4 + 8u;                                   /* 0x043F18 lea.l $8(a4),a0 */
    push_long(m, r, d6);                                 /* 0x043F1C move.l d6,-(a7) */
    push_long(m, r, 0x00043F24u);                        /* 0x043F1E jsr $3c830.l */
    if (sGl_03C830(m, r) < 0)
        return -1;
    d6 = rd32(m, r->a[7]);                               /* 0x043F24 move.l (a7)+,d6 */
    r->a[7] += 4u;
    r->d[6] = d6;

    r->d[0] = rd32(m, a4 + 8u) + d6;                     /* 0x043F26..043F2C */
    r->d[1] = rd32(m, a4 + 12u) - d7;                    /* 0x043F2E sub.l d7,d1 */
    r->d[4] = 0x00070001u;                               /* 0x043F30 move.l #$70001,d4 */
    B8(r->d[5], rd8(m, a4 + 0x79u));                     /* 0x043F36 move.b $79(a4),d5 */
    if ((rd8(m, a4 + 0x6Eu) & 0x04u) == 0u)              /* 0x043F3A btst.b #$2,$6e(a4) ; 0x043F40 bne */
        B8(r->d[5], (uint8_t)r->d[5] + 8u);              /* 0x043F42 addi.b #$8,d5 */
    r->a[0] = a4 + 8u;                                   /* 0x043F46 lea.l $8(a4),a0 */
    push_long(m, r, 0x00043F50u);                        /* 0x043F4A jsr $3c830.l */
    if (sGl_03C830(m, r) < 0)
        return -1;

    /* 0x043F50 bra.w $43e50 */
    if (boss_dec(m, a4 + 0x64u) < 0) {                   /* 0x043E50 subq.w #$1,$64(a4) ; 0x043E54 bmi.w $4418a */
        int32_t dx;
        wr32(m, a4 + 0x7Cu, 0x00044580u);                /* 0x04418A move.l #$44580,$7c(a4) */
        dx = (int32_t)(rd32(m, rd32(m, a4 + 0x74u) + 8u) - rd32(m, a4 + 8u)); /* 0x044192..04419A */
        if (dx < 0)
            dx = -dx;                                    /* 0x0441A0 neg.l d0 */
        r->d[0] = (uint32_t)dx;
        if (dx > 0x0A00) {                               /* 0x0441A2 cmpi.l #$a00,d0 ; 0x0441A8 bgt.w $4420c */
            wr32(m, a4 + 4u, 0x00044228u);               /* 0x04420C move.l #$44228,$4(a4) */
            wr8(m, a4 + 0x6Du, 0u);                      /* 0x044214 sf.b $6d(a4) */
            d0w = (uint16_t)(rd16(m, a5 - 0x5CF0u) >> 1); /* 0x044218..044220 */
            d0w = (uint16_t)(0u - d0w + 0x30u);
            W16(r->d[0], d0w);
            wr16(m, a4 + 0x62u, d0w);                    /* 0x044224 move.w d0,$62(a4) */
            if (boss_dec(m, a4 + 0x62u) < 0)             /* 0x044228 subq.w #$1,$62(a4) ; 0x04422C bmi */
                return -1;
            if ((int16_t)rd16(m, a4 + 0x24u) <= (int16_t)0xFF90u ||
                (int16_t)rd16(m, a4 + 0x24u) >= (int16_t)0x0070u)
                return -1;
            return boss_finish(m, r);
        }
        wr32(m, a4 + 4u, 0x000441D2u);                   /* 0x0441AC move.l #$441d2,$4(a4) */
        wr8(m, a4 + 0x6Du, 0u);                          /* 0x0441B4 sf.b $6d(a4) */
        d0w = (uint16_t)(rd16(m, a5 - 0x5CF0u) >> 1);    /* 0x0441B8..0441C0 */
        d0w = (uint16_t)(0u - d0w + 0x20u);
        W16(r->d[0], d0w);
        wr16(m, a4 + 0x62u, d0w);                        /* 0x0441C4 move.w d0,$62(a4) */
        r->a[3] = a4 + 0x02D8u;                          /* 0x0441C8 lea.l $2d8(a4),a3 */
        push_long(m, r, 0x000441D2u);                    /* 0x0441CC jsr $49e5c.l */
        sGl_049E5C(m, r);
        if (boss_dec(m, a4 + 0x62u) < 0)                 /* 0x0441D2 subq.w #$1,$62(a4) ; 0x0441D6 bmi */
            return -1;
        r->d[0] = rd32(m, a4 + 8u);                      /* 0x0441D8 movem.l $8(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 12u) - 0x2000u;           /* 0x0441DE subi.l #$2000,d1 */
        r->a[3] = a4 + 0x02D8u;                          /* 0x0441E4 lea.l $2d8(a4),a3 */
        push_long(m, r, 0x000441EEu);                    /* 0x0441E8 jsr $49e78.l */
        if (sGl_049E78(m, r) < 0)
            return -1;
        return boss_finish(m, r);                        /* 0x0441EE bra.w $44304 */
    }

    d0w = (uint16_t)(rd16(m, a5 - 0x5CF0u) + 1u);        /* 0x043E58..043E5C */
    d0w >>= 2;                                           /* 0x043E5E lsr.w #$2,d0 */
    d0w = (uint16_t)(0u - d0w + 8u);                     /* 0x043E60..043E62 */
    W16(r->d[0], d0w);
    wr16(m, a4 + 0x62u, d0w);                            /* 0x043E66 move.w d0,$62(a4) */

    if ((int16_t)rd16(m, a4 + 0x24u) <= (int16_t)0xFF90u ||
        (int16_t)rd16(m, a4 + 0x24u) >= (int16_t)0x0070u) { /* 0x043E6A..043E7A */
        wr32(m, a4 + 4u, 0x00043F66u);                   /* 0x043F54 move.l #$43f66,$4(a4) */
        wr8(m, a4 + 0x6Du, 0u);                          /* 0x043F5C sf.b $6d(a4) */
        wr16(m, a4 + 0x62u, 8u);                         /* 0x043F60 move.w #$8,$62(a4) */
        if (boss_dec(m, a4 + 0x62u) < 0)                 /* 0x043F66 subq.w #$1,$62(a4) ; 0x043F6A bpl.w $44304 */
            return -1;
        return boss_finish(m, r);
    }

    if (boss_dec(m, a4 + 0x62u) >= 0)                    /* 0x043E7E subq.w #$1,$62(a4) ; 0x043E82 bpl.w $44304 */
        return boss_finish(m, r);
    return -1;
}
