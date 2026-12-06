/* ROM 0x000D20: fragment of the boot/attract task block: drop the word the task
 * was entered with. When D0 is not negative it counts one more request
 * (A5-0x3274), marks A5-0x326B = 3, takes the state snapshot through 0x0015FC,
 * creates task 0x0000B64A (slot 4, delay 1) through Line-A 0xA011, discards the
 * arguments and requests a one-frame suspend through Line-A 0xA010.
 *
 * PREFIX ONLY: the $A010 at 0x000D4E suspends the task, so no captured exit
 * exists past it. The 0x000CF0 branch (D0 negative: push suspend code 1 and
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * yield at 0x000CF4) is not covered by any capture.
 * Fixed (Codewhale, stack check): the 0xA011 trap frame stores SR 0x2010 -
 * the X flag of the addq.w, not the entry SR. */
#include "bb_auto.h"

/* 0x0EA2BC Line-A 0xA011: SR/PC/0x28 frame, link A6, save D0/A0 in the
 * dispatcher's slots, then 0x0E9812 allocates the task. Arguments start at
 * A6+0xC (entry pointer, delay word, slot request). */
static void line_a_a011(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t sr)
{
    uint32_t frame, sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, sr);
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

int Bb_000D20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t ccr, cnt;

    r->a[7] += 2u;                              /* 0x000D20 addq.l #$2,a7 */
    if (r->d[0] & 0x80000000u)                  /* 0x000D22 tst.l d0 ; bmi.w $cf0 */
        return -1;                              /* 0x000CF0 path: no capture reaches it */

    /* 0x000D28 addq.w #$1,-0x3274(a5): its carry is the X flag the trap stacks
     * (the move.w pushes before the trap leave N/Z clear, X untouched) */
    cnt = (uint16_t)(rd16(m, a5 - 0x3274u) + 1u);
    wr16(m, a5 - 0x3274u, cnt);
    ccr = (uint16_t)((cnt == 0u) ? 0x10u : 0u);
    wr8(m, a5 - 0x326Bu, 3u);                   /* 0x000D2C move.b #$3,-0x326b(a5) */

    push_long(m, r, 0x00000D36u);               /* 0x000D32 bsr.w $15fc */
    if (Bb_0015FC(m, r) < 0)
        return -1;

    push_word(m, r, 4u);                        /* 0x000D36 move.w #$4,-(a7) */
    push_word(m, r, 1u);                        /* 0x000D3A move.w #$1,-(a7) */
    push_long(m, r, 0x0000B64Au);               /* 0x000D3E pea.l $b64a.l */
    line_a_a011(m, r, 0x000D48u,              /* 0x000D44 dc.w $a011 ; 0x000D46 nop */
                (uint16_t)(0x2000u | ccr));
    r->a[7] += 8u;                              /* 0x000D48 addq.l #$8,a7 */
    push_word(m, r, 1u);                        /* 0x000D4A move.w #$1,-(a7) */
    /* 0x000D4E dc.w $a010 -> 0x0E9716: yield; capture exit. */
    return 0;
}
