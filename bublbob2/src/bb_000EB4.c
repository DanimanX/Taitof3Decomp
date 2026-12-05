/* ROM 0x000EB4: continuation of the state handler 0x000E86 after its
 * Line-A $A010 yield at 0x000EB0: discard the yield's delay word and ask
 * 0x0015D0 whether a game may start (D0.b = 0xFF/0x00/credit count). The
 * caller tests D0 against 0xFF at 0x000EBA (0xFF -> Line-A $A041 path,
 * otherwise $A042 + 0x12F4 + bra 0x0FB4, both outside this entry).
 * Capture: injected call, exit PC 0x000EBA (the instruction after the jsr),
 * so the fragment ends with A7 = entry SP + 2 and does not rts. */
#include "bb_auto.h"

int Bb_000EB4(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x000EB4 addq.l #$2,a7 */
    push_long(m, r, 0x000EBAu);                /* 0x000EB6 jsr $15d0(pc) */
    if (Bb_0015D0(m, r) < 0)                   /* 0x0015D0 credit/start test */
        return -1;
    /* 0x000EBA cmpi.b #$ff,d0: end of the captured fragment. */
    return 0;
}
