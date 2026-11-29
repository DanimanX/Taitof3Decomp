/* ROM 0x0D013C: emit one animation frame for the object at A4. A4+0x0E indexes
 * the frame pointer table at 0x0D03D4 (0x0D0142 + 0x292); a null/negative entry
 * ends the animation with clr.w (A4). Otherwise the frame descriptor's two sizes
 * at (A2)/(A2+2) are turned into (0xFFFF - size) << 3 + A4+0x0A/+0x0C - camera
 * (A5+0x1BC4/+0x1BC6), appended to the display list at A5+0x1D00 as
 * { A2, 0, 0, x, y, 0x000A, 0, 0 } while A5+0x1CF0 slots last, then A4+0x0E
 * advances, A4+0x18 clears and A4+4 re-arms 0x0D013C. */
#include "ea_auto.h"

int Ea_0D013C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1;
    uint32_t a0, a2;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x000Eu)); /* 0x0D013C move.w $e(a4),d0 */
    /* 0x0D0140 move.l $292(a16,d0.w*4),d0: PC (0x0D0142) + 0x292 + d0.w*4 */
    d0 = rd32(m, 0x000D0142u + 0x0292u +
                 (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
    r->d[0] = d0;                                  /* 0x0D0146 nop */
    if ((int32_t)d0 <= 0) goto l_a8;               /* 0x0D0148 ble.b $d01a8 */

    a2 = d0;                                       /* 0x0D014A movea.l d0,a2 */
    r->a[2] = a2;
    d0 = 0xFFFFFFFFu;                              /* 0x0D014C moveq #$ff,d0 */
    d1 = 0xFFFFFFFFu;                              /* 0x0D014E moveq #$ff,d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a2 + 0x0002u))); /* 0x0D0150 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a2 + 0x0000u))); /* 0x0D0154 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 3)); /* 0x0D0156 lsl.w #$3,d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 3)); /* 0x0D0158 lsl.w #$3,d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x000Au))); /* 0x0D015A */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x000Cu))); /* 0x0D015E */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u))); /* 0x0D0162 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u))); /* 0x0D0166 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (rd16(m, a5 + 0x1CF0u) != 0u) {             /* 0x0D016A tst.w ; beq.b */
        a0 = rd32(m, a5 + 0x1D00u);                /* 0x0D0170 movea.l $1d00(a5),a0 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x0D0174 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x0D0178 */
        a0 -= 2u; wr16(m, a0, 0x000Au);            /* 0x0D017C */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);       /* 0x0D0180 move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);       /* 0x0D0182 move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x0D0184 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x0D0188 */
        a0 -= 4u; wr32(m, a0, a2);                 /* 0x0D018C move.l a2,-(a0) */
        r->a[0] = a0;
        /* 0x0D018E subq.w #$1,$1cf0(a5) ; 0x0D0192 move.l a0,$1d00(a5) */
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);
    }
    /* 0x0D0196 addq.w #$1,$e(a4) ; 0x0D019A clr.w $18(a4) ;
     * 0x0D019E move.l #$d013c,$4(a4) */
    wr16(m, a4 + 0x000Eu, (uint16_t)(rd16(m, a4 + 0x000Eu) + 1u));
    wr16(m, a4 + 0x0018u, 0u);
    wr32(m, a4 + 0x0004u, 0x000D013Cu);
    r->a[7] += 4u;                                 /* 0x0D01A6 rts */
    return 0;

l_a8:
    wr16(m, a4, 0u);                               /* 0x0D01A8 clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x0D01AA rts */
    return 0;
}
