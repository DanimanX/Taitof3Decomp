/* ROM 0x0C78B0: per-frame driver for the motion list at A5+0xA9C (count word
 * A5+0x1CAA).  Each live entry (0x100-byte slot) bumps its +4 frame counter:
 * a wrap to 0 or arrival at +0 emits one 0x416000 draw record and, on arrival,
 * drops the entry; anything else interpolates 31 points from the +0xA buffer
 * to the +6 buffer into +0x12 (three ramp profiles: linear, the 0x1B54 sine
 * table, and a quadratic ease) and emits the record.  Finally it compacts the
 * list and stores the new last index. */
#include "ea_auto.h"

/* ROM 0x000C58: append {word type 0x20, long src, word val} to the 0x416000
 * queue (count 0x417240, mode 0x417242).  Returns 0, or -1 when full. */
static uint32_t s_enq(const f3mem_t *m, uint32_t src, uint16_t val)
{
    uint16_t cnt = rd16(m, 0x417240u);
    uint32_t a2;

    if ((int16_t)cnt >= 0x30)
        return 0xFFFFFFFFu;                           /* 0x000CAC moveq #$ff,d0 */
    a2 = 0x416000u + (uint32_t)(uint16_t)(cnt << 3);  /* 0x000C7C..0x000C84 */
    wr16(m, a2 + 0u, 0x0020u);                        /* 0x000C86 */
    wr32(m, a2 + 2u, src);                            /* 0x000C88 */
    wr16(m, a2 + 6u, val);                            /* 0x000C8C */
    wr16(m, 0x417242u, 2u);                           /* 0x000C90 */
    wr16(m, 0x417240u, (uint16_t)(cnt + 1u));         /* 0x000C98 */
    return 0u;
}

/* 32/16 unsigned: quotient low word, remainder high word; Dn unchanged on
 * overflow or a zero divisor. */
static uint32_t s_divu_w(uint32_t dn, uint16_t dw)
{
    uint32_t d = dw, q, r;

    if (d == 0u)
        return dn;
    q = dn / d;
    r = dn % d;
    if (q > 0xFFFFu)
        return dn;
    return ((r & 0xFFFFu) << 16) | (q & 0xFFFFu);
}

/* 32/16 signed: quotient low word, remainder high word; Dn unchanged on
 * overflow or a zero divisor. */
static uint32_t s_divs_w(uint32_t dn, uint16_t dw)
{
    int32_t dividend = (int32_t)dn, divisor = (int16_t)dw, q, r;

    if (divisor == 0)
        return dn;
    q = dividend / divisor;
    r = dividend % divisor;
    if (q < -32768 || q > 32767)
        return dn;
    return (((uint32_t)(uint16_t)r) << 16) | (uint16_t)q;
}

