/* ROM 0x1476B4: animate the 32 particle records at A4+0x2444 (0x20 bytes
 * each). Each live record (long +0x1C non-zero and a non-zero frame index at
 * +0x00) places one sprite through the 0x10-byte table at 0x1477A2:
 *
 *   1476B4  A2 = table 0x1477A2, A3 = A4+0x2444, D7 = 0x1F
 *   1476C0  skip a record whose +0x1C or +0x00 long is zero
 *   1476CE  A1 = table + (long +0x00) * 0x10
 *   1476D4  dX = pos(+0x04,+0x08) - A4(+0x04..+0x10), the second delta with
 *           the +0xC/+0x10 copy; both scaled by sext16(A4+0x14) >> 7 (muls.l
 *           keeps the low 32 bits) and added twice, once with the +4/+8 pair
 *   147722  +0x8000 then swap (16.16 -> pixel), D4 = -(A4+0x14 - 0x80).w
 *   147738  slot = (word +0x18) & 7: while A5+0x1CF0[slot] counts down, push
 *           an 0x12-byte sprite record down from A5+0x1D00[slot]:
 *             +0x00 = table long, +0x04/+0x06 = D4, +0x08 = x, +0x0A = y,
 *             +0x0C = table +0xC word, +0x0E/+0x10 = 0
 *   147770  the record falls (long +0x08 -= 0x10000)
 *   147778  toggle long +0x1C, and every 5 frames decrement the +0x00 index
 *   147798  next record, dbra */
#include "ea_auto.h"

/* 68k MULS.L <ea>,Dl: 64-bit product, the low 32 bits land in the register. */
static uint32_t muls_l(uint32_t a, uint32_t b)
{
    return (uint32_t)((uint64_t)((int64_t)(int32_t)a * (int64_t)(int32_t)b)
                      & 0xFFFFFFFFu);
}

