/* ROM 0x0041A0: ONE word-OR instruction, ori.w #$395B,(A6)+ , then a fatal
 * illegal instruction.  0x0041A0 is NOT a routine entry: it is the last two
 * bytes of the displacement of the `bra.w 0x41FE` at 0x419E (the script-opcode
 * dispatcher's handler table at 0x407E targets index 20 = 0x41A2, never
 * 0x41A0, and no jsr/bsr/jmp anywhere in the ROM targets it):
 *
 *   00419E  6000 005E      bra.w 0x41FE
 *   0041A0        005E      <- 0x41A0 = these two bytes (the branch offset)
 *   0041A2  395B 007A  ...  move.w (A3)+,$7A(A4)   <- the real handler
 *
 * Decoding from 0x41A0 the CPU sees:
 *   0041A0  005E 395B      ori.w #$395B,(A6)+
 *   0041A4  007A 395B      ORI.W with EA = (d16,PC): PC-relative is not a
 *                          data-alterable EA, so this is an ILLEGAL
 *                          INSTRUCTION.  The 68k vector table in ROM has
 *                          0xFFFFFFFF in the illegal-instruction slot
 *                          (vector 4, offset 0x10), i.e. no handler at all,
 *                          so control never comes back to the caller and
 *                          no rts is ever reached (a plain "ret" injection
 *                          gives pairs=0 at every hook; the slice is captured
 *                          with F3_INJECT_ABORT=1 F3_EXIT=41A4 and the
 *                          harness resumes the game with the caller's SP).
 *
 * So the routine's whole observable behaviour is the single OR:
 *   word at (A6)+ |= 0x395B, A6 += 2; every other register untouched; the
 *   caller's SP is left as it was (the call never returns, nothing pops the
 *   return address).
 *
 * Draft checked against elvactr/work/recipes/0041A0.env: 20/20 BIT-EXACT,
 * one word changed per pair (A6 = 0x41A0C0/C4/C8/CC seeded with 0000, 00C3,
 * 8000, F00F -> 395B, 39DB, B95B, F95F).  An empty body does not touch the
 * word, so every pair fails for it. */
#include "ea_auto.h"

int Ea_0041A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr16(m, a6, (uint16_t)(rd16(m, a6) | 0x395Bu)); /* 0x0041A0 ori.w #$395b,(a6)+ */
    r->a[6] = a6 + 2u;

    /* 0x0041A4 is the illegal ORI to (d16,PC): the routine never reaches an
     * rts, so a[7] stays at the entry SP (the capture's post SP is the entry
     * SP as well, the abandoned call pops nothing). */
    return 0;
}
