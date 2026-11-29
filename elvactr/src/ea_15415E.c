/* ROM 0x15415E: object-state resume stub reached by a jump from the state
 * dispatcher (A4 = object, A5 = 0x408000). It pops the frame the dispatcher
 * left on the task stack (D0, D1, A0), runs the sprite/hit refresh 0x14F316
 * and tail-jumps into the shared epilogue 0x003AAC, which ends in the 0x3A72
 * tail (lea $3A7A(pc),a6 ; move.l a6,(a4) ; rts) and so returns to the
 * dispatcher's own caller.
 *
 *   15415E  4A 7C 00 1C         tst.w    #$1C            (flags only)
 *   154162  4C DF 01 03         movem.l  (a7)+,d0-d1/a0  (mask 0x0103, 12 bytes)
 *   154166  4E B9 0014F316      jsr      $14F316.l
 *   15416C  4E F9 00003AAC      jmp      $003AAC.l
 *
 * Entry model (same as the accepted 0x153F0A): control arrives by a jump, so
 * the entry SP S holds the dispatcher's saved D0 at S, D1 at S+4 and A0 at
 * S+8, and the return address the final rts consumes sits at S+12. After the
 * movem pop SP = S+12; the jsr pushes 0x15416C and 0x14F316 pops it itself,
 * the jmp pushes nothing, and 0x003AAC's 0x3A78 rts pops the long at S+12,
 * leaving SP = S+16.
 *
 * Verified on the segment capture elvactr/work/ram/fn_15415E (injected at
 * 0C00A2 with the frame 0,0,0C00A2): SP 0x41A214 -> 0x41A224 (+16) and the
 * exit PC is 0x0C00A2 on all 20 pairs. */
#include "ea_auto.h"

int Ea_15415E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t ret;

    /* 0x15415E tst.w #$1C: an immediate tested against itself gives N=Z=V=C=0
     * and leaves X alone; it touches no register or memory and the movem
     * below discards the flags, so nothing is modelled here. */
    ret = rd32(m, sp + 12u);                    /* the 0x3A78 rts pops this */

    /* 0x154162 movem.l (a7)+,d0-d1/a0: ascending mask 0x0103 = D0, D1, A0. */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;

    push_long(m, r, 0x15416Cu);                 /* 0x154166 jsr $14F316 */
    if (Ea_14F316(m, r) < 0)
        return -1;

    /* 0x15416C jmp $003AAC: tail jump, nothing pushed. 0x003AAC ends in the
     * 0x003A72 tail whose rts pops S+12 and leaves SP = S+16. */
    if (Ea_003AAC(m, r) < 0)
        return -1;
    r->pc = ret;
    return 0;
}
