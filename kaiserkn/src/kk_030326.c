/* ROM 0x030326: choose AI reaction code in D1 (D0=0) from opponent state A3, flags D6/D7, and distance D2.w, falling through to Kk_030460 */
#include "kk_auto.h"

int Kk_030326(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];
    uint16_t d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t s5c;

    /* 0x030326: tst.w $11e(a2) ; 0x03032A: bne.w $30460 */
    if (rd16(m, a2 + 0x011Eu) != 0u) {
        return Kk_030460(m, r);
    }

    s5c = rd16(m, a3 + 0x5Cu);
    /* 0x03032E..0x03033A: btst.b #$1d, d7 ; bne.b $30344 ; cmpi.w #$1, $5c(a3) ; bne.w $30344 */
    if ((d7 & (1u << 29)) == 0u && s5c == 1u) {
        r->d[1] = 0u;                                              /* 0x03033E: moveq #$0, d1 */
        r->d[0] = 0u;                                              /* 0x030340: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x030342: rts */
        return 0;
    }
    /* 0x030344..0x030350: cmpi.w #$6, $5c(a3) ; bne.b $30352 */
    if (s5c == 6u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x03034C: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x03034E: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x030350: rts */
        return 0;
    }
    /* 0x030352..0x03035E: cmpi.w #$7, $5c(a3) ; bne.b $30360 */
    if (s5c == 7u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x03035A: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x03035C: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03035E: rts */
        return 0;
    }
    /* 0x030360..0x03036C: cmpi.w #$8, $5c(a3) ; bne.b $3036e */
    if (s5c == 8u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x030368: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x03036A: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03036C: rts */
        return 0;
    }
    /* 0x03036E..0x030380: cmpi.w #$a0, d2 ; bhi.b $30382 ; cmpi.w #$3, $5c(a3) ; bne.b $30382 */
    if (d2w <= 0x00A0u && s5c == 3u) {
        r->d[1] = 0xFFFFFFFCu;                                     /* 0x03037C: moveq #$fc, d1 */
        r->d[0] = 0u;                                              /* 0x03037E: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x030380: rts */
        return 0;
    }
    /* 0x030382..0x0303A2: cmpi.w #$a0, d2 ; bhi ; btst #$1d, d6 ; beq ; cmpi.w #$1c/$1f, $58(a3) */
    if (d2w <= 0x00A0u && (d6 & (1u << 29)) != 0u) {
        int16_t s58 = (int16_t)rd16(m, a3 + 0x58u);
        if (s58 >= 0x001C && s58 <= 0x001F) {
            r->d[1] = 0xFFFFFFFBu;                                 /* 0x03039E: moveq #$fb, d1 */
            r->d[0] = 0u;                                          /* 0x0303A0: moveq #$0, d0 */
            r->a[7] += 4u;                                         /* 0x0303A2: rts */
            return 0;
        }
    }
    /* 0x0303A4..0x0303B0: cmpi.w #$4, $5c(a3) ; bne.b $303b2 */
    if (s5c == 4u) {
        r->d[1] = 0xFFFFFFFAu;                                     /* 0x0303AC: moveq #$fa, d1 */
        r->d[0] = 0u;                                              /* 0x0303AE: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x0303B0: rts */
        return 0;
    }
    /* 0x0303B2..0x0303CA: cmpi.w #$9, $5c(a3) ; cmpi.w #$c8, d2 ; bhi ; cmpi.w #$50, d2 ; bcs */
    if (s5c == 9u && d2w <= 0x00C8u && d2w >= 0x0050u) {
        r->d[1] = 0xFFFFFFF6u;                                     /* 0x0303C6: moveq #$f6, d1 */
        r->d[0] = 0u;                                              /* 0x0303C8: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x0303CA: rts */
        return 0;
    }
    /* 0x0303CC..0x0303E4: cmpi.w #$a, $5c(a3) ; cmpi.w #$9c, d2 ; bhi ; cmpi.w #$46, d2 ; bcs */
    if (s5c == 10u && d2w <= 0x009Cu && d2w >= 0x0046u) {
        r->d[1] = 0xFFFFFFF5u;                                     /* 0x0303E0: moveq #$f5, d1 */
        r->d[0] = 0u;                                              /* 0x0303E2: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x0303E4: rts */
        return 0;
    }
    /* 0x0303E6..0x0303FE: cmpi.w #$c, $5c(a3) ; cmpi.w #$c8, d2 ; bhi ; cmpi.w #$50, d2 ; bcs */
    if (s5c == 12u && d2w <= 0x00C8u && d2w >= 0x0050u) {
        r->d[1] = 0xFFFFFFF6u;                                     /* 0x0303FA: moveq #$f6, d1 */
        r->d[0] = 0u;                                              /* 0x0303FC: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x0303FE: rts */
        return 0;
    }
    /* 0x030400..0x030414: cmpi.w #$e, $5c(a3) ; cmpi.w #$1, $56(a3) */
    if (s5c == 14u && rd16(m, a3 + 0x56u) == 1u) {
        r->d[1] = 0xFFFFFFF3u;                                     /* 0x030410: moveq #$f3, d1 */
        r->d[0] = 0u;                                              /* 0x030412: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x030414: rts */
        return 0;
    }
    /* 0x030416..0x030428: cmpi.w #$f, $5c(a3) ; cmpi.w #$a0, d2 ; bhi */
    if (s5c == 15u && d2w <= 0x00A0u) {
        r->d[1] = 0xFFFFFFF2u;                                     /* 0x030424: moveq #$f2, d1 */
        r->d[0] = 0u;                                              /* 0x030426: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x030428: rts */
        return 0;
    }
    /* 0x03042A..0x03043C: cmpi.w #$2, $5c(a3) ; cmpi.w #$a0, d2 ; bhi */
    if (s5c == 2u && d2w <= 0x00A0u) {
        r->d[1] = 0xFFFFFFFEu;                                     /* 0x030438: moveq #$fe, d1 */
        r->d[0] = 0u;                                              /* 0x03043A: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03043C: rts */
        return 0;
    }
    /* 0x03043E..0x03044A: cmpi.w #$5, $5c(a3) ; bne.b $3044c */
    if (s5c == 5u) {
        r->d[1] = 0xFFFFFFF9u;                                     /* 0x030446: moveq #$f9, d1 */
        r->d[0] = 0u;                                              /* 0x030448: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03044A: rts */
        return 0;
    }
    /* 0x03044C..0x03045E: cmpi.w #$1, $5a(a3) ; cmpi.w #$72, d2 ; bhi */
    if (rd16(m, a3 + 0x5Au) == 1u && d2w <= 0x0072u) {
        r->d[1] = 0xFFFFFFF8u;                                     /* 0x03045A: moveq #$f8, d1 */
        r->d[0] = 0u;                                              /* 0x03045C: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x03045E: rts */
        return 0;
    }

    /* 0x030460: fallthrough to Kk_030460 */
    return Kk_030460(m, r);
}
