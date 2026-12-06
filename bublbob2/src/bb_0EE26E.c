/* ROM 0x0EE26E: resume point of the screen-clear routine 0x0EE224 after the
 * second Line-A $A039 of each pass.  It drops that call's four words, repeats
 * the pass (dbra D0) while the pass counter lasts, then paints the palette /
 * colour table selected by the descriptor list 0x0EE2B8 through Line-A $A03A
 * (service 0x3A -> 0x0EE0DC: resolve each entry with $A038 and fill 0xE0
 * cells of line and text RAM) and finally pokes 0x626000 or 0x6261C2 (the
 * screen-flip latch selected by the word at A5-0x5556).  Captured with
 * F3_EXIT=0EE28C, so the region ends at that rts (SP = entry SP + 8).
 * Fixed: Line-A frame SR is supervisor + interrupt mask 7 (0x2700). */
#include "bb_auto.h"

/* ROM 0x0EA2BC: Line-A dispatcher frame for one service (see bb_0004BA.c):
 * format-0 frame (SR, PC, $0028), link.w a6,#0, movem.l d0/a0,-(a7), then the
 * handler selected by (opcode & 0x7F); the dispatcher reloads D0/A0 and rtes,
 * so the pushed arguments stay on the stack at A6+0xC.. */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    /* The CPU pushes its supervisor SR: S plus the interrupt mask 7 the game
     * runs with here (no CCR bit survives the preceding addq/dbra). */
    wr16(m, r->a[7] + 0u, 0x2700u);             /* CCR is clear at the trap */
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    rc = handler(m, r);
    if (rc < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0EE0DC: Line-A 0x3A handler.  Walk the word list at A6+0xC: each
 * entry is (hi.w, lo.w, tile.w); a first word with bit 15 set ends the walk.
 * The 16-bit selector (hi<<8|lo) is resolved to a text-RAM cell by 0xA038
 * (0x0EE180) and 0xE0 words of `tile` are written there and in the mirror
 * cell +0x800, stepping +2, or -2 with the flipped-screen flag A5-0x8000.
 * d1/d2/a1 are saved and restored. */
static int h_0EE0DC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t a1 = rd32(m, r->a[6] + 0x0Cu);     /* 0x0EE0E0 movea.l $c(a6),a1 */
    uint16_t sel, tile, step, d2;

    r->a[7] = sp - 12u;                         /* 0x0EE0DC movem.l d1-d2/a1,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[1]);

    for (;;) {
        r->d[0] = 0u;                           /* 0x0EE0E4 clr.l d0 */
        sel = rd16(m, a1);                      /* 0x0EE0E6 move.w (a1)+,d0 */
        a1 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | sel;
        if ((sel & 0x8000u) != 0u)              /* 0x0EE0E8 bmi 0x0EE116 */
            break;
        sel = (uint16_t)((sel << 8) | rd16(m, a1)); /* 0x0EE0EA lsl.w #8 ; or.w (a1)+ */
        a1 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | sel;
        tile = rd16(m, a1);                     /* 0x0EE0EE move.w (a1)+,d1 */
        a1 += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | tile;

        push_long(m, r, r->d[0]);               /* 0x0EE0F0 move.l d0,-(a7) */
        if (line_a(m, r, 0x000EE0F6u, 0xA038u, Bb_0EE180) < 0) /* 0x0EE0F2 */
            return -1;
        r->a[7] += 4u;                          /* 0x0EE0F6 addq.l #4,a7 */
        r->a[0] = r->d[0];                      /* 0x0EE0F8 movea.l d0,a0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 2u; /* 0x0EE0FA moveq #2,d0 */
        if (rd16(m, r->a[5] - 0x8000u) != 0u)   /* 0x0EE0FC tst.w ; 0x0EE100 beq */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFEu; /* 0x0EE102 neg.w d0 */
        step = (uint16_t)r->d[0];
        d2 = 0x00DFu;                           /* 0x0EE104 move.w #$df,d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;

        uint32_t a0 = r->a[0];
        for (;;) {
            wr16(m, a0, tile);                  /* 0x0EE108 move.w d1,(a0) */
            wr16(m, a0 + 0x800u, tile);         /* 0x0EE10A move.w d1,$800(a0) */
            a0 += (uint32_t)(int32_t)(int16_t)step; /* 0x0EE10E adda.w d0,a0 */
            d2 = (uint16_t)(d2 - 1u);           /* 0x0EE110 dbra d2,0x0EE108 */
            if (d2 == 0xFFFFu)
                break;
        }
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        r->a[0] = a0;
        /* 0x0EE114 bra 0x0EE0E4 */
    }

    r->d[1] = rd32(m, sp - 12u);                /* 0x0EE116 movem.l (a7)+,d1-d2/a1 */
    r->d[2] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                          /* 0x0EE11A rts */
    return 0;
}

