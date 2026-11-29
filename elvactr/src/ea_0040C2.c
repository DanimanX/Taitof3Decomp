/* ROM 0x0040C2: script-stream opcode — pop the next long from the stream at
 * (A3)+, run the staging reset at 0x4216 (it preserves D0), latch the fetched
 * long at A4+0x0C and continue in the shared 0x41FE tail.
 *
 *   0040C2  move.l  (A3)+,D0
 *   0040C4  bsr.w   $4216
 *   0040C8  move.l  D0,$0C(A4)
 *   0040CC  bra.w   $41FE           ; shared tail
 *   -- tail --
 *   0041FE  move.l  A3,$1C(A4)
 *   004202  bftst   $5E(A4){13:1}   ; bit 2 of the word at A4+0x5E
 *   004208  beq.b   $4214
 *   00420A  move.w  $44(A4),D0
 *   00420E  ble.b   $4214
 *   004210  add.w   D0,$B6(A4)
 *   004214  rts
 *
 * Only D0 and A3 change, plus the 0x0C/0x1C (and maybe 0xB6) slots and the
 * A5+0x87A staging block written by 0x4216. */
#include "ea_auto.h"

int Ea_0040C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4], d0;

    /* 0x0040C2: fetch the next long from the script stream; A3 advances. */
    d0 = rd32(m, a3);
    a3 += 4u;
    r->d[0] = d0;
    r->a[3] = a3;

    /* 0x0040C4: bsr.w 0x4216, returning to 0x40C8. 0x4216 saves and restores
     * D0/D1/D2/A0/A1, so D0 still holds the fetched long afterwards. */
    push_long(m, r, 0x0040C8u);
    Ea_004216(m, r);

    /* 0x0040C8: latch the fetched long in the object. */
    wr32(m, a4 + 0x000Cu, d0);

    /* 0x0040CC: bra.w 0x41FE — remember the advanced stream position. */
    wr32(m, a4 + 0x001Cu, a3);                          /* 0x0041FE */

    /* 0x004202..0x004210: per-frame accumulator when flag bit 13 is set. */
    if ((rd16(m, a4 + 0x005Eu) & 0x0004u) != 0u) {
        /* 0x00420A: the signed word at A4+0x44, then 0x00420E ble -> rts. */
        int16_t w = (int16_t)rd16(m, a4 + 0x0044u);
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)w;
        r->d[0] = d0;
        if (w > 0) {
            /* 0x004210: add.w D0,$B6(A4). */
            wr16(m, a4 + 0x00B6u,
                 (uint16_t)(rd16(m, a4 + 0x00B6u) + (uint16_t)w));
        }
    }

    r->a[7] = r->a[7] + 4u;                             /* 0x004214 rts */
    return 0;
}
