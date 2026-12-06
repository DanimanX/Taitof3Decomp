/* ROM 0x0C5D10: spawn three projectiles aimed toward the tracked enemy target.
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

int Bb_0C5D10(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x471Fu); /* 0x0C5D10 */
    r->a[0] = rd32(m, r->a[7] + 0x36u); /* 0x0C5D14 */
    r->d[4] = 0x0u; /* 0x0C5D18 */
    r->d[2] = 0x0u; /* 0x0C5D1A */
    r->d[3] = set_word(r->d[3], 0x2u); /* 0x0C5D1C */

spawn_next:
    push_long(m, r, r->a[5] - 0x60B8u); /* 0x0C5D20 */
    push_word(m, r, 0x40u); /* 0x0C5D24 */
    push_word(m, r, 0x2Bu); /* 0x0C5D28 */
    push_long(m, r, 0x0u); /* 0x0C5D2C */
    push_long(m, r, 0x0C5D38u); /* 0x0C5D32 */
    h_0174B2(m, r);
    r->a[6] = rd32(m, r->a[7]); /* 0x0C5D38 */
    r->a[7] = r->a[7] + 0xCu; /* 0x0C5D3A */
    if (r->a[6] != 0x0u) /* 0x0C5D3E-0x0C5D44 */
        goto initialize_effect;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C5D46 */
    goto out; /* 0x0C5D4C */

initialize_effect:
    wr8(m, r->a[6], 0x8Cu); /* 0x0C5D50 */
    wr8(m, r->a[6] + 0x1u, 0x0u); /* 0x0C5D54 */
    wr8(m, r->a[6] + 0x2u, 0x0u); /* 0x0C5D5A */
    wr16(m, r->a[6] + 0x4u, 0x0u); /* 0x0C5D60 */
    wr16(m, r->a[6] + 0x10u, 0x0u); /* 0x0C5D66 */
    wr16(m, r->a[6] + 0x12u, 0x0u); /* 0x0C5D6C */
    wr16(m, r->a[6] + 0x18u, 0x2828u); /* 0x0C5D72 */
    wr16(m, r->a[6] + 0x16u, 0x0u); /* 0x0C5D78 */
    wr8(m, r->a[6] + 0x1u, rd8(m, r->a[6] + 0x1u) & ~ 0x80u); /* 0x0C5D7E */
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) | 0x40u); /* 0x0C5D84 */
    wr8(m, r->a[6] + 0x3u, rd8(m, r->a[6] + 0x3u) | 0x40u); /* 0x0C5D8A */
    wr8(m, r->a[6] + 0xEu, 0x0u); /* 0x0C5D90 */
    wr32(m, r->a[6] + 0x38u, 0xC330Cu); /* 0x0C5D96 */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C5D9E */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C5DA4 */
    wr32(m, r->a[6] + 0x30u, r->a[0]); /* 0x0C5DAA */
    wr32(m, r->a[6] + 0x34u, rd32(m, r->a[7] + 0x32u)); /* 0x0C5DAE */
    wr8(m, r->a[6] + 0x14u, rd8(m, r->a[7] + 0x29u)); /* 0x0C5DB4 */
    wr8(m, r->a[6] + 0x22u, 0x7u); /* 0x0C5DBA */
    push_long(m, r, r->a[6]); /* 0x0C5DC0 */
    push_long(m, r, 0x0C5DC8u); /* 0x0C5DC2 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C5DC8 */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[7] + 0x2Eu)); /* 0x0C5DCC */
    wr32(m, r->a[6] + 0xAu, rd32(m, r->a[7] + 0x2Au)); /* 0x0C5DD2 */
    wr16(m, r->a[6] + 0x6u, rd16(m, r->a[6] + 0x6u) + 0x4u); /* 0x0C5DD8 */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[6] + 0xAu) - 0x20u); /* 0x0C5DDE */
    r->a[1] = rd32(m, r->a[5] + 0x6EF8u); /* 0x0C5DE4 */
    r->a[2] = rd32(m, r->a[1] + 0x7Cu); /* 0x0C5DE8 */
    push_long(m, r, rd32(m, r->a[2] + 0x6u)); /* 0x0C5DEC */
    push_long(m, r, rd32(m, r->a[2] + 0xAu)); /* 0x0C5DF0 */
    push_long(m, r, rd32(m, r->a[6] + 0x6u)); /* 0x0C5DF4 */
    push_long(m, r, rd32(m, r->a[6] + 0xAu)); /* 0x0C5DF8 */
    push_word(m, r, 0x0u); /* 0x0C5DFC */
    push_long(m, r, 0x0u); /* 0x0C5E00 */
    push_long(m, r, 0x0C5E0Cu); /* 0x0C5E06 */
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
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x4u)); /* 0x0C5E0C */
    r->a[7] += 0x16u; /* 0x0C5E10 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 0x8u); /* 0x0C5E14 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0xFFu); /* 0x0C5E16 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0x0C5E50u + (uint32_t)(int16_t)r->d[3])); /* 0x0C5E1A */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + (uint8_t)r->d[1]); /* 0x0C5E1E */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0C5E20 */
    push_word(m, r, 0x20u); /* 0x0C5E22 */
    push_long(m, r, 0x0u); /* 0x0C5E26 */
    push_long(m, r, 0x0u); /* 0x0C5E2C */
    push_long(m, r, 0x0C5E38u); /* 0x0C5E32 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, r->a[6] + 0x2Cu, rd32(m, r->a[7] + 0x4u)); /* 0x0C5E38 */
    wr32(m, r->a[6] + 0x28u, rd32(m, r->a[7])); /* 0x0C5E3E */
    r->a[7] += 0xCu; /* 0x0C5E42 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[3] - 1u); /* 0x0C5E46 */
    if ((uint16_t)r->d[3] != 0xFFFFu)
        goto spawn_next;

out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C5E4A */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C5E4A */
    r->d[2] = rd32(m, r->a[7] + 0x8u); /* 0x0C5E4A */
    r->d[3] = rd32(m, r->a[7] + 0xCu); /* 0x0C5E4A */
    r->d[4] = rd32(m, r->a[7] + 0x10u); /* 0x0C5E4A */
    r->a[0] = rd32(m, r->a[7] + 0x14u); /* 0x0C5E4A */
    r->a[1] = rd32(m, r->a[7] + 0x18u); /* 0x0C5E4A */
    r->a[2] = rd32(m, r->a[7] + 0x1Cu); /* 0x0C5E4A */
    r->a[6] = rd32(m, r->a[7] + 0x20u); /* 0x0C5E4A */
    r->a[7] += 36u; /* 0x0C5E4A */
    r->a[7] += 4u; /* 0x0C5E4E */
    return 0;
}
