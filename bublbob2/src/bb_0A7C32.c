/* ROM 0x0A7C32: initialize enemy variant (palette group 0x01, tile 0x093C, bit 4 of +2) and run common init 0x0A7C8A. */
#include "bb_auto.h"

/* ROM 0x01BC70: return cached palette slot for word arg SP+4, or 0 if cache full. */
static int enemy_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint16_t group = rd16(m, sp + 4u);                    /* 0x01BC70-0x01BC74 */
    uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)group); /* 0x01BC78 */

    if (slot == 0u) {                                     /* 0x01BC7E */
        if (((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) != 0u)
            return -1; /* 0x01BC80-0x01BCC8 (no capture reaches it yet, not counted; Line-A 0xA01F) */
        wr16(m, sp + 4u, 0u);                             /* 0x01BCD0 */
    } else {
        wr16(m, sp + 4u, (uint16_t)((r->d[2] & 0xFF00u) | slot)); /* 0x01BCCA */
    }
    r->a[7] += 4u;                                        /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0A7CD2: increment A5+0x6A2C mod 32 and return it in D0.W. */
static void next_z_offset(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t v = (uint16_t)((rd16(m, a5 + 0x6A2Cu) + 1u) & 0x1Fu); /* 0x0A7CD2-0x0A7CD6 */

    wr16(m, a5 + 0x6A2Cu, v);
    r->d[0] = set_word(r->d[0], v);                       /* 0x0A7CDC */
    r->a[7] += 4u;                                        /* 0x0A7CE0 */
}

/* ROM 0x0A7CE2: copy A5+0x6A44 to A6+0x60 and toggle bit 0 of A5+0x6A44. */
static void toggle_target_flag(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a6 + 0x60u, rd8(m, a5 + 0x6A44u));             /* 0x0A7CE2 */
    wr8(m, a5 + 0x6A44u, (uint8_t)(rd8(m, a5 + 0x6A44u) ^ 1u)); /* 0x0A7CE8 */
    r->a[7] += 4u;                                        /* 0x0A7CEE */
}

/* ROM 0x0A7C8A: common enemy state/timer/mode initialization tail. */
static int common_init_tail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    push_long(m, r, a6);                                  /* 0x0A7C8A */
    push_word(m, r, 1u);                                  /* 0x0A7C8C */
    push_long(m, r, 0x000A7C96u);                         /* 0x0A7C90 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x0A7C96 */
    wr16(m, a6 + 0x10u, 0u);                              /* 0x0A7C9A */
    wr16(m, a6 + 0x12u, 0x000Au);                         /* 0x0A7C9E */
    push_long(m, r, 0x000A7CA8u);                         /* 0x0A7CA4 */
    next_z_offset(m, r);
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + (uint16_t)r->d[0])); /* 0x0A7CA8 */
    wr16(m, a6 + 0x16u, 0u);                              /* 0x0A7CAC */
    push_long(m, r, 0x000A7CB6u);                         /* 0x0A7CB2 */
    toggle_target_flag(m, r);
    r->a[2] = a6 + 0x64u;                                 /* 0x0A7CB6-0x0A7CB8 */
    for (int i = 0; i < 4; i++) {                         /* 0x0A7CBC-0x0A7CC2 */
        wr32(m, r->a[2], 0u);
        r->a[2] += 4u;
    }
    wr8(m, a6 + 0x56u, 0u);                               /* 0x0A7CC4 */
    wr8(m, a6 + 0x63u, 0u);                               /* 0x0A7CC8 */
    wr8(m, a6 + 0x57u, 0u);                               /* 0x0A7CCC */
    r->a[7] += 4u;                                        /* 0x0A7CD0 */
    return 0;
}

int Bb_0A7C32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t slot;

    push_long(m, r, 0x000A8FFCu);                         /* 0x0A7C32 */
    push_word(m, r, 0x0001u);                             /* 0x0A7C36 */
    push_long(m, r, 0x000A7C40u);                         /* 0x0A7C3A */
    if (enemy_palette(m, r) < 0)
        return -1;
    slot = rd16(m, r->a[7]);                              /* 0x0A7C40 */
    r->d[0] = set_word(r->d[0], slot);
    r->a[7] += 6u;                                        /* 0x0A7C42 */
    if (slot == 0u) {                                     /* 0x0A7C46-0x0A7C48 */
        /* 0x0A78B2 (no capture reaches it yet, not counted) */
        wr32(m, a6, 0u);
        r->a[7] += 4u;
        return 0;
    }
    wr8(m, a6 + 0x0Eu, (uint8_t)slot);                    /* 0x0A7C4C */
    wr8(m, a6 + 0x5Eu, (uint8_t)slot);                    /* 0x0A7C50 */
    wr16(m, a6 + 0x18u, 0x7F81u);                         /* 0x0A7C54 */
    wr8(m, a6 + 0x74u, 0x09u);                            /* 0x0A7C5A */
    wr8(m, a6 + 0x75u, 0x08u);                            /* 0x0A7C60 */
    wr8(m, a6 + 0x76u, 0x08u);                            /* 0x0A7C66 */
    wr8(m, a6 + 0x77u, 0x11u);                            /* 0x0A7C6C */
    wr16(m, a6 + 0x04u, 0x093Cu);                         /* 0x0A7C72 */
    wr8(m, a6 + 0x02u, (uint8_t)(rd8(m, a6 + 0x02u) | 0x10u)); /* 0x0A7C78 */
    wr8(m, a6 + 0x62u, 0u);                               /* 0x0A7C7E */
    return common_init_tail(m, r);                        /* 0x0A7C82 bra 0x0A7C8A */
}
