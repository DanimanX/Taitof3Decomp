/* ROM 0x0A3F2E: round/scene intro prologue — optional "music 0x85" selection,
 * then a 0x27-item text/slot pass that yields once per item (0x0A4482). The
 * capture stops at the first yield (0x0A44C6), so only the prologue up to that
 * yield is translated here.
 *
 *   0A3F2E  4A2D 819E      tst.b  -$7E62(a5)      ; A5-0x7E62
 *   0A3F32  661C           bne    0x0A3F50
 *   0A3F34  4A2D 021C      tst.b  $21C(a5)
 *   0A3F38  6716           beq    0x0A3F50
 *   0A3F3A  0C2D 0002 CD95 cmpi.b #$2,-$326B(a5)
 *   0A3F40  670E           beq    0x0A3F50
 *   0A3F42  3F3C 0085      move.w #$85,-(a7)
 *   0A3F46  0C57 008B      cmpi.w #$8B,(a7)
 *   0A3F4A  DEFC 0002      adda.w #$2,a7
 *   0A3F4E  6612           bne    0x0A3F62        (0x85-0x8B is never zero)
 *   0A3F50  3B7C 0085 CD4C move.w #$85,-$32B4(a5)
 *   0A3F56  3F3C 0085      move.w #$85,-(a7)
 *   0A3F5A  4EB9 000F42E6  jsr    0x0F42E6
 *   0A3F60  548F           addq.l #$2,a7
 *   0A3F62  363C 0027      move.w #$27,d3          (0x27 = 39 items)
 *   0A3F66  6100 051A      bsr.w  0x0A4482        (draw one item, yield a frame)
 *
 * Everything past the first yield (the 0x2D0-frame loop at 0x0A3FCC, the
 * sub-scene ids 0xE5/0xD1 at 0x0A43A6/0x0A441A and the loop tail 0x0A44CA) is
 * reached only on later frames, so no capture of this entry observes it: not
 * translated here, not counted.
 *
 * Capture: F3_INJECT=0A3F2E F3_INJECT_AT=01B6E0 F3_EXIT=0A44C6 F3_INJECT_ABORT=1
 * F3_NOIRQ=1, state P_play2500: 4/4 pairs. The game state at the hook takes the
 * 0x0A3F50 branch (A5-0x7E62 != 0), so the 0x0A3F42..0x0A3F4E path carries no
 * capture (0x0A3F42 no capture reaches it yet, not counted). */
#include "bb_auto.h"

int Bb_0A3F2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0A3F2E..0x0A3F40: three guards, any of them jumps to 0x0A3F50 */
    if (rd8(m, a5 - 0x7E62u) != 0u ||
        rd8(m, a5 + 0x021Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 0x02u) {
        wr16(m, a5 - 0x32B4u, 0x0085u);        /* 0x0A3F50 move.w #$85,-$32b4(a5) */
        push_word(m, r, 0x0085u);              /* 0x0A3F56 move.w #$85,-(a7) */
        push_long(m, r, 0x000A3F60u);          /* 0x0A3F5A jsr 0x000F42E6 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                         /* 0x0A3F60 addq.l #$2,a7 */
    } else {
        push_word(m, r, 0x0085u);              /* 0x0A3F42 move.w #$85,-(a7) */
        r->a[7] += 2u;                         /* 0x0A3F4A adda.w #$2,a7 (cmpi.w
                                                * #$8b at 0x0A3F46 never matches) */
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0027u; /* 0x0A3F62 move.w #$27,d3 */
    push_long(m, r, 0x000A3F6Au);              /* 0x0A3F66 bsr.w 0x0A4482 */
    if (Bb_0A4482(m, r) < 0)
        return -1;
    /* 0x0A44C6 dc.w $a010: the per-item task yield; the capture's post state
     * is taken at this instruction, which the callee already reproduces. */
    return 0;
}
