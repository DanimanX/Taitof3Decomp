/* ROM 0x02DAD0: choose AI reaction code in D1 (D0=0) from opponent state A3, flags D6/D7, and distance D2.w, falling through to Kk_02DC08 */
#include "kk_auto.h"

int Kk_02DAD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d6 = r->d[6];
    uint32_t d7 = r->d[7];
    uint16_t d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    uint16_t s5c;

    /* 0x02DAD0: tst.w $11e(a2) ; 0x02DAD4: bne.w $2dc08 */
    if (rd16(m, a2 + 0x011Eu) != 0u) {
        return Kk_02DC08(m, r);
    }

    s5c = rd16(m, a3 + 0x5Cu);
    /* 0x02DAD8..0x02DAE4: btst.b #$1d, d7 ; bne.b $2daee ; cmpi.w #$1, $5c(a3) ; bne.w $2daee */
    if ((d7 & (1u << 29)) == 0u && s5c == 1u) {
        r->d[1] = 0u;                                              /* 0x02DAE8: moveq #$0, d1 */
        r->d[0] = 0u;                                              /* 0x02DAEA: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DAEC: rts */
        return 0;
    }
    /* 0x02DAEE..0x02DAFA: cmpi.w #$6, $5c(a3) ; bne.b $2dafc */
    if (s5c == 6u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x02DAF6: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x02DAF8: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DAFA: rts */
        return 0;
    }
    /* 0x02DAFC..0x02DB08: cmpi.w #$7, $5c(a3) ; bne.b $2db0a */
    if (s5c == 7u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x02DB04: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x02DB06: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DB08: rts */
        return 0;
    }
    /* 0x02DB0A..0x02DB16: cmpi.w #$8, $5c(a3) ; bne.b $2db18 */
    if (s5c == 8u) {
        r->d[1] = 0xFFFFFFF7u;                                     /* 0x02DB12: moveq #$f7, d1 */
        r->d[0] = 0u;                                              /* 0x02DB14: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DB16: rts */
        return 0;
    }
    /* 0x02DB18..0x02DB2A: cmpi.w #$a0, d2 ; bhi.b $2db2c ; cmpi.w #$3, $5c(a3) ; bne.b $2db2c */
    if (d2w <= 0x00A0u && s5c == 3u) {
        r->d[1] = 0xFFFFFFFCu;                                     /* 0x02DB26: moveq #$fc, d1 */
        r->d[0] = 0u;                                              /* 0x02DB28: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DB2A: rts */
        return 0;
    }
    /* 0x02DB2C..0x02DB4C: cmpi.w #$a0, d2 ; bhi ; btst #$1d, d6 ; beq ; cmpi.w #$1c/$1f, $58(a3) */
    if (d2w <= 0x00A0u && (d6 & (1u << 29)) != 0u) {
        int16_t s58 = (int16_t)rd16(m, a3 + 0x58u);
        if (s58 >= 0x001C && s58 <= 0x001F) {
            r->d[1] = 0xFFFFFFFBu;                                 /* 0x02DB48: moveq #$fb, d1 */
            r->d[0] = 0u;                                          /* 0x02DB4A: moveq #$0, d0 */
            r->a[7] += 4u;                                         /* 0x02DB4C: rts */
            return 0;
        }
    }
    /* 0x02DB4E..0x02DB5A: cmpi.w #$4, $5c(a3) ; bne.b $2db5c */
    if (s5c == 4u) {
        r->d[1] = 0xFFFFFFFAu;                                     /* 0x02DB56: moveq #$fa, d1 */
        r->d[0] = 0u;                                              /* 0x02DB58: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DB5A: rts */
        return 0;
    }
    /* 0x02DB5C..0x02DB74: cmpi.w #$9, $5c(a3) ; cmpi.w #$c8, d2 ; bhi ; cmpi.w #$50, d2 ; bcs */
    if (s5c == 9u && d2w <= 0x00C8u && d2w >= 0x0050u) {
        r->d[1] = 0xFFFFFFF6u;                                     /* 0x02DB70: moveq #$f6, d1 */
        r->d[0] = 0u;                                              /* 0x02DB72: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DB74: rts */
        return 0;
    }
    /* 0x02DB76..0x02DB8E: cmpi.w #$a, $5c(a3) ; cmpi.w #$9c, d2 ; bhi ; cmpi.w #$46, d2 ; bcs */
    if (s5c == 10u && d2w <= 0x009Cu && d2w >= 0x0046u) {
        r->d[1] = 0xFFFFFFF5u;                                     /* 0x02DB8A: moveq #$f5, d1 */
        r->d[0] = 0u;                                              /* 0x02DB8C: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DB8E: rts */
        return 0;
    }
    /* 0x02DB90..0x02DBA8: cmpi.w #$c, $5c(a3) ; cmpi.w #$c8, d2 ; bhi ; cmpi.w #$50, d2 ; bcs */
    if (s5c == 12u && d2w <= 0x00C8u && d2w >= 0x0050u) {
        r->d[1] = 0xFFFFFFF6u;                                     /* 0x02DBA4: moveq #$f6, d1 */
        r->d[0] = 0u;                                              /* 0x02DBA6: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DBA8: rts */
        return 0;
    }
    /* 0x02DBAA..0x02DBBA: tst.w d2 ; bmi.b $2dbbc ; cmpi.w #$4c, d2 ; bhi.b $2dbbc */
    if ((int16_t)d2w >= 0 && d2w <= 0x004Cu) {
        r->d[1] = set_word(r->d[1], 0xFFF4u);                      /* 0x02DBB4: move.w #$fff4, d1 */
        r->d[0] = 0u;                                              /* 0x02DBB8: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DBBA: rts */
        return 0;
    }
    /* 0x02DBBC..0x02DBD0: cmpi.w #$f, $5c(a3) ; cmpi.w #$a0, d2 ; bhi */
    if (s5c == 15u && d2w <= 0x00A0u) {
        r->d[1] = set_word(r->d[1], 0xFFF3u);                      /* 0x02DBCA: move.w #$fff3, d1 */
        r->d[0] = 0u;                                              /* 0x02DBCE: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DBD0: rts */
        return 0;
    }
    /* 0x02DBD2..0x02DBE4: cmpi.w #$2, $5c(a3) ; cmpi.w #$a0, d2 ; bhi */
    if (s5c == 2u && d2w <= 0x00A0u) {
        r->d[1] = 0xFFFFFFFEu;                                     /* 0x02DBE0: moveq #$fe, d1 */
        r->d[0] = 0u;                                              /* 0x02DBE2: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DBE4: rts */
        return 0;
    }
    /* 0x02DBE6..0x02DBF2: cmpi.w #$5, $5c(a3) ; bne.b $2dbf4 */
    if (s5c == 5u) {
        r->d[1] = 0xFFFFFFF9u;                                     /* 0x02DBEE: moveq #$f9, d1 */
        r->d[0] = 0u;                                              /* 0x02DBF0: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DBF2: rts */
        return 0;
    }
    /* 0x02DBF4..0x02DC06: cmpi.w #$1, $5a(a3) ; cmpi.w #$72, d2 ; bhi */
    if (rd16(m, a3 + 0x5Au) == 1u && d2w <= 0x0072u) {
        r->d[1] = 0xFFFFFFF8u;                                     /* 0x02DC02: moveq #$f8, d1 */
        r->d[0] = 0u;                                              /* 0x02DC04: moveq #$0, d0 */
        r->a[7] += 4u;                                             /* 0x02DC06: rts */
        return 0;
    }

    /* 0x02DC08: fallthrough to Kk_02DC08 */
    return Kk_02DC08(m, r);
}
