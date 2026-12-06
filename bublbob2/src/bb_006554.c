/* ROM 0x006554: fill text RAM plane via Line-A 0xA03A (0x0EA2BC -> 0x0EE0DC
 * -> Bb_0EE180) using the descriptor list at 0x000EE37A, then write 0x0800 to
 * Stack fix (r6): Line-A frame SR words now take the live interrupt mask from
 * r->sr (supervisor S bit set) with the CCR of the previous instruction, so the
 * same code is right in every caller's context; trap resume PC = opcode+4.
 * 0x626000 (normal) or 0x6261C2 (flipped). */
#include "bb_auto.h"

/* ROM 0x0EE0DC: Line-A 0xA03A handler — iterate (row, col, tile) triples from
 * *(A6+0xC) until row < 0, resolve each row/col via Line-A 0xA038 (Bb_0EE180),
 * and fill 0xE0 words at A0 and A0+0x800 stepping by +/-2. */
static int h_0EE0DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t outer_a6 = r->a[6];
    uint32_t sv_d1 = r->d[1], sv_d2 = r->d[2], sv_a1 = r->a[1];
    uint32_t a1 = rd32(m, outer_a6 + 0x0Cu);           /* 0x0EE0E0 */
    uint32_t sp_entry = r->a[7];
    uint32_t sp_save;

    r->a[7] = sp_entry - 12u;                          /* 0x0EE0DC movem.l d1-d2/a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d1);
    wr32(m, r->a[7] + 4u, sv_d2);
    wr32(m, r->a[7] + 8u, sv_a1);
    sp_save = r->a[7];

    for (;;) {
        uint16_t row, tile;
        uint32_t d0 = 0u;                              /* 0x0EE0E4 clr.l d0 */
        uint32_t a0, inner_a6;
        int16_t step;
        int i;

        row = rd16(m, a1);                             /* 0x0EE0E6 move.w (a1)+,d0 */
        a1 += 2u;
        if (row & 0x8000u)                             /* 0x0EE0E8 bmi */
            break;
        d0 = (uint16_t)(row << 8);                     /* 0x0EE0EA lsl.w #8,d0 */
        d0 |= rd16(m, a1);                             /* 0x0EE0EC or.w (a1)+,d0 */
        a1 += 2u;
        tile = rd16(m, a1);                            /* 0x0EE0EE move.w (a1)+,d1 */
        a1 += 2u;

        r->d[0] = d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | tile;
        r->a[1] = a1;
        r->a[7] = sp_save;
        push_long(m, r, d0);                           /* 0x0EE0F0 move.l d0,-(a7) */

        /* 0x0EE0F2 dc.w $a038 -> 0x0EA2BC Line-A handler -> Bb_0EE180 */
        r->a[7] -= 8u;                                 /* 68020 format-0 exception frame */
        /* SR at the trap = the live SR (the capture's interrupt mask) with the
         * CCR left by 0x0EE0EE move.w (a1)+,d1: N/Z of the tile word. */
        wr16(m, r->a[7] + 0u, (uint16_t)((r->sr & 0xFF00u) | 0x2000u |
                                         (tile == 0u ? 0x04u : 0u) |
                                         ((tile & 0x8000u) ? 0x08u : 0u)));
        wr32(m, r->a[7] + 2u, 0x000EE0F6u);
        wr16(m, r->a[7] + 6u, 0x0028u);
        push_long(m, r, r->a[6]);                      /* 0x0EA2BC link.w a6,#0 */
        inner_a6 = r->a[7];
        r->a[6] = inner_a6;
        r->a[7] -= 8u;                                 /* 0x0EA2C0 movem.l d0/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[0]);
        r->d[0] = 0x00000038u;                         /* 0x0EA2C8-0x0EA2D0 */
        r->a[0] = 0x000EE0F6u;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x000EE0F6u - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
        push_long(m, r, 0x000EA2DAu);                  /* 0x0EA2D4 jsr */
        if (Bb_0EE180(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, inner_a6 - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
        r->a[0] = rd32(m, inner_a6 - 4u);
        r->a[6] = rd32(m, inner_a6);                   /* 0x0EA2E0 unlk a6 ; rte */
        r->a[7] = sp_save;                             /* 0x0EE0F6 addq.l #4,a7 */

        a0 = r->d[0];                                  /* 0x0EE0F8 movea.l d0,a0 */
        step = (rd16(m, a5 - 0x8000u) == 0u) ? 2 : -2; /* 0x0EE0FA-0x0EE102 */
        for (i = 0; i < 0xE0; i++) {                   /* 0x0EE104-0x0EE110 dbra #$df */
            wr16(m, a0, tile);                         /* 0x0EE108 */
            wr16(m, a0 + 0x0800u, tile);               /* 0x0EE10A */
            a0 = (uint32_t)((int32_t)a0 + (int32_t)step); /* 0x0EE10E */
        }
        r->a[0] = a0;
    }

    r->d[1] = sv_d1;                                   /* 0x0EE116 movem.l (a7)+,d1-d2/a1 */
    r->d[2] = sv_d2;
    r->a[1] = sv_a1;
    r->a[7] = sp_entry + 4u;                           /* 0x0EE11A rts */
    return 0;
}

int Bb_006554(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint32_t frame_a6;

    push_long(m, r, 0x000EE37Au);                      /* 0x006554 pea.l $ee37a */

    /* 0x00655A dc.w $a03a -> 0x0EA2BC Line-A handler -> 0x0EE0DC */
    r->a[7] -= 8u;                                     /* 68020 format-0 exception frame */
    /* SR at the trap: the pea at 0x006554 sets no flags, so the CCR is the
     * caller's; the interrupt mask is the live one (supervisor, S bit set). */
    wr16(m, r->a[7] + 0u, (uint16_t)(r->sr | 0x2000u));
    wr32(m, r->a[7] + 2u, 0x0000655Eu);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x0000003Au;                             /* 0x0EA2C8-0x0EA2D0 */
    r->a[0] = 0x0000655Eu;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x0000655Eu - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);                      /* 0x0EA2D4 jsr */
    if (h_0EE0DC(m, r) < 0)
        return -1;
    r->d[0] = sv_d0;                                   /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);                       /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = sp;                                      /* 0x00655E addq.l #4,a7 */

    if (rd16(m, a5 - 0x8000u) == 0u)                   /* 0x006560-0x006564 */
        wr16(m, 0x00626000u, 0x0800u);                 /* 0x006566 */
    else
        /* 0x006570 (no capture reaches it yet, not counted) */
        wr16(m, 0x006261C2u, 0x0800u);

    r->a[7] = sp + 4u;                                 /* 0x00656E/0x006578 rts */
    return 0;
}
