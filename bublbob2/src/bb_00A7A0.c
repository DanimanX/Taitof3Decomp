/* ROM 0x00A7A0: fill 0xE0 words (0x1C0 bytes) of the text-RAM row whose
 * address Line-A $A038 (handler 0x0EE180) returns for the (row, column) word
 * pair: row 0x00DF (or 0x0000 when the word at A5-0x8000 is clear) and column
 * 0x0200. Every written word is 0x02FF; D0/D1/A0 are saved by the movem and
 * restored at the exit.
 *
 * The word at A5-0x8000 is 0 in every captured call, so only the row 0x0000
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * side of the `tst.w` is reached (0x00A7B8, not counted yet). */
#include "bb_auto.h"

/* 0x0EA2BC Line-A frame: SR, PC, 0x0028, then link A6; the pushed arguments
 * start at A6+0xC (the last push is nearest the trap). */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2704u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* link a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                              /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);               /* jsr ([$ea2e4,pc,d0.w*4]) */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);              /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* unlk a6 ; rte */
    r->a[7] = frame + 12u;
}

int Bb_00A7A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, frame;
    uint16_t d1;

    r->a[7] -= 12u;                             /* 0x00A7A0 movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    r->d[1] = set_word(r->d[1], 0x00DFu);       /* 0x00A7A4 move.w #$df,d1 */
    if (rd16(m, a5 - 0x8000u) == 0u) {          /* 0x00A7A8 tst.w -$8000(a5) */
        push_word(m, r, 0x0200u);               /* 0x00A7AE move.w #$200,-(a7) */
        push_word(m, r, 0x0000u);               /* 0x00A7B2 move.w #$0,-(a7) */
    } else {                                    /* 0x00A7B8 bne: no capture reaches it yet, not counted */
        push_word(m, r, 0x0200u);               /* 0x00A7B8 move.w #$200,-(a7) */
        push_word(m, r, 0x00DFu);               /* 0x00A7BC move.w #$df,-(a7) */
    }

    /* 0x00A7C0 dc.w $a038 -> 0x0EE180 text-RAM cell address in D0 */
    line_a_frame(m, r, 0x00A7C4u, &frame);
    if (Bb_0EE180(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);

    r->a[7] += 4u;                              /* 0x00A7C4 adda.w #$4,a7 */
    a0 = r->d[0];                               /* 0x00A7C8 movea.l d0,a0 */
    r->a[0] = a0;
    d1 = (uint16_t)r->d[1];
    do {                                        /* 0x00A7CA move.w #$2ff,(a0)+ */
        wr16(m, a0, 0x02FFu);
        a0 += 2u;
        d1 = (uint16_t)(d1 - 1u);
    } while (d1 != 0xFFFFu);                    /* 0x00A7CE dbra d1,$a7ca */
    r->d[1] = set_word(r->d[1], d1);
    r->a[0] = a0;

    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x00A7D2 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                              /* 0x00A7D6 rts */
    return 0;
}
