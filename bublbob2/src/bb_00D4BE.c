/* ROM 0x00D4BE: iterate over the 2 player slots (A6 = A5-0x42B8 + 0x200*p,
 * A4 = A5-0x36B8 + 0x80*p) and dispatch each via A5+0x184+p*2 (jump table
 * 0x00D504); player 1 (d6 == 0) is skipped if A5-0x7E56{11:3} != 0.
 * Exercised cases: 0 (0x00D522), 1 (0x00D57A).
 * fixed: entry movem.l d0-d7/a0-a4/a6 = 56-byte frame (was 52, bytes never written), the d6-d7/a4/a6 save written, and the 0xA01F Line-A SR = live SR | mask | computed CCR.
 */
#include "bb_auto.h"

/* ROM 0x019852: queue a 32-word palette DMA copy to 0x445000 + (pal << 8)
 * from 0x01988C + (bank << 7) via Line-A 0xA01F (0x0EA2BC -> 0x0ED85C). */
static int h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint32_t sp0 = r->a[7];
    uint16_t d0 = (uint16_t)(rd16(m, sp0 + 6u) << 8);
    uint16_t d1 = (uint16_t)(rd16(m, sp0 + 4u) << 7);
    uint16_t ccr = 0u;
    uint32_t frame_a6;

    /* SR at the Line-A trap: 0x019860 lsl.w #7,d1 is the last flag setter;
     * the exception raises the mask to 7 and keeps S, then the pushed SR. */
    if ((rd16(m, sp0 + 4u) >> 9) & 1u)
        ccr |= 0x11u;                       /* X and C */
    if (d1 & 0x8000u)
        ccr |= 0x08u;                       /* N */
    if (d1 == 0u)
        ccr |= 0x04u;                       /* Z */
    if ((rd16(m, sp0 + 4u) >> 8) != 0u && (rd16(m, sp0 + 4u) >> 8) != 0xFFu)
        ccr |= 0x02u;                       /* V: sign changed during the shift */

    r->a[7] = sp0 - 8u;
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);

    push_long(m, r, 0x0001988Cu + (uint32_t)(int32_t)(int16_t)d1);
    push_long(m, r, 0x00445000u + (uint32_t)(int32_t)(int16_t)d0);
    push_word(m, r, 0x0020u);
    push_word(m, r, 4u);
    push_word(m, r, 4u);
    push_word(m, r, 4u);

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)((r->sr & 0xFF00u) | 0x0700u | ccr));
    wr32(m, r->a[7] + 2u, 0x00019882u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, set_word(sv_d0, d0));
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0ED85C(m, r) < 0)
        return -1;

    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);
    r->a[7] = sp0 - 8u;
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp0 + 4u;
    return 0;
}

/* ROM 0x00E824: sprite animation step (using corrected beq sense at 0x00E852:
 * (0,0) chains to the following script, (0,n!=0) sets bit 7 of +2 and loops). */
static void h_00E824(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = rd32(m, a6 + 0x1Eu);
    uint16_t d0, t;

    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x80u));
    for (;;) {
        t = (uint16_t)(rd16(m, a6 + 0x24u) - 1u);
        wr16(m, a6 + 0x24u, t);
        if (!(t & 0x8000u))
            break;
        for (;;) {
            d0 = (uint16_t)(rd16(m, a6 + 0x22u) + 1u);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u) != 0u) {
                wr16(m, a6 + 0x22u, d0);
                wr16(m, a6 + 0x24u, rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 4u));
                break;
            }
            if (rd16(m, a0 + 2u + (uint32_t)(int32_t)(int16_t)d0 * 4u) != 0u) {
                wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x80u));
            } else {
                a0 = a0 + 4u + (uint32_t)(int32_t)(int16_t)d0 * 4u;
                wr32(m, a6 + 0x1Eu, a0);
            }
            wr16(m, a6 + 0x22u, 0xFFFFu);
        }
    }
    r->a[0] = a0;
    r->a[7] += 4u;
}

