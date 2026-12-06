/* ROM 0x00CF86: queue one palette copy 0x000F748A -> 0x440400 (count 0xF00,
 * source step 4, destination step 4, mode 4) through Line-A 0xA01F
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * (0x0EA2BC -> 0x0ED85C), drop the 16 argument bytes and return. */
#include "bb_auto.h"

/* One Line-A 0xA01F trap through the 0x0EA2BC dispatcher; the 16 argument
 * bytes (src, dst, count, src step, dst step, mode) are already pushed.
 * 0x0ED85C stores its result at A6-8, which is exactly the dispatcher's own D0
 * save slot, so the restored D0 is that result, not the caller's D0. */
static void queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;                             /* 0x0EA2BC the Line-A frame */
    wr16(m, r->a[7] + 0u, 0x2700u);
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
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = sp0;
}

int Bb_00CF86(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000F748Au);              /* 0x00CF86 pea.l $f748a.l */
    push_long(m, r, 0x00440400u);              /* 0x00CF8C pea.l $440400.l */
    push_word(m, r, 0x0F00u);                  /* 0x00CF92 move.w #$f00,-(a7) */
    push_word(m, r, 4u);                       /* 0x00CF96 move.w #$4,-(a7) */
    push_word(m, r, 4u);                       /* 0x00CF9A move.w #$4,-(a7) */
    push_word(m, r, 4u);                       /* 0x00CF9E move.w #$4,-(a7) */
    queue_copy(m, r, 0x00CFA6u);             /* 0x00CFA2 dc.w $a01f ; 0x00CFA4 nop */
    r->a[7] += 0x10u;                          /* 0x00CFA6 adda.w #$10,a7 */
    r->a[7] += 4u;                             /* 0x00CFAA rts */
    return 0;
}