int Ea_1476B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t a2 = 0x001477A2u;                       /* 0x1476B4 lea.l $1477a2(pc) */
    uint32_t a3 = a4 + 0x2444u;                      /* 0x1476B8 lea.l $2444(a4) */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d6 = r->d[6];
    uint32_t d7 = set_word(r->d[7], 0x001Fu);        /* 0x1476BC move.w #$1f,d7 */
    uint32_t a0 = r->a[0], a1 = r->a[1];

    r->a[2] = a2;
    r->a[3] = a3;

    for (;;) {
        /* 0x1476C0 tst.l $1c(a3) ; 0x1476C4 beq.w $147778 */
        if (rd32(m, a3 + 0x001Cu) != 0u) {
            d6 = rd32(m, a3);                        /* 0x1476C8 move.l (a3),d6 */
            if (d6 != 0u) {                          /* 0x1476CA beq.w */
                d6 <<= 4;                            /* 0x1476CE lsl.l #$4 */
                a1 = a2 + d6;                        /* 0x1476D0 lea.l (a2,d6.l),a1 */

                d0 = rd32(m, a3 + 0x0004u);          /* 0x1476D4 */
                d1 = rd32(m, a3 + 0x0008u);          /* 0x1476D8 */
                d2 = d0;                             /* 0x1476DC */
                d3 = d1;                             /* 0x1476DE */
                d4 = set_word(d4, rd16(m, a4 + 0x0014u)); /* 0x1476E0 */
                d0 -= rd32(m, a4 + 0x0004u);         /* 0x1476E4 */
                d1 -= rd32(m, a4 + 0x0008u);         /* 0x1476E8 */
                d2 -= rd32(m, a4 + 0x000Cu);         /* 0x1476EC */
                d3 -= rd32(m, a4 + 0x0010u);         /* 0x1476F0 */
                d4 = (uint32_t)(int32_t)(int16_t)(uint16_t)d4; /* 0x1476F4 ext.l */

                d2 = muls_l(d4, d2);                 /* 0x1476F6 muls.l d4,d2 */
                d3 = muls_l(d4, d3);                 /* 0x1476FA */
                d2 = (uint32_t)((int32_t)d2 >> 7);   /* 0x1476FE asr.l #$7 */
                d3 = (uint32_t)((int32_t)d3 >> 7);   /* 0x147700 */
                d0 += d2;                            /* 0x147702 */
                d1 += d3;                            /* 0x147704 */

                d2 = rd32(m, a1 + 0x0004u);          /* 0x147706 */
                d3 = rd32(m, a1 + 0x0008u);          /* 0x14770A */
                d0 += d2;                            /* 0x14770E */
                d1 += d3;                            /* 0x147710 */
                d2 = muls_l(d4, d2);                 /* 0x147712 */
                d3 = muls_l(d4, d3);                 /* 0x147716 */
                d2 = (uint32_t)((int32_t)d2 >> 7);   /* 0x14771A */
                d3 = (uint32_t)((int32_t)d3 >> 7);   /* 0x14771C */
                d0 += d2;                            /* 0x14771E */
                d1 += d3;                            /* 0x147720 */

                d0 += 0x00008000u;                   /* 0x147722 addi.l */
                d1 += 0x00008000u;                   /* 0x147728 */
                d0 = (d0 << 16) | (d0 >> 16);        /* 0x14772E swap */
                d1 = (d1 << 16) | (d1 >> 16);        /* 0x147730 swap */
                d4 = set_word(d4, (uint16_t)((uint16_t)d4 - 0x0080u)); /* 0x147732 */
                d4 = set_word(d4, (uint16_t)(0u - (uint16_t)d4));      /* 0x147736 neg.w */

                d2 = set_word(d2, (uint16_t)(rd16(m, a3 + 0x0018u) & 0x0007u)); /* 0x147738 */
                a0 = a5 + 0x1CF0u;                   /* 0x147740 lea.l $1cf0(a5) */
                a0 += 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x147744 */
                if (rd16(m, a0) != 0u) {             /* 0x147748 beq.b $147770 */
                    wr16(m, a0, (uint16_t)(rd16(m, a0) - 1u)); /* 0x14774C */
                    a0 = a5 + 0x1D00u;               /* 0x14774E lea.l $1d00(a5) */
                    a0 += 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x147752 */
                    d2 = a0;                         /* 0x147756 move.l a0,d2 */
                    a0 = rd32(m, a0);                /* 0x147758 movea.l (a0),a0 */
                    a0 -= 2u; wr16(m, a0, 0u);       /* 0x14775A clr.w -(a0) */
                    a0 -= 2u; wr16(m, a0, 0u);       /* 0x14775C */
                    a0 -= 2u; wr16(m, a0, rd16(m, a1 + 0x000Cu)); /* 0x14775E */
                    a0 -= 2u; wr16(m, a0, (uint16_t)d1); /* 0x147762 */
                    a0 -= 2u; wr16(m, a0, (uint16_t)d0); /* 0x147764 */
                    a0 -= 2u; wr16(m, a0, (uint16_t)d4); /* 0x147766 */
                    a0 -= 2u; wr16(m, a0, (uint16_t)d4); /* 0x147768 */
                    a0 -= 4u; wr32(m, a0, rd32(m, a1));  /* 0x14776A move.l (a1),-(a0) */
                    wr32(m, d2, a0);                 /* 0x14776C move.l a0,(d2.l) */
                }
                wr32(m, a3 + 0x0008u,
                     rd32(m, a3 + 0x0008u) - 0x00010000u); /* 0x147770 subi.l */
            }
        }

        /* 0x147778 eori.l #$1,$1c(a3) */
        wr32(m, a3 + 0x001Cu, rd32(m, a3 + 0x001Cu) ^ 1u);
        if (rd32(m, a3) != 0u) {                     /* 0x147780 tst.l (a3) ; beq */
            uint32_t v = rd32(m, a3 + 0x0014u) - 1u; /* 0x147786 subq.l #1 */
            wr32(m, a3 + 0x0014u, v);
            if ((int32_t)v <= 0) {                   /* 0x14778A bgt.w */
                wr32(m, a3 + 0x0014u, 0x00000004u);  /* 0x14778E */
                wr32(m, a3, rd32(m, a3) - 1u);       /* 0x147796 subq.l #1 */
            }
        }

        a3 += 0x20u;                                 /* 0x147798 lea.l $20(a3),a3 */
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x14779C dbra d7 */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[3] = a3;
    r->a[7] += 4u;                                   /* 0x1477A0 rts */
    return 0;
}
