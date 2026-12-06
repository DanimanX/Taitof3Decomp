/* ROM 0x09B040: draw the text block at 0x09B852 (attribute 0x00FC) into the
 * tilemap at 0x610208 through 0x01B434, then run 0x09B1C0 and mark eight
 * sound/music slots (ids 2, 3, 4, 5, 6, 0x0C, 0x0D, 0x0E) free through
 * Line-A $A015 (handler 0x0E96CE clears bit 2 of its 16-byte table entry).
 *
 * Fixed (stack check): the Line-A frame's SR word (0x2700 | CCR of the pushed
 * id) and stacked PC (opcode + 4). */
#include "bb_auto.h"

/* 0x0EA2BC Line-A frame: SR, PC, 0x0028, then link A6; the pushed arguments
 * start at A6+0xC (the last push is nearest the trap). The stacked PC is the
 * instruction after the opcode word (dc.w + 4): the dispatcher rewrites it to
 * opcode+2, which for the $a0xx+nop pairs is the same word. The SR word is the
 * supervisor SR 0x2700 plus the CCR left by the last flag-setting push
 * (move.w #id,-(a7)); the fn capture has no SR column. */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t ccr,
                         uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)(0x2700u | ccr));
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* link a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                              /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);               /* jsr ([$ea2e4,pc,d0.w*4]) */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);              /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* unlk a6 ; rte */
    r->a[7] = frame + 12u;
}

/* 0x0E96CE: free one slot: skip when the id equals the word at A5-0x7EDE,
 * else clear bit 2 of the byte at A5-0x7FE4 + id*0x10. */
static int line_a_a015(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret_pc)
{
    uint32_t frame;
    uint16_t ccr = (uint16_t)((id == 0u ? 0x04u : 0u) | ((id & 0x8000u) ? 0x08u : 0u));

    push_word(m, r, id);                        /* move.w #id,-(a7): sets CCR */
    line_a_frame(m, r, ret_pc, ccr, &frame);
    if (Bb_0E96CE(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    r->a[7] += 2u;                              /* addq.l #$2,a7 */
    return 0;
}

int Bb_09B040(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0009B852u);               /* 0x09B040 move.l #$9b852,-(a7) */
    push_word(m, r, 0x00FCu);                   /* 0x09B046 move.w #$fc,-(a7) */
    push_long(m, r, 0x00610208u);               /* 0x09B04A move.l #$610208,-(a7) */
    push_long(m, r, 0x0009B056u);               /* 0x09B050 jsr $1b434.l */
    Bb_01B434_copy(m, r);
    r->a[7] += 0x000Au;                         /* 0x09B056 adda.w #$a,a7 */

    push_long(m, r, 0x0009B05Eu);               /* 0x09B05A bsr.w $9b1c0 */
    if (Bb_09B1C0(m, r) < 0)
        return -1;

    if (line_a_a015(m, r, 0x0002u, 0x09B066u) < 0)   /* 0x09B062 dc.w $a015 ; nop */
        return -1;
    if (line_a_a015(m, r, 0x0003u, 0x09B070u) < 0)   /* 0x09B06C dc.w $a015 ; nop */
        return -1;
    if (line_a_a015(m, r, 0x0004u, 0x09B07Au) < 0)   /* 0x09B076 dc.w $a015 ; nop */
        return -1;
    if (line_a_a015(m, r, 0x0005u, 0x09B084u) < 0)   /* 0x09B080 dc.w $a015 ; nop */
        return -1;
    if (line_a_a015(m, r, 0x0006u, 0x09B08Eu) < 0)   /* 0x09B08A dc.w $a015 ; nop */
        return -1;
    if (line_a_a015(m, r, 0x000Cu, 0x09B098u) < 0)   /* 0x09B094 dc.w $a015 ; nop */
        return -1;
    if (line_a_a015(m, r, 0x000Du, 0x09B0A2u) < 0)   /* 0x09B09E dc.w $a015 ; nop */
        return -1;
    if (line_a_a015(m, r, 0x000Eu, 0x09B0ACu) < 0)   /* 0x09B0A8 dc.w $a015 ; nop */
        return -1;

    r->a[7] += 4u;                              /* 0x09B0AE rts */
    return 0;
}
