/* ROM 0x0C3EFE: spawn a spread of effects in the direction of the target.
 * Fixed: reproduce Bb_0BDC16's movem.l d0-d4/a0-a2,-(a7) stack save locally. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8.
 * d0-d2/a0 are saved and restored. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

int Bb_0C3EFE(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x433Fu); /* 0x0C3EFE */
    r->a[0] = rd32(m, r->a[7] + 0x36u); /* 0x0C3F02 */
    r->a[1] = rd32(m, r->a[0] + 0x7Cu); /* 0x0C3F06 */
    push_long(m, r, rd32(m, r->a[1] + 0x6u)); /* 0x0C3F0A */
    push_long(m, r, rd32(m, r->a[1] + 0xAu)); /* 0x0C3F0E */
    push_long(m, r, rd32(m, r->a[0] + 0x6u)); /* 0x0C3F12 */
    push_long(m, r, rd32(m, r->a[0] + 0xAu)); /* 0x0C3F16 */
    push_word(m, r, 0x0u); /* 0x0C3F1A */
    push_long(m, r, 0x0u); /* 0x0C3F1E */
    push_long(m, r, 0x0C3F2Au); /* 0x0C3F24 */
    /* Bb_0BDC16 (elsewhere) starts with movem.l d0-d4/a0-a2,-(a7) but its C
     * omits the save: write the same 32-byte frame at SP-32..SP-4. */
    wr32(m, r->a[7] - 32u, r->d[0]);
    wr32(m, r->a[7] - 28u, r->d[1]);
    wr32(m, r->a[7] - 24u, r->d[2]);
    wr32(m, r->a[7] - 20u, r->d[3]);
    wr32(m, r->a[7] - 16u, r->d[4]);
    wr32(m, r->a[7] - 12u, r->a[0]);
    wr32(m, r->a[7] - 8u, r->a[1]);
    wr32(m, r->a[7] - 4u, r->a[2]);
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7] + 0x4u)); /* 0x0C3F2A */
    r->a[7] += 0x16u; /* 0x0C3F2E */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] >> 0x8u); /* 0x0C3F32 */
    r->d[0] = 0x0u; /* 0x0C3F34 */
    r->d[2] = 0x0u; /* 0x0C3F36 */
    r->d[3] = 0x0u; /* 0x0C3F38 */
    r->d[5] = 0x0u; /* 0x0C3F3A */
    if ((rd8(m, r->a[0] + 0x76u) & 0x4u) == 0u) /* 0x0C3F3C-0x0C3F42 */
        goto check_secondary_spread;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] + 0x6EF6u)); /* 0x0C3F44 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0xC40ACu + (uint32_t)(int16_t)r->d[0])); /* 0x0C3F48 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0xC40ECu + (uint32_t)(int16_t)r->d[0] * 2u)); /* 0x0C3F50 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0xC40EDu + (uint32_t)(int16_t)r->d[0] * 2u)); /* 0x0C3F58 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x6u)); /* 0x0C3F60 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - rd16(m, r->a[1] + 0x6u)); /* 0x0C3F64 */
    if ((rd8(m, r->a[0] + 0x3u) & 0x1u) == 0u) /* 0x0C3F68-0x0C3F6E */
        goto facing_right;
    if ((int16_t)r->d[0] >= 0) /* 0x0C3F70-0x0C3F72 */
        goto aim_at_target;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + 0x80u); /* 0x0C3F74 */
    goto start_spread; /* 0x0C3F78 */

facing_right:
    if ((int16_t)r->d[0] < 0) /* 0x0C3F7A-0x0C3F7C */
        goto aim_at_target;
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + 0x0u); /* 0x0C3F7E */
    goto start_spread; /* 0x0C3F82 */

aim_at_target:
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + (uint8_t)r->d[1]); /* 0x0C3F84 */

start_spread:
    goto set_spawn_count; /* 0x0C3F86 */

check_secondary_spread:
    if ((rd8(m, r->a[0] + 0x76u) & 0x8u) == 0u) /* 0x0C3F88-0x0C3F8E */
        goto set_spawn_count;
    r->d[0] = 0x0u; /* 0x0C3F90 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] + 0x6EF6u)); /* 0x0C3F92 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0xC40CCu + (uint32_t)(int16_t)r->d[0])); /* 0x0C3F96 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0xC412Cu + (uint32_t)(int16_t)r->d[0] * 2u)); /* 0x0C3F9E */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0xC412Du + (uint32_t)(int16_t)r->d[0] * 2u)); /* 0x0C3FA6 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + (uint8_t)r->d[1]); /* 0x0C3FAE */

set_spawn_count:
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 0x1u); /* 0x0C3FB0 */

