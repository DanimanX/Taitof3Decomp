/* ROM 0x143610: walk the 16 sprite slots at A4+0x60 (stride 0x0A) and push one
 * 18-byte display-list entry per live slot into the list pointer at
 * A5+0x1D04, while A5+0x1CF2 still has budget. Entry = the ROM record pointer
 * from the 0x14367C table indexed by the slot word, then two zero words, x =
 * slot+4 - A5+0x1BC4 + (A5+0x1C9E - 0x41C), y = slot+6 - A5+0x1BC6, 0x4E, the
 * slot+8 word and a closing zero word. A5+0x34FE non-zero blocks the whole
 * routine. */
#include "ea_auto.h"

int Ea_143610(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];

    if (rd16(m, a5 + 0x34FEu) != 0u) {             /* 0x143610 tst.w $34fe(a5) ; beq.w $14361a */
        r->a[7] = sp + 4u;                         /* 0x143618 rts */
        return 0;
    }

    r->a[0] = r->a[4] + 0x0060u;                   /* 0x14361A lea.l $60(a4),a0 */
    r->a[1] = 0x0014367Cu;                         /* 0x14361E lea.l $14367c(pc),a1 */
    r->d[0] = set_word(r->d[0], 0x000Fu);          /* 0x143622 move.w #$f,d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x1BC4u)); /* 0x143626 move.w $1bc4(a5),d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x1BC6u)); /* 0x14362A move.w $1bc6(a5),d2 */

    do {
        r->d[3] = set_word(r->d[3], rd16(m, r->a[0])); /* 0x14362E move.w (a0),d3 */
        if ((uint16_t)r->d[3] != 0u) {
            r->d[4] = set_word(r->d[4], rd16(m, r->a[0] + 4u)); /* 0x143634 move.w $4(a0),d4 */
            r->d[5] = set_word(r->d[5], rd16(m, r->a[0] + 6u)); /* 0x143638 move.w $6(a0),d5 */
            r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - r->d[1])); /* 0x14363C sub.w d1,d4 */
            r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - r->d[2])); /* 0x14363E sub.w d2,d5 */
            r->d[6] = set_word(r->d[6], rd16(m, a5 + 0x1C9Eu)); /* 0x143640 move.w $1c9e(a5),d6 */
            r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 0x041Cu)); /* 0x143644 subi.w #$41c,d6 */
            r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[6])); /* 0x143648 add.w d6,d4 */

            if (rd16(m, a5 + 0x1CF2u) != 0u) {     /* 0x14364A tst.w $1cf2(a5) ; beq.b $143672 */
                r->a[2] = rd32(m, a5 + 0x1D04u);   /* 0x143650 movea.l $1d04(a5),a2 */
                r->a[2] -= 2u; wr16(m, r->a[2], 0u); /* 0x143654 clr.w -(a2) */
                r->a[2] -= 2u; wr16(m, r->a[2], rd16(m, r->a[0] + 8u)); /* 0x143656 move.w $8(a0),-(a2) */
                r->a[2] -= 2u; wr16(m, r->a[2], 0x004Eu); /* 0x14365A move.w #$4e,-(a2) */
                r->a[2] -= 2u; wr16(m, r->a[2], r->d[5]); /* 0x14365E move.w d5,-(a2) */
                r->a[2] -= 2u; wr16(m, r->a[2], r->d[4]); /* 0x143660 move.w d4,-(a2) */
                r->a[2] -= 2u; wr16(m, r->a[2], 0u); /* 0x143662 clr.w -(a2) */
                r->a[2] -= 2u; wr16(m, r->a[2], 0u); /* 0x143664 clr.w -(a2) */
                r->a[2] -= 4u;
                wr32(m, r->a[2], rd32(m, r->a[1] + (uint32_t)(int16_t)r->d[3] * 4u)); /* 0x143666 move.l (a1,d3.w*4),-(a2) */
                wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u)); /* 0x14366A subq.w #$1,$1cf2(a5) */
                wr32(m, a5 + 0x1D04u, r->a[2]);    /* 0x14366E move.l a2,$1d04(a5) */
            }
        }
        r->a[0] += 0x000Au;                        /* 0x143672 lea.l $a(a0),a0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u)); /* 0x143676 dbra d0,$14362e */
    } while ((uint16_t)r->d[0] != 0xFFFFu);

    r->a[7] = sp + 4u;                             /* 0x14367A rts */
    return 0;
}
