/* ROM 0x0E9170: fill Work RAM 0x400000 with 0xC000 copies of the word at ROM
 * 0x0E926E through Line-A 0xA01B (0x0ED962, src step 0, dst step 2, width 2),
 * then initialise the 0x410000 heap link list (0x0E93E8) and return.
 *
 *   0E9170  pea.l $e926e(pc) ; pea.l $400000.l ; move.w #$c000,-(a7)
 *   0E917E  move.l #$20000,-(a7) ; move.w #$2,-(a7) ; dc.w $a01b
 *   0E918C  adda.w #$10,a7 ; jsr $e93e8.l ; 0E9196 rts
 *
 * Fixed (stack check): the 0xA01B frame holds the resumption PC (trap
 * 0x0E9188 + 4 = 0x0E918C) and stacks SR 0x2700 (S=1, IPL=7, CCR 0). */
#include "bb_auto.h"

/* ROM 0x0EA2BC: Line-A dispatcher (frame with the caller's arguments at
 * A6+0xC.., D0/A0 saved at A6-8/A6-4, reloaded after the handler). */
static int h_linea(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                   int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);        /* SR: S=1, IPL=7, CCR 0 */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);
    if (handler(m, r) < 0)
        return -1;
    wr32(m, frame + 6u, ret_pc + 4u);      /* 0x0EA2CC move.l a0,$6(a6) */
    r->d[0] = rd32(m, frame - 8u);
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);
    r->a[7] = frame + 12u;
    return 0;
}

int Bb_0E9170(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000E926Eu);          /* 0x0E9170 pea.l $e926e(pc) */
    push_long(m, r, 0x00400000u);          /* 0x0E9174 pea.l $400000.l */
    push_word(m, r, 0xC000u);              /* 0x0E917A move.w #$c000,-(a7) */
    push_long(m, r, 0x00020000u);          /* 0x0E917E move.l #$20000,-(a7) */
    push_word(m, r, 0x0002u);              /* 0x0E9184 move.w #$2,-(a7) */
    if (h_linea(m, r, 0x000E9188u, Bb_0ED962) < 0)  /* 0x0E9188 dc.w $a01b */
        return -1;
    r->a[7] += 0x10u;                      /* 0x0E918C adda.w #$10,a7 */
    push_long(m, r, 0x000E9196u);          /* 0x0E9190 jsr $e93e8.l */
    (void)Bb_0E93E8(m, r);
    r->a[7] += 4u;                         /* 0x0E9196 rts */
    return 0;
}
