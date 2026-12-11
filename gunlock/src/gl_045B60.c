/* ROM 0x045B60: arm the second shadow sub-block's retract-in motion script
 * (handler 0x045B80, state 4, script at ROM 0x45C90, initial angle 0xC000) and
 * fall straight into 0x045B80. */
#include "gl_auto.h"

int Gl_045B60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x00F4u, 0x00045B80u);                 /* 0x045B60 move.l #$45b80,$f4(a4) */
    wr16(m, a4 + 0x00F0u, 0x0004u);                     /* 0x045B68 move.w #$4,$f0(a4) */
    wr16(m, a4 + 0x012Eu, 0xC000u);                     /* 0x045B6E move.w #$c000,$12e(a4) */
    wr32(m, a4 + 0x0134u, 0x00045C90u);                 /* 0x045B74 move.l #$45c90,$134(a4) */
    wr16(m, a4 + 0x0128u, 0x0000u);                     /* 0x045B7C clr.w $128(a4) */
    return Gl_045B80(m, r);                             /* falls through into 0x045B80 */
}
