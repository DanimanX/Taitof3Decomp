/* ROM 0x066FC4: task: ending scene D0 (long left on the stack by the starter): note it in A5+0x6A50 and jump to its script. */
#include "kk_auto.h"

/* ROM 0x000CFE: free the slot of the current task and enter the scheduler at 0x000A92. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x0040E162u);                                /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                           /* 0x000D08 bra.w $a92 */
    return 0;
}

/* DATA 0x066FDE-0x067011: the 13 scene scripts, read by the movea.l at 0x066FD4 */
int Kk_066FC4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    if (r->pc == 0x066FDAu) {                                      /* behind the jmp: the game never gets here */
        push_long(m, r, 0x00066FDEu);                              /* 0x066FDA jsr $cfe.w */
        return sKk_000CFE(m, r);
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x066FC4 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr8(m, a5 + 0x6A50u, (uint8_t)r->d[0]);                        /* 0x066FC8 move.b d0, $6a50(a5) */
    r->a[0] = 0x00066FDEu;                                         /* 0x066FCC lea.l $66fde(pc), a0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 2));         /* 0x066FD0..0x066FD2 add.w d0, d0 ; add.w d0, d0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x066FD4 movea.l (a0, d0.w), a0 */
    r->pc = r->a[0];                                               /* 0x066FD8 jmp (a0) */
    return 0;
}
