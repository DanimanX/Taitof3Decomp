/* ROM 0x15AF06: per-frame script stepper — count down the word at A4+0xD8;
 * when it reaches zero, advance the script pointer at A4+0xDA by one 0xC-byte
 * entry and either reload the delay from the entry's +2 word or, for a
 * negative opcode, hand over to 0x15AF5A (restart the pointer at 0x15AF7A). */
#include "ea_auto.h"

int Ea_15AF06(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t c;

    c = (uint16_t)(rd16(m, a4 + 0xD8u) - 1u);       /* 0x15AF06 subi.w #1,$d8(a4) */
    wr16(m, a4 + 0xD8u, c);
    if (c != 0u) {                                  /* 0x15AF0C bne $15af28 */
        r->a[7] += 4u;                              /* 0x15AF28 rts */
        return 0;
    }

    /* 0x15AF10 addi.l #$c,$da(a4) ; 0x15AF18 movea.l $da(a4),a0 */
    wr32(m, a4 + 0xDAu, rd32(m, a4 + 0xDAu) + 0x0Cu);
    a0 = rd32(m, a4 + 0xDAu);
    r->a[0] = a0;

    if ((int16_t)rd16(m, a0) < 0) {                 /* 0x15AF1C tst.w (a0)/bmi */
        push_long(m, r, 0x15AF2Eu);                 /* 0x15AF2A bsr $15af5a */
        Ea_15AF5A(m, r);
        r->a[7] += 4u;                              /* 0x15AF2E rts */
        return 0;
    }

    wr16(m, a4 + 0xD8u, rd16(m, a0 + 2u));          /* 0x15AF22 move.w $2(a0),$d8(a4) */
    r->a[7] += 4u;                                  /* 0x15AF28 rts */
    return 0;
}
