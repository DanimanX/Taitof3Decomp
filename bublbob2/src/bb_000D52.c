/* ROM 0x000D52: fragment of the boot/attract task block: drop the word the task
 * was entered with, ask 0x0015D0 whether a game can start (D0.b = 0xFF: no) and
 * then request slot 4 through Line-A 0xA041 (handler 0x0E974C, which returns the
 * slot long in D0). With D0 negative (slot busy) it pushes suspend code 1 and
 * yields through Line-A 0xA010; with D0 >= 0 it would go on to create task
 * 0x00001268.
 *
 * PREFIX ONLY: the $A010 at 0x000D4E suspends the task, so no captured exit
 * exists past it, and every captured pair takes the D0 < 0 branch. The
 * 0x000D5E path ($A042 release of slot 4 + 0x00B8FA, whose own $A010 crosses
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * frames) and the 0x000D88 task-create path are not covered by any capture. */
#include "bb_auto.h"

/* 0x0EA2BC Line-A frame; the handler may overwrite the saved D0/A0 slots
 * (that is how 0xA041 returns its value). */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2000u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = frame + 12u;
}

int Bb_000D52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame;

    r->a[7] += 2u;                              /* 0x000D52 addq.l #$2,a7 */
    push_long(m, r, 0x00000D58u);               /* 0x000D54 jsr $15d0(pc) */
    if (Bb_0015D0(m, r) < 0)
        return -1;
    if ((r->d[0] & 0xFFu) != 0xFFu)             /* 0x000D58 cmpi.b #$ff,d0 ; beq 0x000D78 */
        return -1;                              /* 0x000D5E path: no capture reaches it */

    push_word(m, r, 4u);                        /* 0x000D78 move.w #$4,-(a7) */
    line_a_frame(m, r, 0x000D80u, &frame);    /* 0x000D7C dc.w $a041 -> 0x0E974C */
    if (Bb_0E974C(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    r->a[7] += 2u;                              /* 0x000D80 addq.l #$2,a7 */
    if (!(r->d[0] & 0x80000000u))               /* 0x000D82 tst.l d0 ; bmi.w $d4a */
        return -1;                              /* 0x000D88 path: no capture reaches it */

    push_word(m, r, 1u);                        /* 0x000D4A move.w #$1,-(a7) */
    /* 0x000D4E dc.w $a010 -> 0x0E9716: yield; capture exit. */
    return 0;
}
