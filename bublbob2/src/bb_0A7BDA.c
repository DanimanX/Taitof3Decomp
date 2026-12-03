/* ROM 0x0A7BDA: initialize enemy variant (palette group 0x05, +0x62=1, delay 0x0A78B6 + 2) and run common init 0x0A7C8A. */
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

/* ROM 0x0A78B6: cycle A5+0x6A45 mod 4 and store (+9) into A6+0x61. */
static void cycle_delay_field(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t v = (uint8_t)((rd8(m, a5 + 0x6A45u) + 1u) & 3u); /* 0x0A78B6-0x0A78BA */

    wr8(m, a5 + 0x6A45u, v);
    wr8(m, a6 + 0x61u, (uint8_t)(v + 9u));                /* 0x0A78C0-0x0A78C6 */
    r->a[7] += 4u;                                        /* 0x0A78CC */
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

int Bb_0A7BDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t slot;

    push_long(m, r, 0x000A90FCu);                         /* 0x0A7BDA */
    push_word(m, r, 0x0005u);                             /* 0x0A7BDE */
    push_long(m, r, 0x000A7BE8u);                         /* 0x0A7BE2 */
    if (enemy_palette(m, r) < 0)
        return -1;
    slot = rd16(m, r->a[7]);                              /* 0x0A7BE8 */
    r->d[0] = set_word(r->d[0], slot);
    r->a[7] += 6u;                                        /* 0x0A7BEA */
    if (slot == 0u) {                                     /* 0x0A7BEE-0x0A7BF0 */
        /* 0x0A78B2 (no capture reaches it yet, not counted) */
        wr32(m, a6, 0u);
        r->a[7] += 4u;
        return 0;
    }
    wr8(m, a6 + 0x0Eu, (uint8_t)slot);                    /* 0x0A7BF4 */
    wr8(m, a6 + 0x5Eu, (uint8_t)slot);                    /* 0x0A7BF8 */
    wr16(m, a6 + 0x18u, 0x7F81u);                         /* 0x0A7BFC */
    wr8(m, a6 + 0x74u, 0x09u);                            /* 0x0A7C02 */
    wr8(m, a6 + 0x75u, 0x10u);                            /* 0x0A7C08 */
    wr8(m, a6 + 0x76u, 0x05u);                            /* 0x0A7C0E */
    wr8(m, a6 + 0x77u, 0x04u);                            /* 0x0A7C14 */
    wr8(m, a6 + 0x62u, 0x01u);                            /* 0x0A7C1A */
    push_long(m, r, 0x000A7C24u);                         /* 0x0A7C20 */
    cycle_delay_field(m, r);
    wr8(m, a6 + 0x61u, (uint8_t)(rd8(m, a6 + 0x61u) + 2u)); /* 0x0A7C24 */
    return common_init_tail(m, r);                        /* 0x0A7C2A bra 0x0A7C8A */
}
