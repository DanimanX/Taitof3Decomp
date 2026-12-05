/* ROM 0x0A3DA0: stage-clear banner sequence, first step. Calls 0x0A4070 (load
 * the banner tile strip 0x4B5FE through 0x00CFE6 and arm the script pointer
 * A5+0x68EC = 0x0A44D6 with counter A5+0x68E8 = 0), then 0x0A4172 (upload the
 * second strip and latch the two banner counters), then 0x0A408C (place four
 * 0x20-byte banner sprite records at A5-0x6BB8) and finally loops 0x1E0 times
 * through 0x0A41E0/0x0A4212/0x0A3C7C/0x0A4482, which yields once per frame
 * through Line-A $A010. The capture is taken at 0x0A3DA4 (bsr 0x0A4172), so
 * the translation covers only the first step. */
#include "bb_auto.h"

/* ROM 0x0A4070: load the banner strip 0x4B5FE (0x00CFE6 resets the display
 * lists) and arm the banner script: A5+0x68EC = 0x0A44D6, A5+0x68E8 = 0. */
static int sBb_0A4070(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];

    r->a[0] = 0x0004B5FEu;                         /* 0x0A4070 lea $4b5fe.l,a0 */
    push_long(m, r, 0x000A407Cu);                  /* 0x0A4076 jsr 0x00CFE6 */
    if (Bb_00CFE6(m, r) < 0)
        return -1;
    r->a[7] = sp;

    r->a[4] = 0x000A44D6u;                         /* 0x0A407C lea $458(pc),a4 */
    wr32(m, a5 + 0x68ECu, 0x000A44D6u);            /* 0x0A4082 move.l a4,$68ec(a5) */
    wr32(m, a5 + 0x68E8u, 0u);                     /* 0x0A4086 clr.l $68e8(a5) */
    r->a[7] = sp + 4u;                             /* 0x0A408A rts */
    return 0;
}

int Bb_0A3DA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x000A3DA4u);                  /* 0x0A3DA0 bsr 0x0A4070 */
    if (sBb_0A4070(m, r) < 0)
        return -1;
    r->a[7] = sp;
    return 0;                                      /* stop at 0x0A3DA4 (captured exit) */
}
