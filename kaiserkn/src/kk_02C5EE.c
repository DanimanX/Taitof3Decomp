/* ROM 0x02C5EE: AI attack/counter decision table on opponent state A3+0x5C/0x58/0x5A and range D2.w, returning action code in D1 (D0=0) or tail-calling Kk_02C74C. */
#include "kk_auto.h"

int Kk_02C5EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t state5c;

    if (rd16(m, a2 + 0x11Eu) != 0u) {                              /* 0x02C5EE..0x02C5F2 tst.w $11e(a2) ; bne.w $2c74c */
        return Kk_02C74C(m, r);
    }

    state5c = rd16(m, a3 + 0x5Cu);
    if ((d7 & (1u << 29)) == 0u && state5c == 1u) {                /* 0x02C5F6..0x02C602 btst #$1d,d7 ; cmpi.w #1,$5c(a3) */
        r->d[1] = 0u;                                              /* 0x02C606 moveq #$0,d1 */
        r->d[0] = 0u;                                              /* 0x02C608 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C60A rts */
        return 0;
    }
    if (state5c == 6u || state5c == 7u || state5c == 8u) {         /* 0x02C60C..0x02C634 cmpi.w #6/7/8,$5c(a3) */
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x02C614/0x02C622/0x02C630 moveq #$f7,d1 */
        r->d[0] = 0u;                                              /* 0x02C616/0x02C624/0x02C632 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C618/0x02C626/0x02C634 rts */
        return 0;
    }
    if (d2w <= 0x00A0u && state5c == 3u) {                         /* 0x02C636..0x02C642 cmpi.w #$a0,d2 ; cmpi.w #3,$5c(a3) */
        r->d[1] = 0xFFFFFFFCu;                                     /* 0x02C644 moveq #$fc,d1 */
        r->d[0] = 0u;                                              /* 0x02C646 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C648 rts */
        return 0;
    }
    if (d2w <= 0x00A0u && (d6 & (1u << 29)) != 0u) {               /* 0x02C64A..0x02C654 cmpi.w #$a0,d2 ; btst #$1d,d6 */
        int16_t s58 = (int16_t)rd16(m, a3 + 0x58u);
        if (s58 >= 0x1C && s58 <= 0x1F) {                          /* 0x02C656..0x02C664 cmpi.w #$1c/$1f,$58(a3) */
            r->d[1] = 0xFFFFFFFBu;                                 /* 0x02C666 moveq #$fb,d1 */
            r->d[0] = 0u;                                          /* 0x02C668 moveq #$0,d0 */
            r->a[7] += 4u;                                         /* 0x02C66A rts */
            return 0;
        }
    }
    if (state5c == 4u) {                                           /* 0x02C66C..0x02C672 cmpi.w #4,$5c(a3) */
        r->d[1] = 0xFFFFFFFAu;                                     /* 0x02C674 moveq #$fa,d1 */
        r->d[0] = 0u;                                              /* 0x02C676 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C678 rts */
        return 0;
    }
    if (state5c == 9u && d2w >= 0x0050u && d2w <= 0x00C8u) {       /* 0x02C67A..0x02C68C cmpi.w #9,$5c(a3) ; d2 in 0x50..0xC8 */
        r->d[1] = 0xFFFFFFF6u;                                     /* 0x02C68E moveq #$f6,d1 */
        r->d[0] = 0u;                                              /* 0x02C690 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C692 rts */
        return 0;
    }
    if (state5c == 0xAu && d2w >= 0x0046u && d2w <= 0x009Cu) {     /* 0x02C694..0x02C6A6 cmpi.w #$a,$5c(a3) ; d2 in 0x46..0x9C */
        r->d[1] = 0xFFFFFFF5u;                                     /* 0x02C6A8 moveq #$f5,d1 */
        r->d[0] = 0u;                                              /* 0x02C6AA moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C6AC rts */
        return 0;
    }
    if (state5c == 0xCu && d2w >= 0x0050u && d2w <= 0x00C8u) {     /* 0x02C6AE..0x02C6C0 cmpi.w #$c,$5c(a3) ; d2 in 0x50..0xC8 */
        r->d[1] = 0xFFFFFFF6u;                                     /* 0x02C6C2 moveq #$f6,d1 */
        r->d[0] = 0u;                                              /* 0x02C6C4 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C6C6 rts */
        return 0;
    }
    if (d2w <= 0x0080u && state5c == 0xDu) {                       /* 0x02C6C8..0x02C6D4 cmpi.w #$80,d2 ; cmpi.w #$d,$5c(a3) */
        r->d[1] = set_word(r->d[1], 0xFFF2u);                      /* 0x02C6D6 move.w #$fff2,d1 */
        r->d[0] = 0u;                                              /* 0x02C6DA moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C6DC rts */
        return 0;
    }
    if (d2w <= 0x0044u) {                                          /* 0x02C6DE..0x02C6E6 tst.w d2 ; bmi ; cmpi.w #$44,d2 ; bhi */
        r->d[1] = set_word(r->d[1], 0xFFF4u);                      /* 0x02C6E8 move.w #$fff4,d1 */
        r->d[0] = 0u;                                              /* 0x02C6EC moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C6EE rts */
        return 0;
    }
    if (state5c == 0xEu) {                                         /* 0x02C6F0..0x02C6F6 cmpi.w #$e,$5c(a3) */
        r->d[1] = set_word(r->d[1], 0xFFF1u);                      /* 0x02C6F8 move.w #$fff1,d1 */
        r->d[0] = 0u;                                              /* 0x02C6FC moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C6FE rts */
        return 0;
    }
    if (state5c == 0xFu && d2w <= 0x0090u) {                       /* 0x02C700..0x02C70C cmpi.w #$f,$5c(a3) ; cmpi.w #$90,d2 */
        r->d[1] = set_word(r->d[1], 0xFFF0u);                      /* 0x02C70E move.w #$fff0,d1 */
        r->d[0] = 0u;                                              /* 0x02C712 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C714 rts */
        return 0;
    }
    if (rd16(m, a3 + 0x5Au) == 1u && d2w <= 0x0072u) {             /* 0x02C716..0x02C722 cmpi.w #1,$5a(a3) ; cmpi.w #$72,d2 */
        r->d[1] = 0xFFFFFFF8u;                                     /* 0x02C724 moveq #$f8,d1 */
        r->d[0] = 0u;                                              /* 0x02C726 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C728 rts */
        return 0;
    }
    if (state5c == 2u && d2w <= 0x00A0u) {                         /* 0x02C72A..0x02C736 cmpi.w #2,$5c(a3) ; cmpi.w #$a0,d2 */
        r->d[1] = 0xFFFFFFFEu;                                     /* 0x02C738 moveq #$fe,d1 */
        r->d[0] = 0u;                                              /* 0x02C73A moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C73C rts */
        return 0;
    }
    if (state5c == 5u) {                                           /* 0x02C73E..0x02C744 cmpi.w #5,$5c(a3) */
        r->d[1] = 0xFFFFFFF9u;                                     /* 0x02C746 moveq #$f9,d1 */
        r->d[0] = 0u;                                              /* 0x02C748 moveq #$0,d0 */
        r->a[7] += 4u;                                             /* 0x02C74A rts */
        return 0;
    }

    return Kk_02C74C(m, r);                                        /* 0x02C74C fall-through */
}
