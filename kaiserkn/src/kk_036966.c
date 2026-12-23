/* ROM 0x036966: load D0 = 0x003C00E0, run approach check via Kk_02AC20, and branch to 0x0367D6. */
#include "kk_auto.h"

int Kk_036966(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    if (r->pc == 0x036976u) goto resume;                          /* the task comes back from the yield */
    d0 = (r->d[0] & 0xFFFF0000u) | 0x003Cu;               /* 0x036966 move.w #$3c, d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x03696A swap d0 */
    r->d[0] = (d0 & 0xFFFF0000u) | 0x00E0u;                        /* 0x03696C move.w #$e0, d0 */

    push_long(m, r, 0x00036976u);                                  /* 0x036970 jsr $2ac20.l */
    if (Kk_02AC20(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                              /* yielded inside the callee: the task resumes at 0x036976 */

resume:
    { r->pc = 0x0367D6u; return 0; }                                                      /* 0x036976 bra.w $367d6 (explicit exit) */
}
