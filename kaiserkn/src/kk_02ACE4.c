/* ROM 0x02ACE4: recursive binary-search-like routine that processes 8-bit
 * chunks of a value, accumulating a bitmask in D0 and a running sum in D1 */
#include "kk_auto.h"

int Kk_02ACE4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x02ACE4: movem.l d2-d7,-(a7) */
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[3];
    uint32_t d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t d0, d1;

    r->a[7] = sp - 24u;
    wr32(m, r->a[7] +  0u, d2);
    wr32(m, r->a[7] +  4u, d3);
    wr32(m, r->a[7] +  8u, d4);
    wr32(m, r->a[7] + 12u, d5);
    wr32(m, r->a[7] + 16u, d6);
    wr32(m, r->a[7] + 20u, d7);

    /* 0x02ACE8: move.l $8(a3),d5 */
    d5 = rd32(m, a3 + 8u);
    /* 0x02ACEC: move.l $3c(a3),d6 */
    d6 = rd32(m, a3 + 0x3Cu);
    /* 0x02ACF0: move.l $40(a3),d7 */
    d7 = rd32(m, a3 + 0x40u);
    /* 0x02ACF4: sub.l d7,d6 */
    d6 = d6 - d7;
    /* 0x02ACF6: moveq #$0,d0 */
    d0 = 0u;
    /* 0x02ACF8/0x02ACFA: moveq #$0,d1 ; move.w #$100,d1 */
    d1 = 0x0100u;
    /* 0x02ACFE: moveq #$8,d4 */
    d4 = 8u;

    /* 0x02AD00: asr.l d4,d5 */
    d5 = (uint32_t)((int32_t)d5 >> (d4 & 31));
    /* 0x02AD02: asr.l d4,d6 */
    d6 = (uint32_t)((int32_t)d6 >> (d4 & 31));
    /* 0x02AD04: asr.l d4,d7 */
    d7 = (uint32_t)((int32_t)d7 >> (d4 & 31));
    /* 0x02AD06: move.l d6,d2 */
    d2 = d6;
    /* 0x02AD08: asl.l d4,d2 */
    d2 = d2 << (d4 & 31);
    /* 0x02AD0A: move.l d7,d3 */
    d3 = d7;
    /* 0x02AD0C: swap d3 */
    d3 = (d3 << 16u) | (d3 >> 16u);
    /* 0x02AD0E: clr.w d3 */
    d3 &= 0xFFFF0000u;
    /* 0x02AD10: add.l d2,d5 */
    d5 = d5 + d2;
    /* 0x02AD12: add.l d3,d5 */
    d5 = d5 + d3;
    /* 0x02AD14: move.l d7,d3 */
    d3 = d7;
    /* 0x02AD16: asl.l d4,d3 */
    d3 = d3 << (d4 & 31);
    /* 0x02AD18: add.l d3,d6 */
    d6 = d6 + d3;

    /* --- main loop --- */
    for (;;) {
        /* 0x02AD1A: tst.l d5 */
        if ((int32_t)d5 <= 0)
            goto check_d0;

        /* 0x02AD1E: movem.l (a7)+,d2-d7 */
        d2 = rd32(m, r->a[7] +  0u);
        d3 = rd32(m, r->a[7] +  4u);
        d4 = rd32(m, r->a[7] +  8u);
        d5 = rd32(m, r->a[7] + 12u);
        d6 = rd32(m, r->a[7] + 16u);
        d7 = rd32(m, r->a[7] + 20u);
        r->a[7] += 24u;

        /* 0x02AD22: tst.w d0 */
        /* 0x02AD24: rts */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
        r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
        r->d[6] = d6; r->d[7] = d7;
        return 0;

    check_d0:
        /* 0x02AD36: move.w d1,d0 */
        d0 = (d0 & 0xFFFF0000u) | (d1 & 0xFFFFu);
        /* 0x02AD38: subq.w #1,d4 */
        d4 = (d4 - 1u) & 0xFFFFu;
        /* 0x02AD3A: bmi.b $2ad1e */
        if ((int16_t)d4 < 0)
            goto exit;

        /* 0x02AD3C: sub.w $2ad26(pc,d4.w),d1
         * PC-relative indexed: base = 0x02AD40 (ext word addr),
         * table at 0x02AD26, index = d4*2 (word) */
        {
            uint32_t tbl = 0x02AD26u + 2u * (d4 & 0xFFFFu);
            int16_t sub_val = (int16_t)rd16(m, tbl);
            d1 = (uint16_t)((int16_t)d1 - sub_val);
        }

        /* 0x02AD40: move.l d6,d2 */
        d2 = d6;
        /* 0x02AD42: asl.l d4,d2 */
        d2 = d2 << (d4 & 31);
        /* 0x02AD44: move.l d7,d3 */
        d3 = d7;
        /* 0x02AD46: asl.l d4,d3 */
        d3 = d3 << (d4 & 31);
        /* 0x02AD48: asl.l d4,d3 */
        d3 = d3 << (d4 & 31);
        /* 0x02AD4A: sub.l d2,d5 */
        d5 = d5 - d2;
        /* 0x02AD4C: sub.l d3,d5 */
        d5 = d5 - d3;
        /* 0x02AD4E: move.l d7,d3 */
        d3 = d7;
        /* 0x02AD50: asl.l d4,d3 */
        d3 = d3 << (d4 & 31);
        /* 0x02AD52: sub.l d3,d6 */
        d6 = d6 - d3;
        /* 0x02AD54: tst.l d5 */
        if ((int32_t)d5 <= 0)
            goto check_d0;

        /* 0x02AD58: subq.w #1,d4 */
        d4 = (d4 - 1u) & 0xFFFFu;
        /* 0x02AD5A: bmi.b $2ad1e */
        if ((int16_t)d4 < 0)
            goto exit;

        /* 0x02AD5C: add.w $2ad26(pc,d4.w),d1 */
        {
            uint32_t tbl = 0x02AD26u + 2u * (d4 & 0xFFFFu);
            int16_t add_val = (int16_t)rd16(m, tbl);
            d1 = (uint16_t)((int16_t)d1 + add_val);
        }

        /* 0x02AD60: move.l d6,d2 */
        d2 = d6;
        /* 0x02AD62: asl.l d4,d2 */
        d2 = d2 << (d4 & 31);
        /* 0x02AD64: move.l d7,d3 */
        d3 = d7;
        /* 0x02AD66: asl.l d4,d3 */
        d3 = d3 << (d4 & 31);
        /* 0x02AD68: asl.l d4,d3 */
        d3 = d3 << (d4 & 31);
        /* 0x02AD6A: add.l d2,d5 */
        d5 = d5 + d2;
        /* 0x02AD6C: add.l d3,d5 */
        d5 = d5 + d3;
        /* 0x02AD6E: move.l d7,d3 */
        d3 = d7;
        /* 0x02AD70: asl.l d4,d3 */
        d3 = d3 << (d4 & 31);
        /* 0x02AD72: add.l d3,d6 */
        d6 = d6 + d3;
        /* 0x02AD74: tst.l d5 */
        if ((int32_t)d5 <= 0)
            goto check_d0;
        /* 0x02AD78: bgt.b $2ad58 */
        goto sub1_d4;

    sub1_d4:
        /* 0x02AD58: subq.w #1,d4 */
        d4 = (d4 - 1u) & 0xFFFFu;
        /* 0x02AD5A: bmi.b $2ad1e */
        if ((int16_t)d4 < 0)
            goto exit;
        goto add_w_table;

    add_w_table:
        /* 0x02AD5C: add.w $2ad26(pc,d4.w),d1 */
        {
            uint32_t tbl = 0x02AD26u + 2u * (d4 & 0xFFFFu);
            int16_t add_val = (int16_t)rd16(m, tbl);
            d1 = (uint16_t)((int16_t)d1 + add_val);
        }
        /* 0x02AD60: move.l d6,d2 */
        d2 = d6;
        /* 0x02AD62: asl.l d4,d2 */
        d2 = d2 << (d4 & 31);
        /* 0x02AD64: move.l d7,d3 */
        d3 = d7;
        /* 0x02AD66: asl.l d4,d3 */
        d3 = d3 << (d4 & 31);
        /* 0x02AD68: asl.l d4,d3 */
        d3 = d3 << (d4 & 31);
        /* 0x02AD6A: add.l d2,d5 */
        d5 = d5 + d2;
        /* 0x02AD6C: add.l d3,d5 */
        d5 = d5 + d3;
        /* 0x02AD6E: move.l d7,d3 */
        d3 = d7;
        /* 0x02AD70: asl.l d4,d3 */
        d3 = d3 << (d4 & 31);
        /* 0x02AD72: add.l d3,d6 */
        d6 = d6 + d3;
        /* 0x02AD74: tst.l d5 */
        if ((int32_t)d5 <= 0)
            goto check_d0;
        /* 0x02AD78: bgt.b $2ad58 */
        goto sub1_d4;

    exit:
        /* 0x02AD1E: movem.l (a7)+,d2-d7 */
        d2 = rd32(m, r->a[7] +  0u);
        d3 = rd32(m, r->a[7] +  4u);
        d4 = rd32(m, r->a[7] +  8u);
        d5 = rd32(m, r->a[7] + 12u);
        d6 = rd32(m, r->a[7] + 16u);
        d7 = rd32(m, r->a[7] + 20u);
        r->a[7] += 24u;
        /* 0x02AD22: tst.w d0 ; 0x02AD24: rts */
        r->d[0] = d0; r->d[1] = d1; r->d[2] = d2;
        r->d[3] = d3; r->d[4] = d4; r->d[5] = d5;
        r->d[6] = d6; r->d[7] = d7;
        r->a[7] += 4u;
        return 0;
    }
}
