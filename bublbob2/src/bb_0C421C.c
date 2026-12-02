/* ROM 0x0C421C: spawn a directional effect with an offset and initial velocity. */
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

int Bb_0C421C(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x411Fu); /* 0x0C421C */
    r->a[0] = rd32(m, r->a[7] + 0x2Eu); /* 0x0C4220 */
    push_long(m, r, r->a[5] - 0x60B8u); /* 0x0C4224 */
    push_word(m, r, 0x40u); /* 0x0C4228 */
    push_word(m, r, 0x2Bu); /* 0x0C422C */
    push_long(m, r, 0x0u); /* 0x0C4230 */
    push_long(m, r, 0x0C423Cu); /* 0x0C4236 */
    h_0174B2(m, r);
    r->a[6] = rd32(m, r->a[7]); /* 0x0C423C */
    r->a[7] = r->a[7] + 0xCu; /* 0x0C423E */
    if (r->a[6] != 0x0u) /* 0x0C4242-0x0C4248 */
        goto initialize_effect;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C424A */
    goto out; /* 0x0C4250 */

initialize_effect:
    wr8(m, r->a[6], 0x8Cu); /* 0x0C4254 */
    wr8(m, r->a[6] + 0x1u, 0x0u); /* 0x0C4258 */
    wr8(m, r->a[6] + 0x2u, 0x0u); /* 0x0C425E */
    wr16(m, r->a[6] + 0x4u, 0x0u); /* 0x0C4264 */
    wr16(m, r->a[6] + 0x10u, 0x0u); /* 0x0C426A */
    wr16(m, r->a[6] + 0x12u, 0x0u); /* 0x0C4270 */
    wr16(m, r->a[6] + 0x18u, 0x0u); /* 0x0C4276 */
    wr8(m, r->a[6] + 0xEu, 0x0u); /* 0x0C427C */
    wr32(m, r->a[6] + 0x38u, 0xC3230u); /* 0x0C4282 */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C428A */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C4290 */
    wr32(m, r->a[6] + 0x30u, r->a[0]); /* 0x0C4296 */
    wr32(m, r->a[6] + 0x34u, rd32(m, r->a[7] + 0x2Au)); /* 0x0C429A */
    wr8(m, r->a[6] + 0x14u, rd8(m, r->a[7] + 0x21u)); /* 0x0C42A0 */
    wr8(m, r->a[6] + 0x22u, 0x0u); /* 0x0C42A6 */
    push_long(m, r, r->a[6]); /* 0x0C42AC */
    push_long(m, r, 0x0C42B4u); /* 0x0C42AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C42B4 */
    wr8(m, r->a[6] + 0x23u, 0u); /* 0x0C42B8 */
    wr16(m, r->a[6] + 0x26u, 0u); /* 0x0C42BC */
    r->d[0] = set_word(r->d[0], 0x20u); /* 0x0C42C0 */
    wr8(m, r->a[6] + 0x25u, (uint8_t)r->d[0]); /* 0x0C42C4 */
    wr8(m, r->a[6] + 0x28u, (uint8_t)r->d[0]); /* 0x0C42C8 */
    r->d[1] = 0x130000u; /* 0x0C42CC */
    r->d[2] = 0xFFC60000u; /* 0x0C42D2 */
    if ((rd8(m, r->a[0] + 0x3u) & 0x1u) == 0u) /* 0x0C42D8-0x0C42DE */
        goto set_angle;
    r->d[0] = set_word(r->d[0], 0x60u); /* 0x0C42E0 */
    wr8(m, r->a[6] + 0x25u, (uint8_t)r->d[0]); /* 0x0C42E4 */
    wr8(m, r->a[6] + 0x28u, (uint8_t)r->d[0]); /* 0x0C42E8 */
    r->d[1] = 0u - r->d[1]; /* 0x0C42EC */
    wr8(m, r->a[6], rd8(m, r->a[6]) | 0x2u); /* 0x0C42EE */
    wr8(m, r->a[6] + 0x23u, 0x1u); /* 0x0C42F2 */

set_angle:
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0C42F8 */
    push_word(m, r, 0x10u); /* 0x0C42FA */
    push_long(m, r, 0x0u); /* 0x0C42FE */
    push_long(m, r, 0x0u); /* 0x0C4304 */
    push_long(m, r, 0x0C4310u); /* 0x0C430A */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7] + 0x4u); /* 0x0C4310 */
    r->d[3] = rd32(m, r->a[7]); /* 0x0C4314 */
    r->a[7] += 0xCu; /* 0x0C4316 */
    wr32(m, r->a[6] + 0x2Cu, r->d[0]); /* 0x0C431A */
    wr32(m, r->a[6] + 0x28u, r->d[3]); /* 0x0C431E */
    r->d[1] = r->d[1] + rd32(m, r->a[7] + 0x26u); /* 0x0C4322 */
    wr32(m, r->a[6] + 0x6u, r->d[1]); /* 0x0C4326 */
    r->d[2] = r->d[2] + rd32(m, r->a[7] + 0x22u); /* 0x0C432A */
    wr32(m, r->a[6] + 0xAu, r->d[2]); /* 0x0C432E */

out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C4332 */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C4332 */
    r->d[2] = rd32(m, r->a[7] + 0x8u); /* 0x0C4332 */
    r->d[3] = rd32(m, r->a[7] + 0xCu); /* 0x0C4332 */
    r->d[4] = rd32(m, r->a[7] + 0x10u); /* 0x0C4332 */
    r->a[0] = rd32(m, r->a[7] + 0x14u); /* 0x0C4332 */
    r->a[6] = rd32(m, r->a[7] + 0x18u); /* 0x0C4332 */
    r->a[7] += 28u; /* 0x0C4332 */
    r->a[7] += 4u; /* 0x0C4336 */
    return 0;
}
