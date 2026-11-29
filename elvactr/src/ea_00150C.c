/* ROM 0x00150C: task yield gate (Sys_Yield) — saves the caller's SR at
 * A5-0x7860 (0x4007A0), raises the interrupt mask to 7 for the kernel, and
 * rebuilds the caller's 4-byte jsr return slot on the stack into the 8-byte
 * 68020 format-0 exception frame the later RTE resumes from:
 *
 *   00150C  move.w   sr,-$7860(a5)      ; 0x4007A0 = caller SR
 *   001510  ori.w    #$700,sr           ; interrupt mask 7 for the kernel
 *   001514  move.l   (a7),-$2(a7)       ; copy the return long two bytes lower
 *   001518  clr.w    $2(a7)             ; word after the frame = 0
 *   00151C  subq.l   #2,a7
 *   00151E  move.w   -$7860(a5),-(a7)   ; frame SR = the caller's SR
 *   001522  ...TRAP #5 body (already translated as Ea_001522: it saves the
 *           register set and tail-enters the scheduler at 0x1820, which RTE's
 *           back to the caller)
 *
 * With entry SP = S and the return address RA = long(S), the stack ends as
 *   S-4: SR.w (caller SR)   S-2: RA.l   S+2: 0x0000
 * i.e. a format-0 frame whose PC is RA and whose vector word is zero, with
 * A7 = S-4.  The RTE consumes those 8 bytes, so the caller resumes at RA with
 * SP = S+4 (its jsr frame gone) and its SR restored.  D0-D7 and A0-A6 come
 * out of the yield unchanged.
 *
 * The routine never reaches an rts of its own: it falls through into the
 * TRAP #5 body at 0x001522.  That instruction is the yield, so the routine is
 * captured and tested as one segment — entry 0x00150C -> exit 0x001522 (the
 * exit PC is reported, not executed) — and the C stops there with the frame
 * laid out for 0x001522.
 *
 * The saved SR is a real input (it is the word 0x4007A0 receives): it comes
 * from r->sr, which an F3_SRCOL capture supplies. */
#include "ea_auto.h"

int Ea_00150C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t sr = (uint16_t)r->sr;
    uint32_t pc;

    wr16(m, a5 - 0x7860u, sr);                     /* 0x00150C move.w sr,-$7860(a5) */
    r->sr = (uint32_t)sr | 0x0700u;                /* 0x001510 ori.w #$700,sr */

    pc = rd32(m, sp);                              /* 0x001514 move.l (a7),-$2(a7) */
    wr32(m, sp - 2u, pc);
    wr16(m, sp + 2u, 0u);                          /* 0x001518 clr.w $2(a7) */

    r->a[7] = sp - 2u;                             /* 0x00151C subq.l #2,a7 */
    r->a[7] = sp - 4u;                             /* 0x00151E move.w -$7860(a5),-(a7) */
    wr16(m, sp - 4u, sr);

    r->pc = 0x001522u;                             /* 0x001522 the TRAP #5 body: the yield */
    return 0;
}
