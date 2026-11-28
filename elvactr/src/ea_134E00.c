/* ROM 0x134E00: two-player "button held at the end of a stage" latch - when
 * the P1 (A5-0x842) / P2 (A5+0x9A) state word is negative and its input byte
 * (A5-0x7F47 / A5-0x7F43) has 0xB0 held, clear the +0x362C flag and, if the
 * 0x80 bit is still set, raise the +0x362A confirm flag. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits, as MAME's 68000 core
 * does (the 0x134E00 capture shows the byte/word ops leaving D0's high half). */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

int Ea_134E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];

    /* 0x134E00 tst.w -$842(a5) ; bpl.w $134e2a */
    if ((int16_t)rd16(m, a5 - 0x0842u) < 0) {
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F47u); /* 0x134E08 move.b */
        d0 = wset(d0, (uint16_t)(d0 & 0x00B0u));        /* 0x134E0C andi.w #$b0 */
        if ((uint16_t)d0 != 0u) {                       /* 0x134E10 beq.w */
            wr16(m, a5 + 0x362Cu, 0u);                  /* 0x134E14 move.w #$0 */
            d0 = wset(d0, (uint16_t)(d0 & 0x0080u));    /* 0x134E1A andi.w #$80 */
            if ((uint16_t)d0 != 0u) {                   /* 0x134E1E beq.w */
                wr16(m, a5 + 0x362Au, 1u);              /* 0x134E22 move.w #$1 */
                goto done;                              /* 0x134E28 rts */
            }
        }
    }

    /* 0x134E2A tst.w $9a(a5) ; bpl.w $134e54 */
    if ((int16_t)rd16(m, a5 + 0x009Au) < 0) {
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F43u); /* 0x134E32 move.b */
        d0 = wset(d0, (uint16_t)(d0 & 0x00B0u));        /* 0x134E36 andi.w #$b0 */
        if ((uint16_t)d0 != 0u) {                       /* 0x134E3A beq.w */
            wr16(m, a5 + 0x362Cu, 0u);                  /* 0x134E3E move.w #$0 */
            d0 = wset(d0, (uint16_t)(d0 & 0x0080u));    /* 0x134E44 andi.w #$80 */
            if ((uint16_t)d0 != 0u) {                   /* 0x134E48 beq.w */
                wr16(m, a5 + 0x362Au, 1u);              /* 0x134E4C move.w #$1 */
                goto done;                              /* 0x134E52 rts */
            }
        }
    }

done:
    r->d[0] = d0;
    r->a[7] = sp + 4u;                                  /* 0x134E54 rts */
    return 0;
}
