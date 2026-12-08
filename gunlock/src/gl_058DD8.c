/* ROM 0x058DD8: twin of 0x058A5A for the second object (A4+0xC4 state): aim
 * check through 0xA6EA, then the 4-way state dispatch of table 0x58E78 whose
 * first state ($104/$106 blink timer) is modelled. */
#include "gl_auto.h"

int Gl_058DD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1, d0, d1, d2, d3;
    uint16_t v, nv;

    /* 0x058DD8  tst.b $2d2(a4) ; 0x058DDC bne.b $58de2 */
    if (rd8(m, a4 + 0x02D2u) == 0u) {
        /* 0x058DDE  st.b $2d2(a4) */
        wr8(m, a4 + 0x02D2u, 0xFFu);
    }

    /* 0x058DE2  tst.b $e4(a4) ; 0x058DE6 bne.w $58fda */
    if (rd8(m, a4 + 0x00E4u) != 0u) {
        /* 0x058FDA..0x05909E: the $e6 countdown/hit path (needs 0x29E7E and
         * 0xB562A): no capture reaches it -> 0x058FDA */
        return -1;
    }

    /* 0x058DEA  tst.b $105(a4) ; 0x058DEE beq.w $58e66 */
    if (rd8(m, a4 + 0x0105u) != 0u) {
        /* 0x058DF2  cmpi.b #$2,$c4(a4) ; 0x058DF8 beq.w $58fda */
        if (rd8(m, a4 + 0x00C4u) == 0x02u) {
            return -1;      /* 0x058FDA (same unmodelled path) */
        }
        /* 0x058DFC  movea.l $110(a4),a1 */
        a1 = rd32(m, a4 + 0x0110u);
        r->a[1] = a1;
        /* 0x058E00  move.w $24(a4),d0 ; 0x058E04 move.w $26(a4),d1
         * 0x058E08 addi.w #$30,d0 ; 0x058E0C addi.w #$40,d1 */
        d0 = (r->d[0] & 0xFFFF0000u) |
             (uint32_t)(uint16_t)(rd16(m, a4 + 0x0024u) + 0x0030u);
        d1 = (r->d[1] & 0xFFFF0000u) |
             (uint32_t)(uint16_t)(rd16(m, a4 + 0x0026u) + 0x0040u);
        r->d[0] = d0;
        r->d[1] = d1;
        /* 0x058E10  move.w $24(a1),d2 ; 0x058E14 move.w $26(a1),d3 */
        d2 = (r->d[2] & 0xFFFF0000u) | (uint32_t)rd16(m, a1 + 0x0024u);
        d3 = (r->d[3] & 0xFFFF0000u) | (uint32_t)rd16(m, a1 + 0x0026u);
        r->d[2] = d2;
        r->d[3] = d3;
        /* 0x058E18  jsr $a6ea.l */
        push_long(m, r, 0x00058E1Eu);
        if (Gl_00A6EA(m, r) < 0)
            return -1;

        /* 0x058E1E  move.b d0,d2 ; 0x058E20 bpl.b $58e64 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0x000000FFu);
        if (!(r->d[2] & 0x80u)) {
            /* 0x058E64  rts */
            r->a[7] = sp + 4u;
            return 0;
        }
        d2 = r->d[2];
        /* 0x058E22  tst.b $c4(a4) ; 0x058E26 bne.b $58e4e */
        if (rd8(m, a4 + 0x00C4u) != 0u) {
            /* 0x058E4E  cmpi.b #$1,$c4(a4) ; 0x058E54 bne.b $58e66 */
            if (rd8(m, a4 + 0x00C4u) == 0x01u) {
                /* 0x058E56  move.b d2,$108(a4) ; 0x058E5A addi.b #$80,d2
                 * 0x058E5E cmpi.b #$40,d2 ; 0x058E62 ble.b $58e66 */
                wr8(m, a4 + 0x0108u, (uint8_t)d2);
                d2 = (d2 & 0xFFFFFF00u) | (uint32_t)(uint8_t)((uint8_t)d2 + 0x80u);
                r->d[2] = d2;
                if ((int8_t)(uint8_t)d2 > 0x40) {
                    /* 0x058E64  rts */
                    r->a[7] = sp + 4u;
                    return 0;
                }
            }
        } else {
            /* 0x058E28  andi.w #$ff,d2 ; 0x058E2C cmpi.w #$80,d2 ; bpl.b $58e3a */
            d2 = (d2 & 0xFFFF0000u) | (d2 & 0x000000FFu);
            r->d[2] = d2;
            if (!((uint16_t)((uint16_t)d2 - 0x0080u) & 0x8000u)) {
                /* 0x058E3A  cmpi.w #$c0,d2 ; 0x058E3E bmi.b $58e48 */
                if ((int16_t)(uint16_t)((uint16_t)d2 - 0x00C0u) < 0) {
                    /* 0x058E48  move.b d2,$108(a4) */
                    wr8(m, a4 + 0x0108u, (uint8_t)d2);
                } else {
                    /* 0x058E40  move.b #$c0,$108(a4) */
                    wr8(m, a4 + 0x0108u, 0xC0u);
                }
            } else {
                /* 0x058E32  move.b #$80,$108(a4) */
                wr8(m, a4 + 0x0108u, 0x80u);
            }
        }
    }

    /* 0x058E66  move.b $c4(a4),d0 ; 0x058E6A andi.w #$3,d0
     * 0x058E6E move.w $58e78(pc,d0.w),d0 ; 0x058E74 jmp $58e78(pc,d0.w) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x00C4u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00000003u);
    {
        uint32_t idx = r->d[0] & 3u;
        uint16_t off = rd16(m, 0x00058E78u + idx * 2u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)off;
        if (idx != 0u)
            return -1;      /* 0x058F52 / 0x058FDA states: no capture reaches them */
    }

    /* ---- 0x058E80 (state 0, table offset 0x0008) ---- */
    /* 0x058E80  tst.b $104(a4) ; 0x058E84 bne.b $58ea2 */
    if (rd8(m, a4 + 0x0104u) == 0u) {
        /* 0x058E86  move.w #$40,$106(a4) */
        wr16(m, a4 + 0x0106u, 0x0040u);
        /* 0x058E8C  move.w -$5cf0(a5),d2 ; 0x058E90 asr.w #2,d2
         * 0x058E94 andi.w #$3,d2 ; 0x058E96 sub.w d2,$106(a4) */
        v = (uint16_t)rd16(m, a5 - 0x5CF0u);
        d2 = (r->d[2] & 0xFFFF0000u) | (uint32_t)(uint16_t)((int16_t)v >> 2);
        d2 = (d2 & 0xFFFF0000u) | (d2 & 0x00000003u);
        r->d[2] = d2;
        wr16(m, a4 + 0x0106u, (uint16_t)(rd16(m, a4 + 0x0106u) - (uint16_t)d2));
        /* 0x058E9A  sf.b $105(a4) ; 0x058E9E st.b $104(a4) */
        wr8(m, a4 + 0x0105u, 0x00u);
        wr8(m, a4 + 0x0104u, 0xFFu);
    }

    /* 0x058EA2  subq.w #1,$106(a4) ; 0x058EA6 bhi.w $58eb2 */
    v = rd16(m, a4 + 0x0106u);
    nv = (uint16_t)(v - 1u);
    wr16(m, a4 + 0x0106u, nv);
    if (v == 0u || nv == 0u) {
        /* 0x058EAA  sf.b $104(a4) ; 0x058EAE st.b $105(a4) */
        wr8(m, a4 + 0x0104u, 0x00u);
        wr8(m, a4 + 0x0105u, 0xFFu);
    }

    /* 0x058EB2  cmpi.w #$30,$106(a4) ; 0x058EB8 bpl.b $58f20 */
    nv = rd16(m, a4 + 0x0106u);
    if (!((uint16_t)(nv - 0x0030u) & 0x8000u)) {
        /* 0x058F20  rts */
        r->a[7] = sp + 4u;
        return 0;
    }
    /* 0x058EBA  cmpi.w #$10,$106(a4) ; 0x058EC0 bmi.b $58f20 */
    if ((uint16_t)(nv - 0x0010u) & 0x8000u) {
        /* 0x058F20  rts */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x058EC2..0x058F1E: sprite emission (tables 0x58F22/0x58F32/0x58F42,
     * 0x3C830): no capture reaches it -> 0x058EC2 */
    return -1;
}
