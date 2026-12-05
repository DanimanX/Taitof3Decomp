/* ROM 0x04533C: stage-task frame loop back edge — pop the Line-A yield word,
 * run one whole frame of stage services and suspend again at the 0x045338
 * $A010 yield.
 *
 *   0452B6 E9ED 03C1 8002   bfextu -$7FFE(a5){15:1},d0   (bit 0 of the word
 *                                                         at 0x400002)
 *   0452BC 4A79 00000308    tst.w $308.l                  (debug flag, ROM 0)
 *   0452C2 670A             beq.b 0x452CE
 *   0452C4 23FB 0520 0080 004403BC  move.l $80(a16,d0.w*4),$4403bc.l
 *   0452CE .. 04531E      21 bsr.w to the stage services
 *   045322 4A79 00000308    tst.w $308.l
 *   045328 670A             beq.b 0x45334
 *   04532A 23FC 00000000 004403BC  move.l #$0,$4403bc.l
 *   045334 3F3C 0001        move.w #$1,-(a7)
 *   045338 A010             dc.w $a010                    ($A010 yield)
 *   04533A 4E71             nop
 *   04533C 548F             addq.l #2,a7                  (entry)
 *   04533E 6000 FF76        bra.w 0x452B6
 *
 * The $308 word is 0 in the ROM, so both debug-only palette writes are dead
 * code here (no capture reaches them either). The palette table entry is
 * 0x45346 + (int16)d0.w * 4, i.e. 0x0000FF00 (d0 = 0) / 0x00FF00FF (d0 = -1).
 *
 * Capture: F3_INJECT=04533C F3_INJECT_AT=01B6E0 F3_EXIT=045338 F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1, state P_play2500: 5/5 pairs (a whole frame of
 * stage RAM updated: 0x400E70, 0x400EA8, 0x610940 ...). */
#include "bb_auto.h"

int Bb_04533C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t b;

    r->a[7] += 2u;                              /* 0x04533C addq.l #$2,a7 */

    /* 0x04533E bra.w $452b6 */
    b = rd16(m, a5 - 0x7FFEu);                  /* 0x0452B6 bfextu {15:1} */
    r->d[0] = (uint32_t)((b >> 0) & 1u);        /* bit 15 of the word = bit 0 */
    if (rd16(m, 0x00000308u) != 0u) {           /* 0x0452BC tst.w ; 0x0452C2 beq */
        uint32_t idx = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);
        /* 0x0452C4 move.l $80(a16,d0.w*4),$4403bc.l: EA = 0x0452C6 + 0x80
         * + d0.w*4. Dead code ($308 = 0), no capture reaches it. */
        wr32(m, 0x004403BCu, rd32(m, 0x00045346u + idx * 4u));
    }

    push_long(m, r, 0x0452D2u); if (Bb_04534A(m, r) < 0) return -1; /* 0x0452CE */
    push_long(m, r, 0x0452D6u); if (Bb_0456D4(m, r) < 0) return -1; /* 0x0452D2 */
    push_long(m, r, 0x0452DAu); if (Bb_045754(m, r) < 0) return -1; /* 0x0452D6 */
    push_long(m, r, 0x0452DEu); if (Bb_0457F4(m, r) < 0) return -1; /* 0x0452DA */
    push_long(m, r, 0x0452E2u); if (Bb_0458AE(m, r) < 0) return -1; /* 0x0452DE */
    push_long(m, r, 0x0452E6u); if (Bb_045A14(m, r) < 0) return -1; /* 0x0452E2 */
    push_long(m, r, 0x0452EAu); if (Bb_045A9C(m, r) < 0) return -1; /* 0x0452E6 */
    push_long(m, r, 0x0452EEu); if (Bb_045B26(m, r) < 0) return -1; /* 0x0452EA */
    push_long(m, r, 0x0452F2u); if (Bb_045D1E(m, r) < 0) return -1; /* 0x0452EE */
    push_long(m, r, 0x0452F6u); if (Bb_045D5E(m, r) < 0) return -1; /* 0x0452F2 */
    push_long(m, r, 0x0452FAu); if (Bb_045D60(m, r) < 0) return -1; /* 0x0452F6 */
    push_long(m, r, 0x0452FEu); if (Bb_045E74(m, r) < 0) return -1; /* 0x0452FA */
    push_long(m, r, 0x045302u); if (Bb_0462F6(m, r) < 0) return -1; /* 0x0452FE */
    push_long(m, r, 0x045306u); if (Bb_0466BE(m, r) < 0) return -1; /* 0x045302 */
    push_long(m, r, 0x04530Au); if (Bb_046798(m, r) < 0) return -1; /* 0x045306 */
    push_long(m, r, 0x04530Eu); if (Bb_0467E0(m, r) < 0) return -1; /* 0x04530A */
    push_long(m, r, 0x045312u); if (Bb_046866(m, r) < 0) return -1; /* 0x04530E */
    push_long(m, r, 0x045316u); if (Bb_0468EE(m, r) < 0) return -1; /* 0x045312 */
    push_long(m, r, 0x04531Au); if (Bb_045E14(m, r) < 0) return -1; /* 0x045316 */
    push_long(m, r, 0x04531Eu); if (Bb_0469A4(m, r) < 0) return -1; /* 0x04531A */
    push_long(m, r, 0x045322u); if (Bb_0469E6(m, r) < 0) return -1; /* 0x04531E */

    if (rd16(m, 0x00000308u) != 0u)             /* 0x045322 tst.w ; 0x045328 beq */
        wr32(m, 0x004403BCu, 0u);               /* 0x04532A (dead code) */
    push_word(m, r, 1u);                        /* 0x045334 move.w #$1,-(a7) */
    /* 0x045338 dc.w $a010: suspend the task for one frame; the capture's post
     * state is taken at this trap. */
    return 0;
}
