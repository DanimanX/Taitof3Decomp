/* ROM 0x0432A6: stage-3 boss sub-state tick. While the altitude/offset word at
 * A4+0x0C has already passed 0x2000 it just advances that offset by the frame
 * delta A5-0x294C and falls into the shared boss tail (0x0444D4 -> the
 * A4+0x7C mover, here 0x0445DA, then 0x0445EA). On the first frame below the
 * threshold it arms the next state A4+4 = 0x0432DE / mover 0x0445BC and
 * initialises A4+0x88/0x8C/0x1C, then falls through into 0x0432DE.
 *
 *   0432A6  cmpi.l #$2000,$c(a4) ; ble.b $432bc
 *   0432B0  move.l -$294c(a5),d0 ; add.l d0,$c(a4) ; bra.w $444d4
 *   0432BC  move.l #$432de,$4(a4) ; move.l #$445bc,$7c(a4)
 *   0432CC  clr.l $88(a4) ; move.l #$90,$8c(a4) ; move.l -$294c(a5),$1c(a4)
 *
 * 0x0444D4 is `jsr ([$7c,a4])` (return 0x0444DA) followed by `bra.w $445ea`,
 * so the tail is Gl_0445DA when A4+0x7C = 0x0445DA and then Gl_0445EA. */
#include "gl_auto.h"

int Gl_0432A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t step;
    uint32_t mover;

    if ((int32_t)rd32(m, a4 + 0x0Cu) > 0x2000) {       /* 0x0432A6 cmpi.l #$2000,$c(a4) ; 0x0432AE ble.b */
        step = rd32(m, a5 - 0x294Cu);                   /* 0x0432B0 move.l -$294c(a5),d0 */
        r->d[0] = step;
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + step); /* 0x0432B4 add.l d0,$c(a4) */

        /* 0x0432B8 bra.w $444d4: 0x0444D4 jsr ([$7c,a4]) */
        mover = rd32(m, a4 + 0x7Cu);
        push_long(m, r, 0x000444DAu);
        if (mover == 0x000445DAu) {
            if (Gl_0445DA(m, r) < 0) return -1;
        } else if (mover == 0x0004454Cu) {
            if (Gl_04454C(m, r) < 0) return -1;
        } else if (mover == 0x00044560u) {
            if (Gl_044560(m, r) < 0) return -1;
        } else if (mover == 0x000445BCu) {
            if (Gl_0445BC(m, r) < 0) return -1;
        } else {
            return -1;                                  /* mover not decompiled */
        }
        return Gl_0445EA(m, r);                         /* 0x0444DA bra.w $445ea */
    }

    /* 0x0432BC arm the next state and fall through into it */
    wr32(m, a4 + 0x04u, 0x000432DEu);                   /* 0x0432BC move.l #$432de,$4(a4) */
    wr32(m, a4 + 0x7Cu, 0x000445BCu);                   /* 0x0432C4 move.l #$445bc,$7c(a4) */
    wr32(m, a4 + 0x88u, 0u);                            /* 0x0432CC clr.l $88(a4) */
    wr32(m, a4 + 0x8Cu, 0x00000090u);                   /* 0x0432D0 move.l #$90,$8c(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a5 - 0x294Cu));         /* 0x0432D8 move.l -$294c(a5),$1c(a4) */
    return -1;                                          /* 0x0432DE.. (no capture reaches it yet, not counted) */
}
