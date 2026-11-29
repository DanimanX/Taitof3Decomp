/* ROM 0x1356D0: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x1356D0: bare rts -- a no-op state handler (the 0x134DF8 handler slot of
 * the 0x134D88 table, paired with the 0x135A06 continuation). It touches no
 * register but SP.
 *
 *   1356D0  4E75  rts
 *
 * The whole routine is those two bytes (functions.tsv: FUN_001356d0 size 2;
 * 0x1356D2 follows as its own function). It is record 14 of the 15-record
 * (handler, continuation) table dispatched at 0x134B86/0x134B92, and state 14
 * is really entered: 0x1355D4 writes `move.w #$e,$3626(a5)` at 0x13561C when
 * its 0x3720 counter masked with 0xF reaches 0xF. So this is the deliberate
 * one-frame no-op state.
 *
 * Being 2 bytes of rts, it can take no branch and writes no memory, so no
 * capture of it can ever be strong: an empty function scores identically (see
 * elvactr/work/recipes/1356D0.env). This is the complete semantic. */
#include "ea_auto.h"

int Ea_1356D0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                      /* 0x1356D0 rts */
    return 0;
}
