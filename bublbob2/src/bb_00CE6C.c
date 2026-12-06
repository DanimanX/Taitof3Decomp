/* ROM 0x00CE6C: palette-copy task step — pop the delay word, queue the copy
 * 0x000FC88C -> 0x445000 (count 0x200, both steps 4, mode 4) through Line-A
 * 0xA01F (0x0EA2BC -> 0x0ED85C) and stop at the segment end 0x00CE8E, which
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * discards the 16 argument bytes (adda.w #$10,a7) and yields (0xA010). */
#include "bb_auto.h"

/* Queue one copy job through Line-A 0xA01F (0x0EA2BC -> 0x0ED85C); the 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already
 * pushed. 0x0ED85C stores its result at A6-8, which is exactly the handler's
 * own D0 save slot, so the restored D0 is that result, not the caller's D0.
 * Unlike the ×0x00CE9A/×0x00CF52 drafts, this step's argument bytes are left
 * on the stack: the ROM discards them in the next segment (0x00CE8E). */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;                             /* 0x0EA2BC the Line-A frame */
    wr16(m, r->a[7] + 0u, 0x2000u);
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

int Bb_00CE6C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x00CE6C addq.l #$2,a7 */
    push_long(m, r, 0x000FC88Cu);              /* 0x00CE6E pea.l $fc88c.l */
    push_long(m, r, 0x00445000u);              /* 0x00CE74 pea.l $445000.l */
    push_word(m, r, 0x0200u);                  /* 0x00CE7A move.w #$200,-(a7) */
    push_word(m, r, 4u);                       /* 0x00CE7E move.w #$4,-(a7) */
    push_word(m, r, 4u);                       /* 0x00CE82 move.w #$4,-(a7) */
    push_word(m, r, 4u);                       /* 0x00CE86 move.w #$4,-(a7) */
    queue_copy(m, r, 0x00CE8Eu);             /* 0x00CE8A dc.w $a01f ; 0x00CE8C nop */
    /* 0x00CE8E: end of this segment (the delay-word drop and the 0xA010 yield
     * live in the next one). The capture's post state is taken here. */
    return 0;
}
