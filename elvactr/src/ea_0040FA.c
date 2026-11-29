/* ROM 0x0040FA: follow the object's script link (A3 = long at (A3)) and run the
 * 0x41FE action it tail-branches to: store the new pointer at A4+0x1C and, when
 * bit 13 of the bit field at A4+0x5E is set, add the signed word at A4+0x44 to
 * the word at A4+0xB6. */
#include "ea_auto.h"

int Ea_0040FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    int16_t d0w;

    /* 0x0040FA movea.l (a3),a3 ; 0x0040FC bra.w $41FE */
    a3 = rd32(m, a3);
    r->a[3] = a3;

    /* 0x0041FE move.l a3,$1c(a4) */
    wr32(m, a4 + 0x001Cu, a3);

    /* 0x004202 bftst $5e(a4){13:1} ; 0x004208 beq $4214
     * bit 13 counted from the MSB of the field = bit 2 of the byte at A4+0x5F */
    if (rd8(m, a4 + 0x005Fu) & 0x04u) {
        /* 0x00420A move.w $44(a4),d0 ; 0x00420E ble $4214 */
        d0w = (int16_t)rd16(m, a4 + 0x0044u);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)(uint16_t)d0w;
        if (d0w > 0) {
            /* 0x004210 add.w d0,$b6(a4) */
            wr16(m, a4 + 0x00B6u,
                 (uint16_t)(rd16(m, a4 + 0x00B6u) + (uint16_t)d0w));
        }
    }

    /* 0x004214 rts */
    r->a[7] = sp + 4u;
    return 0;
}
