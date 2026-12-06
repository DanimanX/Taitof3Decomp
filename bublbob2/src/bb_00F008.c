/* ROM 0x00F008: if task slot 6 still holds a task pointer (Line-A $A041
 * copies the slot's long to D0), count the wait by incrementing the word at
 * A5+0x1E4, then return:
 *
 *   00F008  move.w #$6,-(a7) ; dc.w $a041 ; nop ; addq.l #$2,a7
 *   00F012  tst.l d0 ; bmi.b $f01a
 *   00F016  addq.w #$1,A5+0x1E4
 *   00F01A  rts
 *
 * 0x00F01C / 0x00F036 are separate routines. */
#include "bb_auto.h"

/* One Line-A trap through the 0x0EA2BC dispatcher: the caller's argument word
 * sits at A6+0xC, and the dispatcher keeps D0/A0 in the frame so the handler's
 * D0 reaches the caller (0x0E974C stores the task slot's long there). */
static int h_a041(const f3mem_t *m, f3regs_t *r, uint32_t retpc, uint16_t task)
{
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;
    uint16_t sr_trap = (uint16_t)(r->sr & 0xFF10u); /* move.w #6,-(a7) keeps X, clears N/Z/V/C */

    push_word(m, r, task);                         /* 0x00F008 move.w #$6,-(a7) */
    y = r->a[7];
    r->a[7] -= 8u;                                 /* exception frame (SR, PC, SR) */
    wr16(m, r->a[7] + 0u, sr_trap);
    wr32(m, r->a[7] + 2u, retpc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                        /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                 /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->a[0] = retpc;                               /* 0x0EA2C4-CA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0041u;   /* 0x0EA2C8/D0 andi.w #$7f */
    push_long(m, r, 0x0000EA2DAu);                 /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    if (Bb_0E974C(m, r) < 0)                       /* 0x0EA3E8 */
        return -1;
    r->d[0] = rd32(m, frame - 8u);                 /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                      /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->sr = sr_trap;
    r->a[7] = y;                                   /* the caller pops its own word */
    return 0;
}

int Bb_00F008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (h_a041(m, r, 0x0000F010u, 6u) < 0)         /* 0x00F008-0x00F00C */
        return -1;
    r->a[7] += 2u;                                 /* 0x00F010 addq.l #$2,a7 */
    if ((r->d[0] & 0x80000000u) == 0u) {           /* 0x00F012 tst.l d0 ; bmi.b */
        uint16_t w = (uint16_t)(rd16(m, a5 + 0x1E4u) + 1u);
        wr16(m, a5 + 0x1E4u, w);                   /* 0x00F016 addq.w #$1,$1e4(a5) */
    }
    r->a[7] += 4u;                                 /* 0x00F01A rts */
    return 0;
}
