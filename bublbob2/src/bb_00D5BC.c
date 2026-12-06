/* ROM 0x00D5BC: initialize the 8 sprite slots of a player's continue overlay
 * (A6/A0, A4 = player, D7 = player index), queue palette DMA via 0x019852,
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * set state A5+0x185+D7*2 = 1, and tail-branch into 0x00D69A. */
#include "bb_auto.h"

/* ROM 0x019852: queue a 32-word palette DMA copy to 0x445000 + (pal << 8)
 * from 0x01988C + (bank << 7) via Line-A 0xA01F (0x0EA2BC -> 0x0ED85C). */
static int h_019852(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint32_t sp0 = r->a[7];
    uint16_t d0 = (uint16_t)(rd16(m, sp0 + 6u) << 8);  /* 0x019856-0x01985A */
    uint16_t d1 = (uint16_t)(rd16(m, sp0 + 4u) << 7);  /* 0x01985C-0x019860 */
    uint32_t frame_a6;

    r->a[7] = sp0 - 8u;                                /* 0x019852 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);

    push_long(m, r, 0x0001988Cu + (uint32_t)(int32_t)(int16_t)d1); /* 0x019862 */
    push_long(m, r, 0x00445000u + (uint32_t)(int32_t)(int16_t)d0); /* 0x019866 */
    push_word(m, r, 0x0020u);                          /* 0x01986E */
    push_word(m, r, 4u);                               /* 0x019872 */
    push_word(m, r, 4u);                               /* 0x019876 */
    push_word(m, r, 4u);                               /* 0x01987A */

    r->a[7] -= 8u;                                     /* 0x01987E dc.w $a01f -> 0x0EA2BC */
    wr16(m, r->a[7] + 0u, 0x2000u);
    wr32(m, r->a[7] + 2u, 0x00019882u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, set_word(sv_d0, d0));
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;
    r->a[0] = 0x00019882u;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x00019882u - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);                      /* 0x0EA2D4 jsr 0x0ED85C */
    if (Bb_0ED85C(m, r) < 0)
        return -1;

    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);
    r->a[7] = sp0 - 8u;                                /* 0x019882 */
    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x019886 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp0 + 4u;                                /* 0x01988A rts */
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

int Bb_00D5BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a6 = r->a[6];
    uint32_t a0;
    int32_t d7_s = (int32_t)(int16_t)r->d[7];
    uint16_t d0, d1;
    int i;

    wr16(m, a6 + 0x30u, 0u);                           /* 0x00D5BC */
    wr16(m, a6 + 0x1Au, rd16(m, 0x0000D686u + (uint32_t)(d7_s * 8))); /* 0x00D5C2 */
    wr16(m, a6 + 0x1Cu, rd16(m, 0x0000D688u + (uint32_t)(d7_s * 8))); /* 0x00D5CA */
    wr32(m, a6 + 0x32u, 0x00D60000u);                  /* 0x00D5D2 */
    wr32(m, a6 + 0x1Eu, 0x0000D9F8u);                  /* 0x00D5DA */
    wr16(m, a6 + 0x24u, 0u);                           /* 0x00D5E2 */
    wr16(m, a6 + 0x22u, 0xFFFFu);                      /* 0x00D5E8 */
    d0 = rd16(m, a4 + 0x6Eu);                          /* 0x00D5EE */
    wr16(m, a6 + 0x2Au, d0);                           /* 0x00D5F2 */
    d1 = rd16(m, a4 + 0x66u);                          /* 0x00D5F6 */
    wr16(m, a6 + 0x2Cu, d1);                           /* 0x00D5FA */
    d0 = (uint16_t)(d0 + d1);                          /* 0x00D5FE */
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[7]);                /* 0x00D600 */
    push_word(m, r, d0);                               /* 0x00D602 */
    push_long(m, r, 0x0000D60Au);                      /* 0x00D604 jsr $19852 */
    if (h_019852(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x00D60A adda.w #$4,a7 */

    a0 = r->a[0];
    wr8(m, a0, 0x80u);                                 /* 0x00D60E */
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000D694u + (uint32_t)d7_s)); /* 0x00D612 */
    wr16(m, a0 + 0x12u, 0x0400u);                      /* 0x00D61C */
    wr8(m, a0, (uint8_t)((rd8(m, a0) & ~0x10u) | ((r->d[7] & 1u) << 4))); /* 0x00D622 */

    a0 += 0x40u;                                       /* 0x00D626 */
    wr8(m, a0, 0x80u);                                 /* 0x00D62A */
    d0 = rd16(m, a4 + 0x6Eu);                          /* 0x00D62E */
    r->d[0] = set_word(r->d[0], d0);
    wr8(m, a0 + 0x0Eu, rd8(m, 0x0000D696u + (uint32_t)(int32_t)(int16_t)d0)); /* 0x00D632 */
    wr16(m, a0 + 0x12u, 0x03FFu);                      /* 0x00D638 */

    a0 += 0x40u;                                       /* 0x00D63E */
    wr8(m, a0, 0x84u);                                 /* 0x00D642 */
    wr8(m, a0 + 0x0Eu, 0x6Eu);                         /* 0x00D646 */
    wr16(m, a0 + 0x12u, 0x0401u);                      /* 0x00D64C */

    for (i = 0; i < 5; i++) {                          /* 0x00D652-0x00D676 */
        a0 += 0x40u;
        wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));
    }
    r->a[0] = a0;
    wr8(m, a5 + 0x0185u + (uint32_t)(d7_s * 2), 1u);   /* 0x00D67A */
    return h_00D69A(m, r);                             /* 0x00D682 bra.b $d69a */
}
