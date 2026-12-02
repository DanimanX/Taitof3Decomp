/* ROM 0x00E1CE: update the character-select HUD tiles (+4, +0x4E, +0x44) and
 * queue the player's palette via 0x019852 (Line-A 0xA01F -> 0x0ED85C) for
 * character +0x2A and variant +0x2C. */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x019852: queue palette DMA (Line-A 0xA01F -> 0x0EA2BC -> 0x0ED85C)
 * for player slot arg2 (dest 0x445000 + (arg2<<8)) and palette arg1
 * (src 0x01988C + (arg1<<7)). Preserves all registers except SP (+4). */
static int h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint16_t w0 = (uint16_t)(rd16(m, sp + 6u) << 8); /* 0x019856-0x01985A */
    uint16_t w1 = (uint16_t)(rd16(m, sp + 4u) << 7); /* 0x01985C-0x019860 */
    uint32_t frame_a6;

    r->a[7] = sp - 36u;
    frame_a6 = r->a[7];
    wr32(m, frame_a6 + 0x18u, 0x0001988Cu + SX(w1)); /* 0x019862 */
    wr32(m, frame_a6 + 0x14u, 0x00445000u + SX(w0)); /* 0x019866 */
    wr16(m, frame_a6 + 0x12u, 0x0020u);                /* 0x01986E */
    wr16(m, frame_a6 + 0x10u, 0x0004u);                /* 0x019872 */
    wr16(m, frame_a6 + 0x0Eu, 0x0004u);                /* 0x019876 */
    wr16(m, frame_a6 + 0x0Cu, 0x0004u);                /* 0x01987A */
    wr16(m, frame_a6 + 0x0Au, 0x0080u);                /* 0x01987E Line-A 0xA01F */
    wr32(m, frame_a6 + 0x06u, 0x00019880u);
    wr16(m, frame_a6 + 0x04u, (uint16_t)r->sr);
    wr32(m, frame_a6 + 0x00u, sv_a6);
    r->a[6] = frame_a6;
    push_long(m, r, 0x000EA2DAu);                      /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[6] = sv_a6;
    r->a[7] = sp + 4u;                                 /* 0x01988A rts */
    return 0;
}

int Bb_00E1CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d7 = (uint16_t)r->d[7];
    uint16_t d0, d1;

    d0 = (uint16_t)(rd16(m, a6 + 0x2Au) + rd16(m, a6 + 0x2Cu)); /* 0x00E1CE-0x00E1D2 */
    wr16(m, a6 + 4u, rd16(m, 0x0000E210u + SX(d0) * 2u));       /* 0x00E1D6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, d7);                                         /* 0x00E1DC */
    push_word(m, r, d0);                                         /* 0x00E1DE */
    push_long(m, r, 0x0000E1E6u);                                /* 0x00E1E0 jsr 0x019852 */
    if (h_019852(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                               /* 0x00E1E6 */

    d0 = rd16(m, a6 + 0x2Au);                                    /* 0x00E1EA */
    wr8(m, a6 + 0x4Eu, rd8(m, 0x0000E242u + SX(d0)));            /* 0x00E1EE */
    d0 = (uint16_t)(d0 + rd16(m, a6 + 0x2Cu));                   /* 0x00E1F4 */
    d1 = (rd16(m, 0x000FFFFEu) == 1u) ? 0xFFF8u : 0u;            /* 0x00E1F8-0x00E204 */
    d0 = (uint16_t)(d0 + d1);                                    /* 0x00E206 */
    wr16(m, a6 + 0x44u, rd16(m, 0x0000E232u + SX(d0) * 2u));     /* 0x00E208 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                               /* 0x00E20E rts */
    return 0;
}
