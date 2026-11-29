/* ROM 0x0014DA: TRAP #4 handler (vector 0x24).  It is the "yield" path of the
 * kernel: the current task pushes its sleep/command word as the only stack
 * argument, the handler masks interrupts, saves D0-D7/A0-A6 on the task stack,
 * records that stack pointer in the current task's save slot, writes a command
 * long "<task slot | 0xA000> : <argument word>" into the per-task command
 * queue, clears the halted flag of the next slot and falls into the scheduler
 * at 0x001820 (which picks the next runnable task and RTE's into it, so this
 * routine never returns to its caller):
 *
 *   0014DA  ori.w #$700,sr
 *   0014DE  movem.l d0-d7/a0-a6,-(a7)
 *   0014E2  movea.l -$7d08(a5),a6     ; A6 = 0x4002B0 for slot 0
 *   0014E6  move.l a7,(a6)            ; save the task's SP
 *   0014E8  move.w -$7d0e(a5),d1      ; current task slot (0x4002F2)
 *   0014EC  move.w d1,d0
 *   0014EE  ori.w #$a000,d0
 *   0014F2  swap d0
 *   0014F4  move.w $46(a7),d0         ; the pushed argument (a7 is 60 lower here)
 *   0014F8  movea.l -$7d04(a5),a4     ; A4 = 0x400300, the command slot
 *   0014FC  move.l d0,(a4)
 *   0014FE  lea.l -$7cc0(a5),a4       ; A4 = 0x400340
 *   001502  asl.w #$2,d1
 *   001504  clr.l (a4,d1.w)
 *   001508  bra.w $1820
 *
 * The capture stops at 0x001820, i.e. with A7 still at entry SP - 60. */
#include "ea_auto.h"

int Ea_0014DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a4, a6;
    uint32_t k;

    /* 0x0014DE movem.l d0-d7/a0-a6,-(a7)  (0x0014DA's ori.w #$700,sr only
     * raises the interrupt mask; SR is not part of this capture's result) */
    r->a[7] = sp - 60u;
    for (k = 0; k < 8u; k++)
        wr32(m, r->a[7] + 4u * k, r->d[k]);
    for (k = 0; k < 7u; k++)
        wr32(m, r->a[7] + 32u + 4u * k, r->a[k]);

    /* 0x0014E2 movea.l -$7d08(a5),a6 ; 0x0014E6 move.l a7,(a6) */
    a6 = rd32(m, a5 - 0x7D08u);
    wr32(m, a6, r->a[7]);

    /* 0x0014E8 move.w -$7d0e(a5),d1 ; 0x0014EC move.w d1,d0 ;
     * 0x0014EE ori.w #$a000,d0 ; 0x0014F2 swap d0 ;
     * 0x0014F4 move.w $46(a7),d0 */
    d1 = set_word(d1, rd16(m, a5 - 0x7D0Eu));
    d0 = set_word(d0, (uint16_t)((uint16_t)d1 | 0xA000u));
    d0 = (d0 << 16) | (d0 >> 16);
    d0 = set_word(d0, rd16(m, r->a[7] + 0x46u));

    /* 0x0014F8 movea.l -$7d04(a5),a4 ; 0x0014FC move.l d0,(a4) */
    a4 = rd32(m, a5 - 0x7D04u);
    wr32(m, a4, d0);

    /* 0x0014FE lea.l -$7cc0(a5),a4 ; 0x001502 asl.w #$2,d1 ;
     * 0x001504 clr.l (a4,d1.w) */
    a4 = a5 - 0x7CC0u;
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 2));
    wr32(m, a4 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, 0u);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[4] = a4;
    r->a[6] = a6;
    /* 0x001508 bra.w $1820: the scheduler continues from here */
    return 0;
}
