/* ROM 0x0C80EA: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0C80EA: the null entry of the 16-way game-mode dispatch table at
 * 0x0C80EC -- a bare rts, i.e. "this mode does nothing this frame".
 *
 * Verified against work/maincpu.bin:
 *   0C80DE  bsr.w 0C5778                 ; D0 = clamp(word at A5-0x6104 = 0x401EFC)
 *   0C80E2  jmp   ([0x0C80EC,PC,D0.w*4])
 *   0C80E8  nop
 *   0C80EA  4E 75  rts                   ; this routine, one instruction
 *   0C80EC  table of 16 longs:
 *             0..5  -> 0C812C 0C9318 0C97FC 0CAE28 0CB22C 0CB874
 *             6..15 -> 0C80EA  (0C8104, 0C8108, ... 0C8128)
 *
 * Those ten 000C80EA longs are the only references to 0x0C80EA in the whole
 * 2 MiB image (no jsr/bsr/jmp operand, no second table), so every caller of
 * this routine reaches this same bare rts.
 *
 * It reads no memory and writes none; every register is left as it was and
 * a[7] advances by 4 because the rts pops the return address.
 *
 * Capture elvactr/work/ram/fn_0C80EA (20 pairs, hook 0105B8, D0 swept 6..9):
 * all 20 pairs show zero change in D0-D7/A0-A6, zero changed Work RAM bytes,
 * and SP 0x41B230 -> 0x41B234. An empty function passes it too, so the capture
 * cannot be strong; see elvactr/work/recipes/0C80EA.env. */
#include "ea_auto.h"

int Ea_0C80EA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->a[7] = r->a[7] + 4u;   /* 0x0C80EA rts pops the caller's PC */
    return 0;
}