static uint32_t s_swap(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

int Ea_0C78B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint16_t outer;

    /* 0x0C78B0 move.w $1caa(a5),d7 ; 0x0C78B4 bmi.w $c7a3e */
    d7 = (d7 & 0xFFFF0000u) | rd16(m, r->a[5] + 0x1CAAu);
    if ((int16_t)(d7 & 0xFFFFu) < 0)
        goto ret;

    a4 = r->a[5] + 0x0A9Cu;                           /* 0x0C78B8 lea $a9c(a5),a4 */
    for (;;) {
        /* 0x0C78BC move.l (a4)+,d0 ; 0x0C78BE ble.w $c7a1e */
        d0 = rd32(m, a4);
        a4 += 4u;
        if ((int32_t)d0 <= 0)
            goto l7a1e;

        a3 = d0;                                      /* 0x0C78C2 movea.l d0,a3 */
        {
            uint16_t c = (uint16_t)(rd16(m, a3 + 4u) + 1u); /* 0x0C78C4 addq.w #1,$4(a3) */
            wr16(m, a3 + 4u, c);
            if (c != 0u)                              /* 0x0C78C8 bne.b $c78ee */
                goto l78ee;
        }
        /* 0x0C78CA..0x0C78EA: counter wrapped, emit src +0xA and keep going */
        d0 = s_enq(m, rd32(m, a3 + 0x0Au), rd16(m, a3 + 0x10u)); /* low word of the long at +0xE */
        goto l7a1e;

    l78ee:
        /* 0x0C78EE move.w (a3),d0 ; 0x0C78F0 cmp.w $4(a3),d0 ; 0x0C78F4 bne */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a3);
        if ((uint16_t)d0 != rd16(m, a3 + 4u))
            goto l7920;

        /* 0x0C78F6..0x0C791C: arrived, emit src +6 and drop the entry */
        d0 = s_enq(m, rd32(m, a3 + 6u), rd16(m, a3 + 0x10u));
        wr16(m, a3 + 0u, 0u);                         /* 0x0C7916 clr.w (a3) */
        wr32(m, a4 - 4u, 0u);                         /* 0x0C7918 clr.l -$4(a4) */
        goto l7a1e;

    l7920:
        a2 = a3 + 0x16u;                              /* 0x0C7920 lea $16(a3),a2 */
        outer = (uint16_t)d7;                         /* 0x0C7924 move.w d7,-(a7) */
        d7 = (d7 & 0xFFFF0000u) | rd16(m, a3);        /* 0x0C792A move.w (a3),d7 */
        d0 = (d0 & 0xFFFF0000u) | rd16(m, a3 + 4u);   /* 0x0C792C */
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a3 + 2u);   /* 0x0C7930 */
        if ((uint16_t)d2 == 0u)                       /* 0x0C7934 beq.w $c79b0 */
            goto l79b0;

        d6 = (d6 & 0xFFFF0000u) | (d7 & 0xFFFFu);     /* 0x0C7938 moveq #0,d6 ; 0x0C793A */
        /* 0x0C793C cmp2.w $c78aa(pc),d2: bounds at 0x0C78AC = -1,+1; the
         * following beq (Z) is taken when D2 is inside them. */
        if ((int16_t)(d2 & 0xFFFFu) >= -1 && (int16_t)(d2 & 0xFFFFu) <= 1)
            goto l7994;

        d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x0C7944 ext.l d0 */
        d1 = d0 << 7;                                  /* 0x0C7946..0x0C7948 */
        d1 = s_divu_w(d1, (uint16_t)d7);               /* 0x0C794A divu.w d7,d1 */
        if ((int16_t)(d2 & 0xFFFFu) < 0)               /* 0x0C794C tst.w d2 ; bmi */
            goto l7970;

        /* 0x0C7950 ext.w d1 ; add.w d1,d1 ; add.w d1,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(d1 & 0xFFu);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) << 1);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) << 1);
        a0 = 0x1B54u;                                  /* 0x0C7956 lea $1b54.w,a0 */
        d1 = rd32(m, 0x1B54u + (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu)); /* 0x0C795A */
        d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);      /* 0x0C795E move.w d0,d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) << 1); /* 0x0C7960 */
        /* 0x0C7962 cmp.w d6,d2 ; 0x0C7964 ble.b $c7988 */
        if ((int16_t)(d2 & 0xFFFFu) > (int16_t)(d6 & 0xFFFFu)) {
            d1 = 0u - d1;                              /* 0x0C7966 neg.l d1 */
            d1 = d1 + 0x20000u;                        /* 0x0C7968 addi.l #$20000,d1 */
        }
        goto l7988;

    l7970:
        /* 0x0C7970 subi.w #$40,d1 ; ext.w ; *4 ; table ; +0x10000 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) - 0x0040u);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(d1 & 0xFFu);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) << 1);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) << 1);
        a0 = 0x1B54u;
        d1 = rd32(m, 0x1B54u + (uint32_t)(int32_t)(int16_t)(d1 & 0xFFFFu));
        d1 = d1 + 0x10000u;                            /* 0x0C7982 addi.l #$10000,d1 */

    l7988:
        /* 0x0C7988 move.l d1,d0 ; lsl.l #8,d0 ; swap d0 ; move.w #$200,d7 */
        d0 = s_swap(d1 << 8);
        d7 = (d7 & 0xFFFF0000u) | 0x0200u;
        goto l79b0;

    l7994:
        /* 0x0C7994 tst.w d2 ; 0x0C7996 bmi ; 0x0C7998 neg.w d0 ; add.w d6,d0 */
        if ((int16_t)(d2 & 0xFFFFu) >= 0)
            d0 = (d0 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)(0u - (d0 & 0xFFFFu)) + (d6 & 0xFFFFu));
        /* 0x0C799C mulu.w d0,d0 ; 0x0C799E add.l d0,d0 ; 0x0C79A0 divu.w d6,d0 */
        d0 = (uint32_t)(uint16_t)(d0 & 0xFFFFu) * (uint32_t)(uint16_t)(d0 & 0xFFFFu);
        d0 = d0 + d0;
        d0 = s_divu_w(d0, (uint16_t)d6);
        /* 0x0C79A2 addq.w #1,d0 ; 0x0C79A4 asr.w #1,d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + 1u);
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((int16_t)(d0 & 0xFFFFu) >> 1);
        /* 0x0C79A6 tst.w $2(a3) ; bmi ; 0x0C79AC neg.w d0 ; add.w d6,d0 */
        if ((int16_t)rd16(m, a3 + 2u) >= 0)
            d0 = (d0 & 0xFFFF0000u) |
                 (uint16_t)((uint16_t)(0u - (d0 & 0xFFFFu)) + (d6 & 0xFFFFu));

    l79b0:
        /* 0x0C79B0 lea.l ([$a,a3],$4),a0 ; 0x0C79B8 lea.l ([$6,a3],$4),a1:
         * memory-indirect postindexed with the index suppressed, so the
         * pointer at A3+0xA / A3+6 plus the outer displacement 4. */
        a0 = rd32(m, a3 + 0x0Au) + 4u;
        a1 = rd32(m, a3 + 0x06u) + 4u;
        {
            int k;
            for (k = 0; k < 0x1F; k++) {               /* push 0x1E, then subq/bpl */
                d2 = 0u;                               /* 0x0C79C0 moveq #0,d2 */
                d3 = 0u;                               /* 0x0C79C2 moveq #0,d3 */
                d5 = 0u;                               /* 0x0C79C4 moveq #0,d5 */
                d6 = 0u;                               /* 0x0C79C6 moveq #0,d6 */
                d1 = (d1 & 0xFFFF0000u) | rd16(m, a0); /* 0x0C79C8 move.w (a0)+,d1 */
                a0 += 2u;
                d2 = (d2 & 0xFFFFFF00u) | rd8(m, a0);  /* 0x0C79CA move.b (a0)+,d2 */
                a0 += 1u;
                d3 = (d3 & 0xFFFFFF00u) | rd8(m, a0);  /* 0x0C79CC */
                a0 += 1u;
                d4 = (d4 & 0xFFFF0000u) | rd16(m, a1); /* 0x0C79CE move.w (a1)+,d4 */
                a1 += 2u;
                d5 = (d5 & 0xFFFFFF00u) | rd8(m, a1);  /* 0x0C79D0 */
                a1 += 1u;
                d6 = (d6 & 0xFFFFFF00u) | rd8(m, a1);  /* 0x0C79D2 */
                a1 += 1u;
                /* 0x0C79D4 sub.w d1,d4 ; 0x0C79D6 sub.w d2,d5 ; 0x0C79D8 sub.w d3,d6 */
                d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d4 & 0xFFFFu) - (d1 & 0xFFFFu));
                d5 = (d5 & 0xFFFF0000u) | (uint16_t)((d5 & 0xFFFFu) - (d2 & 0xFFFFu));
                d6 = (d6 & 0xFFFF0000u) | (uint16_t)((d6 & 0xFFFFu) - (d3 & 0xFFFFu));
                /* 0x0C79DA..0x0C79DE muls.w d0,d4/d5/d6 */
                d4 = (uint32_t)((int32_t)(int16_t)(d4 & 0xFFFFu) * (int32_t)(int16_t)(d0 & 0xFFFFu));
                d5 = (uint32_t)((int32_t)(int16_t)(d5 & 0xFFFFu) * (int32_t)(int16_t)(d0 & 0xFFFFu));
                d6 = (uint32_t)((int32_t)(int16_t)(d6 & 0xFFFFu) * (int32_t)(int16_t)(d0 & 0xFFFFu));
                /* 0x0C79E0..0x0C79E4 divs.w d7,d4/d5/d6 */
                d4 = s_divs_w(d4, (uint16_t)(d7 & 0xFFFFu));
                d5 = s_divs_w(d5, (uint16_t)(d7 & 0xFFFFu));
                d6 = s_divs_w(d6, (uint16_t)(d7 & 0xFFFFu));
                /* 0x0C79E6 add.w d4,d1 ; 0x0C79E8 add.w d5,d2 ; 0x0C79EA add.w d6,d3 */
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) + (d4 & 0xFFFFu));
                d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + (d5 & 0xFFFFu));
                d3 = (d3 & 0xFFFF0000u) | (uint16_t)((d3 & 0xFFFFu) + (d6 & 0xFFFFu));
                /* 0x0C79EC swap d1 ; move.w d2,d1 ; lsl.w #8,d1 ; move.b d3,d1 */
                d1 = s_swap(d1);
                d1 = (d1 & 0xFFFF0000u) | (d2 & 0xFFFFu);
                d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) << 8);
                d1 = (d1 & 0xFFFFFF00u) | (d3 & 0xFFu);
                wr32(m, a2, d1);                       /* 0x0C79F4 move.l d1,(a2)+ */
                a2 += 4u;
            }
        }
        d7 = 0xFFFF0000u | (uint32_t)outer;            /* 0x0C79FA move.l (a7)+,d7 */
        a0 = a3 + 0x12u;                               /* 0x0C79FC lea $12(a3),a0 */
        d0 = s_enq(m, a0, rd16(m, a3 + 0x10u));        /* 0x0C7A00..0x0C7A10 */

    l7a1e:
        /* 0x0C7A1E dbra d7,$c78bc */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
        if ((d7 & 0xFFFFu) != 0xFFFFu)
            continue;
        break;
    }

    /* 0x0C7A22 moveq #$ff,d0 ; 0x0C7A24 move.w $1caa(a5),d1 ;
     * 0x0C7A28 lea $a9c(a5),a0 ; 0x0C7A2C lea (a0),a1 */
    d0 = 0xFFFFFFFFu;
    d1 = (d1 & 0xFFFF0000u) | rd16(m, r->a[5] + 0x1CAAu);
    a0 = r->a[5] + 0x0A9Cu;
    a1 = a0;
    for (;;) {
        /* 0x0C7A2E move.l (a0)+,d2 ; 0x0C7A30 beq ; 0x0C7A32 move.l d2,(a1)+ */
        d2 = rd32(m, a0);
        a0 += 4u;
        if (d2 != 0u) {
            wr32(m, a1, d2);
            a1 += 4u;
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + 1u);
        }
        /* 0x0C7A36 dbra d1,$c7a2e */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) - 1u);
        if ((d1 & 0xFFFFu) == 0xFFFFu)
            break;
    }
    wr16(m, r->a[5] + 0x1CAAu, (uint16_t)d0);          /* 0x0C7A3A */

ret:
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2; r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] = sp + 4u;                                 /* 0x0C7A3E rts */
    return 0;
}
