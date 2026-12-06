/* ROM 0x000CCE: fragment of the boot/attract task block. The word the task was
 * entered with is dropped; when D0 is not negative the block sets
 * A5-0x326B = 1, creates task 0x000A5A2C (slot 5, delay 1) through Line-A
 * 0xA011, discards the three arguments and requests a one-frame suspend through
 * Line-A 0xA010.
 *
 * PREFIX ONLY: the $A010 at 0x000CF4 suspends the task, so no captured exit
 * exists past it. The 0x000CA0 branch (D0 negative: push suspend code 1 and
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * yield at 0x000CA4) is not covered by any capture. */
#include "bb_auto.h"

/* 0x0EA2BC Line-A 0xA011: SR/PC/0x28 frame, link A6, save D0/A0 in the
 * dispatcher's slots, then 0x0E9812 allocates the task. Arguments start at
 * A6+0xC (entry pointer, delay word, slot request). */
static void line_a_a011(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame, sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2000u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000011u;                      /* 0x0EA2C8-0x0EA2D0: $A011 & $7f */
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr */
    Bb_0E9812(m, r);
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = frame + 12u;
}

int Bb_000CCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                              /* 0x000CCE addq.l #$2,a7 */
    if (r->d[0] & 0x80000000u)                  /* 0x000CD0 tst.l d0 ; bmi.w $ca0 */
        return -1;                              /* 0x000CA0 path: no capture reaches it */

    wr8(m, a5 - 0x326Bu, 1u);                   /* 0x000CD6 move.b #$1,-0x326b(a5) */
    push_word(m, r, 5u);                        /* 0x000CDC move.w #$5,-(a7) */
    push_word(m, r, 1u);                        /* 0x000CE0 move.w #$1,-(a7) */
    push_long(m, r, 0x000A5A2Cu);               /* 0x000CE4 pea.l $a5a2c.l */
    line_a_a011(m, r, 0x000CEEu);             /* 0x000CEA dc.w $a011 ; 0x000CEC nop */
    r->a[7] += 8u;                              /* 0x000CEE addq.l #$8,a7 */
    push_word(m, r, 1u);                        /* 0x000CF0 move.w #$1,-(a7) */
    /* 0x000CF4 dc.w $a010 -> 0x0E9716: yield; capture exit. */
    return 0;
}
