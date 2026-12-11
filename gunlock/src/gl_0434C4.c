/* ROM 0x0434C4: stage-3 boss phase 0x0434C4 prelude. When the phase byte A4+0x6C
 * is already set it goes straight to the shared monitor tail 0x043976 (build the
 * blocked-limb mask via 0x0444DE, pick the next script state from the tables at
 * 0x0439B4/0x0439C0, run the boss tick 0x0444D4). On entry with A4+0x6C = 0 it
 * arms state 0x0434FC / mover 0x044580, installs limb callbacks 0x0469CA and
 * 0x046FB0, seeds the phase timer A4+0x62 from A5-0x5CF0 and falls through into
 * 0x0434FC (timer down; on expiry state 0x043516, phase byte A4+0x6C = 0xC),
 * which then runs the same tail.
 *
 *   0434C4  tst.b $6c(a4) ; bne.w $43976
 *   0434CC  move.l #$434fc,$4(a4) ; move.l #$44580,$7c(a4)
 *   0434DC  lea $469ca(pc),a0 ; jsr $46914(pc)
 *   0434E4  lea $46fb0(pc),a0 ; jsr $46efa(pc)
 *   0434EC  move.w -$5cf0(a5),d0 ; lsr.w #2,d0 ; neg.w d0 ; addi.w #$c,d0 ; move.w d0,$62(a4)
 *   0434FC  subq.w #$1,$62(a4) ; bpl.w $43976
 *   043504  move.l #$43516,$4(a4) ; move.b #$c,$6c(a4) ; bra.w $43976
 *
 * The monitor/boss-tick bodies below are the shared stage-3 tail (0x043976 and
 * 0x0444D4) copied from the verified 0x0434AA translation. */
#include "gl_auto.h"

#define W16(reg, v) do { (reg) = ((reg) & 0xFFFF0000u) | (uint16_t)(v); } while (0)
#define B8(reg, v)  do { (reg) = ((reg) & 0xFFFFFF00u) | (uint8_t)(v); } while (0)

static int16_t boss_dec(const f3mem_t *m, uint32_t addr)
{
    uint16_t value = (uint16_t)(rd16(m, addr) - 1u);
    wr16(m, addr, value);
    return (int16_t)value;
}

