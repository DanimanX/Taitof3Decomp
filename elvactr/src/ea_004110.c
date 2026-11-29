/* ROM 0x004110: script opcode -- move a word from the A3 script pointer to
 * A4+0x96, consume the following script word, then run the shared epilogue at
 * 0x41FE: store A3 at A4+0x1C and, when bit 13 of the word at A4+0x5E is set
 * and A4+0x44 is positive, add that word to the word at A4+0xB6.
 *
 *   004110  move.w (A3)+,A4+0x96
 *   004114  tst.w  (A3)+              (only advances A3; flags unused)
 *   004116  bra.w  0x41FE
 *   0041FE  move.l A3,A4+0x1C
 *   004202  bftst  A4+0x5E{13:1}      (bit 13 from the word MSB = mask 0x0004)
 *   004208  beq.b  0x4214 (rts)
 *   00420A  move.w A4+0x44,D0
 *   00420E  ble.b  0x4214 (rts)
 *   004210  add.w  D0,A4+0xB6
 *   004214  rts
 *
 * No other register is touched; A3 advances by 4. */
#include "ea_auto.h"

int Ea_004110(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint16_t v;

    v = rd16(m, a3);                               /* 0x004110 move.w (a3)+,$96(a4) */
    wr16(m, a4 + 0x0096u, v);
    a3 += 2u;

    a3 += 2u;                                      /* 0x004114 tst.w (a3)+ -- no effect */
    r->a[3] = a3;

    wr32(m, a4 + 0x001Cu, a3);                     /* 0x0041FE move.l a3,$1c(a4) */

    if ((rd16(m, a4 + 0x005Eu) & 0x0004u) != 0u) { /* 0x004202 bftst $5e(a4){13:1} */
        int16_t d0 = (int16_t)rd16(m, a4 + 0x0044u); /* 0x00420A move.w $44(a4),d0 */

        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
        if (d0 > 0) {                              /* 0x00420E ble -> rts */
            wr16(m, a4 + 0x00B6u,
                 (uint16_t)(rd16(m, a4 + 0x00B6u) + (uint16_t)d0)); /* 0x004210 */
        }
    }

    r->a[7] = r->a[7] + 4u;                        /* 0x004214 rts pops the caller's PC */
    return 0;
}
