/* ROM 0x037D0C: load D0 = 0x003C00E0, run approach check via Kk_02AC20, and branch to 0x037B98. */
#include "kk_auto.h"

int Kk_037D0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    if (r->pc == 0x037D1Cu) goto resume;                          /* the task comes back from the yield */
    d0 = (r->d[0] & 0xFFFF0000u) | 0x003Cu;               /* 0x037D0C move.w #$3c, d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x037D10 swap d0 */
    r->d[0] = (d0 & 0xFFFF0000u) | 0x00E0u;                        /* 0x037D12 move.w #$e0, d0 */

    push_long(m, r, 0x00037D1Cu);                                  /* 0x037D16 jsr $2ac20.l */
    if (Kk_02AC20(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                              /* yielded inside the callee: the task resumes at 0x037D1C */

resume:
    { r->pc = 0x037B98u; return 0; }                                                      /* 0x037D1C bra.w $37b98 (explicit exit) */
}
