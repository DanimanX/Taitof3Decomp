/* ROM 0x0E90E6: two-instruction thunk that clears the 0x1000-word text row
 * at 0x61E000 from the ROM pattern at 0x0F5480 through Line-A 0xA01B
 * (0x0EA2BC -> Bb_0ED962), i.e. a call to 0x0F545C followed by rts.
 *
 * Fixed (stack check): the 0xA01B frame now holds the dispatcher's resumption
 * PC (trap 0x0F5474 + 4 = 0x0F5478) and stacks SR 0x2700 (S=1, IPL=7, CCR 0). */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher frame (see bb_01C6F2.c / bb_0E9224.c): the 68020
 * format-0 exception frame is SR, PC, 0x0028, then link a6,#0; the dispatcher
 * saves D0/A0 at A6-8/A6-4, calls the handler and restores them. */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;                             /* 0x0EA2BC: exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u);             /* SR: S=1, IPL=7, CCR 0 */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* link.w a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                             /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);              /* jsr (a6,d0.w) dispatcher */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);             /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* unlk a6 */
    r->a[7] = frame + 12u;                     /* rte */
}

/* 0x0EA2BC -> Bb_0ED962 (0x0ED962): Line-A 0xA01B strided copy. The caller has
 * pushed source, destination, count-1, step pair and width. */
static int line_a_a01b(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, &frame);
    if (Bb_0ED962(m, r) < 0)
        return -1;
    wr32(m, frame + 6u, ret_pc + 4u);          /* 0x0EA2CC move.l a0,$6(a6) */
    line_a_done(m, r, frame);
    return 0;
}

/* ROM 0x0F545C: fill 0x1000 words of 0x61E000 from 0x0F5480 (stride 2). */
static int sub_0F545C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000F5480u);              /* 0x0F545C pea.l $f5480(pc) */
    push_long(m, r, 0x0061E000u);              /* 0x0F5460 pea.l $61e000.l */
    push_word(m, r, 0x1000u);                  /* 0x0F5466 move.w #$1000,-(a7) */
    push_long(m, r, 0x00020002u);              /* 0x0F546A move.l #$20002,-(a7) */
    push_word(m, r, 2u);                       /* 0x0F5470 move.w #$2,-(a7) */
    if (line_a_a01b(m, r, 0x000F5474u) < 0)    /* 0x0F5474 dc.w $a01b */
        return -1;
    r->a[7] += 0x10u;                          /* 0x0F5478 adda.w #$10,a7 */
    r->a[7] += 4u;                             /* 0x0F547C rts */
    return 0;
}

int Bb_0E90E6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000E90ECu);              /* 0x0E90E6 jsr $f545c.l */
    if (sub_0F545C(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0E90EC rts */
    return 0;
}
