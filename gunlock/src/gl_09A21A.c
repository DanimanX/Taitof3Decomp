/* ROM 0x09A21A: for 4 child slots at A4+0xC0 (stride 0x50), set +0x48 to 0xFFFF whenever A4+0xB0[i] != 0. */
#include "gl_auto.h"

int Gl_09A21A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0x00C0u;                 /* 0x09A21A lea.l $c0(a4), a3 */
    uint32_t d7 = 0u;                           /* 0x09A21E moveq #$0, d7 */

    do {
        /* 0x09A220  tst.l $b0(a4, d7.w * 4) ; beq.b $9a22e */
        if (rd32(m, a4 + 0x00B0u + (uint32_t)(int32_t)(int16_t)d7 * 4u) != 0u) {
            wr16(m, a3 + 0x48u, 0xFFFFu);       /* 0x09A228 move.w #$ffff, $48(a3) */
        }
        a3 += 0x50u;                            /* 0x09A22E lea.l $50(a3), a3 */
        d7 = set_word(d7, (uint16_t)(d7 + 1u)); /* 0x09A232 addq.w #$1, d7 */
    } while ((uint16_t)d7 != 4u);               /* 0x09A234..0x09A238 cmpi.w #$4, d7 ; bne */

    r->a[3] = a3;
    r->d[7] = d7;
    r->a[7] += 4u;                              /* 0x09A23A rts */
    return 0;
}
