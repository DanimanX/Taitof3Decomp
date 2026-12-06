/* ROM 0x00084A: reset the HUD-change trackers A5-0x3278 (word) and A5-0x327C
 * (long), then create scheduler task 0x00084A (the 0x000160A jump-table entry
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * for index *(0x00000330)) through Line-A 0xA011. */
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

int Bb_00084A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry;

    wr16(m, a5 - 0x3278u, 0u);                  /* 0x00084A move.w #$0,-0x3278(a5) */
    wr32(m, a5 - 0x327Cu, 0u);                  /* 0x000850 move.l #$0,-0x327c(a5) */

    push_word(m, r, 3u);                        /* 0x000858 move.w #$3,-(a7) */
    push_word(m, r, 1u);                        /* 0x00085C move.w #$1,-(a7) */
    /* 0x000860 pea.l $9d0(pc): 0x000862 + 0x16E = 0x000009D0 */
    entry = 0x000009D0u;
    push_long(m, r, entry);
    if (line_a_a011(m, r, 0x000868u) < 0)       /* 0x000864 dc.w $a011 */
        return -1;

    return 0;                                   /* 0x000868 addq.l #$8,a7: captured exit */
}
