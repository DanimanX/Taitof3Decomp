/* ROM 0x096B04: step camera/player target position (A5+0x308E/0x3090 and scroll A5+0x3064/0x3068) 1 px toward table entry A5+0x3072 via 0x09743E; returns D0=-1 if reached or A5+0x3072==0, else D0=0. */
#include "pb_auto.h"

/* ROM 0x09743E: load (D0.w, D1.w) target offset pair from ROM table 0x097450 indexed by D0.w * 4. */
static int sub_09743E(const f3mem_t *m, f3regs_t *r)
{
    int32_t off = (int32_t)(int16_t)(uint16_t)r->d[0] * 4;
    uint16_t d1 = rd16(m, 0x00097452u + (uint32_t)off); /* 0x09743E move.w $97452(pc, d0.w*4), d1 */
    uint16_t d0 = rd16(m, 0x00097450u + (uint32_t)off); /* 0x097446 move.w $97450(pc, d0.w*4), d0 */

    r->d[1] = set_word(r->d[1], d1);
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                      /* 0x09744E rts */
    return 0;
}

int Pb_096B04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w, d1_w, d2_w;

    d0_w = rd16(m, a5 + 0x3072u);                       /* 0x096B04 move.w $3072(a5), d0 */
    r->d[0] = set_word(r->d[0], d0_w);
    if (d0_w == 0u) {                                   /* 0x096B08 beq.b $96b42 */
        r->d[0] = 0xFFFFFFFFu;                          /* 0x096B42 moveq #$ff, d0 */
        r->a[7] += 4u;                                  /* 0x096B44 rts */
        return 0;
    }

    push_long(m, r, 0x00096B0Eu);                       /* 0x096B0A bsr.w $9743e */
    sub_09743E(m, r);
    d0_w = (uint16_t)r->d[0];
    d1_w = (uint16_t)r->d[1];

    r->d[2] = 1u;                                       /* 0x096B0E moveq #$1, d2 */
    d2_w = 1u;
    d0_w = (uint16_t)(d0_w - rd16(m, a5 + 0x308Eu));    /* 0x096B10 sub.w $308e(a5), d0 */
    r->d[0] = set_word(r->d[0], d0_w);
    if (d0_w != 0u) {                                   /* 0x096B14 beq.b $96b22 */
        if ((int16_t)d0_w < 0) {                        /* 0x096B16 bpl.b $96b1a */
            d2_w = (uint16_t)(-(int16_t)d2_w);          /* 0x096B18 neg.w d2 */
            r->d[2] = set_word(r->d[2], d2_w);
        }
        wr16(m, a5 + 0x308Eu, (uint16_t)(rd16(m, a5 + 0x308Eu) + d2_w)); /* 0x096B1A add.w d2, $308e(a5) */
        wr16(m, a5 + 0x3064u, (uint16_t)(rd16(m, a5 + 0x3064u) + d2_w)); /* 0x096B1E add.w d2, $3064(a5) */
    }

    r->d[2] = 1u;                                       /* 0x096B22 moveq #$1, d2 */
    d2_w = 1u;
    d1_w = (uint16_t)(d1_w - rd16(m, a5 + 0x3090u));    /* 0x096B24 sub.w $3090(a5), d1 */
    r->d[1] = set_word(r->d[1], d1_w);
    if (d1_w != 0u) {                                   /* 0x096B28 beq.b $96b36 */
        if ((int16_t)d1_w < 0) {                        /* 0x096B2A bpl.b $96b2e */
            d2_w = (uint16_t)(-(int16_t)d2_w);          /* 0x096B2C neg.w d2 */
            r->d[2] = set_word(r->d[2], d2_w);
        }
        wr16(m, a5 + 0x3090u, (uint16_t)(rd16(m, a5 + 0x3090u) + d2_w)); /* 0x096B2E add.w d2, $3090(a5) */
        wr16(m, a5 + 0x3068u, (uint16_t)(rd16(m, a5 + 0x3068u) + d2_w)); /* 0x096B32 add.w d2, $3068(a5) */
    }

    if (d0_w != 0u || d1_w != 0u) {                     /* 0x096B36..0x096B3C tst.w d0 ; bne.b $96b3e ; tst.w d1 ; beq.b $96b42 */
        r->d[0] = 0u;                                   /* 0x096B3E moveq #$0, d0 */
    } else {
        r->d[0] = 0xFFFFFFFFu;                          /* 0x096B42 moveq #$ff, d0 */
    }
    r->a[7] += 4u;                                      /* 0x096B40 / 0x096B44 rts */
    return 0;
}
