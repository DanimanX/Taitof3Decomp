/* ROM 0x0E9A7E: rebuild the text layer. Line-A 0xA004 (handler 0x0EE8EC,
 * inlined below) merges the ROM nibble pattern at 0x0E9ACA into char RAM at
 * 0x61E000 + (0xFF << 5) = 0x61FFE0, one group of 8 rows of 8 longs (the
 * pushed #$ff selects the destination plane and #$1 - 1 = 0 the group count).
 * Then the routine stores 0x1CFF in each of the 28 cells of the row at
 * 0x61C000 (stride 0x80). */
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

int Bb_0E9A7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x61C000u;                        /* 0x0E9A96 lea $61c000.l,a0 ; both adda.w #0 */
    int i;

    /* 0x0E9A7E pea 0x0E9ACA ; 0x0E9A82 move.w #$ff ; 0x0E9A86 move.w #$1 ;
     * 0x0E9A8A pea 0x0E9ACA ; 0x0E9A8E dc.w $a004 ; 0x0E9A92 adda.w #$c,a7 */
    linea_a004(m, 0x0E9ACAu, 0x0E9ACAu, 0x61FFE0u, 1);

    /* 0x0E9AA4-0x0E9AB4: the row index it scales and adds is the 0 it pushes
     * itself, so A0 keeps the 0x61C000 base and d0 is restored. */
    r->a[0] = a0;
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