static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);                                       /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0)
        return -1;
    return Gl_025930(m, r);                                             /* 0x02567A bra.w $25930 */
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
            push_long(m, r, r->d[1]); push_long(m, r, r->d[0]);
            r->d[2] = rd32(m, a5 - 0x34E4u); r->d[3] = rd32(m, a5 - 0x34E0u);
            push_long(m, r, 0x0003A912u); if (Gl_00B7B6(m, r) < 0) return -1;
            W16(r->d[4], r->d[1]);
            r->d[0] = rd32(m, r->a[7]); r->d[1] = rd32(m, r->a[7] + 4u); r->a[7] += 8u;
            r->d[2] = rd32(m, a5 - 0x33E4u); r->d[3] = rd32(m, a5 - 0x33E0u);
            push_long(m, r, 0x0003A924u); if (Gl_00B7B6(m, r) < 0) return -1;
            if ((uint16_t)r->d[1] > (uint16_t)r->d[4]) {
                W16(r->d[1], r->d[4]); r->a[1] = a5 - 0x34ECu;
            }
        }
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0464F4: limb 0x138 tick. */
static int sGl_0464F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x174u) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x160u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x164u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x168u);
    wr32(m, a4 + 0x148u, r->d[0]); wr32(m, a4 + 0x14Cu, r->d[1]); wr32(m, a4 + 0x150u, r->d[2]);
    if ((int16_t)rd16(m, a4 + 0x13Au) >= 0) {
        if (rd32(m, a4 + 0x150u) == 0u) {
            if (rd8(m, a4 + 0x142u) == 0u) {
                r->d[2] = rd32(m, a4 + 0x148u) - 0x1200u;
                r->d[3] = rd32(m, a4 + 0x148u) + 0x0800u;
                r->d[4] = rd32(m, a4 + 0x14Cu) - 0x2800u;
                r->d[5] = rd32(m, a4 + 0x14Cu) - 0x1000u;
                push_long(m, r, 0x0004657Eu);
                if (sub_25676(m, r) < 0) return -1;
                W16(r->d[0], (uint16_t)r->d[1]);
                if ((uint16_t)r->d[1] != 0u) {
                    if (rd8(m, a4 + 0x6Fu) == 0u) {
                        W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                        w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
                        wr16(m, a4 + 0x13Au, w);
                        if ((int16_t)w < 0) return -1;
                        if ((int16_t)w <= 0x27) return -1;
                    }
                    if ((int16_t)rd16(m, a4 + 0x140u) < 0) wr16(m, a4 + 0x140u, 1u);
                }
            }
            r->d[2] = rd32(m, a4 + 0x148u) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0x148u) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0x14Cu) - 0x1000u;
            r->d[5] = rd32(m, a4 + 0x14Cu) + 0x2600u;
            push_long(m, r, 0x000465D6u);
            if (sub_25676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                if (rd8(m, a4 + 0x6Fu) == 0u) {
                    W16(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);
                    w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
                    wr16(m, a4 + 0x13Au, w);
                    if ((int16_t)w < 0) return -1;
                    if (rd8(m, a4 + 0x142u) == 0u && (int16_t)w <= 0x27) return -1;
                }
                if ((int16_t)rd16(m, a4 + 0x140u) < 0) wr16(m, a4 + 0x140u, 1u);
            }
        }
        r->a[0] = a4 + 0x16Cu;
        push_long(m, r, 0x00046614u); if (Gl_0307F8(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] != 0u) {
            if (rd8(m, a4 + 0x6Fu) == 0u) {
                W16(r->d[0], (uint16_t)r->d[1] & 0x3FFFu);
                w = (uint16_t)(rd16(m, a4 + 0x13Au) - (uint16_t)r->d[0]);
                wr16(m, a4 + 0x13Au, w);
                if ((int16_t)w < 0) return -1;
            }
            if ((int16_t)rd16(m, a4 + 0x140u) < 0) wr16(m, a4 + 0x140u, 1u);
        }
    }
    r->a[0] = 0x000C144Au;
    r->d[3] = rd32(m, a4 + 0x150u) == 0u ? 0x002Au : 0x0030u;
    if ((int16_t)rd16(m, a4 + 0x140u) >= 0 && boss_dec(m, a4 + 0x140u) >= 0) r->d[3] = 2u;
    r->d[5] = rd8(m, a4 + 0x142u) == 0u ? 0u : 1u;
    r->d[2] = rd32(m, a4 + 0x150u);
    r->d[0] = rd32(m, a4 + 0x148u); r->d[1] = rd32(m, a4 + 0x14Cu);
    if (r->d[2] == 0u) {
        push_long(m, r, 0x0004667Eu); if (Gl_02DB44(m, r) < 0) return -1;
    } else {
        push_long(m, r, 0x0004667Eu); if (Gl_029BD8(m, r) < 0) return -1;
    }
    wr16(m, a4 + 0x144u, (uint16_t)r->d[0]); wr16(m, a4 + 0x146u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x143u, (uint8_t)r->d[4]);
    W16(r->d[2], rd16(m, a4 + 0x13Au));
    if ((int16_t)(uint16_t)r->d[2] < 0) { r->a[7] += 4u; return 0; }
    r->a[0] = a4 + 0x16Cu;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x144u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
    r->d[5] = rd32(m, a4 + 0x148u); r->d[6] = rd32(m, a4 + 0x14Cu); r->d[7] = rd32(m, a4 + 0x150u);
    if (r->d[7] == 0u) {
        return Gl_0306E6(m, r);
    }
    r->d[2] = (((r->d[2] << 16) | (r->d[2] >> 16)) & 0xFFFF0000u) | 2u;
    W16(r->d[3], 6u);
    B8(r->d[4], rd8(m, a4 + 0x143u));
    return Gl_030446(m, r);
}