int Bb_0EE26E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)r->d[0], d1, d2v, d3, d4;

    r->a[7] += 8u;                              /* 0x0EE26E addq.l #8,a7 */
    for (;;) {
        d0 = (uint16_t)(d0 - 1u);               /* 0x0EE270 dbra d0,0x0EE230 */
        if (d0 == 0xFFFFu)
            break;
        d1 = rd16(m, r->a[0]);                  /* 0x0EE230 move.w (a0)+,d1 */
        r->a[0] += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        d2v = rd16(m, r->a[0]);                 /* 0x0EE232 move.w (a0)+,d2 */
        r->a[0] += 2u;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2v;
        d3 = rd16(m, 0x000EE170u + (uint32_t)((int32_t)(int16_t)d1 * 2)); /* 0x0EE234 */
        d3 = (uint16_t)(d3 | d2v);              /* 0x0EE23A or.w d2,d3 */
        d3 = (uint16_t)(d3 | 0x000Fu);          /* 0x0EE23C ori.w #$f,d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x00FFu; /* 0x0EE240 move.w #$ff,d4 */
        for (d4 = 0x00FFu;;) {                  /* 0x0EE244 move.w d3,(a1)+ ; dbra d4 */
            wr16(m, r->a[1], d3);
            r->a[1] += 2u;
            d4 = (uint16_t)(d4 - 1u);
            if (d4 == 0xFFFFu)
                break;
        }
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;

        push_word(m, r, d1);                    /* 0x0EE24A move.w d1,-(a7) */
        push_word(m, r, 0x000Fu);               /* 0x0EE24C move.w #$f,-(a7) */
        push_word(m, r, 0x0000u);               /* 0x0EE250 move.w #$0,-(a7) */
        push_word(m, r, 0x0001u);               /* 0x0EE254 move.w #$1,-(a7) */
        if (line_a(m, r, 0x000EE25Cu, 0xA039u, Bb_0EE11C) < 0) /* 0x0EE258 */
            return -1;
        r->a[7] += 8u;                          /* 0x0EE25C addq.l #8,a7 */

        push_word(m, r, d1);                    /* 0x0EE25E move.w d1,-(a7) */
        push_word(m, r, d2v);                   /* 0x0EE260 move.w d2,-(a7) */
        push_word(m, r, 0x0001u);               /* 0x0EE262 move.w #$1,-(a7) */
        push_word(m, r, 0x00DFu);               /* 0x0EE266 move.w #$df,-(a7) */
        if (line_a(m, r, 0x000EE26Eu, 0xA039u, Bb_0EE11C) < 0) /* 0x0EE26A */
            return -1;
        r->a[7] += 8u;                          /* 0x0EE26E addq.l #8,a7 */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    push_long(m, r, 0x000EE2B8u);               /* 0x0EE274 pea.l $ee2b8(pc) */
    if (line_a(m, r, 0x000EE27Cu, 0xA03Au, h_0EE0DC) < 0) /* 0x0EE278 */
        return -1;
    r->a[7] += 4u;                              /* 0x0EE27C addq.l #4,a7 */

    if (rd16(m, r->a[5] - 0x8000u) == 0u) {     /* 0x0EE27E tst.w ; 0x0EE282 bne */
        wr16(m, 0x00626000u, 0x0800u);          /* 0x0EE284 move.w #$800,$626000 */
    } else {
        wr16(m, 0x006261C2u, 0x0800u);          /* 0x0EE28E move.w #$800,$6261c2 */
    }
    /* exit PC 0x0EE28C / 0x0EE296 (rts): SP = entry SP + 8 */
    return 0;
}
