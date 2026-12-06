/* ROM 0x00CE12: queue the palette copy 0x000FB88C -> 0x444000 (count 0x200,
 * both steps 4) through Line-A 0xA01F and suspend the task for one frame at
 * 0x00CE3A (Line-A 0xA010). First block of the palette-fade task body; the
 * Stack fix (r6): the Line-A frame's SR word now takes the live interrupt mask
 * from r->sr (supervisor S bit set) instead of a hard-coded 0x2000.
 * capture's post state is taken at the yield. */
#include "bb_auto.h"

/* Queue one copy job through Line-A 0xA01F (0x0EA2BC -> 0x0ED85C); the 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already
 * pushed. 0x0ED85C stores its result at A6-8, which is exactly the handler's
 * own D0 save slot, so the restored D0 is that result, not the caller's D0. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;                             /* 0x0EA2BC the Line-A frame */
    /* SR at the trap: the last flag-setting instruction is 0x00CE2A
     * move.w #$4,-(a7) (MOVE sets N/Z from the source), so CCR = 0; the
     * interrupt mask is the live one, supervisor (S bit) set. */
    wr16(m, r->a[7] + 0u, (uint16_t)((r->sr & 0xFF00u) | 0x2000u));
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                  /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000001Fu;                     /* 0x0EA2D0 andi.w #$7f,d0 */
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr 0x0ED85C */
    Bb_0ED85C(m, r);
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = sp0;
}

int Bb_00CE12(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000FB88Cu);              /* 0x00CE12 pea.l $fb88c.l */
    push_long(m, r, 0x00444000u);              /* 0x00CE18 pea.l $444000.l */
    push_word(m, r, 0x0200u);                  /* 0x00CE1E move.w #$200,-(a7) */
    push_word(m, r, 4u);                       /* 0x00CE22 move.w #$4,-(a7) */
    push_word(m, r, 4u);                       /* 0x00CE26 move.w #$4,-(a7) */
    push_word(m, r, 4u);                       /* 0x00CE2A move.w #$4,-(a7) */
    queue_copy(m, r, 0x00CE32u);             /* 0x00CE2E dc.w $a01f ; 0x00CE30 nop */
    r->a[7] += 0x10u;                          /* 0x00CE32 adda.w #$10,a7 */
    push_word(m, r, 1u);                       /* 0x00CE36 move.w #$1,-(a7) */
    /* 0x00CE3A dc.w $a010: suspend the task for one frame (0x0E9716); the
     * capture's post state is taken at this instruction. */
    return 0;
}
