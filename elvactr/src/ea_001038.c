/* ROM 0x001038: tail entry into the frame handler 0x0017D8.
 *
 *   001038  jmp $17d8.l
 *
 * 0x0017D8 is already translated (elvactr/src/ea_0017D8.c, Ea_0017D8): it
 * masks interrupts, saves D0-D7/A0-A6 on the interrupted stack, stores A7 in
 * the current task slot (long at A5-0x7D08), copies the A5-0x7D10 flag byte
 * over A5-0x7D0F and then either clears the low 14 bits of the current task's
 * status word at (A5-0x7D04) with A7 = 0x41B444 (cold path) or clears the flag
 * byte (warm path), stopping at the 0x000FE0 call site (exits 0x1800/0x1812).
 *
 * 0x001038 is reached by `bra.w 0x1038` (0x001006) and `beq.w 0x1038`
 * (0x001026) with the exception frame still on the stack; the jmp pushes no
 * return address and touches no register, so this entry is exactly a tail
 * call into Ea_0017D8 with the same r (same SP, same registers, same exits). */
#include "ea_auto.h"

int Ea_001038(const f3mem_t *m, f3regs_t *r)
{
    return Ea_0017D8(m, r);                        /* 0x001038 jmp $17d8.l */
}
