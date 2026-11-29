/* ROM 0x0068C0: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0068C0: entry 0 of the 4-entry walk-step table at 0x68B0, used by the
 * byte-XOR blitter 0x6814. It selects the plain forward/down walk and only
 * seeds the blitter's two step registers:
 *
 *   0068C0  move.w #$4,d2        ; column step, added to A1 after each column
 *   0068C4  move.w #$100,d3      ; row stride, added to A1 after each row
 *   0068C8  rts
 *
 * Caller 0x6814 (and 0x6866, its word-less twin):
 *   006832  bfextu d5{0:2},d4          ; d5's low word is 0, so bits 31-30
 *   006836  lea    $68b0.l,a2          ;   of the flags long pick the entry
 *   00683C  movea.l (a2,d4.w*4),a2     ; 0x68C0 / 68CA / 68D8 / 68EA
 *   006840  jsr    (a2)                ; -> here
 *   006842  bfins  d6,d5{7:9}          ; then the XOR pattern uses d2/d3
 *   006850  adda.w d2,a1 / 006856 lea (a2,d3.w),a1
 * The flags long is stack arg 0x12(A6); its high half is the word the caller
 * pushes FIRST. All 50 static `jsr $6814` sites push 0x0000 (35) or 0x0200 (14)
 * there -- bits 31-30 = 00 -> THIS entry -- except 0x12E9A0, which pushes
 * 0x4200 (index 1 -> 0x68CA). So the plain forward walk is the one every
 * normal blit uses; entries 2 and 3 (0x68D8/0x68EA) are never selected, and
 * nothing else in the 2 MiB image references the table at 0x68B0.
 *
 * The routine has no branches and no callees, so no input makes it write
 * memory: its whole observable effect is D2.w and D3.w, which is why the
 * capture below forces pre-values that tell a word write from a long write or
 * a byte write: the LOW WORDS of D2/D3 take the new step, their high halves
 * and every other register and all of memory survive, and the rts only pops
 * the return address. */
#include "ea_auto.h"

int Ea_0068C0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;   /* 0x0068C0 move.w #$4,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0100u;   /* 0x0068C4 move.w #$100,d3 */

    r->a[7] += 4u;                                 /* 0x0068C8 rts */
    return 0;
}
