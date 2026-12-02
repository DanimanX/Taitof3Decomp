/* ROM 0x0C5AB0: spawn six effects with table-driven positions and velocities. */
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

int Bb_0C5AB0(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x470Fu); /* 0x0C5AB0 */
    r->a[0] = rd32(m, r->a[7] + 0x32u); /* 0x0C5AB4 */
    r->d[3] = set_word(r->d[3], 0x5u); /* 0x0C5AB8 */

spawn_next:
    push_long(m, r, r->a[5] - 0x60B8u); /* 0x0C5ABC */
    push_word(m, r, 0x40u); /* 0x0C5AC0 */
    push_word(m, r, 0x2Bu); /* 0x0C5AC4 */
    push_long(m, r, 0x0u); /* 0x0C5AC8 */
    push_long(m, r, 0x0C5AD4u); /* 0x0C5ACE */
    h_0174B2(m, r);
    r->a[6] = rd32(m, r->a[7]); /* 0x0C5AD4 */
    r->a[7] = r->a[7] + 0xCu; /* 0x0C5AD6 */
    if (r->a[6] != 0x0u) /* 0x0C5ADA-0x0C5AE0 */
        goto initialize_effect;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C5AE2 */
    goto out; /* 0x0C5AE8 */

initialize_effect:
    wr8(m, r->a[6], 0x8Cu); /* 0x0C5AEC */
    wr8(m, r->a[6] + 0x1u, 0x0u); /* 0x0C5AF0 */
    wr8(m, r->a[6] + 0x2u, 0x0u); /* 0x0C5AF6 */
    wr16(m, r->a[6] + 0x4u, 0x0u); /* 0x0C5AFC */
    wr16(m, r->a[6] + 0x10u, 0x0u); /* 0x0C5B02 */
    wr16(m, r->a[6] + 0x12u, 0x0u); /* 0x0C5B08 */
    wr16(m, r->a[6] + 0x18u, 0x1717u); /* 0x0C5B0E */
    wr16(m, r->a[6] + 0x16u, 0x0u); /* 0x0C5B14 */
    wr8(m, r->a[6] + 0x1u, rd8(m, r->a[6] + 0x1u) | 0x80u); /* 0x0C5B1A */
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) | 0x40u); /* 0x0C5B20 */
    wr8(m, r->a[6] + 0xEu, 0x0u); /* 0x0C5B26 */
    wr32(m, r->a[6] + 0x38u, 0xC3384u); /* 0x0C5B2C */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C5B34 */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C5B3A */
    wr32(m, r->a[6] + 0x30u, r->a[0]); /* 0x0C5B40 */
    wr32(m, r->a[6] + 0x34u, rd32(m, r->a[7] + 0x2Eu)); /* 0x0C5B44 */
    wr8(m, r->a[6] + 0x14u, rd8(m, r->a[7] + 0x25u)); /* 0x0C5B4A */
    wr8(m, r->a[6] + 0x22u, 0x0u); /* 0x0C5B50 */
    push_long(m, r, r->a[6]); /* 0x0C5B56 */
    push_long(m, r, 0x0C5B5Eu); /* 0x0C5B58 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C5B5E */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[7] + 0x2Au)); /* 0x0C5B62 */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[7] + 0x26u)); /* 0x0C5B68 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0C5BC0u + (uint32_t)(int16_t)r->d[3] * 4u)); /* 0x0C5B6E */
    r->d[1] = set_word(r->d[1], rd16(m, 0x0C5BC2u + (uint32_t)(int16_t)r->d[3] * 4u)); /* 0x0C5B76 */
    wr16(m, r->a[6] + 0x6u, rd16(m, r->a[6] + 0x6u) + (uint16_t)r->d[0]); /* 0x0C5B7E */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[6] + 0xAu) + (uint16_t)r->d[1]); /* 0x0C5B82 */
    r->d[0] = 0x0u; /* 0x0C5B86 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0x0C5BD8u + (uint32_t)(int16_t)r->d[3])); /* 0x0C5B88 */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0C5B8C */
    push_word(m, r, 0x80u); /* 0x0C5B8E */
    push_long(m, r, 0x0u); /* 0x0C5B92 */
    push_long(m, r, 0x0u); /* 0x0C5B98 */
    push_long(m, r, 0x0C5BA4u); /* 0x0C5B9E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 0x4u); /* 0x0C5BA4 */
    r->d[1] = rd32(m, r->a[7]); /* 0x0C5BA8 */
    r->a[7] += 0xCu; /* 0x0C5BAA */
    wr32(m, r->a[6] + 0x2Cu, r->d[0]); /* 0x0C5BAE */
    wr32(m, r->a[6] + 0x28u, r->d[1]); /* 0x0C5BB2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[3] - 1u); /* 0x0C5BB6 */
    if ((uint16_t)r->d[3] != 0xFFFFu)
        goto spawn_next;

out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C5BBA */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C5BBA */
    r->d[2] = rd32(m, r->a[7] + 0x8u); /* 0x0C5BBA */
    r->d[3] = rd32(m, r->a[7] + 0xCu); /* 0x0C5BBA */
    r->a[0] = rd32(m, r->a[7] + 0x10u); /* 0x0C5BBA */
    r->a[1] = rd32(m, r->a[7] + 0x14u); /* 0x0C5BBA */
    r->a[2] = rd32(m, r->a[7] + 0x18u); /* 0x0C5BBA */
    r->a[6] = rd32(m, r->a[7] + 0x1Cu); /* 0x0C5BBA */
    r->a[7] += 32u; /* 0x0C5BBA */
    r->a[7] += 4u; /* 0x0C5BBE */
    return 0;
}
