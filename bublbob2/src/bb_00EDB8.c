/* ROM 0x00EDB8: populate the stage-select / round-intro HUD sprite slots at
 * A5-0x2FC0 (round number digits, stage title string from 0x4796E, and 3-char
 * suffix from A5+0x160). */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

int Bb_00EDB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x2FC0u;                /* 0x00EDB8 lea -$2fc0(a5),a0 */
    uint32_t a1 = r->a[1];
    uint32_t d0, d1;
    uint16_t w;
    int i;

    w = rd16(m, a5 + 0x00F6u);                 /* 0x00EDBC move.w $f6(a5),d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | w;
    w = rd16(m, 0x0000EF04u + SX(d0) * 4u);    /* 0x00EDC0 move.w (0xEF04,d0.w*4),d1 */
    d1 = (r->d[1] & 0xFFFF0000u) | w;
    wr32(m, a0 + 0x34u, rd32(m, 0x0000EE74u + SX(d1) * 4u)); /* 0x00EDC6 */

    w = (uint16_t)(rd16(m, 0x0000EF06u + SX(d0) * 4u) + rd16(m, a5 + 0x00F8u)); /* 0x00EDCE-0x00EDD4 */
    d0 = (d0 & 0xFFFF0000u) | w;
    if ((uint16_t)(w - 10u) & 0x8000u) {       /* 0x00EDD8 cmpi.w #$a,d0 ; bmi */
        /* 0x00EDF8 (no capture reaches it yet, not counted) */
        wr32(m, a0 + 0x48u, rd32(m, 0x0000EEE0u + SX(d0) * 4u));
        wr32(m, a0 + 0x52u, 0x00065860u);      /* 0x00EE00 */
    } else {
        int32_t sd0 = (int32_t)(int16_t)w;     /* 0x00EDDE ext.l d0 */
        uint32_t ud0 = (uint32_t)sd0;
        uint32_t q = ud0 / 10u;                /* 0x00EDE0 divu.w #$a,d0 */
        uint32_t rem = ud0 % 10u;

        if (q <= 0xFFFFu) {
            d0 = ((rem & 0xFFFFu) << 16) | (q & 0xFFFFu);
        } else {
            d0 = ud0;
        }
        wr32(m, a0 + 0x48u, rd32(m, 0x0000EEE0u + SX(d0) * 4u)); /* 0x00EDE4 */
        d0 = (d0 >> 16) | (d0 << 16);          /* 0x00EDEC swap d0 */
        wr32(m, a0 + 0x52u, rd32(m, 0x0000EEE0u + SX(d0) * 4u)); /* 0x00EDEE */
    }

    if (rd16(m, 0x0000EF80u) != 0u) {          /* 0x00EE08 tst.w $ef80.l ; beq */
        a0 = rd32(m, a5 + 0x0154u);            /* 0x00EE12 */
        w = (uint16_t)(rd16(m, a0 + 0x10u) << 5); /* 0x00EE16-0x00EE1A */
        d0 = (d0 & 0xFFFF0000u) | w;
        a1 = 0x0004796Eu + SX(d0);             /* 0x00EE1C lea $4796e(d0.w),a1 */
        a0 = a5 - 0x2F28u;                     /* 0x00EE24 */
        d0 = (d0 & 0xFFFF0000u) | 0x001Fu;     /* 0x00EE28 move.w #$1f,d0 */
        d1 = 0u;                               /* 0x00EE2C moveq #0,d1 */
        for (i = 0x1F; i >= 0; i--) {          /* 0x00EE2E..0x00EE4E */
            d1 = (uint32_t)rd8(m, a1++);       /* 0x00EE2E-0x00EE30 move.b (a1)+,d1 ; andi.w #$ff,d1 */
            if ((uint16_t)d1 == 0x0020u) {     /* 0x00EE34 cmpi.w #$20,d1 */
                wr32(m, a0, 0x00065860u);      /* 0x00EE3A */
            } else {
                wr32(m, a0, rd32(m, 0x0009E48Cu + SX(d1) * 4u)); /* 0x00EE42 */
            }
            a0 += 0x0Au;                       /* 0x00EE4A */
        }
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;     /* dbra ends at 0xFFFF */
    }

    if (rd16(m, 0x0000EF82u) != 0u) {          /* 0x00EE52 tst.w $ef82.l ; beq */
        a0 = a5 - 0x2DE8u;                     /* 0x00EE5A */
        a1 = a5 + 0x0160u;                     /* 0x00EE5E */
        d0 = 2u;                               /* 0x00EE62 moveq #2,d0 */
        d1 = 0u;                               /* 0x00EE64 moveq #0,d1 */
        for (i = 2; i >= 0; i--) {             /* 0x00EE66..0x00EE72 */
            d1 = (d1 & 0xFFFFFF00u) | (uint32_t)rd8(m, a1++); /* 0x00EE66 move.b (a1)+,d1 */
            wr32(m, a0, rd32(m, 0x0000EF5Cu + SX(d1) * 4u)); /* 0x00EE68 */
            a0 += 0x0Au;                       /* 0x00EE6E */
        }
        d0 = 0x0000FFFFu;                      /* dbra ends at 0xFFFF */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                             /* 0x00EE76 rts */
    return 0;
}
