/* ROM 0x0C521C: spawn a formation of effects with table-driven offsets and angles. */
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

int Bb_0C521C(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x473Fu); /* 0x0C521C */
    r->a[0] = rd32(m, r->a[7] + 0x3Au); /* 0x0C5220 */
    wr8(m, r->a[5] + 0x6E8Bu, 0u); /* 0x0C5224 */
    r->d[3] = set_word(r->d[3], 0x70u); /* 0x0C5228 */
    r->d[4] = set_word(r->d[4], 0x7u); /* 0x0C522C */

spawn_next:
    push_long(m, r, r->a[5] - 0x60B8u); /* 0x0C5230 */
    push_word(m, r, 0x40u); /* 0x0C5234 */
    push_word(m, r, 0x2Bu); /* 0x0C5238 */
    push_long(m, r, 0x0u); /* 0x0C523C */
    push_long(m, r, 0x0C5248u); /* 0x0C5242 */
    h_0174B2(m, r);
    r->a[6] = rd32(m, r->a[7]); /* 0x0C5248 */
    r->a[7] = r->a[7] + 0xCu; /* 0x0C524A */
    if (r->a[6] != 0x0u) /* 0x0C524E-0x0C5254 */
        goto initialize_effect;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C5256 */
    goto out; /* 0x0C525C */

initialize_effect:
    wr8(m, r->a[6], 0x8Cu); /* 0x0C5260 */
    wr8(m, r->a[6] + 0x1u, 0x0u); /* 0x0C5264 */
    wr8(m, r->a[6] + 0x2u, 0x0u); /* 0x0C526A */
    wr16(m, r->a[6] + 0x4u, 0x0u); /* 0x0C5270 */
    wr16(m, r->a[6] + 0x10u, 0x0u); /* 0x0C5276 */
    wr16(m, r->a[6] + 0x12u, 0x0u); /* 0x0C527C */
    wr16(m, r->a[6] + 0x18u, 0x1717u); /* 0x0C5282 */
    wr16(m, r->a[6] + 0x16u, 0x0u); /* 0x0C5288 */
    wr8(m, r->a[6] + 0x1u, rd8(m, r->a[6] + 0x1u) | 0x80u); /* 0x0C528E */
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) | 0x40u); /* 0x0C5294 */
    wr8(m, r->a[6] + 0xEu, 0x0u); /* 0x0C529A */
    wr32(m, r->a[6] + 0x38u, 0xC336Cu); /* 0x0C52A0 */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C52A8 */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C52AE */
    wr32(m, r->a[6] + 0x30u, r->a[0]); /* 0x0C52B4 */
    wr32(m, r->a[6] + 0x34u, rd32(m, r->a[7] + 0x36u)); /* 0x0C52B8 */
    wr8(m, r->a[6] + 0x14u, rd8(m, r->a[7] + 0x2Du)); /* 0x0C52BE */
    wr8(m, r->a[6] + 0x22u, 0x7u); /* 0x0C52C4 */
    push_long(m, r, r->a[6]); /* 0x0C52CA */
    push_long(m, r, 0x0C52D2u); /* 0x0C52CC */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C52D2 */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[7] + 0x32u)); /* 0x0C52D6 */
    wr32(m, r->a[6] + 0xAu, rd32(m, r->a[7] + 0x2Eu)); /* 0x0C52DC */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0C5316u + (uint32_t)(int16_t)r->d[4] * 4u)); /* 0x0C52E2 */
    wr16(m, r->a[6] + 0x6u, rd16(m, r->a[6] + 0x6u) + (uint16_t)r->d[0]); /* 0x0C52EA */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0C5318u + (uint32_t)(int16_t)r->d[4] * 4u)); /* 0x0C52EE */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[6] + 0xAu) + (uint16_t)r->d[0]); /* 0x0C52F6 */
    wr8(m, r->a[6] + 0x23u, rd8(m, 0x0C5336u + (uint32_t)(int16_t)r->d[4])); /* 0x0C52FA */
    wr8(m, r->a[6] + 0x23u, rd8(m, r->a[6] + 0x23u) - 0x10u); /* 0x0C5300 */
    wr16(m, r->a[6] + 0x24u, 0x20u); /* 0x0C5306 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[4] - 1u); /* 0x0C530C */
    if ((uint16_t)r->d[4] != 0xFFFFu)
        goto spawn_next;

out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C5310 */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C5310 */
    r->d[2] = rd32(m, r->a[7] + 0x8u); /* 0x0C5310 */
    r->d[3] = rd32(m, r->a[7] + 0xCu); /* 0x0C5310 */
    r->d[4] = rd32(m, r->a[7] + 0x10u); /* 0x0C5310 */
    r->d[5] = rd32(m, r->a[7] + 0x14u); /* 0x0C5310 */
    r->a[0] = rd32(m, r->a[7] + 0x18u); /* 0x0C5310 */
    r->a[1] = rd32(m, r->a[7] + 0x1Cu); /* 0x0C5310 */
    r->a[2] = rd32(m, r->a[7] + 0x20u); /* 0x0C5310 */
    r->a[6] = rd32(m, r->a[7] + 0x24u); /* 0x0C5310 */
    r->a[7] += 40u; /* 0x0C5310 */
    r->a[7] += 4u; /* 0x0C5314 */
    return 0;
}
