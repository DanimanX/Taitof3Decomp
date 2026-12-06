/* ROM 0x000868: continuation of the 0x00084A reset/HUD-setup routine after
 * its Line-A 0xA011 task create at 0x000864 (bb_00084A.c stops there). It
 * drops the three create arguments, initialises the HUD/timer sprites
 * (0x045204) and the six high-score entries (0x0B5498), creates the
 * 0x000452B6 task in slot 0xD through a second Line-A 0xA011, and then
 * suspends the task with a one-frame Line-A 0xA010 yield.
 *
 *   000868 508F       addq.l #$8,a7        (drop the 0x00084A create args)
 *   00086A 4EB9 045204 jsr $45204.l
 *   000870 3F3C 000D  move.w #$d,-(a7)
 *   000874 3F3C 0001  move.w #$1,-(a7)
 *   000878 4879 0452B6 pea.l $452b6.l
 *   00087E A011       dc.w $a011           (task create)
 *   000880 4E71       nop
 *   000882 508F       addq.l #$8,a7        (drop the 3 create args)
 *   000884 4EB9 0B5498 jsr $b5498.l
 *   00088A 3F3C 0001  move.w #$1,-(a7)
 *   00088E A010       dc.w $a010           (frame yield: captured exit)
 *
 * The Line-A $A011 call shape is the one of bb_00084A.c: 0x0EA2BC dispatcher
 * (8-byte format-0 frame, then link a6) -> 0x0E9812 task allocator. Here it
 * asks for slot 0xD; the task entry word A6+0x12 is the last pushed word, the
 * priority A6+0x10 the one before and the entry PC A6+0xC the pea.
 *
 * PREFIX ONLY: 0x00088E yields the task, so no capture reaches the rest of the
 * loop (0x000892 addq.l #$2,a7 ; 0x000894 bsr 0x976 ; 0x000898 bsr 0x99a ;
 * 0x00089C jsr $657a ; 0x0008A2 tst.w $308 ; 0x0008A8 beq ; 0x0008AA jsr
 * 0x8B6(pc) ; 0x0008AE move.l -0x3280(a5),-0x3284(a5) ; 0x0008B4 bra 0x88A ->
 * the routine 0x0008B6).
 *
 * Capture: F3_INJECT=000868 F3_INJECT_AT=01B6E0 F3_EXIT=00088E F3_EXITPC=1
 * F3_INJECT_ABORT=1 F3_NOIRQ=1 F3_POKE8=4000EC=00, state P_play2500: 1/1 pair,
 * frame advance 0. The poke frees scheduler slot 0xD (A5-0x7FE4+0xD*0x10) so
 * the captured $A011 succeeds and 0x0E9812 writes the new task slot and its
 * stack. Without the poke the same recipe gives the slot-busy path (D0 = -1
 * from 0x0E9812 before 0x0B5498 ORs it to 0xFFFFFFFF), also 1/1 bit-exact.
 * Only one pair: the abort restores PC/SP but not the A6 that 0x045204
 * leaves behind, so the interrupted enemy runner does not reach the hook
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * again (CAPTURE PARTIAL pairs=1 after 200 frames). */
#include "bb_auto.h"

/* ROM 0x0EA2BC -> Bb_0E9812: Line-A 0xA011 task create. The 68020 exception
 * frame is SR, PC, 0x0028, then the pushed arguments from A6+0xC; the
 * dispatcher saves D0/A0 in A6-8/A6-4 and passes A6 to the handler. */
static int line_a_a011(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame, sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* link a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);               /* jsr ([$ea2e4,pc,d0.w*4]) */
    if (Bb_0E9812(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);              /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* unlk a6 ; rte */
    r->a[7] = frame + 12u;
    return 0;
}

int Bb_000868(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 8u;                              /* 0x000868 addq.l #$8,a7 */

    push_long(m, r, 0x000870u);                 /* 0x00086A jsr $45204.l */
    if (Bb_045204(m, r) < 0)
        return -1;

    push_word(m, r, 0x000Du);                   /* 0x000870 move.w #$d,-(a7) */
    push_word(m, r, 0x0001u);                   /* 0x000874 move.w #$1,-(a7) */
    push_long(m, r, 0x000452B6u);               /* 0x000878 pea.l $452b6.l */
    if (line_a_a011(m, r, 0x000882u) < 0)       /* 0x00087E dc.w $a011
                                                   0x000880 nop */
        return -1;
    r->a[7] += 8u;                              /* 0x000882 addq.l #$8,a7 */

    push_long(m, r, 0x00088Au);                 /* 0x000884 jsr $b5498.l */
    if (Bb_0B5498(m, r) < 0)
        return -1;

    push_word(m, r, 0x0001u);                   /* 0x00088A move.w #$1,-(a7) */
    /* 0x00088E dc.w $a010: suspend the task for one frame (0x0E9716); the
     * capture's post state is taken at this trap. */
    return 0;
}
