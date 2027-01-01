/* ROM 0x09C2C2: step sprite angle towards 0x200, draw frame, and advance to script 0x9C4C4 / state 0x9C306 when angle reaches 0x200. */
#include "pb_auto.h"

/* ROM 0x09C37A: step word angle A4+0x18 by +/-0x20 toward ((uint8_t)A4[0x1A]) << 9, masked to 0x3FF. */
static int sub_09C37A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w = rd16(m, a4 + 0x1Au);             /* 0x09C37A move.w $1a(a4), d0 */
    uint32_t d1 = 0x00000020u;                      /* 0x09C382 moveq #$20, d1 */
    uint16_t d2w = rd16(m, a4 + 0x18u);             /* 0x09C384 move.w $18(a4), d2 */
    uint16_t diff;

    d0w &= 0xFF00u;                                 /* 0x09C37E clr.b d0 */
    d0w = (uint16_t)(d0w << 1);                     /* 0x09C380 lsl.w #$1, d0 */
    diff = (uint16_t)(d0w - d2w);                   /* 0x09C388 sub.w d2, d0 */
    r->d[0] = set_word(r->d[0], diff);

    if (diff != 0u) {                               /* 0x09C38A beq.b $9c39a */
        if ((int16_t)diff < 0) {                    /* 0x09C38C bpl.b $9c390 */
            d1 = set_word(d1, (uint16_t)(-(int16_t)(uint16_t)d1)); /* 0x09C38E neg.w d1 */
        }
        d2w = (uint16_t)(d2w + (uint16_t)d1);       /* 0x09C390 add.w d1, d2 */
        d2w &= 0x03FFu;                             /* 0x09C392 andi.w #$3ff, d2 */
        wr16(m, a4 + 0x18u, d2w);                   /* 0x09C396 move.w d2, $18(a4) */
    }

    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;                                  /* 0x09C39A rts */
    return 0;
}

int Pb_09C2C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t a0;

    if (rd8(m, a4 + 0x1Au) == 0u) {                 /* 0x09C2C2 tst.b $1a(a4) ; 0x09C2C6 bne.b $9c2ce */
        wr8(m, a4 + 0x1Au, 1u);                     /* 0x09C2C8 move.b #$1, $1a(a4) */
    }

    push_long(m, r, 0x0009C2D2u);                   /* 0x09C2CE bsr.w $9c37a */
    sub_09C37A(m, r);

    push_long(m, r, 0x0009C2D6u);                   /* 0x09C2D2 bsr.w $9c39c */
    if (Pb_09C39C(m, r) != 0) {
        return -1;
    }

    if (rd16(m, a4 + 0x18u) != 0x0200u) {           /* 0x09C2D6 cmpi.w #$200, $18(a4) ; 0x09C2DC bne.b $9c2ba */
        r->pc = 0x0009C2BAu;
        return 0;
    }

    wr16(m, a4 + 0x22u, 0x01A3u);                   /* 0x09C2DE move.w #$1a3, $22(a4) */
    push_long(m, r, a4);                            /* 0x09C2E4 move.l a4, -(a7) */
    push_long(m, r, 0x0009C4C4u);                   /* 0x09C2E6 move.l #$9c4c4, -(a7) */
    push_long(m, r, 0x0009C2F2u);                   /* 0x09C2EC jsr $8a414.l */
    if (Pb_08A414(m, r) != 0) {
        return -1;
    }
    r->a[7] += 8u;                                  /* 0x09C2F2 addq.w #$8, a7 */
    a0 = rd32(m, a4 + 4u);                          /* 0x09C2F4 movea.l $4(a4), a0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a0 + 4u));          /* 0x09C2F8 move.l $4(a0), $1c(a4) */
    r->a[0] = a0;
    wr32(m, a6, 0x0009C306u);                       /* 0x09C2FE move.l #$9c306, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x09C304 rts */
    r->a[7] += 4u;
    return 0;
}
