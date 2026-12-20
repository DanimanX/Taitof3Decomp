/* ROM 0x02EF0C: choose AI reaction code in D1 (D0=0) from opponent state A3, flags D6/D7, and distance D2.w, falling through to Kk_02F01C */
#include "kk_auto.h"

int Kk_02EF0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];
    uint16_t d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t s5c;

    /* 0x02EF0C: tst.w $11e(a2) ; 0x02EF10: bne.w $2f01c */
    if (rd16(m, a2 + 0x011Eu) != 0u) {
        return Kk_02F01C(m, r);
    }

    s5c = rd16(m, a3 + 0x5Cu);
    /* 0x02EF14..0x02EF20: btst.b #$1d, d7 ; bne.b $2ef2a ; cmpi.w #$1, $5c(a3) ; bne.w $2ef2a */
    if ((d7 & (1u << 29)) == 0u && s5c == 1u) {
        r->d[1] = 0u;                                              /* 0x02EF24: moveq #$0, d1 */
        r->d[0] = 0u;                                              /* 0x02EF26: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02EF28: rts */
        return 0;
    }
    /* 0x02EF2A..0x02EF36: cmpi.w #$6, $5c(a3) ; bne.b $2ef38 */
    if (s5c == 6u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x02EF32: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x02EF34: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02EF36: rts */
        return 0;
    }
    /* 0x02EF38..0x02EF44: cmpi.w #$7, $5c(a3) ; bne.b $2ef46 */
    if (s5c == 7u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x02EF40: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x02EF42: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02EF44: rts */
        return 0;
    }
    /* 0x02EF46..0x02EF52: cmpi.w #$8, $5c(a3) ; bne.b $2ef54 */
    if (s5c == 8u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x02EF4E: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x02EF50: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02EF52: rts */
        return 0;
    }
    /* 0x02EF54..0x02EF66: cmpi.w #$a0, d2 ; bhi.b $2ef68 ; cmpi.w #$3, $5c(a3) ; bne.b $2ef68 */
    if (d2w <= 0x00A0u && s5c == 3u) {
        r->d[1] = 0xFFFFFFFCu;                                     /* 0x02EF62: moveq #$fc, d1 */
        r->d[0] = 0u;                                              /* 0x02EF64: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02EF66: rts */
        return 0;
    }
    /* 0x02EF68..0x02EF88: cmpi.w #$a0, d2 ; bhi ; btst #$1d, d6 ; beq ; cmpi.w #$1c/$1f, $58(a3) */
    if (d2w <= 0x00A0u && (d6 & (1u << 29)) != 0u) {
        int16_t s58 = (int16_t)rd16(m, a3 + 0x58u);
        if (s58 >= 0x001C && s58 <= 0x001F) {
            r->d[1] = 0xFFFFFFFBu;                                 /* 0x02EF84: moveq #$fb, d1 */
            r->d[0] = 0u;                                          /* 0x02EF86: moveq #$0, d0 */
            r->a[7] += 4u;                                         /* 0x02EF88: rts */
            return 0;
        }
    }
    /* 0x02EF8A..0x02EF96: cmpi.w #$4, $5c(a3) ; bne.b $2ef98 */
    if (s5c == 4u) {
        r->d[1] = 0xFFFFFFFAu;                                     /* 0x02EF92: moveq #$fa, d1 */
        r->d[0] = 0u;                                              /* 0x02EF94: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02EF96: rts */
        return 0;
    }
    /* 0x02EF98..0x02EFB0: cmpi.w #$9, $5c(a3) ; cmpi.w #$c8, d2 ; bhi ; cmpi.w #$50, d2 ; bcs */
    if (s5c == 9u && d2w <= 0x00C8u && d2w >= 0x0050u) {
        r->d[1] = 0xFFFFFFF6u;                                     /* 0x02EFAC: moveq #$f6, d1 */
        r->d[0] = 0u;                                              /* 0x02EFAE: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02EFB0: rts */
        return 0;
    }
    /* 0x02EFB2..0x02EFCA: cmpi.w #$a, $5c(a3) ; cmpi.w #$9c, d2 ; bhi ; cmpi.w #$46, d2 ; bcs */
    if (s5c == 10u && d2w <= 0x009Cu && d2w >= 0x0046u) {
        r->d[1] = 0xFFFFFFF5u;                                     /* 0x02EFC6: moveq #$f5, d1 */
        r->d[0] = 0u;                                              /* 0x02EFC8: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02EFCA: rts */
        return 0;
    }
    /* 0x02EFCC..0x02EFE4: cmpi.w #$c, $5c(a3) ; cmpi.w #$c8, d2 ; bhi ; cmpi.w #$50, d2 ; bcs */
    if (s5c == 12u && d2w <= 0x00C8u && d2w >= 0x0050u) {
        r->d[1] = 0xFFFFFFF6u;                                     /* 0x02EFE0: moveq #$f6, d1 */
        r->d[0] = 0u;                                              /* 0x02EFE2: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02EFE4: rts */
        return 0;
    }
    /* 0x02EFE6..0x02EFF8: cmpi.w #$2, $5c(a3) ; cmpi.w #$a0, d2 ; bhi */
    if (s5c == 2u && d2w <= 0x00A0u) {
        r->d[1] = 0xFFFFFFFEu;                                     /* 0x02EFF4: moveq #$fe, d1 */
        r->d[0] = 0u;                                              /* 0x02EFF6: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02EFF8: rts */
        return 0;
    }
    /* 0x02EFFA..0x02F006: cmpi.w #$5, $5c(a3) ; bne.b $2f008 */
    if (s5c == 5u) {
        r->d[1] = 0xFFFFFFF9u;                                     /* 0x02F002: moveq #$f9, d1 */
        r->d[0] = 0u;                                              /* 0x02F004: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02F006: rts */
        return 0;
    }
    /* 0x02F008..0x02F01A: cmpi.w #$1, $5a(a3) ; cmpi.w #$72, d2 ; bhi */
    if (rd16(m, a3 + 0x5Au) == 1u && d2w <= 0x0072u) {
        r->d[1] = 0xFFFFFFF8u;                                     /* 0x02F016: moveq #$f8, d1 */
        r->d[0] = 0u;                                              /* 0x02F018: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02F01A: rts */
        return 0;
    }

    /* 0x02F01C: fallthrough to Kk_02F01C */
    return Kk_02F01C(m, r);
}
