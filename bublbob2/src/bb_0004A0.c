/* ROM 0x0004A0: Line-A $A023 wrapper: queue the fourth LineFx row blit of the 0x000464 sequence: the 0x10-row
 * block at A5-0x34B8 (pitch 0x20), argument pair (row byte 0x20, word 3).
 * The twelve argument bytes stay on the stack; execution continues in the
 * return stub at 0x0004B4.
 *
 * Line-A $A023 -> 0x0EF440 (Bb_0EF440, "LineFx" row blit), reached through the
 * 0x0EA2BC dispatcher. The capture closes at 0x0004B4 because the dispatcher's
 * RTE resumes past the trailing nop (0x0x0004B2); that is exactly the next
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * block's entry, so the nop itself is not part of this routine. */
#include "bb_auto.h"

/* Line-A dispatcher 0x0EA2BC for $A023: build the format-0 frame under the
 * caller's twelve argument bytes, save D0/A0 at A6-8/A6-4, run the handler
 * through its jsr slot and let it answer in D0 (it writes A6-8), then drop
 * the frame so only the arguments remain. */
static int linea_a023(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;

    r->a[7] -= 8u;                                  /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                         /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                  /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);                   /* 0x0EA2D4 jsr handler */
    if (Bb_0EF440(m, r) < 0)                        /* 0x0EF440 row blit */
        return -1;
    r->d[0] = rd32(m, frame - 8u);                  /* 0x0EA2DC movem.l (a7)+ */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                       /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = frame + 12u;
    return 0;
}

int Bb_0004A0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, a5 - 0x34B8u);                  /* 0x0004A0 pea.l -$34b8(a5) */
    push_long(m, r, 0x00200010u);                  /* 0x0004A4 move.l #$200010,-(a7) */
    push_long(m, r, 0x00020003u);                  /* 0x0004AA move.l #$20003,-(a7) */
    if (linea_a023(m, r, 0x0004B4u) < 0)              /* 0x0004B0 dc.w $a023 */
        return -1;

    return 0;                                   /* captured exit 0x0004B4 */
}
