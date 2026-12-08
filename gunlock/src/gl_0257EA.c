/* ROM 0x0257EA: collision / range test against a table of 0x20-byte entries at
 * A5-0x3CF0 (the count lives at A5-0x3CF8, one entry per call). For each entry
 * compare D5, D4, D3 and D2 with the four longs at +0, +4, +8, +0xC; when D2
 * falls inside its window, clear the "hit" bits (0xFC mask, or 0xFE/0xFD when
 * the entry carries a sub-index) of the object the entry points at (+0x1C).
 * Registers are untouched except D7 (restored) and A0 (the walk position). */
#include "gl_auto.h"

int Gl_0257EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint16_t d7w;
    int32_t v;

    /* 0x0257EA move.l d7,-(a7) */
    sp -= 4u;
    wr32(m, sp, r->d[7]);

    /* 0x0257EC move.w -$3cf8(a5),d7 ; 0x0257F0 bpl.b $257f6 */
    d7w = rd16(m, a5 - 0x3CF8u);
    if (d7w & 0x8000u) {
        /* 0x0257F2 move.l (a7)+,d7 ; 0x0257F4 rts */
        r->d[7] = rd32(m, sp);
        r->a[7] = sp + 8u;
        return 0;
    }

    /* 0x0257F6 lea.l -$3cf0(a5),a0 */
    a0 = a5 - 0x3CF0u;

    for (;;) {
        /* 0x0257FA cmp.l (a0)+,d5 ; 0x0257FC ble.b $25816 */
        v = (int32_t)rd32(m, a0); a0 += 4u;
        if ((int32_t)r->d[5] <= v) {
            a0 += 0x1Cu;                            /* 0x025816 lea.l $1c(a0),a0 */
        } else {
            /* 0x0257FE cmp.l (a0)+,d4 ; 0x025800 bgt.b $25822 */
            v = (int32_t)rd32(m, a0); a0 += 4u;
            if ((int32_t)r->d[4] > v) {
                a0 += 0x18u;                        /* 0x025822 lea.l $18(a0),a0 */
            } else {
                /* 0x025802 cmp.l (a0)+,d3 ; 0x025804 ble.b $2582e */
                v = (int32_t)rd32(m, a0); a0 += 4u;
                if ((int32_t)r->d[3] <= v) {
                    a0 += 0x14u;                    /* 0x02582E lea.l $14(a0),a0 */
                } else {
                    /* 0x025806 cmp.l (a0)+,d2 ; 0x025808 ble.b $2583a */
                    v = (int32_t)rd32(m, a0); a0 += 4u;
                    if ((int32_t)r->d[2] <= v) {
                        /* 0x02583A tst.w (a0)+ ; 0x02583C bne.b $25850 */
                        v = (int32_t)rd16(m, a0); a0 += 2u;
                        if (v == 0) {
                            /* 0x02583E lea.l $a(a0),a0 ; 0x025842 movea.l (a0)+,a1
                             * ; 0x025844 andi.b #$fc,(a1) */
                            a0 += 0xAu;
                            a1 = rd32(m, a0); a0 += 4u;
                            wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFCu));
                        } else {
                            /* 0x025850 cmp.l $2(a0),d2 ; 0x025854 bgt.b $2585e */
                            if ((int32_t)r->d[2] > (int32_t)rd32(m, a0 + 2u)) {
                                /* nothing */
                            } else {
                                /* 0x025856 movea.l $a(a0),a1 ; 0x02585A andi.b #$fe,(a1) */
                                a1 = rd32(m, a0 + 0xAu);
                                wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFEu));
                            }
                            /* 0x02585E cmp.l $6(a0),d3 ; 0x025862 ble.b $2586c */
                            if ((int32_t)r->d[3] > (int32_t)rd32(m, a0 + 6u)) {
                                /* 0x025864 movea.l $a(a0),a1 ; 0x025868 andi.b #$fd,(a1) */
                                a1 = rd32(m, a0 + 0xAu);
                                wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFDu));
                            }
                            a0 += 0xEu;                 /* 0x02586C lea.l $e(a0),a0 */
                        }
                    } else {
                        a0 += 0x10u;                    /* 0x02580A lea.l $10(a0),a0 */
                    }
                }
            }
        }

        /* 0x02580E / 0x02581A / 0x025826 / 0x025832 / 0x025848 / 0x025870 dbra d7 */
        d7w = (uint16_t)(d7w - 1u);
        if (d7w == 0xFFFFu)
            break;
    }

    /* 0x025812 / 0x02581E / 0x02582A / 0x025836 / 0x02584C / 0x025874
     * move.l (a7)+,d7 ; rts */
    r->d[7] = rd32(m, sp);
    r->a[0] = a0;
    r->a[7] = sp + 8u;
    return 0;
}
