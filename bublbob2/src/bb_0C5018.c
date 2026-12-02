/* ROM 0x0C5018: spawn a group of effects using the position table. */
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

int Bb_0C5018(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x471Fu); /* 0x0C5018 */
    r->a[0] = rd32(m, r->a[7] + 0x36u); /* 0x0C501C */
    r->d[3] = 0x0u; /* 0x0C5020 */
    r->d[4] = set_word(r->d[4], 0x14u); /* 0x0C5022 */

spawn_next:
    push_long(m, r, r->a[5] - 0x60B8u); /* 0x0C5026 */
    push_word(m, r, 0x40u); /* 0x0C502A */
    push_word(m, r, 0x2Bu); /* 0x0C502E */
    push_long(m, r, 0x0u); /* 0x0C5032 */
    push_long(m, r, 0x0C503Eu); /* 0x0C5038 */
    h_0174B2(m, r);
    r->a[6] = rd32(m, r->a[7]); /* 0x0C503E */
    r->a[7] = r->a[7] + 0xCu; /* 0x0C5040 */
    if (r->a[6] != 0x0u) /* 0x0C5044-0x0C504A */
        goto initialize_effect;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C504C */
    goto out; /* 0x0C5052 */

initialize_effect:
    wr8(m, r->a[6], 0x88u); /* 0x0C5056 */
    wr8(m, r->a[6] + 0x1u, 0x0u); /* 0x0C505A */
    wr8(m, r->a[6] + 0x2u, 0x0u); /* 0x0C5060 */
    wr16(m, r->a[6] + 0x4u, 0x0u); /* 0x0C5066 */
    wr16(m, r->a[6] + 0x10u, 0x0u); /* 0x0C506C */
    wr16(m, r->a[6] + 0x12u, 0x0u); /* 0x0C5072 */
    wr16(m, r->a[6] + 0x18u, 0x0u); /* 0x0C5078 */
    wr16(m, r->a[6] + 0x16u, 0x0u); /* 0x0C507E */
    wr8(m, r->a[6] + 0xEu, 0x0u); /* 0x0C5084 */
    wr32(m, r->a[6] + 0x38u, 0xC3324u); /* 0x0C508A */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C5092 */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C5098 */
    wr32(m, r->a[6] + 0x30u, r->a[0]); /* 0x0C509E */
    wr32(m, r->a[6] + 0x34u, rd32(m, r->a[7] + 0x32u)); /* 0x0C50A2 */
    wr8(m, r->a[6] + 0x14u, rd8(m, r->a[7] + 0x29u)); /* 0x0C50A8 */
    wr8(m, r->a[6] + 0x22u, 0x7u); /* 0x0C50AE */
    push_long(m, r, r->a[6]); /* 0x0C50B4 */
    push_long(m, r, 0x0C50BCu); /* 0x0C50B6 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C50BC */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[7] + 0x2Eu)); /* 0x0C50C0 */
    wr32(m, r->a[6] + 0xAu, rd32(m, r->a[7] + 0x2Au)); /* 0x0C50C6 */
    r->d[0] = 0x0u; /* 0x0C50CC */
    r->d[1] = 0x0u; /* 0x0C50CE */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] + 0x6E8Au)); /* 0x0C50D0 */
    wr8(m, r->a[5] + 0x6E8Au, rd8(m, r->a[5] + 0x6E8Au) + 0x1u); /* 0x0C50D4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0x0C5116u + (uint32_t)(int16_t)r->d[0])); /* 0x0C50D8 */
    if ((int8_t)r->d[1] >= 0) /* 0x0C50DC-0x0C50DE */
        goto apply_offset;
    wr8(m, r->a[5] + 0x6E8Au, 0u); /* 0x0C50E0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0xC5116u)); /* 0x0C50E4 */

apply_offset:
    r->d[0] = set_word(r->d[0], rd16(m, 0x0C5190u + (uint32_t)(int16_t)r->d[1] * 4u)); /* 0x0C50E8 */
    r->d[1] = set_word(r->d[1], rd16(m, 0x0C5192u + (uint32_t)(int16_t)r->d[1] * 4u)); /* 0x0C50F0 */
    wr16(m, r->a[6] + 0x6u, rd16(m, r->a[6] + 0x6u) + (uint16_t)r->d[0]); /* 0x0C50F8 */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[6] + 0xAu) + (uint16_t)r->d[1]); /* 0x0C50FC */
    wr16(m, r->a[6] + 0x24u, (uint16_t)r->d[3]); /* 0x0C5100 */
    wr8(m, r->a[6], rd8(m, r->a[6]) & ~ 0x4u); /* 0x0C5104 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[3] + 0x4u); /* 0x0C5108 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[4] - 1u); /* 0x0C510C */
    if ((uint16_t)r->d[4] != 0xFFFFu)
        goto spawn_next;

out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C5110 */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C5110 */
    r->d[2] = rd32(m, r->a[7] + 0x8u); /* 0x0C5110 */
    r->d[3] = rd32(m, r->a[7] + 0xCu); /* 0x0C5110 */
    r->d[4] = rd32(m, r->a[7] + 0x10u); /* 0x0C5110 */
    r->a[0] = rd32(m, r->a[7] + 0x14u); /* 0x0C5110 */
    r->a[1] = rd32(m, r->a[7] + 0x18u); /* 0x0C5110 */
    r->a[2] = rd32(m, r->a[7] + 0x1Cu); /* 0x0C5110 */
    r->a[6] = rd32(m, r->a[7] + 0x20u); /* 0x0C5110 */
    r->a[7] += 36u; /* 0x0C5110 */
    r->a[7] += 4u; /* 0x0C5114 */
    return 0;
}
