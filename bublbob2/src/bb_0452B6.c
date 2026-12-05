/* ROM 0x0452B6: one frame of the "objects and effects" task: bit 15 of
 * A5-0x7FFE picks one of the two palette-DMA sources (0x045346) written to
 * 0x4403BC while the debug/coin flag at 0x308 is set, then every per-object
 * subsystem runs (boxes, bubbles, enemies, items, sparks, texts, ...) and the
 * frame ends with the task yield. The Line-A 0xA010 at 0x045338 is outside the
 * captured function. */
#include "bb_auto.h"

int Bb_0452B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = (uint32_t)(rd8(m, a5 - 0x7FFDu) >> 7) & 1u; /* 0x0452B6 bfextu -$7ffe(a5){15:1},d0 */
    if (rd16(m, 0x00000308u) != 0u) {                      /* 0x0452BC tst.w $308 ; 0x0452C2 beq */
        wr32(m, 0x004403BCu,                               /* 0x0452C4 move.l $80(a16,d0.w*4),$4403bc */
             rd32(m, 0x045346u + (r->d[0] & 1u) * 4u));
    }
    push_long(m, r, 0x000452D2u); if (Bb_04534A(m, r) < 0) return -1; /* 0x0452CE */
    push_long(m, r, 0x000452D6u); if (Bb_0456D4(m, r) < 0) return -1; /* 0x0452D2 */
    push_long(m, r, 0x000452DAu); if (Bb_045754(m, r) < 0) return -1; /* 0x0452D6 */
    push_long(m, r, 0x000452DEu); if (Bb_0457F4(m, r) < 0) return -1; /* 0x0452DA */
    push_long(m, r, 0x000452E2u); if (Bb_0458AE(m, r) < 0) return -1; /* 0x0452DE */
    push_long(m, r, 0x000452E6u); if (Bb_045A14(m, r) < 0) return -1; /* 0x0452E2 */
    push_long(m, r, 0x000452EAu); if (Bb_045A9C(m, r) < 0) return -1; /* 0x0452E6 */
    push_long(m, r, 0x000452EEu); if (Bb_045B26(m, r) < 0) return -1; /* 0x0452EA */
    push_long(m, r, 0x000452F2u); if (Bb_045D1E(m, r) < 0) return -1; /* 0x0452EE */
    /* 0x0452F2 bsr.w 0x045D5E = the 2-byte "rts" leaf: nothing to do. */
    push_long(m, r, 0x000452FAu); if (Bb_045D60(m, r) < 0) return -1; /* 0x0452F6 */
    push_long(m, r, 0x000452FEu); if (Bb_045E74(m, r) < 0) return -1; /* 0x0452FA */
    push_long(m, r, 0x00045302u); if (Bb_0462F6(m, r) < 0) return -1; /* 0x0452FE */
    push_long(m, r, 0x00045306u); if (Bb_0466BE(m, r) < 0) return -1; /* 0x045302 */
    push_long(m, r, 0x0004530Au); if (Bb_046798(m, r) < 0) return -1; /* 0x045306 */
    push_long(m, r, 0x0004530Eu); if (Bb_0467E0(m, r) < 0) return -1; /* 0x04530A */
    push_long(m, r, 0x00045312u); if (Bb_046866(m, r) < 0) return -1; /* 0x04530E */
    push_long(m, r, 0x00045316u); if (Bb_0468EE(m, r) < 0) return -1; /* 0x045312 */
    push_long(m, r, 0x0004531Au); if (Bb_045E14(m, r) < 0) return -1; /* 0x045316 */
    push_long(m, r, 0x0004531Eu); if (Bb_0469A4(m, r) < 0) return -1; /* 0x04531A */
    push_long(m, r, 0x00045322u); if (Bb_0469E6(m, r) < 0) return -1; /* 0x04531E */
    if (rd16(m, 0x00000308u) != 0u)                        /* 0x045322 tst.w $308 */
        wr32(m, 0x004403BCu, 0u);                          /* 0x04532A */
    push_word(m, r, 0x0001u);                              /* 0x045334 move.w #$1,-(a7) */
    return 0;                                              /* capture post = 0x045338 */
}
