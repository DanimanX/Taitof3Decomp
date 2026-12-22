/* ROM 0x06F34E: advance cursor/counter byte at (A0) and toggle/wrap against limit 0x1C or 0x0E via flag byte (A0+1). */
#include "kk_auto.h"

int Kk_06F34E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t v = (uint8_t)(rd8(m, a0) + 1u);        /* 0x06F34E addq.b #$1,(a0) */

    wr8(m, a0, v);
    if (rd8(m, a0 + 1u) == 0u) {                   /* 0x06F350..0x06F356 tst.b $1(a0) ; beq.b $6f358 ; bra.b $6f368 */
        if (v == 0x1Cu) {                          /* 0x06F358..0x06F35C cmpi.b #$1c,(a0) ; bne.b $6f374 */
            wr8(m, a0 + 1u, 0xFFu);                /* 0x06F35E move.b #$ff,$1(a0) */
            wr8(m, a0, 0u);                        /* 0x06F364 clr.b (a0) ; 0x06F366 bra.b $6f374 */
        }
    } else {
        if (v == 0x0Eu) {                          /* 0x06F368..0x06F36C cmpi.b #$e,(a0) ; bne.b $6f374 */
            wr8(m, a0 + 1u, 0u);                   /* 0x06F36E clr.b $1(a0) */
            wr8(m, a0, 0u);                        /* 0x06F372 clr.b (a0) */
        }
    }

    r->a[7] += 4u;                                 /* 0x06F374 rts */
    return 0;
}
