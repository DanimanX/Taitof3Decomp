/* ROM 0x001D88: items CANCEL and RESET of the debug menu list 0x001D08, entered by jmp (a1) at 0x001C7C.
 * Entries: 0x001D88 (rts), 0x001D8A (cold boot, exit r->pc = 0x0000F2) */
#include "kk_auto.h"

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* TRAP #10: format 0 frame on the supervisor stack (its handler 0x0000EC only replaces the stacked SR, so the
 * RTE stays in supervisor mode). `reset` only pulses the RESET line of the external devices. */
static int trap10(const f3mem_t *m, f3regs_t *r, uint32_t next)
{
    r->a[7] = rd32(m, 0x000000u) - 8u;
    wr32(m, r->a[7] + 2u, next);
    wr16(m, r->a[7] + 6u, 0x00A8u);
    if (Kk_0000EC(m, r) < 0) return -1;
    r->sr = rd16(m, r->a[7]);
    r->a[7] += 8u;
    return 0;
}

int Kk_001D88(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x001D8Au)
        return rts(m, r);                                            /* 0x001D88 rts */
    if (trap10(m, r, 0x001D8Cu) < 0) return -1;                      /* 0x001D8A trap #$a */
    r->pc = 0x0000F2u;                                               /* 0x001D8C reset ; 0x001D8E jmp $f2.w */
    return 0;
}
