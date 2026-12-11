/* ROM 0x03B35C: select effect script 0x3B9B8 and art pointer 0x0C4CCC at
 * A4+0x60/A4+0x64, then run the shared per-frame tail at 0x03B450. */
#include "gl_auto.h"

int Gl_03B35C(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x60u, 0x0003B9B8u);        /* 0x03B35C move.l #$3b9b8,$60(a4) */
    wr32(m, r->a[4] + 0x64u, 0x000C4CCCu);        /* 0x03B364 move.l #$c4ccc,$64(a4) */
    return Gl_03B450(m, r);                       /* 0x03B36C bra.w $3b450 */
}
