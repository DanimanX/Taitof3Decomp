/* ROM 0x01C8A0: fill one text row: A0 = D0 (the work-RAM base A5) is used to
 * read the 0x82E16-style cell table at A0+0x64D4 indexed by the word
 * A5-0x8000, the (row 0x202, cell) pair is resolved to a text RAM address
 * through Line-A 0xA038 (0x0EE180) and kept in A1, and the row-value table
 * 0x01C8FA is loaded into A2. Then the task yields (Line-A 0xA010) and, after
 * each resume, writes the 0xE0 words of one row (values 0xFFFF, 0xEEEE, ...)
 * and ORs the cell attribute bits. The capture's post state is taken at that
 * first $A010 (0x01C8CA); the row loop after it (0x01C8CE-0x01C8EE) is not
 * covered by any capture yet.
 * Fixed (Codewhale, stack check): Line-A frame: SR word and the PC the handler rewrites (0x0EA2CC) now match the ROM.
 */

#include "bb_auto.h"

/* 0x0EA2BC Line-A frame: SR, return PC, 0x0028, then link A6 on it; the pushed
 * arguments start at A6+0xC. */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2704u);          /* SR at the trap */
    wr32(m, r->a[7] + 2u, ret_pc + 2u);      /* 0x0EA2CC rewrites the PC */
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

int Bb_01C8A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], frame;
    uint16_t idx, cell;
    int32_t sd0;

    r->a[7] += 4u;                              /* 0x01C8A0 adda.w #$4,a7 */
    r->a[0] = r->d[0];                          /* 0x01C8A4 movea.l d0,a0 */
    idx = rd16(m, a5 - 0x8000u);                /* 0x01C8A6 move.w -$8000(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
    sd0 = (int32_t)(int16_t)idx;                /* the index is the sign-extended low word */
    cell = rd16(m, r->a[0] + 0x64D4u + (uint32_t)sd0 * 2u); /* 0x01C8AA move.w (d32,a0,d0.w*2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | cell;

    push_word(m, r, 0x0202u);                   /* 0x01C8B2 move.w #$202,-(a7) */
    push_word(m, r, cell);                      /* 0x01C8B6 move.w d0,-(a7) */
    line_a_frame(m, r, 0x01C8BAu, &frame);      /* 0x01C8B8 dc.w $a038 */
    if (Bb_0EE180(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    /* 0x01C8BA nop */
    r->a[7] += 4u;                              /* 0x01C8BC adda.w #$4,a7 */
    r->a[1] = r->d[0];                          /* 0x01C8C0 movea.l d0,a1 */
    r->a[2] = 0x0001C8FAu;                      /* 0x01C8C2 lea.l $1c8fa(pc),a2 */
    push_word(m, r, 1u);                        /* 0x01C8C6 move.w #$1,-(a7) */
    /* 0x01C8CA dc.w $a010 -> 0x0E9716: task yield; the capture's post state is
     * taken here. */
    return 0;
}
