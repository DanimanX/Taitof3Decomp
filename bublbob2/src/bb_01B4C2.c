/* ROM 0x01B4C2: run a text-screen descriptor A0 = *(SP+4): the first long is
 * the (row, col, tile) triple list for 0x01C760 (Line-A 0xA03A -> 0x0EE0DC ->
 * Bb_0EE180, i.e. a text-plane fill), then D0+1 times a (source long, count
 * word, destination long) record goes through 0x01B434's block copy. d0/a0
 * are saved and restored.
 * Fixed (stack check): the 0x01B4C2 movem.l d0/a0 save is written, the
 * descriptor cursor lives in A0 (not a C local) and the 0x0EE0DC frame keeps
 * the live CCR for its Line-A SR. */
#include "bb_auto.h"

/* CCR after a word logic/compare result (X preserved). */
static void set_ccr_nz(f3regs_t *r, uint16_t v)
{
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | (v == 0u ? 0x0004u : (v & 0x8000u ? 0x0008u : 0u)));
}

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
        set_ccr_nz(r, (uint16_t)d0);                   /* or.w sets N/Z */
        tile = rd16(m, a1);                            /* 0x0EE0EE move.w (a1)+,d1 */
        a1 += 2u;

        r->d[0] = d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | tile;
        r->a[1] = a1;
        r->a[7] = sp_save;
        push_long(m, r, d0);                           /* 0x0EE0F0 move.l d0,-(a7) */

        /* 0x0EE0F2 dc.w $a038 -> 0x0EA2BC Line-A handler -> Bb_0EE180 */
        r->a[7] -= 8u;                                 /* 68020 format-0 exception frame */
        wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
        wr32(m, r->a[7] + 2u, 0x000EE0F6u);
        wr16(m, r->a[7] + 6u, 0x0028u);
        push_long(m, r, r->a[6]);                      /* 0x0EA2BC link.w a6,#0 */
        inner_a6 = r->a[7];
        r->a[6] = inner_a6;
        r->a[7] -= 8u;                                 /* 0x0EA2C0 movem.l d0/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[0]);
        r->d[0] = 0x00000038u;                         /* 0x0EA2C8-0x0EA2D0 */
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

/* ROM 0x01C760: pass pointer arg *(SP+4) to Line-A 0xA03A (0x0EE0DC), then
 * write 0x0800 to 0x626000 (normal) or 0x6261C2 (flipped). */
static int h_01C760(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint32_t arg = rd32(m, sp + 4u);
    uint32_t frame_a6;

    push_long(m, r, sv_a0);                            /* 0x01C760 move.l a0,-(a7) */
    r->a[0] = arg;                                     /* 0x01C762 movea.l $8(a7),a0 */
    push_long(m, r, arg);                              /* 0x01C766 pea.l (a0) */

    /* 0x01C768 dc.w $a03a -> 0x0EA2BC Line-A handler -> 0x0EE0DC */
    r->a[7] -= 8u;                                     /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, 0x0001C76Cu);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, arg);
    r->d[0] = 0x0000003Au;                             /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);                      /* 0x0EA2D4 jsr */
    if (h_0EE0DC(m, r) < 0)
        return -1;
    r->d[0] = sv_d0;                                   /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = arg;
    r->a[6] = rd32(m, frame_a6);                       /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = sp - 4u;                                 /* 0x01C76C addq.l #4,a7 */

    if (rd16(m, a5 - 0x8000u) == 0u)                   /* 0x01C76E-0x01C772 */
        wr16(m, 0x00626000u, 0x0800u);                 /* 0x01C774 */
    else
        wr16(m, 0x006261C2u, 0x0800u);                 /* 0x01C780 */

    r->a[0] = sv_a0;                                   /* 0x01C77C/0x01C788 movea.l (a7)+,a0 */
    r->a[7] = sp + 4u;                                 /* 0x01C77E/0x01C78A rts */
    return 0;
}

int Bb_01B4C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0];

    /* 0x01B4C2 movem.l d0/a0,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->a[0] = rd32(m, sp + 4u);               /* 0x01B4C6 movea.l $c(a7),a0 */
    /* 0x01B4CA move.l (a0)+,-(a7) ; 0x01B4CC jsr $1c760 ; 0x01B4D2 adda.w #$4,a7 */
    push_long(m, r, rd32(m, r->a[0]));
    r->a[0] += 4u;
    push_long(m, r, 0x01B4D2u);
    if (h_01C760(m, r) < 0)
        return -1;
    r->a[7] += 4u;
    /* 0x01B4D6 move.w (a0)+,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[0]);
    r->a[0] += 2u;
    for (;;) {
        /* 0x01B4D8 move.l (a0)+,-(a7) ; 0x01B4DA move.w (a0)+,-(a7) ;
         * 0x01B4DC move.l (a0)+,-(a7) ; 0x01B4DE bsr.w $1b434 */
        push_long(m, r, rd32(m, r->a[0]));
        r->a[0] += 4u;
        push_word(m, r, rd16(m, r->a[0]));
        r->a[0] += 2u;
        push_long(m, r, rd32(m, r->a[0]));
        r->a[0] += 4u;
        push_long(m, r, 0x01B4E2u);
        Bb_01B434_copy(m, r);
        r->a[7] += 10u;                       /* 0x01B4E2 lea.l $a(a7),a7 */
        /* 0x01B4E6 dbra d0,0x1B4D8 */
        r->d[0] = ((r->d[0] - 1u) & 0xFFFFu) | (r->d[0] & 0xFFFF0000u);
        if ((r->d[0] & 0xFFFFu) == 0xFFFFu)
            break;
    }
    /* 0x01B4EA movem.l (a7)+,d0/a0 ; 0x01B4EE rts */
    r->d[0] = sv_d0;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;
    return 0;
}
