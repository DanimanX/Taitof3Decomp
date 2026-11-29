/* ROM 0x0009F4: per-frame idle/repeat timer for one key row: while bit D2 of
 * D1 is clear and the A5-0x7F33 busy byte is 0 it bumps the byte at (A0) and
 * gives up through the fatal path at 0x000A2E once it passes 0x1E; otherwise
 * it clears that byte. No register survives changed. */
#include "ea_auto.h"

int Ea_0009F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint8_t v;

    /* 0x0009F4 btst.l d2,d1 ; 0x0009F6 bne 0x000A08
     * 0x0009F8 tst.b -$7f33(a5) ; 0x0009FC bne 0x000A08 */
    if ((r->d[1] & (1u << (r->d[2] & 31u))) != 0u ||
        rd8(m, a5 - 0x7F33u) != 0u) {
        wr8(m, a0, 0u);                            /* 0x000A08 clr.b (a0) */
        r->a[7] += 4u;                             /* 0x000A0A rts */
        return 0;
    }

    v = (uint8_t)(rd8(m, a0) + 1u);                /* 0x0009FE addq.b #1,(a0) */
    wr8(m, a0, v);

    /* 0x000A00 cmpi.b #$1e,(a0) ; 0x000A04 bhi 0x000A2E (unsigned) */
    if (v > 0x1Eu) {
        /* 0x000A2E move.b #$2,-(a7) ; 0x000A32 jsr $640 (sound packet) */
        r->a[7] -= 2u;
        wr8(m, r->a[7], 0x02u);
        push_long(m, r, 0x0000A038u);
        Ea_000640(m, r);
        r->a[7] += 2u;                             /* 0x000A38 addq.l #2,a7 */
        r->a[0] = 0x0000A052u;                     /* 0x000A3A lea $a52(pc),a0 */
        Ea_010108(m, r);                           /* 0x000A3E jmp $10108: never returns */
        return 0;
    }

    r->a[7] += 4u;                                 /* 0x000A06 rts */
    return 0;
}
