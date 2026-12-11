/* ROM 0x04060A: every 8th frame of the +0x88(A4) timer bump the +0x76(A4) sub-state,
 * then run the shared 0x0405E8 ease (the +0x64(A4) speed signs toward +0x1c, 1/32
 * easing, integrated into +0xc) and the 0x0409BA tick:
 *
 *   04060A  move.w $88(a4), d0 ; andi.w #$7, d0 ; bne.b $405e8
 *   040614  addi.w #$1, $76(a4)
 *   04061A  bra.b $405e8
 *   0405E8  move.l $64(a4), d0 ; tst.b $d2(a4) ; bne ; neg.l d0
 *           sub.l $1c(a4), d0 ; asr.l #$5 ; add.l d0, $1c(a4) ;
 *           move.l $1c(a4), d0 ; add.l d0, $c(a4) ; jmp $409ba
 */
#include "gl_auto.h"

int Gl_04060A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x04060A move.w $88(a4), d0 ; 0x04060E andi.w #$7, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0088u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint32_t)(uint16_t)((uint16_t)r->d[0] & 0x0007u);
    /* 0x040612 bne.b $405e8 */
    if ((uint16_t)r->d[0] == 0u) {
        /* 0x040614 addi.w #$1, $76(a4) */
        wr16(m, a4 + 0x0076u, (uint16_t)(rd16(m, a4 + 0x0076u) + 1u));
    }
    /* 0x04061A bra.b $405e8 (shared tail) */
    /* 0x0405E8 move.l $64(a4), d0 ; 0x0405EC tst.b $d2(a4) ; 0x0405F0 bne.b $405f4 */
    r->d[0] = rd32(m, a4 + 0x0064u);
    if (rd8(m, a4 + 0x00D2u) == 0u) {
        /* 0x0405F2 neg.l d0 */
        r->d[0] = 0u - r->d[0];
    }
    /* 0x0405F4 sub.l $1c(a4), d0 ; 0x0405F8 asr.l #$5, d0 */
    r->d[0] = (uint32_t)((int32_t)(r->d[0] - rd32(m, a4 + 0x001Cu)) >> 5);
    /* 0x0405FA add.l d0, $1c(a4) */
    wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + r->d[0]);
    /* 0x0405FE move.l $1c(a4), d0 ; 0x040602 add.l d0, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x001Cu);
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[0]);
    /* 0x040606 jmp $409ba(pc) */
    return Gl_0409BA(m, r);
}
