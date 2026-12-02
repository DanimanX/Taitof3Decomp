/* ROM 0x0C7BD0: spawn up to nine effects with table-defined animation, position and velocity. */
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

static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t args = r->a[7] - 12u;

    wr32(m, args + 8u, r->a[5] - 0x60B8u);
    wr16(m, args + 6u, 0x40u);
    wr16(m, args + 4u, 0x2Bu);
    wr32(m, args, 0u);
    r->a[7] = args;
    push_long(m, r, ret);
    h_0174B2(m, r);
    r->a[7] += 12u;
    return rd32(m, args);
}

static void animate(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, r->a[6]);
    push_long(m, r, ret);
    Bb_0431AE(m, r);
    r->a[7] += 4u;
}

int Bb_0C7BD0(const f3mem_t *m, f3regs_t *r)
{

    uint32_t sp = r->a[7];
    push_movem(m, r, 0x413Fu); /* 0x0C7BD0 */
    uint32_t parent = r->a[0] = rd32(m, sp + 0x12u); /* 0x0C7BD4 */
    r->d[5] = 8u; /* 0x0C7BD8 */
    do {
        uint32_t effect = r->a[6] = allocate_effect(m, r, 0x0C7BF2u); /* 0x0C7BDA–0x0C7BF4 */
        if (!effect) { /* 0x0C7BF8–0x0C7C06 */
            wr8(m, parent + 0x2u, rd8(m, parent + 0x2u) | 0x20u);
            break;
        }
        uint32_t index = (uint16_t)r->d[5];
        wr8(m, effect + 0x0u, 0x8Cu); /* 0x0C7C0A */
        wr8(m, effect + 0x1u, 0u); /* 0x0C7C0E */
        wr8(m, effect + 0x2u, 0u); /* 0x0C7C14 */
        wr16(m, effect + 0x4u, 0u); /* 0x0C7C1A */
        wr16(m, effect + 0x10u, 0u); /* 0x0C7C20 */
        wr16(m, effect + 0x18u, rd16(m, 0x0C7D48u + index * 2u)); /* 0x0C7C26 */
        wr16(m, effect + 0x16u, 0u); /* 0x0C7C30 */
        wr8(m, effect + 0xEu, 0u); /* 0x0C7C36 */
        wr8(m, effect + 0x2u, rd8(m, effect + 0x2u) | 0x40u); /* 0x0C7C3C */
        wr16(m, effect + 0x12u, rd16(m, parent + 0x12u)); /* 0x0C7C42 */
        wr16(m, effect + 0x12u, rd16(m, effect + 0x12u) + index + 2u); /* 0x0C7C4C */
        wr32(m, effect + 0x38u, rd32(m, 0x0C7CDCu + index * 4u)); /* 0x0C7C50 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C7C5A */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C7C60 */
        wr32(m, effect + 0x30u, parent); /* 0x0C7C66 */
        wr32(m, effect + 0x34u, rd32(m, sp + 0xEu)); /* 0x0C7C6A */
        wr8(m, effect + 0x14u, rd8(m, sp + 5u)); /* 0x0C7C70 */
        wr8(m, effect + 0x22u, 5u); /* 0x0C7C76 */
        r->d[0] = set_word(r->d[0], index + 2u); /* 0x0C7C48–0x0C7C4A */
        animate(m, r, 0x0C7C84u); /* 0x0C7C7C–0x0C7C84 */
        wr32(m, effect + 0x6u, rd32(m, sp + 0xAu)); /* 0x0C7C88 */
        wr32(m, effect + 0xAu, rd32(m, sp + 6u)); /* 0x0C7C8E */
        r->d[0] = set_word(r->d[0], rd16(m, 0x0C7D00u + index * 4u)); /* 0x0C7C94 */
        r->d[1] = set_word(r->d[1], rd16(m, 0x0C7D02u + index * 4u)); /* 0x0C7C9C */
        wr16(m, effect + 0x6u, rd16(m, effect + 6u) + (uint16_t)r->d[0]); /* 0x0C7CA4 */
        wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) + (uint16_t)r->d[1]); /* 0x0C7CA8 */
        wr32(m, effect + 0x2Cu, 0u); /* 0x0C7CAC */
        wr32(m, effect + 0x28u, 0u); /* 0x0C7CB0 */
        wr16(m, effect + 0x2Cu, rd16(m, 0x0C7D24u + index * 4u)); /* 0x0C7CB4 */
        wr16(m, effect + 0x28u, rd16(m, 0x0C7D26u + index * 4u)); /* 0x0C7CBE */
        wr16(m, effect + 0x24u, 0x10u); /* 0x0C7CC8 */
        wr8(m, effect + 0x26u, index); /* 0x0C7CCE */
        r->d[5] = set_word(r->d[5], index - 1u); /* 0x0C7CD2 */
    } while ((uint16_t)r->d[5] != 0xFFFFu);
    /* 0x0C7CD6 restore saved registers and return. */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[6] = rd32(m, r->a[7] + 28u);
    r->a[7] = sp + 4u;
    return 0;
}
