/* ROM 0x049E7C: tick the script record at A3 with sprite table index D7 = 0
 * by falling into 0x049E88. */
#include "gl_auto.h"

int Gl_049E7C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x049E7C moveq #$0, d7 */
    r->d[7] = 0u;
    /* 0x049E7E bra.b $49e88 (tail call) */
    return Gl_049E88(m, r);
}