/* ROM 0x00D754: run the continue overlay animation and sprite updates. */
static int h_00D754(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000D758u);
    h_00E824(m, r);
    push_long(m, r, 0x0000D75Cu);
    if (Bb_00D766(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000D760u);
    if (Bb_00D88E(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000D764u);
    if (Bb_00D92C(m, r) < 0)
        return -1;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x00D69A: state 1 - slide overlay in horizontally and update sprites. */
static int h_00D69A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    int32_t d7_s = (int32_t)(int16_t)r->d[7];
    uint16_t t;

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));
    t = (uint16_t)(rd16(m, a6 + 0x1Cu) - 1u);
    wr16(m, a6 + 0x1Cu, t);
    if ((t & 0x8000u) == 0u) {
        uint32_t step = (uint32_t)((int32_t)(int16_t)rd16(m, a6 + 0x1Au) << 8);
        r->d[0] = step;
        wr32(m, a6 + 0x2Eu, rd32(m, a6 + 0x2Eu) + step);
        return h_00D754(m, r);
    }
    wr8(m, a5 + 0x0185u + (uint32_t)(d7_s * 2), 2u);
    wr16(m, a6 + 0x1Cu, 0x00B4u);
    wr32(m, a6 + 0x1Eu, 0x0000DA14u);
    wr16(m, a6 + 0x24u, 0u);
    wr16(m, a6 + 0x22u, 0xFFFFu);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x00D5BC: initialize the 8 sprite slots of the continue overlay and
 * queue palette DMA via 0x019852, then enter state 1 (0x00D69A). */
static int h_00D5BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint32_t a0;
    int32_t d7_s = (int32_t)(int16_t)r->d[7];
    uint16_t d0, d1;
    int i;

    wr16(m, a6 + 0x30u, 0u);
    wr16(m, a6 + 0x1Au, rd16(m, 0x0000D686u + (uint32_t)(d7_s * 8)));
    wr16(m, a6 + 0x1Cu, rd16(m, 0x0000D688u + (uint32_t)(d7_s * 8)));
    wr32(m, a6 + 0x32u, 0x00D60000u);
    wr32(m, a6 + 0x1Eu, 0x0000D9F8u);
    wr16(m, a6 + 0x24u, 0u);
    wr16(m, a6 + 0x22u, 0xFFFFu);
    d0 = rd16(m, a4 + 0x6Eu);
    wr16(m, a6 + 0x2Au, d0);
    d1 = rd16(m, a4 + 0x66u);
    wr16(m, a6 + 0x2Cu, d1);
    d0 = (uint16_t)(d0 + d1);
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[7]);
    push_word(m, r, d0);
    push_long(m, r, 0x0000D60Au);
    if (h_019852(m, r) < 0)
        return -1;
    r->a[7] += 4u;

    a0 = r->a[0];
    wr8(m, a0, 0x80u);
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000D694u + (uint32_t)d7_s));
    wr16(m, a0 + 0x12u, 0x0400u);
    wr8(m, a0, (uint8_t)((rd8(m, a0) & ~0x10u) | ((r->d[7] & 1u) << 4)));

    a0 += 0x40u;
    wr8(m, a0, 0x80u);
    d0 = rd16(m, a4 + 0x6Eu);
    r->d[0] = set_word(r->d[0], d0);
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000D696u + (uint32_t)(int32_t)(int16_t)d0));
    wr16(m, a0 + 0x12u, 0x03FFu);

    a0 += 0x40u;
    wr8(m, a0, 0x84u);
    wr8(m, a0 + 0x0Eu, 0x6Eu);
    wr16(m, a0 + 0x12u, 0x0401u);

    for (i = 0; i < 5; i++) {
        a0 += 0x40u;
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));
    }
    r->a[0] = a0;
    wr8(m, a5 + 0x0185u + (uint32_t)(d7_s * 2), 1u);
    return h_00D69A(m, r);
}

