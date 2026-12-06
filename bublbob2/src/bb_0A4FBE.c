/* ROM 0x0A4FBE: body of the palette converter entered by 0x0A4F64: for each of
 * the D1+1 groups convert D2 colours from the long table (A1)+ into (A0)+
 * through Line-A 0xA032, packing the results into the palette buffer at A3,
 * then queue the palette DMA (Line-A 0xA01F) 0x40E8F8 -> 0x440800.
 * Fix: the capture stops at the 0x0A4FEC rts, so SP ends at entry+0xA (the
 * 0x0A4FE8 lea $10 cancels the four peas/word pushes); no rts +4.
 * Fixed: Line-A frame SR is 0x2700|CCR and the pushed PCs are 0x0A4FBE / 0x0A4FE8. */
#include "bb_auto.h"

/* ROM 0x0EA2BC: enter Line-A service "opcode": build the exception frame the
 * dispatcher sees (SR, return PC, format word, link A6) and its D0/A0 save
 * area, then call the handler with D0 = opcode & 0x7F. -1 if untranslated. */
static int la_call(const f3mem_t *m, f3regs_t *r, uint16_t opcode, uint32_t retpc,
                   int (*fn)(const f3mem_t *, f3regs_t *))
{
    uint32_t y = r->a[7], frame, sv_a6 = r->a[6];

    r->a[7] -= 8u;                             /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u);             /* SR at the trap: S set, IPL 7 */
    wr32(m, r->a[7] + 2u, retpc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (uint16_t)(opcode & 0x7Fu);      /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x0000EA2DAu);             /* 0x0EA2D4 jsr ([table,d0.w*4]) */
    if (fn(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;
    return 0;
}

int Bb_0A4FBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a3 = r->a[3];
    uint16_t d1 = (uint16_t)r->d[1], d2 = (uint16_t)r->d[2];

    for (;;) {
        r->a[7] += 0x0Au;                      /* 0x0A4FBE lea.l $a(a7),a7 */
        wr32(m, a3, r->d[0]);                  /* 0x0A4FC2 move.l d0,(a3)+ */
        a3 += 4u;
        r->a[3] = a3;
        d1 = (uint16_t)(d1 - 1u);              /* 0x0A4FC4 dbra d1,$a4fb4 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        if (d1 == 0xFFFFu)
            break;
        push_word(m, r, d2);                   /* 0x0A4FB4 move.w d2,-(a7) */
        push_long(m, r, rd32(m, a0));          /* 0x0A4FB6 move.l (a0)+,-(a7) */
        a0 += 4u;
        r->a[0] = a0;
        push_long(m, r, rd32(m, a1));          /* 0x0A4FB8 move.l (a1)+,-(a7) */
        a1 += 4u;
        r->a[1] = a1;
        if (la_call(m, r, 0xA032u, 0x0000A4FBEu, Bb_0EDE0E) < 0) /* 0x0A4FBA dc.w $a032 */
            return -1;
    }

    push_long(m, r, 0x0040E8F8u);              /* 0x0A4FC8 pea.l $40e8f8.l */
    push_long(m, r, 0x00440800u);              /* 0x0A4FCE pea.l $440800.l */
    push_word(m, r, 0x20u);                    /* 0x0A4FD4 move.w #$20,-(a7) */
    push_word(m, r, 4u);                       /* 0x0A4FD8 */
    push_word(m, r, 4u);                       /* 0x0A4FDC */
    push_word(m, r, 4u);                       /* 0x0A4FE0 */
    if (la_call(m, r, 0xA01Fu, 0x0000A4FE8u, Bb_0ED85C) < 0) /* 0x0A4FE4 dc.w $a01f */
        return -1;
    r->a[7] += 0x10u;                          /* 0x0A4FE8 lea.l $10(a7),a7 */
    /* 0x0A4FEC rts: the capture exits at this PC, so SP does not advance */
    return 0;
}
