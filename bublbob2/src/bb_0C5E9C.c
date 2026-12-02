/* ROM 0x0C5E9C: spawn four projectiles and advance the shared firing angle. */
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

int Bb_0C5E9C(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x471Fu); /* 0x0C5E9C */
    r->a[0] = rd32(m, r->a[7] + 0x36u); /* 0x0C5EA0 */
    r->d[4] = 0x0u; /* 0x0C5EA4 */
    r->d[3] = 0x3u; /* 0x0C5EA6 */

spawn_next:
    push_long(m, r, r->a[5] - 0x60B8u); /* 0x0C5EA8 */
    push_word(m, r, 0x40u); /* 0x0C5EAC */
    push_word(m, r, 0x2Bu); /* 0x0C5EB0 */
    push_long(m, r, 0x0u); /* 0x0C5EB4 */
    push_long(m, r, 0x0C5EC0u); /* 0x0C5EBA */
    h_0174B2(m, r);
    r->a[6] = rd32(m, r->a[7]); /* 0x0C5EC0 */
    r->a[7] = r->a[7] + 0xCu; /* 0x0C5EC2 */
    if (r->a[6] != 0x0u) /* 0x0C5EC6-0x0C5ECC */
        goto initialize_effect;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C5ECE */
    goto out; /* 0x0C5ED4 */

initialize_effect:
    wr8(m, r->a[6], 0x8Cu); /* 0x0C5ED8 */
    wr8(m, r->a[6] + 0x1u, 0x0u); /* 0x0C5EDC */
    wr8(m, r->a[6] + 0x2u, 0x0u); /* 0x0C5EE2 */
    wr16(m, r->a[6] + 0x4u, 0x0u); /* 0x0C5EE8 */
    wr16(m, r->a[6] + 0x10u, 0x0u); /* 0x0C5EEE */
    wr16(m, r->a[6] + 0x12u, 0x0u); /* 0x0C5EF4 */
    wr16(m, r->a[6] + 0x18u, 0x1717u); /* 0x0C5EFA */
    wr16(m, r->a[6] + 0x16u, 0x0u); /* 0x0C5F00 */
    wr8(m, r->a[6] + 0x1u, rd8(m, r->a[6] + 0x1u) & ~ 0x80u); /* 0x0C5F06 */
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) | 0x40u); /* 0x0C5F0C */
    wr8(m, r->a[6] + 0x3u, rd8(m, r->a[6] + 0x3u) | 0x40u); /* 0x0C5F12 */
    wr8(m, r->a[6] + 0xEu, 0x0u); /* 0x0C5F18 */
    wr32(m, r->a[6] + 0x38u, 0xC33A0u); /* 0x0C5F1E */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C5F26 */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C5F2C */
    wr32(m, r->a[6] + 0x30u, r->a[0]); /* 0x0C5F32 */
    wr32(m, r->a[6] + 0x34u, rd32(m, r->a[7] + 0x32u)); /* 0x0C5F36 */
    wr8(m, r->a[6] + 0x14u, rd8(m, r->a[7] + 0x29u)); /* 0x0C5F3C */
    wr8(m, r->a[6] + 0x22u, 0x0u); /* 0x0C5F42 */
    push_long(m, r, r->a[6]); /* 0x0C5F48 */
    push_long(m, r, 0x0C5F50u); /* 0x0C5F4A */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C5F50 */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[7] + 0x2Eu)); /* 0x0C5F54 */
    wr32(m, r->a[6] + 0xAu, rd32(m, r->a[7] + 0x2Au)); /* 0x0C5F5A */
    if (rd8(m, r->a[5] + 0x6E91u) > 0xA0u) /* 0x0C5F60-0x0C5F66 */
        goto set_velocity;
    wr8(m, r->a[5] + 0x6E91u, rd8(m, r->a[5] + 0x6E91u) + 0xA0u); /* 0x0C5F68 */

set_velocity:
    r->d[0] = 0x0u; /* 0x0C5F6E */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] + 0x6E91u)); /* 0x0C5F70 */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0C5F74 */
    push_word(m, r, 0x40u); /* 0x0C5F76 */
    push_long(m, r, 0x0u); /* 0x0C5F7A */
    push_long(m, r, 0x0u); /* 0x0C5F80 */
    push_long(m, r, 0x0C5F8Cu); /* 0x0C5F86 */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, r->a[6] + 0x2Cu, rd32(m, r->a[7] + 0x4u)); /* 0x0C5F8C */
    wr32(m, r->a[6] + 0x28u, rd32(m, r->a[7])); /* 0x0C5F92 */
    r->a[7] += 0xCu; /* 0x0C5F96 */
    wr8(m, r->a[5] + 0x6E91u, rd8(m, r->a[5] + 0x6E91u) + 0x16u); /* 0x0C5F9A */
    if (rd8(m, r->a[5] + 0x6E91u) <= 0xE0u) /* 0x0C5FA0-0x0C5FA6 */
        goto advance_projectile_counter;
    wr8(m, r->a[5] + 0x6E91u, rd8(m, r->a[5] + 0x6E91u) - 0xA0u); /* 0x0C5FA8 */

advance_projectile_counter:
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[3] - 1u); /* 0x0C5FAE */
    if ((uint16_t)r->d[3] != 0xFFFFu)
        goto spawn_next;

out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C5FB2 */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C5FB2 */
    r->d[2] = rd32(m, r->a[7] + 0x8u); /* 0x0C5FB2 */
    r->d[3] = rd32(m, r->a[7] + 0xCu); /* 0x0C5FB2 */
    r->d[4] = rd32(m, r->a[7] + 0x10u); /* 0x0C5FB2 */
    r->a[0] = rd32(m, r->a[7] + 0x14u); /* 0x0C5FB2 */
    r->a[1] = rd32(m, r->a[7] + 0x18u); /* 0x0C5FB2 */
    r->a[2] = rd32(m, r->a[7] + 0x1Cu); /* 0x0C5FB2 */
    r->a[6] = rd32(m, r->a[7] + 0x20u); /* 0x0C5FB2 */
    r->a[7] += 36u; /* 0x0C5FB2 */
    r->a[7] += 4u; /* 0x0C5FB6 */
    return 0;
}
