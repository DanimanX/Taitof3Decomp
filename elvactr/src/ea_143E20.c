/* ROM 0x143E20: stage-5 (mission 5) title banner. Unless the text-queue lock
 * word A5+0x34FE is set, it queues two caption strings through the 0x12C348
 * text-sprite dispatcher, with exactly the argument set 0x137F66 uses for the
 * mission-1 banner (x 0xA0, y 0x40 / 0x60, leading 0x20, advance 0x80, mode 1):
 *
 *   143E20  tst.w $34fe(a5) ; beq.w 143e2a ; rts
 *   143E2A  push 1, 0, 0x80, 0, 0x20, 0x40, 0xA0, long 0x143F74
 *   143E4C  jsr $12c348 ; 143E52 lea.l $12(a7),a7   -> "MISSION 5"
 *   143E56  push 1, 0, 0, 0, 0x20, 0x60, 0xA0, long 0x143F7E
 *   143E78  jsr $12c348 ; 143E7E lea.l $12(a7),a7   -> "CRIMSON LINE"
 *   143E82  rts
 *
 * Every pushed value is an immediate and 0x12C348 saves/restores D0-D7/A0-A3
 * and A6, so no register other than SP (by the final rts) changes.
 *
 * NOTE for the audit: 0x143E3C (a Ghidra seed in functions.tsv with size 0) is
 * NOT an entry point. It is the immediate word of the move.w #$20,-(a7) at
 * 0x143E3A, i.e. +0x1C into this routine; see elvactr/work/recipes/143E3C.env. */
#include "ea_auto.h"

int Ea_143E20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x143E20 tst.w $34fe(a5) ; 0x143E24 beq.w $143e2a ; 0x143E28 rts */
    if (rd16(m, a5 + 0x34FEu) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x143E2A..0x143E4A: push the "MISSION 5" arguments, last pushed first */
    push_word(m, r, 0x0001u);                      /* 0x143E2A move.w #$1,-(a7) */
    push_word(m, r, 0x0000u);                      /* 0x143E2E */
    push_word(m, r, 0x0080u);                      /* 0x143E32 */
    push_word(m, r, 0x0000u);                      /* 0x143E36 */
    push_word(m, r, 0x0020u);                      /* 0x143E3A move.w #$20,-(a7) */
    push_word(m, r, 0x0040u);                      /* 0x143E3E */
    push_word(m, r, 0x00A0u);                      /* 0x143E42 */
    push_long(m, r, 0x00143F74u);                  /* 0x143E46 move.l #$143f74,-(a7) */
    push_long(m, r, 0x143E52u);                    /* 0x143E4C jsr $12c348 */
    if (Ea_12C348(m, r) != 0) return -1;
    r->a[7] += 0x12u;                              /* 0x143E52 lea $12(a7),a7 */

    /* 0x143E56..0x143E76: push the "CRIMSON LINE" arguments */
    push_word(m, r, 0x0001u);                      /* 0x143E56 move.w #$1,-(a7) */
    push_word(m, r, 0x0000u);                      /* 0x143E5A */
    push_word(m, r, 0x0000u);                      /* 0x143E5E */
    push_word(m, r, 0x0000u);                      /* 0x143E62 */
    push_word(m, r, 0x0020u);                      /* 0x143E66 */
    push_word(m, r, 0x0060u);                      /* 0x143E6A */
    push_word(m, r, 0x00A0u);                      /* 0x143E6E */
    push_long(m, r, 0x00143F7Eu);                  /* 0x143E72 move.l #$143f7e,-(a7) */
    push_long(m, r, 0x143E7Eu);                    /* 0x143E78 jsr $12c348 */
    if (Ea_12C348(m, r) != 0) return -1;
    r->a[7] += 0x12u;                              /* 0x143E7E lea $12(a7),a7 */

    r->a[7] += 4u;                                 /* 0x143E82 rts */
    return 0;
}
