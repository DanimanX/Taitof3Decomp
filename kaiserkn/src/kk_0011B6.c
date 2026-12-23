/* ROM 0x0011B6: sum 16-bit words of ROM 0x000000..0x1FFF8D, store checksum at 0x408104, and return if zero. */
#include "kk_auto.h"

int Kk_0011B6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = 0u;                                             /* 0x0011B8 clr.w d0 */
    uint32_t a0 = 0u;                                              /* 0x0011BA lea.l $0.w,a0 */

    r->d[7] = set_word(r->d[7], 0u);                               /* 0x0011B6 clr.w d7 */
    do {
        d0w = (uint16_t)(d0w + rd16(m, a0));                       /* 0x0011BE add.w (a0)+,d0 */
        a0 += 2u;
        /* 0x0011C0 move.w d7,$4a0000.l (watchdog poke, unmapped in harness) */
    } while (a0 < 0x001FFF8Eu);                                    /* 0x0011C6..0x0011CC cmpa.l #$1fff8e,a0 ; bcs.b $11be */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    wr16(m, 0x00408104u, d0w);                                     /* 0x0011CE move.w d0,$408104.l */
    /* 0x0011D4..0x0011D8 nop ; nop ; nop */
    if (d0w != 0u) {                                               /* 0x0011DA bne.w $12b8 */
        /* 0x0012B8 (not counted: impossible, the checksum of this ROM is right (the error screen is endless)) */
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x0011DE rts */
    return 0;
}
