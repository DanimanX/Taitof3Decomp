/* ROM 0x032062: AI handlers 0x032062-0x03207F (bne 03206C), ending in 0x031B64 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_032062(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x032062 clr.w $138(a2) */
    if (rd16(m, r->a[3] + 0x56u) == 3u) {                              /* 0x032066 cmpi.w #$3, $56(a3); 0x03206C bne.w $32078 */
        r->a[0] = 0x032080u;                                           /* 0x032070 lea.l $32080(pc), a0 */
        return leave(r, 0x031B64u);                                    /* 0x032074 bra.w $31b64 */
    }
    r->a[0] = 0x032158u;                                               /* 0x032078 lea.l $32158(pc), a0 */
    return leave(r, 0x031B64u);                                        /* 0x03207C bra.w $31b64 */
}
