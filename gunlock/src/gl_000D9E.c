/* ROM 0x000D9E: upload playfield and text scroll registers via Gl_000DA6 when A5-0x7F5E is non-zero. */
#include "gl_auto.h"

int Gl_000D9E(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x7F5Eu) == 0u) {    /* 0x000D9E..0x000DA2 tst.b -$7f5e(a5) ; bne.b $da6 */
        r->a[7] += 4u;                         /* 0x000DA4 rts */
        return 0;
    }
    return Gl_000DA6(m, r);                    /* 0x000DA6 fall through */
}