spawn_next:
    push_long(m, r, r->a[5] - 0x60B8u); /* 0x0C3FB2 */
    push_word(m, r, 0x40u); /* 0x0C3FB6 */
    push_word(m, r, 0x2Bu); /* 0x0C3FBA */
    push_long(m, r, 0x0u); /* 0x0C3FBE */
    push_long(m, r, 0x0C3FCAu); /* 0x0C3FC4 */
    h_0174B2(m, r);
    r->a[6] = rd32(m, r->a[7]); /* 0x0C3FCA */
    r->a[7] = r->a[7] + 0xCu; /* 0x0C3FCC */
    if (r->a[6] != 0x0u) /* 0x0C3FD0-0x0C3FD6 */
        goto initialize_effect;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C3FD8 */
    goto out; /* 0x0C3FDE */

initialize_effect:
    wr8(m, r->a[6], 0x8Cu); /* 0x0C3FE2 */
    wr8(m, r->a[6] + 0x1u, 0x0u); /* 0x0C3FE6 */
    wr8(m, r->a[6] + 0x2u, 0x0u); /* 0x0C3FEC */
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) | 0x40u); /* 0x0C3FF2 */
    wr16(m, r->a[6] + 0x4u, 0x0u); /* 0x0C3FF8 */
    wr16(m, r->a[6] + 0x10u, 0x0u); /* 0x0C3FFE */
    wr16(m, r->a[6] + 0x12u, 0x0u); /* 0x0C4004 */
    wr16(m, r->a[6] + 0x18u, 0x2828u); /* 0x0C400A */
    wr16(m, r->a[6] + 0x16u, 0x0u); /* 0x0C4010 */
    wr8(m, r->a[6] + 0xEu, 0x0u); /* 0x0C4016 */
    wr32(m, r->a[6] + 0x38u, 0xC3338u); /* 0x0C401C */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C4024 */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C402A */
    wr32(m, r->a[6] + 0x30u, r->a[0]); /* 0x0C4030 */
    wr32(m, r->a[6] + 0x34u, rd32(m, r->a[7] + 0x32u)); /* 0x0C4034 */
    wr8(m, r->a[6] + 0x14u, rd8(m, r->a[7] + 0x29u)); /* 0x0C403A */
    wr8(m, r->a[6] + 0x22u, 0x7u); /* 0x0C4040 */
    push_long(m, r, r->a[6]); /* 0x0C4046 */
    push_long(m, r, 0x0C404Eu); /* 0x0C4048 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C404E */
    push_word(m, r, (uint16_t)r->d[3]); /* 0x0C4052 */
    push_word(m, r, 0x40u); /* 0x0C4054 */
    push_long(m, r, 0x0u); /* 0x0C4058 */
    push_long(m, r, 0x0u); /* 0x0C405E */
    push_long(m, r, 0x0C406Au); /* 0x0C4064 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 0x4u); /* 0x0C406A */
    r->d[4] = rd32(m, r->a[7]); /* 0x0C406E */
    r->a[7] += 0xCu; /* 0x0C4070 */
    r->d[1] = 0x160000u; /* 0x0C4074 */
    if ((rd8(m, r->a[0] + 0x3u) & 0x1u) == 0u) /* 0x0C407A-0x0C4080 */
        goto set_velocity_and_position;
    r->d[1] = 0u - r->d[1]; /* 0x0C4082 */
    wr8(m, r->a[6] + 0x3u, rd8(m, r->a[6] + 0x3u) | 0x1u); /* 0x0C4084 */

set_velocity_and_position:
    wr32(m, r->a[6] + 0x2Cu, r->d[0]); /* 0x0C408A */
    wr32(m, r->a[6] + 0x28u, r->d[4]); /* 0x0C408E */
    r->d[1] = r->d[1] + rd32(m, r->a[7] + 0x2Eu); /* 0x0C4092 */
    wr32(m, r->a[6] + 0x6u, r->d[1]); /* 0x0C4096 */
    wr32(m, r->a[6] + 0xAu, rd32(m, r->a[7] + 0x2Au)); /* 0x0C409A */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + (uint8_t)r->d[5]); /* 0x0C40A0 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[2] - 1u); /* 0x0C40A2 */
    if ((uint16_t)r->d[2] != 0xFFFFu)
        goto spawn_next;

out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C40A6 */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C40A6 */
    r->d[2] = rd32(m, r->a[7] + 0x8u); /* 0x0C40A6 */
    r->d[3] = rd32(m, r->a[7] + 0xCu); /* 0x0C40A6 */
    r->d[4] = rd32(m, r->a[7] + 0x10u); /* 0x0C40A6 */
    r->d[5] = rd32(m, r->a[7] + 0x14u); /* 0x0C40A6 */
    r->a[0] = rd32(m, r->a[7] + 0x18u); /* 0x0C40A6 */
    r->a[1] = rd32(m, r->a[7] + 0x1Cu); /* 0x0C40A6 */
    r->a[6] = rd32(m, r->a[7] + 0x20u); /* 0x0C40A6 */
    r->a[7] += 36u; /* 0x0C40A6 */
    r->a[7] += 4u; /* 0x0C40AA */
    return 0;
}
