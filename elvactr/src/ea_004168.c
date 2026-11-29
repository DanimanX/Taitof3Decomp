/* ROM 0x004168: script-opcode handler (jump-table entry) — store the next
 * long word of the script stream (A3) into field +0x8 of the object (A4),
 * then fall into the shared tail at 0x0041FE: save the advanced stream
 * pointer at +0x1C and, when bit {13:1} of the word at +0x5E is set and the
 * signed word at +0x44 is positive, add that word to the counter at +0xB6.
 *
 *   004168  move.l (a3)+,$8(a4)
 *   00416C  bra.w  $41fe
 *   0041FE  move.l a3,$1c(a4)
 *   004202  bftst  $5e(a4){13:1}
 *   004208  beq.b  $4214
 *   00420A  move.w $44(a4),d0
 *   00420E  ble.b  $4214
 *   004210  add.w  d0,$b6(a4)
 *   004214  rts
 *
 * A3 advances by 4; D0's low word is only rewritten on the taken path. */
#include "ea_auto.h"

int Ea_004168(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint16_t v;

    wr32(m, a4 + 0x08u, rd32(m, a3));              /* 0x004168 move.l (a3)+,$8(a4) */
    a3 += 4u;
    r->a[3] = a3;                                  /* 0x00416C bra.w -> 0x0041FE */

    wr32(m, a4 + 0x1Cu, a3);                       /* 0x0041FE move.l a3,$1c(a4) */

    if ((rd16(m, a4 + 0x5Eu) & 0x0004u) != 0u) {   /* 0x004202 bftst $5e(a4){13:1} */
        v = rd16(m, a4 + 0x44u);                   /* 0x00420A move.w $44(a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
        if ((int16_t)v > 0)                        /* 0x00420E ble.b $4214 */
            wr16(m, a4 + 0xB6u, (uint16_t)(rd16(m, a4 + 0xB6u) + v)); /* 0x004210 */
    }

    r->a[7] += 4u;                                 /* 0x004214 rts */
    return 0;
}