/* ROM 0x00D57A: player continue overlay state machine. */
static int h_00D57A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t d7_s = (int32_t)(int16_t)r->d[7];
    uint32_t d0;

    if (rd8(m, a5 - 0x3263u) == 0u && rd16(m, a5 - 0x7DDEu) != 0u) {
        wr16(m, a5 + 0x0184u + (uint32_t)(d7_s * 2), 0x0200u);
        r->a[7] += 4u;
        return 0;
    }
    d0 = rd8(m, a5 + 0x0185u + (uint32_t)(d7_s * 2));
    r->d[0] = d0;
    switch (d0) {
    case 0:
        r->a[0] = r->a[6];
        wr16(m, r->a[6] + 0x2Eu, rd16(m, 0x0000D684u + (uint32_t)(d7_s * 8)));
        return h_00D5BC(m, r);
    case 1:
        return h_00D69A(m, r);
    default:
        return -1;
    }
}

int Bb_00D4BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t sv_d[8], sv_a[7];
    uint32_t d7 = 0u, a6 = a5 - 0x42B8u, a4 = a5 - 0x36B8u;
    uint16_t d6 = 1u;
    int i;

    for (i = 0; i < 8; i++)
        sv_d[i] = r->d[i];
    for (i = 0; i < 7; i++)
        sv_a[i] = r->a[i];

    r->a[7] = sp - 56u;                                /* 0x00D4BE movem.l d0-d7/a0-a4/a6,-(a7) */
    for (i = 0; i < 8; i++)                            /* 14 registers, lowest at the lowest address */
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv_d[i]);
    for (i = 0; i < 5; i++)
        wr32(m, r->a[7] + 32u + (uint32_t)i * 4u, sv_a[i]);
    wr32(m, r->a[7] + 52u, sv_a[6]);
    for (;;) {
        if (d6 != 0u || (rd16(m, a5 - 0x7E56u) & 0x001Cu) == 0u) { /* 0x00D4CE-0x00D4D8 */
            uint32_t d0 = rd8(m, a5 + 0x0184u + (uint32_t)(int32_t)(int16_t)d7 * 2u); /* 0x00D4DA-0x00D4DC */
            uint32_t lp_d6 = (r->d[6] & 0xFFFF0000u) | d6;
            r->d[0] = d0;
            r->d[6] = lp_d6;
            r->d[7] = d7;
            r->a[4] = a4;
            r->a[6] = a6;
            r->a[7] -= 16u;                            /* 0x00D4E2 movem.l d6-d7/a4/a6,-(a7) */
            wr32(m, r->a[7] + 0u, lp_d6);
            wr32(m, r->a[7] + 4u, d7);
            wr32(m, r->a[7] + 8u, a4);
            wr32(m, r->a[7] + 12u, a6);
            push_long(m, r, 0x0000D4ECu);              /* 0x00D4E6 jsr ([$d504,pc,d0.w*4]) */
            switch (d0) {
            case 0:
                if (Bb_00D522(m, r) < 0)
                    return -1;
                break;
            case 1:
                if (h_00D57A(m, r) < 0)
                    return -1;
                break;
            default:
                return -1;
            }
            r->a[7] += 16u;                            /* 0x00D4EC movem.l (a7)+,d6-d7/a4/a6 */
            d6 = (uint16_t)lp_d6;
            r->d[6] = lp_d6;
        }
        d7 += 1u;                                      /* 0x00D4F0 */
        a6 += 0x200u;                                  /* 0x00D4F2 */
        a4 += 0x80u;                                   /* 0x00D4F6 */
        d6 = (uint16_t)(d6 - 1u);                      /* 0x00D4FA dbra d6,$d4ce */
        if (d6 == 0xFFFFu)
            break;
    }

    for (i = 0; i < 8; i++)                            /* 0x00D4FE movem.l (a7)+ */
        r->d[i] = sv_d[i];
    for (i = 0; i < 5; i++)
        r->a[i] = sv_a[i];
    r->a[6] = sv_a[6];
    r->a[7] = sp + 4u;                                 /* 0x00D502 rts */
    return 0;
}
