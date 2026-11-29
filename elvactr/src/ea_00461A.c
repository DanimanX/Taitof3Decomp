/* ROM 0x00461A: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00461A: the shared `rts` that ends the point classifier at 0x0045E2 --
 * not a routine head. The classifier probes A4+0x46 / A4+0x4A through
 * jsr 0x0BD546 and sends every arm here:
 *
 *   0045FE  blt.w 0x4612   -> move.w #-1,D0 ; bra 0x461A
 *   004602  beq.w 0x4618   -> clr.w D0       ; (falls into) 0x461A
 *   00460A  beq.b 0x4610   -> bra 0x461A     (D0 = 2 already)
 *   00460C  bra.w 0x461A   (D0 = 1 already)
 *   00461A  rts
 *
 * The bytes at 0x461A are 4E 75 - one instruction. Nothing in the image calls
 * it: the only references are the three branches above (no jsr/bsr/jmp/lea
 * operand equals 0x0000461A anywhere in maincpu.bin). So this entry only pops
 * the caller's return address (A7 += 4); it changes no other register and
 * writes no memory.
 */
#include "ea_auto.h"

int Ea_00461A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->a[7] += 4u;                                 /* 0x00461A rts pops the return PC */
    return 0;
}
