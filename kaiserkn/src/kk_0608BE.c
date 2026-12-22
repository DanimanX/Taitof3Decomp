/* ROM 0x0608BE: task: cutscene D0 (long left on the stack by the starter): jump to its script. */
#include "kk_auto.h"

/* DATA 0x0608D4-0x060903: the 12 cutscene scripts, read by the movea.l at 0x0608CA */
int Kk_0608BE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0608BE movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[0] = 0x000608D4u;                                         /* 0x0608C2 lea.l $608d4(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 2));         /* 0x0608C6..0x0608C8 add.w d0, d0 ; add.w d0, d0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x0608CA movea.l (a0, d0.w), a0 */
    r->pc = r->a[0];                                               /* 0x0608CE jmp (a0) */
    return 0;
}
