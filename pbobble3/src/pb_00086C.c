/* ROM 0x00086C: copy NUL-terminated byte string at A3 as 16-bit words to A4, clearing D5 and returning via jmp (A6). */
#include "pb_auto.h"

int Pb_00086C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d5 = 0u;

    for (;;) {
        uint8_t ch;

        d5 = 0u;                                    /* 0x00086C clr.l d5 */
        ch = rd8(m, a3);                            /* 0x00086E move.b (a3)+, d5 */
        a3 += 1u;
        d5 = ch;
        if (ch == 0u) {                             /* 0x000870 beq.w $878 */
            break;
        }
        wr16(m, a4, (uint16_t)d5);                  /* 0x000874 move.w d5, (a4)+ */
        a4 += 2u;
    }                                               /* 0x000876 bra.b $86c */

    r->d[5] = d5;
    r->a[3] = a3;
    r->a[4] = a4;
    r->pc = r->a[6];                                /* 0x000878 jmp (a6) */
    return 0;
}
