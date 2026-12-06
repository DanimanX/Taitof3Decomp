/* ROM 0x01C674: clear the text plane: Line-A 0xA039 fills 0xE0 lines of
 * section 2 with 0x000F, then Line-A 0xA038 gives the text-RAM cell of
 * (column 0, row 0x200) and 0xD0 words 0xA2FF + 0x10 words 0x02FF are stored
 * from it (on a flipped screen (A5-0x8000 != 0) backwards, one word back).
 * D0/D1/A0 are preserved.
 * Fixed (stack check): fixed movem.l d0-d1/a0 order, per-site Line-A return
 * PCs (0x01C68C/0x01C6A2/0x01C6CE), and trap SR (IPL 7 + CCR). */
#include "bb_auto.h"

/* ROM 0x0EA2BC: enter a Line-A service "opcode": build the exception frame the
 * dispatcher sees (SR, return PC, format word, link A6) and the D0/A0 save
 * area, then call the handler with D0 = opcode & 0x7F. Returns -1 when the
 * handler is not translated. The pushed arguments stay above the frame. */
static int la_call(const f3mem_t *m, f3regs_t *r, uint16_t opcode,
                   uint32_t ret_pc, uint16_t sr,
                   int (*fn)(const f3mem_t *, f3regs_t *))
{
    uint32_t y = r->a[7], frame, sv_a6 = r->a[6];

    r->a[7] -= 8u;                             /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, sr);
    wr32(m, r->a[7] + 2u, ret_pc);             /* 0x0EA2C4 the Line-A PC + 4 */
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;                          /* 0x0EA2C4-0x0EA2CC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opcode & 0x7Fu); /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x0000EA2DAu);             /* 0x0EA2D4 jsr ([table,d0.w*4]) */
    if (fn(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;
    return 0;
}

int Bb_01C674(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0;
    uint16_t d1;
    uint16_t sr_base = (uint16_t)((r->sr & ~0x000Fu) | 0x0700u);

    push_movem(m, r, 0x0103u);                 /* 0x01C674 movem.l d0-d1/a0,-(a7) */

    push_word(m, r, 2u);                       /* 0x01C678 move.w #$2,-(a7) */
    push_word(m, r, 0x0Fu);                    /* 0x01C67C move.w #$f,-(a7) */
    push_word(m, r, 0u);                       /* 0x01C680 move.w #$0,-(a7) */
    push_word(m, r, 0xDFu);                    /* 0x01C684 move.w #$df,-(a7) */
    if (la_call(m, r, 0xA039u, 0x0001C68Cu, sr_base, Bb_0EE11C) < 0) /* 0x01C688 dc.w $a039 */
        return -1;
    r->a[7] += 8u;                             /* 0x01C68C adda.w #$8,a7 */

    push_word(m, r, 0x200u);                   /* 0x01C696 / 0x01C6C2 move.w #$200,-(a7) */
    push_word(m, r, 0u);                       /* 0x01C69A / 0x01C6C6 move.w #$0,-(a7) */
    if (la_call(m, r, 0xA038u,
                rd16(m, a5 - 0x8000u) == 0u ? 0x0001C6A2u : 0x0001C6CEu,
                (uint16_t)(sr_base | 0x0004u), Bb_0EE180) < 0) /* 0x01C69E / 0x01C6CA dc.w $a038 */
        return -1;
    r->a[7] += 4u;                             /* 0x01C6A2 / 0x01C6CE adda.w #$4,a7 */
    a0 = r->d[0];                              /* 0x01C6A6 / 0x01C6D2 movea.l d0,a0 */

    if (rd16(m, a5 - 0x8000u) == 0u) {         /* 0x01C690 tst.w -$8000(a5) ; bne */
        d1 = 0x00CFu;                          /* 0x01C6A8 move.w #$cf,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        do {
            wr16(m, a0, 0xA2FFu);              /* 0x01C6AC move.w #$a2ff,(a0)+ */
            a0 += 2u;
            d1 = (uint16_t)(d1 - 1u);          /* 0x01C6B0 dbra d1,$1c6ac */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        } while (d1 != 0xFFFFu);
        d1 = 0x000Fu;                          /* 0x01C6B4 move.w #$f,d1 */
        do {
            wr16(m, a0, 0x02FFu);              /* 0x01C6B8 move.w #$2ff,(a0)+ */
            a0 += 2u;
            d1 = (uint16_t)(d1 - 1u);          /* 0x01C6BC dbra d1,$1c6b8 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        } while (d1 != 0xFFFFu);
    } else {                                   /* 0x01C6C2 (flipped screen) */
        a0 += 2u;                              /* 0x01C6D4 adda.w #$2,a0 */
        d1 = (uint16_t)r->d[1];                /* D1 comes in from the caller */
        do {
            a0 -= 2u;                          /* 0x01C6D8 move.w #$a2ff,-(a0) */
            wr16(m, a0, 0xA2FFu);
            d1 = (uint16_t)(d1 - 1u);          /* 0x01C6DC dbra d1,$1c6d8 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        } while (d1 != 0xFFFFu);
        d1 = 0x000Fu;                          /* 0x01C6E0 move.w #$f,d1 */
        do {
            a0 -= 2u;                          /* 0x01C6E4 move.w #$2ff,-(a0) */
            wr16(m, a0, 0x02FFu);
            d1 = (uint16_t)(d1 - 1u);          /* 0x01C6E8 dbra d1,$1c6e4 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        } while (d1 != 0xFFFFu);
    }

    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x01C6EC movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                             /* 0x01C6F0 rts */
    return 0;
}
