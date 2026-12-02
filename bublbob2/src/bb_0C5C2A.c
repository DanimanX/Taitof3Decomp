/* ROM 0x0C5C2A: spawn an effect above the supplied position. */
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

int Bb_0C5C2A(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x411Fu); /* 0x0C5C2A */
    r->a[0] = rd32(m, r->a[7] + 0x2Eu); /* 0x0C5C2E */
    push_long(m, r, r->a[5] - 0x60B8u); /* 0x0C5C32 */
    push_word(m, r, 0x40u); /* 0x0C5C36 */
    push_word(m, r, 0x2Bu); /* 0x0C5C3A */
    push_long(m, r, 0x0u); /* 0x0C5C3E */
    push_long(m, r, 0x0C5C4Au); /* 0x0C5C44 */
    h_0174B2(m, r);
    r->a[6] = rd32(m, r->a[7]); /* 0x0C5C4A */
    r->a[7] = r->a[7] + 0xCu; /* 0x0C5C4C */
    if (r->a[6] != 0x0u) /* 0x0C5C50-0x0C5C56 */
        goto initialize_effect;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C5C58 */
    goto out; /* 0x0C5C5E */

initialize_effect:
    wr8(m, r->a[6], 0x8Cu); /* 0x0C5C62 */
    wr8(m, r->a[6] + 0x1u, 0x0u); /* 0x0C5C66 */
    wr8(m, r->a[6] + 0x2u, 0x0u); /* 0x0C5C6C */
    wr16(m, r->a[6] + 0x4u, 0x0u); /* 0x0C5C72 */
    wr16(m, r->a[6] + 0x10u, 0x0u); /* 0x0C5C78 */
    wr16(m, r->a[6] + 0x12u, 0x0u); /* 0x0C5C7E */
    wr16(m, r->a[6] + 0x18u, 0x1717u); /* 0x0C5C84 */
    wr16(m, r->a[6] + 0x16u, 0x0u); /* 0x0C5C8A */
    wr8(m, r->a[6] + 0xEu, 0x0u); /* 0x0C5C90 */
    wr32(m, r->a[6] + 0x38u, 0xC3244u); /* 0x0C5C96 */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C5C9E */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C5CA4 */
    wr32(m, r->a[6] + 0x30u, r->a[0]); /* 0x0C5CAA */
    wr32(m, r->a[6] + 0x34u, rd32(m, r->a[7] + 0x2Au)); /* 0x0C5CAE */
    wr8(m, r->a[6] + 0x14u, rd8(m, r->a[7] + 0x21u)); /* 0x0C5CB4 */
    wr8(m, r->a[6] + 0x22u, 0x0u); /* 0x0C5CBA */
    wr8(m, r->a[6] + 0x1u, rd8(m, r->a[6] + 0x1u) | 0x80u); /* 0x0C5CC0 */
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) | 0x40u); /* 0x0C5CC6 */
    push_long(m, r, r->a[6]); /* 0x0C5CCC */
    push_long(m, r, 0x0C5CD4u); /* 0x0C5CCE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C5CD4 */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[7] + 0x26u)); /* 0x0C5CD8 */
    wr32(m, r->a[6] + 0xAu, rd32(m, r->a[7] + 0x22u)); /* 0x0C5CDE */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[6] + 0xAu) - 0x18u); /* 0x0C5CE4 */

out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C5CEA */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C5CEA */
    r->d[2] = rd32(m, r->a[7] + 0x8u); /* 0x0C5CEA */
    r->d[3] = rd32(m, r->a[7] + 0xCu); /* 0x0C5CEA */
    r->d[4] = rd32(m, r->a[7] + 0x10u); /* 0x0C5CEA */
    r->a[0] = rd32(m, r->a[7] + 0x14u); /* 0x0C5CEA */
    r->a[6] = rd32(m, r->a[7] + 0x18u); /* 0x0C5CEA */
    r->a[7] += 28u; /* 0x0C5CEA */
    r->a[7] += 4u; /* 0x0C5CEE */
    return 0;
}