/* ROM 0x0469CA / 0x0469F2: limb 0x180 fire-burst state, then 0x046B56. */
static int sGl_0469F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    if (boss_dec(m, a4 + 0x1ACu) < 0) {
        if (boss_dec(m, a4 + 0x1AEu) < 0) {
            wr32(m, a4 + 0x184u, 0x00046B56u);
            wr8(m, a4 + 0x6Cu, (uint8_t)(rd8(m, a4 + 0x6Cu) & (uint8_t)~0x04u));
        } else {
            return -1;
        }
    }
    if ((rd8(m, a4 + 0x6Cu) & 0x40u) != 0u) return -1;
    return Gl_046AE4(m, r);
}

static int sGl_0469CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    if ((rd8(m, a4 + 0x6Cu) & 0x04u) == 0u) {
        if ((rd8(m, a4 + 0x6Cu) & 0x40u) != 0u) return -1;
        return Gl_046AE4(m, r);
    }
    wr32(m, a4 + 0x184u, 0x000469F2u);
    wr16(m, a4 + 0x1AEu, 5u);
    uint16_t d0w = (uint16_t)(0x000Cu - (rd16(m, a5 - 0x5CF0u) >> 2));
    W16(r->d[0], d0w);
    wr16(m, a4 + 0x1ACu, d0w);
    return sGl_0469F2(m, r);
}

/* ROM 0x046FB0 / 0x046FD8: limb 0x1B0 fire-burst state, then 0x047140. */
static int sGl_046FD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    if (boss_dec(m, a4 + 0x1DCu) < 0) {
        if (boss_dec(m, a4 + 0x1DEu) < 0) {
            wr32(m, a4 + 0x1B4u, 0x00047140u);
            wr8(m, a4 + 0x6Cu, (uint8_t)(rd8(m, a4 + 0x6Cu) & (uint8_t)~0x08u));
        } else {
            return -1;
        }
    }
    if ((rd8(m, a4 + 0x6Cu) & 0x80u) != 0u) return -1;
    return Gl_0470CE(m, r);
}

static int sGl_046FB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    if ((rd8(m, a4 + 0x6Cu) & 0x08u) == 0u) {
        if ((rd8(m, a4 + 0x6Cu) & 0x80u) != 0u) return -1;
        return Gl_0470CE(m, r);
    }
    wr32(m, a4 + 0x1B4u, 0x00046FD8u);
    wr16(m, a4 + 0x1DEu, 5u);
    uint16_t d0w = (uint16_t)(0x000Cu - (rd16(m, a5 - 0x5CF0u) >> 2));
    W16(r->d[0], d0w);
    wr16(m, a4 + 0x1DCu, d0w);
    return sGl_046FD8(m, r);
}

/* ROM 0x0474E8: limb 0x1E0 tick (airborne path). */
static int sGl_0474E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x20Eu) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) - 0x2800u; r->d[1] = rd32(m, a4 + 0x0Cu); r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x1F0u, r->d[0]); wr32(m, a4 + 0x1F4u, r->d[1]); wr32(m, a4 + 0x1F8u, r->d[2]);
    r->a[0] = a4 + 0x208u;
    push_long(m, r, 0x00047542u); if (Gl_0307F8(m, r) < 0) return -1;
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
    push_long(m, r, 0x00047630u); if (Gl_030446(m, r) < 0) return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047764: limb 0x210 tick (airborne path). */
