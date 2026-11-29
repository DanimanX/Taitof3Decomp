/* ROM 0x0041B2: copy two words from the (A3)+ table into the object fields
 * A4+0x80 and A4+0x82, then fall into the shared 0x41FE tail: latch A3 into
 * A4+0x1C, and if bit 13 of the flag word at A4+0x5E is set, add the signed
 * word at A4+0x44 to A4+0xB6 when that word is positive.
 *
 *   0041B2  move.w (A3)+,0x80(A4)
 *   0041B6  move.w (A3)+,0x82(A4)
 *   0041BA  bra.w  0x0041FE
 *   0041FE  move.l A3,0x1C(A4)
 *   004202  bftst  0x5E(A4){13:1}
 *   004208  beq.b  0x004214
 *   00420A  move.w 0x44(A4),D0
 *   00420E  ble.b  0x004214
 *   004210  add.w  D0,0xB6(A4)
 *   004214  rts
 *
 * Only A3 advances (two post-increment word reads) and the rts pops SP;
 * D0 changes only on the flagged path. */
#include "ea_auto.h"

int Ea_0041B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint16_t w;

    w = rd16(m, a3);                            /* 0x0041B2 move.w (A3)+ */
    a3 += 2u;
    wr16(m, a4 + 0x0080u, w);                   /*           0x80(A4)  */

    w = rd16(m, a3);                            /* 0x0041B6 move.w (A3)+ */
    a3 += 2u;
    wr16(m, a4 + 0x0082u, w);                   /*           0x82(A4)  */

    /* 0x0041BA bra.w 0x0041FE (shared tail) */
    r->a[3] = a3;
    wr32(m, a4 + 0x001Cu, a3);                  /* 0x0041FE move.l A3,0x1C(A4) */

    /* 0x004202 bftst 0x5E(A4){13:1}: bit 13 from the MSB of the addressed
     * byte = 0x0004 of the big-endian word at 0x5E. Flags only, no write. */
    if (rd16(m, a4 + 0x005Eu) & 0x0004u) {
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a4 + 0x0044u); /* 0x00420A */
        if ((int16_t)d0 > 0) {                  /* 0x00420E ble.b 0x004214 */
            w = (uint16_t)(rd16(m, a4 + 0x00B6u) + (uint16_t)d0);  /* 0x004210 */
            wr16(m, a4 + 0x00B6u, w);
        }
    }
    r->d[0] = d0;

    r->a[7] = sp + 4u;                          /* 0x004214 rts */
    return 0;
}
