/* ROM 0x02FB34: AI decision handler: check chance via Kk_02AE04 (on miss set cooldown A2+0x11E from table 0x02FDA0 and exit to 0x02E88C), else dispatch by distance D2.w (<=0x70, 0x71..0xA0, >0xA0) into 0x02AA22/0x02A96A/0x02A8A2 (yielding at 0x000A86) or exit to 0x02E88C. */
#include "kk_auto.h"

/* ROM 0x02A8A2: push yield frame argument 1 and return address 0x02A8AA, yielding at 0x000A86. */
static int sKk_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x02AA22: store D0.w to A2+0x58, set D1=7, and yield 1 frame via 0x02A8A2. */
static int sKk_02AA22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                   /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                  /* 0x02AA26..0x02AA2A moveq #$8, d1 ; subq.w #$1, d1 ; bmi.w $2a500 */
    push_long(m, r, 0x0002AA32u);                                  /* 0x02AA2E jsr $2a8a2(pc) */
    return sKk_02A8A2(m, r);
}

int Kk_02FB34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d2w;

    push_long(m, r, 0x0002FB3Au);                                  /* 0x02FB34 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }

    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02FB3A beq.w $2fd90 */
        d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);              /* 0x02FD90..0x02FD94 move.w $13bc(a5), d0 ; add.w d0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 0x11Eu,                                      /* 0x02FD96 move.w $2fda0(pc, d0.w), $11e(a2) */
             rd16(m, 0x0002FDA0u + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x02FD9C bra.w $2e88c (F3_EXIT=02E88C, stack untouched) */
    }

    d2w = (uint16_t)r->d[2];
    if (d2w <= 0x0070u) {                                          /* 0x02FB3E..0x02FB42 cmpi.w #$70, d2 ; bls.b $2fb9e */
        if (rd16(m, a3 + 0x56u) == 4u) {                           /* 0x02FB9E..0x02FBA4 cmpi.w #$4, $56(a3) ; beq.b $2fbba */
            if (rd16(m, a3 + 0x5Cu) != 5u) {                       /* 0x02FBBA..0x02FBC0 cmpi.w #$5, $5c(a3) ; bne.w $2e88c */
                return 0;                                          /* (no capture reaches it yet, not counted) */
            }
            wr16(m, a2 + 0x58u, 0u);                               /* 0x02FBC4 clr.w $58(a2) */
            push_long(m, r, 0x0002FBCEu);                          /* 0x02FBC8 jsr $2a8a2.l */
            return sKk_02A8A2(m, r);
        }
        push_long(m, r, 0x0002FBAAu);                              /* 0x02FBA6 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] < 0) {                      /* 0x02FBAA bmi.b $2fb70 */
            /* 0x02FB70 (no capture reaches it via this branch yet) */
            goto L_02FB70;
        }
        r->d[0] = set_word(r->d[0], 0x001Fu);                      /* 0x02FBAC move.w #$1f, d0 */
        push_long(m, r, 0x0002FBB6u);                              /* 0x02FBB0 jsr $2a96a.l */
        r->pc = 0x0002A96Au;
        return Kk_02A96A(m, r);
    }

    if (d2w <= 0x00A0u) {                                          /* 0x02FB44..0x02FB48 cmpi.w #$a0, d2 ; bhi.b $2fb70 */
        r->d[0] = set_word(r->d[0], 0x0006u);                      /* 0x02FB4A move.w #$6, d0 */
        push_long(m, r, 0x0002FB54u);                              /* 0x02FB4E jsr $2aa22.l */
        return sKk_02AA22(m, r);
    }

L_02FB70:
    if (rd16(m, a3 + 0x5Cu) != 5u) {                               /* 0x02FB70..0x02FB76 cmpi.w #$5, $5c(a3) ; bne.w $2e88c */
        return 0;                                                  /* F3_EXIT=02E88C, stack untouched */
    }
    if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) < 0) {            /* 0x02FB7A..0x02FB82 tst.b ([$2c, a2], $1) ; bmi.b $2fb92 */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x02FB92 clr.w $58(a2) */
        push_long(m, r, 0x0002FB9Cu);                              /* 0x02FB96 jsr $2a8a2.l */
        return sKk_02A8A2(m, r);
    }
    r->d[0] = set_word(r->d[0], 0x0030u);                          /* 0x02FB84 move.w #$30, d0 */
    push_long(m, r, 0x0002FB8Eu);                                  /* 0x02FB88 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}