static int sGl_047764(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    if (rd8(m, a4 + 0x23Eu) != 0u) return -1;
    r->d[0] = rd32(m, a4 + 0x08u) + 0x2800u; r->d[1] = rd32(m, a4 + 0x0Cu); r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;
    wr32(m, a4 + 0x220u, r->d[0]); wr32(m, a4 + 0x224u, r->d[1]); wr32(m, a4 + 0x228u, r->d[2]);
    r->a[0] = a4 + 0x238u;
    push_long(m, r, 0x000477BEu); if (Gl_0307F8(m, r) < 0) return -1;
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
    push_long(m, r, 0x000478ACu); if (Gl_030446(m, r) < 0) return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x047A70: claw 0x90 tick. */
static int sGl_047A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xB4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xB8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xBCu);
    wr32(m, a4 + 0x9Cu, r->d[0]); wr32(m, a4 + 0xA0u, r->d[1]); wr32(m, a4 + 0xA4u, r->d[2]);
    if (rd32(m, a4 + 0xA4u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x2000u;
            r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047AC8u);
            if (sub_25676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t w = (uint16_t)(rd16(m, a4 + 0x92u) - ((uint16_t)r->d[0] & 0x3FFFu));
                wr16(m, a4 + 0x92u, w);
                if ((int16_t)w < 0) return -1;
                if ((int16_t)rd16(m, a4 + 0x98u) < 0) wr16(m, a4 + 0x98u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0x9Cu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0x9Cu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xA0u) - 0x0800u;
            r->d[5] = rd32(m, a4 + 0xA0u) + 0x2000u;
            push_long(m, r, 0x00047B04u);
            if (sub_25676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - ((uint16_t)r->d[0] & 0x3FFFu));
                wr16(m, a4 + 0x36u, hp < 0 ? 0u : (uint16_t)hp);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0x98u) < 0) wr16(m, a4 + 0x98u, 1u);
            }
        }
    }
    r->d[3] = rd32(m, a4 + 0xA4u) == 0u ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13DAu; r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0x92u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0x98u) >= 0 && boss_dec(m, a4 + 0x98u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0x9Cu) + 0x2000u; r->d[1] = rd32(m, a4 + 0xA0u); r->d[2] = rd32(m, a4 + 0xA4u);
    if (r->d[2] == 0u) return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

/* ROM 0x047C96: claw 0xC0 tick. */
static int sGl_047C96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[0] = rd32(m, a4 + 0x08u) + rd32(m, a4 + 0xE4u);
    r->d[1] = rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0xE8u);
    r->d[2] = rd32(m, a4 + 0x10u) + rd32(m, a4 + 0xECu);
    wr32(m, a4 + 0xCCu, r->d[0]); wr32(m, a4 + 0xD0u, r->d[1]); wr32(m, a4 + 0xD4u, r->d[2]);
    if (rd32(m, a4 + 0xD4u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x2000u;
            r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047CEEu);
            if (sub_25676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                uint16_t w = (uint16_t)(rd16(m, a4 + 0xC2u) - ((uint16_t)r->d[0] & 0x3FFFu));
                wr16(m, a4 + 0xC2u, w);
                if ((int16_t)w < 0) return -1;
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0) wr16(m, a4 + 0xC8u, 1u);
            }
        } else {
            r->d[2] = rd32(m, a4 + 0xCCu) - 0x1000u;
            r->d[3] = rd32(m, a4 + 0xCCu) + 0x1000u;
            r->d[4] = rd32(m, a4 + 0xD0u) - 0x0800u;
            r->d[5] = rd32(m, a4 + 0xD0u) + 0x2000u;
            push_long(m, r, 0x00047D2Au);
            if (sub_25676(m, r) < 0) return -1;
            W16(r->d[0], (uint16_t)r->d[1]);
            if ((uint16_t)r->d[1] != 0u) {
                int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - ((uint16_t)r->d[0] & 0x3FFFu));
                wr16(m, a4 + 0x36u, hp < 0 ? 0u : (uint16_t)hp);
                if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
                if ((int16_t)rd16(m, a4 + 0xC8u) < 0) wr16(m, a4 + 0xC8u, 1u);
            }
        }
    }
    r->d[3] = rd32(m, a4 + 0xD4u) == 0u ? 0x002Au : 0x0030u;
    r->a[0] = 0x000C13E6u; r->d[5] = 0u;
    if ((int16_t)rd16(m, a4 + 0xC2u) >= 0) {
        if ((int16_t)rd16(m, a4 + 0xC8u) >= 0 && boss_dec(m, a4 + 0xC8u) >= 0) r->d[3] = 2u;
    } else {
        r->d[5] = 1u;
        if (rd16(m, a4 + 0x3Au) == 0u) r->d[3] = 2u;
    }
    r->d[0] = rd32(m, a4 + 0xCCu) - 0x2000u; r->d[1] = rd32(m, a4 + 0xD0u); r->d[2] = rd32(m, a4 + 0xD4u);
    if (r->d[2] == 0u) return Gl_02DB44(m, r);
    return Gl_029BD8(m, r);
}

