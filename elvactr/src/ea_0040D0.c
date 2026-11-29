/* ROM 0x0040D0: object-script opcode — pop the next long from the script
 * stream at (A3)+ as the object's "pending" long, hand it to the 0x4216 guard
 * (which arms the A4+0x44 step counter when the long is the 0x3FF0 script
 * terminator), store it at A4+0x10, then fall into the shared epilogue at
 * 0x41FE: save the advanced script pointer at A4+0x1C and, if the object's
 * "animated" flag bit (0x5E(A4){13:1}, i.e. bit 0x04 of the byte at A4+0x5F)
 * is set and 0x44(A4) is positive, add 0x44(A4) into the 0xB6(A4)
 * accumulator. No register survives modified except D0 (the popped long),
 * A3 (+4) and A7 (rts pop); A4 only supplies the object base.
 *
 *   0040D0  move.l   (A3)+,D0
 *   0040D2  bsr.w    0x4216            ; script-opcode guard (Ea_004216)
 *   0040D6  move.l   D0,0x10(A4)
 *   0040DA  bra.w    0x41FE            ; shared epilogue
 *   0041FE  move.l   A3,0x1C(A4)
 *   004202  bftst    0x5E(A4){13:1}
 *   004208  beq.b    0x4214
 *   00420A  move.w   0x44(A4),D0
 *   00420E  ble.b    0x4214
 *   004210  add.w    D0,0xB6(A4)
 *   004214  rts
 */
#include "ea_auto.h"

int Ea_0040D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t w;

    r->d[0] = rd32(m, r->a[3]);                    /* 0x0040D0 move.l (A3)+,D0 */
    r->a[3] += 4u;

    push_long(m, r, 0x0040D6u);                    /* 0x0040D2 bsr.w 0x4216 */
    Ea_004216(m, r);                               /* pops the pushed return PC */

    wr32(m, a4 + 0x10u, r->d[0]);                  /* 0x0040D6 move.l D0,0x10(A4) */

    wr32(m, a4 + 0x1Cu, r->a[3]);                  /* 0x0041FE move.l A3,0x1C(A4) */

    /* 0x004202 bftst 0x5E(A4){13:1}: memory bit fields count from the MSB of
     * the addressed byte, so offset 13 is bit 0x04 of the byte at A4+0x5F. */
    if ((rd8(m, a4 + 0x5Fu) & 0x04u) != 0u) {
        w = rd16(m, a4 + 0x44u);                   /* 0x00420A move.w 0x44(A4),D0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w;
        if ((int16_t)w > 0) {                      /* 0x00420E ble.b 0x4214 */
            wr16(m, a4 + 0xB6u,                    /* 0x004210 add.w D0,0xB6(A4) */
                 (uint16_t)((uint32_t)rd16(m, a4 + 0xB6u) + (uint32_t)w));
        }
    }

    r->a[7] = sp + 4u;                             /* 0x004214 rts */
    return 0;
}
