/* ROM 0x000EDA: resume point of the "message shown" state handler after the
 * Line-A $A010 yield at 0x000ED8.
 *
 *   000EDA  addq.l #$2,a7                 (drop the yield word)
 *   000EDC  tst.l d0 ; bmi.w 0x000EAC     D0 < 0 -> push suspend code 1, yield
 *   000EE2  move.b #$1,-$326b(a5)         (resume path) phase byte = 1
 *   000EE8  push 5, 1, 0x000B6558         create the message task (Line-A $A011
 *   000EF6  dc.w $a011                     -> 0x0E9812)
 *   000EFA  addq.l #$8,a7 ; push 1 ; $a010 (0x000F00) -> yield
 *
 * PREFIX ONLY: both exits are Line-A $A010 yields (handler 0x0E9716), so the
 * capture stops at a trap: 0x000EB0 for the negative-D0 path and 0x000F00 for
 * the create path. The create's result overwrites the dispatcher's saved D0
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * (0xFFFFFFFF in the capture), which is why D0 changes on that path. */
#include "bb_auto.h"

/* ROM 0x0EA2BC -> Bb_0E9812: Line-A 0xA011 task create. The 68020 exception
 * frame is SR, PC, 0x0028, then the pushed arguments from A6+0xC; the
 * dispatcher saves D0/A0 in A6-8/A6-4 (same model as bb_000E26.c). */
static int h_a011(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame, sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000011u;                      /* 0x0EA2C8-0x0EA2D0: trap code 0x11 */
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0E9812(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = frame + 12u;
    return 0;
}

int Bb_000EDA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x000EDA addq.l #$2,a7 */
    if ((int32_t)r->d[0] < 0) {                /* 0x000EDC tst.l d0 ; 0x000EDE bmi.w */
        push_word(m, r, 1u);                   /* 0x000EAC move.w #$1,-(a7) */
        /* 0x000EB0 dc.w $a010 -> 0x0E9716: yield; the capture stops here. */
        return 0;
    }
    wr8(m, r->a[5] - 0x326Bu, 1u);             /* 0x000EE2 move.b #$1,-$326b(a5) */
    push_word(m, r, 5u);                       /* 0x000EE8 move.w #$5,-(a7) */
    push_word(m, r, 1u);                       /* 0x000EEC move.w #$1,-(a7) */
    push_long(m, r, 0x000B6558u);              /* 0x000EF0 pea.l $b6558 */
    if (h_a011(m, r, 0x0000EFAu) < 0)         /* 0x000EF6 dc.w $a011 */
        return -1;
    r->a[7] += 8u;                             /* 0x000EFA addq.l #$8,a7 */
    push_word(m, r, 1u);                       /* 0x000EFC move.w #$1,-(a7) */
    /* 0x000F00 dc.w $a010 -> 0x0E9716: yield; the capture stops here. */
    return 0;
}
