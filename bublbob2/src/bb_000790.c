/* ROM 0x000790: start a new round's state block: clear the round flags
 * (A5-0x3263, A5-0x3294, A5+0x1E2, A5+0x344, A5+0x22BA, A5-0x3270), copy the
 * coin/credit byte 0x404D4A into A5-0x3268 and create the scheduler task whose
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * entry is the 0x000160A table slot *(0x00000330) through Line-A 0xA011. */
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

int Bb_000790(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry;

    wr8(m, a5 - 0x3263u, 0u);                   /* 0x000790 clr.b -0x3263(a5) */
    wr32(m, a5 - 0x3294u, 0u);                  /* 0x000794 clr.l -0x3294(a5) */
    wr16(m, a5 + 0x01E2u, 0u);                  /* 0x000798 move.w #$0,$1e2(a5) */
    wr8(m, a5 + 0x0344u, 0u);                   /* 0x00079E clr.b $344(a5) */
    wr8(m, a5 + 0x22BAu, 0u);                   /* 0x0007A2 clr.b $22ba(a5) */
    wr16(m, a5 - 0x3270u, 0u);                  /* 0x0007A6 clr.w -0x3270(a5) */
    wr8(m, a5 - 0x3268u, rd8(m, 0x00404D4Au));  /* 0x0007AA move.b $404d4a.l,-0x3268(a5) */

    r->d[0] = rd32(m, 0x00000330u);             /* 0x0007B2 move.l $330.l,d0 */
    push_word(m, r, 2u);                        /* 0x0007B8 move.w #$2,-(a7) */
    push_word(m, r, 1u);                        /* 0x0007BC move.w #$1,-(a7) */
    /* 0x0007C0 pea.l ([$160a,pc,d0.w*4]): memory-indirect table slot */
    entry = rd32(m, 0x000160Au + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u);
    push_long(m, r, entry);
    if (line_a_a011(m, r, 0x0007CAu) < 0)       /* 0x0007C6 dc.w $a011 */
        return -1;

    return 0;                                   /* 0x0007CA addq.l #$8,a7: captured exit */
}
