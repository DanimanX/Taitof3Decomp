/* ROM 0x02FA7C: AI decision handler: check chance via Kk_02AE04 (on miss set cooldown A2+0x11E from table 0x02FDA0 and exit to 0x02E88C), else dispatch by distance D2.w (<=0x70, >0x70) and opponent state A3+0x58 into Kk_02A96A / 0x02ED28 / 0x02FA60. */
#include "kk_auto.h"

/* ROM 0x02A8A2: push yield frame argument 1 and return address 0x02A8AA, yielding at 0x000A86. */
static int sKk_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x02ED28: pop return address into A4, set A2+0x58=0x40, set D1=7, and yield 1 frame via 0x02A8A2. */
static int sKk_02ED28(const f3mem_t *m, f3regs_t *r)
{
    r->a[4] = rd32(m, r->a[7]);                                    /* 0x02ED28 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    wr16(m, r->a[2] + 0x58u, 0x0040u);                             /* 0x02ED2C move.w #$40, $58(a2) */
    r->d[1] = 7u;                                                  /* 0x02ED32..0x02ED36 moveq #$8, d1 ; subq.w #$1, d1 ; bmi.b $2ed6a */
    push_long(m, r, 0x0002ED3Eu);                                  /* 0x02ED38 jsr $2a8a2.l */
    return sKk_02A8A2(m, r);
}

int Kk_02FA7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d2w;

    push_long(m, r, 0x0002FA82u);                                  /* 0x02FA7C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }

    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02FA82 beq.w $2fd90 */
        d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);              /* 0x02FD90..0x02FD94 move.w $13bc(a5), d0 ; add.w d0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 0x11Eu,                                      /* 0x02FD96 move.w $2fda0(pc, d0.w), $11e(a2) */
             rd16(m, 0x0002FDA0u + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x02FD9C bra.w $2e88c (F3_EXIT=02E88C, stack untouched) */
    }

    d2w = (uint16_t)r->d[2];
    if (d2w <= 0x0070u) {                                          /* 0x02FA86..0x02FA8A cmpi.w #$70, d2 ; bls.b $2fad2 */
        push_long(m, r, 0x0002FAD6u);                              /* 0x02FAD2 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x02FAD6 andi.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x02FADA beq.b $2faec */
            goto L_02FAEC;
        }
        if (d0w != 3u) {                                           /* 0x02FADC..0x02FAE0 cmpi.w #$3, d0 ; bne.w $2fa60 */
            if ((r->d[6] & 0x20000000u) == 0u) {                   /* 0x02FA60..0x02FA64 btst.b #$1d, d6 ; beq.w $2e88c */
                return 0;                                          /* F3_EXIT=02E88C, stack untouched */
            }
            /* 0x02FA68 jsr $2a770.l (no capture reaches it yet, not counted) */
            return -1;
        }
        push_long(m, r, 0x0002FAE8u);                              /* 0x02FAE4 jsr $2ed28(pc) */
        return sKk_02ED28(m, r);
    }

    if (rd16(m, a3 + 0x58u) == 0x001Cu) {                          /* 0x02FA8C..0x02FA92 cmpi.w #$1c, $58(a3) ; beq.b $2fac6 */
        push_long(m, r, 0x0002FACAu);                              /* 0x02FAC6 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x02FACA andi.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x02FACE bne.b $2faa0 ; 0x02FAD0 bra.b $2faec */
            goto L_02FAEC;
        }
        goto L_02FAA0;
    }

    if (d2w < 0x0094u) {                                           /* 0x02FA94..0x02FA98 cmpi.w #$94, d2 ; bcs.b $2fab8 */
        goto L_02FAB8;
    }
    push_long(m, r, 0x0002FA9Eu);                                  /* 0x02FA9A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x02FA9E bmi.b $2fab8 */
        goto L_02FAB8;
    }

L_02FAA0:
    if ((int8_t)rd8(m, rd32(m, a3 + 0x2Cu) + 1u) < 0) {            /* 0x02FAA0..0x02FAA8 tst.b ([$2c, a3], $1) ; bmi.b $2fab8 */
        goto L_02FAB8;
    }
    r->d[0] = set_word(r->d[0], 0x0030u);                          /* 0x02FAAA move.w #$30, d0 */
    push_long(m, r, 0x0002FAB4u);                                  /* 0x02FAAE jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);

L_02FAB8:
    r->d[0] = set_word(r->d[0], 0x0038u);                          /* 0x02FAB8 move.w #$38, d0 */
    push_long(m, r, 0x0002FAC2u);                                  /* 0x02FABC jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);

L_02FAEC:
    r->d[0] = set_word(r->d[0], 0x001Au);                          /* 0x02FAEC move.w #$1a, d0 */
    push_long(m, r, 0x0002FAF6u);                                  /* 0x02FAF0 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}
