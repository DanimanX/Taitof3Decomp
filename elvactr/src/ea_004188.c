/* ROM 0x004188: script step handler for the object state at A4. It reads two
 * words from the script cursor A3 and adds them to the position deltas at
 * A4+0x46 / A4+0x4A (only the second word drives X when A4+0xAC is set), reads
 * a third word, then falls through the shared epilogue at 0x41FE: the cursor
 * is stored to A4+0x1C and, when bitfield $5e(a4){13:1} is set and the signed
 * delay at A4+0x44 is positive, that delay is added to A4+0xB6. Only the low
 * words of D0/D1, A3 and those Work RAM fields change. */
#include "ea_auto.h"

int Ea_004188(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t w;

    w = rd16(m, a3);                                   /* 0x004188 move.w (a3)+,d0 */
    a3 += 2u;
    d0 = (d0 & 0xFFFF0000u) | w;

    w = rd16(m, a3);                                   /* 0x00418A move.w (a3)+,d1 */
    a3 += 2u;
    d1 = (d1 & 0xFFFF0000u) | w;

    if (rd16(m, a4 + 0x00ACu) != 0u)                   /* 0x00418C tst.w $ac(a4) ; beq */
        d0 = (d0 & 0xFFFF0000u) | (d1 & 0x0000FFFFu);  /* 0x004192 move.w d1,d0 */

    w = (uint16_t)((uint16_t)rd16(m, a4 + 0x0046u) + (uint16_t)d0);
    wr16(m, a4 + 0x0046u, w);                          /* 0x004194 add.w d0,$46(a4) */

    w = rd16(m, a3);                                   /* 0x004198 move.w (a3)+,d0 */
    a3 += 2u;
    d0 = (d0 & 0xFFFF0000u) | w;

    w = (uint16_t)((uint16_t)rd16(m, a4 + 0x004Au) + (uint16_t)d0);
    wr16(m, a4 + 0x004Au, w);                          /* 0x00419A add.w d0,$4a(a4) */

    /* 0x00419E bra.w $41fe */
    wr32(m, a4 + 0x001Cu, a3);                         /* 0x0041FE move.l a3,$1c(a4) */

    /* 0x004202 bftst $5e(a4){13:1} -> bit 31-13 of that long = bit 2 of byte 0 */
    if (rd8(m, a4 + 0x005Eu) & 0x04u) {
        w = rd16(m, a4 + 0x0044u);                     /* 0x00420A move.w $44(a4),d0 */
        d0 = (d0 & 0xFFFF0000u) | w;
        if ((int16_t)w > 0)                            /* 0x00420E ble.s $4214 */
            wr16(m, a4 + 0x00B6u,
                 (uint16_t)((uint16_t)rd16(m, a4 + 0x00B6u) + w));  /* 0x004210 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[3] = a3;
    r->a[7] = r->a[7] + 4u;                            /* 0x004214 rts */
    return 0;
}
