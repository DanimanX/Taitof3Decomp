/* ROM 0x0C551E: spawn a formation at an in-range horizontal coordinate. */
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

int Bb_0C551E(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x473Fu); /* 0x0C551E */
    r->a[0] = rd32(m, r->a[7] + 0x3Au); /* 0x0C5522 */
    r->d[0] = rd32(m, r->a[7] + 0x32u); /* 0x0C5526 */
    if ((int32_t)r->d[0] < 0) /* 0x0C552A-0x0C552C */
        goto outside_playfield;
    if ((int32_t)r->d[0] < (int32_t)0x1400000u) /* 0x0C552E-0x0C5534 */
        goto prepare_formation;

outside_playfield:
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) | 0x20u); /* 0x0C5536 */
    goto out; /* 0x0C553C */

prepare_formation:
    r->d[0] = 0x0u; /* 0x0C5540 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[0] + 0x77u)); /* 0x0C5542 */
    wr8(m, r->a[5] + 0x6E8Bu + (uint32_t)(int16_t)r->d[0], 0u); /* 0x0C5546 */
    r->d[3] = set_word(r->d[3], 0x70u); /* 0x0C554C */
    r->d[4] = set_word(r->d[4], 0x7u); /* 0x0C5550 */

spawn_next:
    push_long(m, r, r->a[5] - 0x60B8u); /* 0x0C5554 */
    push_word(m, r, 0x40u); /* 0x0C5558 */
    push_word(m, r, 0x2Bu); /* 0x0C555C */
    push_long(m, r, 0x0u); /* 0x0C5560 */
    push_long(m, r, 0x0C556Cu); /* 0x0C5566 */
    h_0174B2(m, r);
    r->a[6] = rd32(m, r->a[7]); /* 0x0C556C */
    r->a[7] = r->a[7] + 0xCu; /* 0x0C556E */
    if (r->a[6] != 0x0u) /* 0x0C5572-0x0C5578 */
        goto initialize_effect;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C557A */
    goto out; /* 0x0C5580 */

initialize_effect:
    wr8(m, r->a[6], 0x8Cu); /* 0x0C5584 */
    wr8(m, r->a[6] + 0x1u, 0x0u); /* 0x0C5588 */
    wr8(m, r->a[6] + 0x2u, 0x0u); /* 0x0C558E */
    wr16(m, r->a[6] + 0x4u, 0x0u); /* 0x0C5594 */
    wr16(m, r->a[6] + 0x10u, 0x0u); /* 0x0C559A */
    wr16(m, r->a[6] + 0x12u, 0x0u); /* 0x0C55A0 */
    wr16(m, r->a[6] + 0x18u, 0x1717u); /* 0x0C55A6 */
    wr16(m, r->a[6] + 0x16u, 0x0u); /* 0x0C55AC */
    wr8(m, r->a[6] + 0x1u, rd8(m, r->a[6] + 0x1u) | 0x80u); /* 0x0C55B2 */
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) | 0x40u); /* 0x0C55B8 */
    wr8(m, r->a[6] + 0xEu, 0x0u); /* 0x0C55BE */
    wr32(m, r->a[6] + 0x38u, 0xC336Cu); /* 0x0C55C4 */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C55CC */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C55D2 */
    wr32(m, r->a[6] + 0x30u, r->a[0]); /* 0x0C55D8 */
    wr32(m, r->a[6] + 0x34u, rd32(m, r->a[7] + 0x36u)); /* 0x0C55DC */
    wr8(m, r->a[6] + 0x14u, rd8(m, r->a[7] + 0x2Du)); /* 0x0C55E2 */
    wr8(m, r->a[6] + 0x22u, 0x7u); /* 0x0C55E8 */
    push_long(m, r, r->a[6]); /* 0x0C55EE */
    push_long(m, r, 0x0C55F6u); /* 0x0C55F0 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C55F6 */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[7] + 0x32u)); /* 0x0C55FA */
    wr16(m, r->a[6] + 0xAu, 0x50u); /* 0x0C5600 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0C5640u + (uint32_t)(int16_t)r->d[4] * 4u)); /* 0x0C5606 */
    wr16(m, r->a[6] + 0x6u, rd16(m, r->a[6] + 0x6u) + (uint16_t)r->d[0]); /* 0x0C560E */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0C5642u + (uint32_t)(int16_t)r->d[4] * 4u)); /* 0x0C5612 */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[6] + 0xAu) + (uint16_t)r->d[0]); /* 0x0C561A */
    wr8(m, r->a[6] + 0x23u, rd8(m, 0x0C5660u + (uint32_t)(int16_t)r->d[4])); /* 0x0C561E */
    wr8(m, r->a[6] + 0x23u, rd8(m, r->a[6] + 0x23u) - 0x10u); /* 0x0C5624 */
    wr16(m, r->a[6] + 0x24u, 0x20u); /* 0x0C562A */
    wr8(m, r->a[6] + 0x27u, rd8(m, r->a[0] + 0x77u)); /* 0x0C5630 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[4] - 1u); /* 0x0C5636 */
    if ((uint16_t)r->d[4] != 0xFFFFu)
        goto spawn_next;

out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C563A */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C563A */
    r->d[2] = rd32(m, r->a[7] + 0x8u); /* 0x0C563A */
    r->d[3] = rd32(m, r->a[7] + 0xCu); /* 0x0C563A */
    r->d[4] = rd32(m, r->a[7] + 0x10u); /* 0x0C563A */
    r->d[5] = rd32(m, r->a[7] + 0x14u); /* 0x0C563A */
    r->a[0] = rd32(m, r->a[7] + 0x18u); /* 0x0C563A */
    r->a[1] = rd32(m, r->a[7] + 0x1Cu); /* 0x0C563A */
    r->a[2] = rd32(m, r->a[7] + 0x20u); /* 0x0C563A */
    r->a[6] = rd32(m, r->a[7] + 0x24u); /* 0x0C563A */
    r->a[7] += 40u; /* 0x0C563A */
    r->a[7] += 4u; /* 0x0C563E */
    return 0;
}
