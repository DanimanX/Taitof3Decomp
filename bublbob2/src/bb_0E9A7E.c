/* ROM 0x0E9A7E: rebuild the text layer. Line-A 0xA004 (handler 0x0EE8EC,
 * inlined below) merges the ROM nibble pattern at 0x0E9ACA into char RAM at
 * 0x61E000 + (0xFF << 5) = 0x61FFE0, one group of 8 rows of 8 longs (the
 * pushed #$ff selects the destination plane and #$1 - 1 = 0 the group count).
 * Then the routine stores 0x1CFF in each of the 28 cells of the row at
 * 0x61C000 (stride 0x80).
 * Fix: the arguments (pea/word/word/pea), the Line-A 0xA004 trap frame (SR
 * 0x2700, PC = opcode+4), the 0x0EA2BC dispatcher frame and the 0x0EE8EC
 * handler's movem save, plus the two 0x0E9AA4/0x0E9AA6 word pushes, are now
 * written to the stack as the ROM does. */
#include "bb_auto.h"

/* ROM 0x0EE8EC -> invoked as Line-A 0xA004 with A6+0xC = srcA, A6+0x10 = d1,
 * A6+0x12 = d0, A6+0x14 = srcB: for every nibble of srcA that is zero, put the
 * matching srcB nibble in its place (both rotated right by 4 per nibble), 8
 * longs per row, groups * 8 rows. */
static void linea_a004(const f3mem_t *m, uint32_t srcA, uint32_t srcB,
                       uint32_t dst, int groups)
{
    uint32_t a0 = srcA, a1 = dst;
    int g, row, n;

    for (g = 0; g < groups; g++) {                  /* 0x0EE936 dbra d1 */
        uint32_t a2 = srcB;                         /* 0x0EE908 movea.l $14(a6),a2 */
        for (row = 0; row < 8; row++) {             /* 0x0EE932 dbra d2 */
            uint32_t d0 = rd32(m, a0), d3 = rd32(m, a2); /* 0x0EE90E/0x0EE910 */
            a0 += 4u; a2 += 4u;
            for (n = 0; n < 8; n++) {               /* 0x0EE92C dbra d7 */
                if ((d0 & 0xFu) == 0u)              /* 0x0EE916 andi.b #$f ; 0x0EE91A bne */
                    d0 = (d0 & 0xFFFFFFF0u) | (d3 & 0xFu); /* 0x0EE91C-0x0EE926 */
                d0 = (d0 >> 4) | (d0 << 28);        /* 0x0EE928 ror.l #4,d0 */
                d3 = (d3 >> 4) | (d3 << 28);        /* 0x0EE92A ror.l #4,d3 */
            }
            wr32(m, a1, d0);                        /* 0x0EE930 move.l d0,(a1)+ */
            a1 += 4u;
        }
    }
}

/* 0x0EA2BC Line-A dispatcher for the 0xA004 trap at 0x0E9A8E: the CPU frame
 * (SR, PC = opcode+4, vector 0x28), link A6, movem.l d0/a0 and the jsr return
 * 0x0EA2DA, then the 0x0EE8EC handler's movem.l d1-d5/d7/a1-a2.  The handler
 * body (linea_a004) runs after this; rte puts SP back at frame+12. */
static void line_a_a004(const f3mem_t *m, f3regs_t *r, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];
    uint32_t f;

    r->a[7] -= 8u;                              /* exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u);             /* SR: supervisor, IPL 7 */
    wr32(m, r->a[7] + 2u, 0x000E9A92u);         /* stacked PC = opcode + 4 */
    wr16(m, r->a[7] + 6u, 0x0028u);             /* vector 0x28 (Line-A) */
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    f = r->a[7];
    r->a[6] = f;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr table[0xA004&0x7f] */
    r->a[7] -= 32u;                             /* 0x0EE8EC movem.l d1-d5/d7/a1-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->d[4]);
    wr32(m, r->a[7] + 16u, r->d[5]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    *frame = f;
}

int Bb_0E9A7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x61C000u;
    uint32_t frame;
    int i;

    /* 0x0E9A7E pea 0x0E9ACA ; 0x0E9A82 move.w #$ff,-(a7) ; 0x0E9A86
     * move.w #$1,-(a7) ; 0x0E9A8A pea 0x0E9ACA ; 0x0E9A8E dc.w $a004 */
    push_long(m, r, 0x000E9ACAu);
    push_word(m, r, 0x00FFu);
    push_word(m, r, 0x0001u);
    push_long(m, r, 0x000E9ACAu);
    line_a_a004(m, r, &frame);                  /* 0x0EA2BC dispatcher frame */
    linea_a004(m, 0x0E9ACAu, 0x0E9ACAu, 0x61FFE0u, 1);
    r->a[7] += 32u;                             /* 0x0EE93A movem.l (a7)+ */
    r->a[7] += 4u;                              /* 0x0EE93E rts */
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    r->a[7] += 0xCu;                            /* 0x0E9A92 adda.w #$c,a7 */

    /* 0x0E9AA4 move.w d0,-(a7) ; 0x0E9AA6 move.w #$0,-(a7) ; 0x0E9AAA
     * move.w (a7)+,d0 ; 0x0E9AAC andi.w #$3f ; 0x0E9AB0 lsl.w #$7 ;
     * 0x0E9AB2 adda.w d0,a0 ; 0x0E9AB4 move.w (a7)+,d0 */
    push_word(m, r, (uint16_t)r->d[0]);
    push_word(m, r, 0u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x0E9AAA */
    r->a[7] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x003Fu); /* 0x0E9AAC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] << 7); /* 0x0E9AB0 */
    a0 += (uint16_t)r->d[0];                    /* 0x0E9AB2 adda.w d0,a0 */
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x0E9AB4 move.w (a7)+,d0 */
    r->a[7] += 2u;

    r->d[2] = set_word(r->d[2], 0x0080u);           /* 0x0E9AB6 move.w #$80,d2 */
    r->d[3] = set_word(r->d[3], 0x1CFFu);           /* 0x0E9ABA move.w #$1cff,d3 */
    for (i = 0x1B; i >= 0; i--) {                   /* 0x0E9ABE moveq #$1b,d0 ; 0x0E9AC4 dbra */
        wr16(m, a0, 0x1CFFu);                       /* 0x0E9AC0 move.w d3,(a0) */
        a0 += 0x80u;                                /* 0x0E9AC2 adda.w d2,a0 */
    }
    r->a[0] = a0;
    r->d[0] = 0xFFFFu;                              /* dbra leaves $ffff (moveq cleared the long) */
    return 0;                                       /* 0x0E9AC8 rts */
}