static int hit_ground_44600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {
        d0w &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], d0w);
        uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - d0w);
        wr16(m, a4 + 0x36u, hp);
        if ((int16_t)hp < 0) return -1;
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
    }
    return 0;
}

static int boss_finish_434(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t height;
    uint32_t fn7c = rd32(m, a4 + 0x7Cu);

    push_long(m, r, 0x000444DAu);
    if (fn7c == 0x00044580u) {
        if (Gl_044580(m, r) < 0) return -1;
    } else if (fn7c == 0x00044560u) {
        if (Gl_044560(m, r) < 0) return -1;
    } else if (fn7c == 0x000445BCu) {
        if (Gl_0445BC(m, r) < 0) return -1;
    } else if (fn7c == 0x0004454Cu) {
        r->d[0] = rd32(m, a4 + 0x18u); r->d[1] = rd32(m, a4 + 0x1Cu);
        r->d[0] -= (uint32_t)((int32_t)r->d[0] >> 4);
        r->d[1] -= (uint32_t)((int32_t)r->d[1] >> 4);
        wr32(m, a4 + 0x18u, r->d[0]); wr32(m, a4 + 0x1Cu, r->d[1]);
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);
        r->a[7] += 4u;
    } else {
        return -1;
    }

    if (rd32(m, a4 + 0x10u) == 0u && (int16_t)rd16(m, a4 + 0x36u) >= 0) {
        push_long(m, r, 0x00044600u);
        if (Gl_025632(m, r) < 0) return -1;
        if (hit_ground_44600(m, r) < 0) return -1;

        r->d[2] = rd32(m, a4 + 0x08u) - 0x1800u;
        r->d[3] = rd32(m, a4 + 0x08u) - 0x0800u;
        r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u;
        r->d[5] = rd32(m, a4 + 0x0Cu) - 0x2000u;
        push_long(m, r, 0x00044646u);
        if (sub_25676(m, r) < 0) return -1;
        if (hit_ground_44600(m, r) < 0) return -1;

        r->d[2] = rd32(m, a4 + 0x08u) + 0x0800u;
        r->d[3] = rd32(m, a4 + 0x08u) + 0x1800u;
        r->d[4] = rd32(m, a4 + 0x0Cu) - 0x4800u;
        r->d[5] = rd32(m, a4 + 0x0Cu) - 0x2000u;
        push_long(m, r, 0x0004468Cu);
        if (sub_25676(m, r) < 0) return -1;
        if (hit_ground_44600(m, r) < 0) return -1;
    }

    r->a[0] = a4 + 0x3Cu;
    push_long(m, r, 0x000446AEu);
    if (Gl_0307F8(m, r) < 0) return -1;
    if (rd8(m, a4 + 0x3Eu) != 0u) r->a[1] = r->a[5] + 0x6248u;
    else if (rd8(m, a4 + 0x3Cu) != 0u) r->a[1] = r->a[5] + 0x5448u;
    if ((uint16_t)r->d[1] != 0u && rd8(m, a4 + 0x6Fu) == 0u) {
        uint16_t damage = (uint16_t)r->d[1] & 0x3FFFu;
        W16(r->d[0], damage);
        if (rd32(m, a4 + 0x10u) == 0u) damage >>= 2;
        int16_t hp = (int16_t)(rd16(m, a4 + 0x36u) - damage);
        wr16(m, a4 + 0x36u, hp < 0x7BB ? 0x7BBu : (uint16_t)hp);
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) wr16(m, a4 + 0x3Au, 1u);
    }

    push_long(m, r, 0x000446EAu);
    if (sGl_03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x74u, r->a[1]);
    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u));
    height = rd32(m, a4 + 0x10u);
    r->d[3] = height == 0u ? 0x2Au : 0x30u;
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0 && boss_dec(m, a4 + 0x3Au) >= 0) r->d[3] = 2u;

    if (height != 0u) {
        for (unsigned side = 0; side < 2u; ++side) {
            W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
            r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u);
            r->a[0] = side == 0u ? 0x0C13B6u : 0x0C13C2u;
            r->d[2] = height;
            push_long(m, r, side == 0u ? 0x04472Cu : 0x044748u);
            if (Gl_029BD8(m, r) < 0) return -1;
        }
    } else {
        if (rd8(m, a4 + 0x6Du) != 0u && (rd8(m, a4 + 0x61u) & 2u) != 0u) {
            r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u); r->a[0] = 0x000C13CEu;
            push_long(m, r, 0x0004476Cu); if (Gl_02D904(m, r) < 0) return -1;
            r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u); r->a[0] = 0x000C13D4u;
            push_long(m, r, 0x0004477Eu); if (Gl_02D904(m, r) < 0) return -1;
        }
        W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
        r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u); r->a[0] = 0x000C13B6u;
        push_long(m, r, 0x0004479Au); if (Gl_02DB44(m, r) < 0) return -1;
        W16(r->d[5], (int16_t)rd16(m, a4 + 0x36u) < 0 ? 1u : 0u);
        r->d[0] = rd32(m, a4 + 8u); r->d[1] = rd32(m, a4 + 12u); r->a[0] = 0x000C13C2u;
        push_long(m, r, 0x000447B6u); if (Gl_02DB44(m, r) < 0) return -1;
    }

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]); wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    if ((int16_t)rd16(m, a4 + 0x36u) >= 0) {
        if (rd32(m, a4 + 0x10u) == 0u) {
            push_long(m, r, 0x000447E2u);
            if (Gl_030738(m, r) < 0) return -1;
        } else {
            B8(r->d[4], rd8(m, a4 + 0x44u)); W16(r->d[2], 6u);
            push_long(m, r, 0x000447E2u); if (Gl_03058A(m, r) < 0) return -1;
        }
    }

    if (rd16(m, a4 + 0x0F0u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x0F4u);
        push_long(m, r, 0x000447EEu);
        if (fn == 0x00045CF8u) { if (Gl_045CF8(m, r) < 0) return -1; }
        else if (fn == 0x00045944u) { if (Gl_045944(m, r) < 0) return -1; }
        else if (fn == 0x00045968u) { if (Gl_045968(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x138u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x13Cu);
        push_long(m, r, 0x000447FAu);
        if (fn == 0x000464F4u) { if (sGl_0464F4(m, r) < 0) return -1; }
        else if (fn == 0x00046134u) { if (Gl_046134(m, r) < 0) return -1; }
        else if (fn == 0x00046158u) { if (Gl_046158(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x180u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x184u);
        push_long(m, r, 0x00044806u);
        if (fn == 0x000469CAu) { if (sGl_0469CA(m, r) < 0) return -1; }
        else if (fn == 0x000469F2u) { if (sGl_0469F2(m, r) < 0) return -1; }
        else if (fn == 0x00046AE4u) { if (Gl_046AE4(m, r) < 0) return -1; }
        else if (fn == 0x00046B56u) { if ((rd8(m, a4 + 0x6Cu) & 0x40u) != 0u || Gl_046AE4(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x1B0u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x1B4u);
        push_long(m, r, 0x00044812u);
        if (fn == 0x00046FB0u) { if (sGl_046FB0(m, r) < 0) return -1; }
        else if (fn == 0x00046FD8u) { if (sGl_046FD8(m, r) < 0) return -1; }
        else if (fn == 0x000470CEu) { if (Gl_0470CE(m, r) < 0) return -1; }
        else if (fn == 0x00047140u) { if ((rd8(m, a4 + 0x6Cu) & 0x80u) != 0u || Gl_0470CE(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x1E0u) != 0u) { push_long(m, r, 0x0004481Eu); if (sGl_0474E8(m, r) < 0) return -1; }
    if (rd16(m, a4 + 0x210u) != 0u) { push_long(m, r, 0x0004482Au); if (sGl_047764(m, r) < 0) return -1; }
    push_long(m, r, 0x00044830u); if (sGl_047A70(m, r) < 0) return -1;
    push_long(m, r, 0x00044836u); if (sGl_047C96(m, r) < 0) return -1;

    if (rd16(m, a4 + 0x2C0u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x2C8u);
        push_long(m, r, 0x00044844u);
        if (fn == 0x0004589Au) { if (Gl_04589A(m, r) < 0) return -1; }
        else if (fn == 0x000458EAu) { if (Gl_0458EA(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x240u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x248u);
        push_long(m, r, 0x00044852u);
        if (fn == 0x000453E0u) { if (Gl_0453E0(m, r) < 0) return -1; }
        else if (fn == 0x00045336u) { if (Gl_045336(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x260u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x268u);
        push_long(m, r, 0x00044860u);
        if (fn == 0x00045542u) { if (Gl_045542(m, r) < 0) return -1; }
        else if (fn == 0x00045498u) { if (Gl_045498(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x280u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x288u);
        push_long(m, r, 0x0004486Eu);
        if (fn == 0x0004569Au) { if (Gl_04569A(m, r) < 0) return -1; }
        else if (fn == 0x00045632u) { if (Gl_045632(m, r) < 0) return -1; }
        else return -1;
    }
    if (rd16(m, a4 + 0x2A0u) != 0u) {
        uint32_t fn = rd32(m, a4 + 0x2A8u);
        push_long(m, r, 0x0004487Cu);
        if (fn == 0x000457F2u) { if (Gl_0457F2(m, r) < 0) return -1; }
        else if (fn == 0x0004578Au) { if (Gl_04578A(m, r) < 0) return -1; }
        else return -1;
    }
    r->a[7] += 4u;
    return 0;
}

static int monitor_43976(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    push_long(m, r, 0x0004397Au);                                       /* 0x043976 jsr $444de(pc) */
    if (Gl_0444DE(m, r) < 0)
        return -1;
    if ((uint8_t)r->d[0] != 0u) {                                       /* 0x04397A beq.b $439cc */
        r->a[0] = 0x000439C0u;                                          /* 0x04397C */
        uint16_t mask = (uint16_t)r->d[0] >> 2;                         /* 0x043980..0x043982 */
        W16(r->d[2], mask >> 2);                                        /* 0x043984..0x043986 */
        W16(r->d[1], (mask | (mask >> 2)) & 3u);                        /* 0x043988..0x04398A */
        if ((uint16_t)r->d[1] != 0u) {                                  /* 0x04398E beq.b $4399c */
            W16(r->d[1], r->d[1] - 1u);                                 /* 0x043990 */
            wr32(m, a4 + 4u, rd32(m, r->a[0] + 4u * (uint16_t)r->d[1])); /* 0x043992 */
        } else {
            r->a[0] = 0x000439B4u;                                      /* 0x04399C */
            W16(r->d[0], r->d[0] & 3u);                                 /* 0x0439A0 */
            if ((uint16_t)r->d[0] != 0u) {                              /* 0x0439A4 beq.w $444d4 */
                W16(r->d[0], r->d[0] - 1u);                             /* 0x0439A8 */
                wr32(m, a4 + 4u, rd32(m, r->a[0] + 4u * (uint16_t)r->d[0])); /* 0x0439AA */
            }
        }
    } else if ((int16_t)rd16(m, a4 + 0x68u) >= 0) {                     /* 0x0439CC tst.w $68(a4) ; bmi.w $444d4 */
        w = (uint16_t)(rd16(m, a4 + 0x68u) + 1u);                       /* 0x0439D4 */
        wr16(m, a4 + 0x68u, w);
        if (w >= 0x0780u) {                                             /* 0x0439D8..0x0439DE */
            if ((int16_t)rd16(m, a4 + 0x36u) > 0x0923)                  /* 0x0439E0..0x0439E6 */
                wr16(m, a4 + 0x36u, 0x0923u);                           /* 0x0439E8 */
            wr32(m, a4 + 4u, 0x00043B5Cu);                              /* 0x0439FA */
        } else if ((int16_t)rd16(m, a4 + 0x36u) <= 0x086F) {            /* 0x0439F0..0x0439F6 */
            wr32(m, a4 + 4u, 0x00043B5Cu);                              /* 0x0439FA */
        }
    }
    return boss_finish_434(m, r);                                       /* 0x0444D4 */
}

int Gl_0434C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint16_t w;

    if (rd8(m, a4 + 0x6Cu) != 0u)                      /* 0x0434C4 tst.b $6c(a4) ; 0x0434C8 bne.w $43976 */
        return monitor_43976(m, r);                    /* 0x043976 */

    wr32(m, a4 + 0x04u, 0x000434FCu);                  /* 0x0434CC move.l #$434fc,$4(a4) */
    wr32(m, a4 + 0x7Cu, 0x00044580u);                  /* 0x0434D4 move.l #$44580,$7c(a4) */

    r->a[0] = 0x000469CAu;                             /* 0x0434DC lea $469ca(pc),a0 */
    push_long(m, r, 0x000434E4u);                      /* 0x0434E0 jsr $46914(pc) */
    if (Gl_046914(m, r) < 0) return -1;

    r->a[0] = 0x00046FB0u;                             /* 0x0434E4 lea $46fb0(pc),a0 */
    push_long(m, r, 0x000434ECu);                      /* 0x0434E8 jsr $46efa(pc) */
    if (Gl_046EFA(m, r) < 0) return -1;

    w = (uint16_t)(rd16(m, a5 - 0x5CF0u) >> 2);        /* 0x0434EC move.w -$5cf0(a5),d0 ; 0x0434F0 lsr.w #2,d0 */
    w = (uint16_t)(0u - (uint16_t)w);                  /* 0x0434F2 neg.w d0 */
    w = (uint16_t)(w + 0x000Cu);                       /* 0x0434F4 addi.w #$c,d0 */
    d0 = (d0 & 0xFFFF0000u) | w;
    r->d[0] = d0;
    wr16(m, a4 + 0x62u, w);                            /* 0x0434F8 move.w d0,$62(a4) */

    /* 0x0434FC subq.w #$1,$62(a4) ; 0x043500 bpl.w $43976 */
    w = (uint16_t)(rd16(m, a4 + 0x62u) - 1u);
    wr16(m, a4 + 0x62u, w);
    if ((int16_t)w < 0) {
        wr32(m, a4 + 0x04u, 0x00043516u);              /* 0x043504 move.l #$43516,$4(a4) */
        wr8(m, a4 + 0x6Cu, 0x0Cu);                     /* 0x04350C move.b #$c,$6c(a4) */
    }
    return monitor_43976(m, r);                        /* 0x043512 bra.w $43976 */
}
