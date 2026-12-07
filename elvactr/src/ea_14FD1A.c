/* ROM 0x14FD1A: stage one object spawn for 0x00393C from the five stack words
 * at SP+4..SP+14: arg0/arg1 become the A5-0x60C6/-0x60C4 origin, arg2/arg3 the
 * words at A5+0x4DEE/0x4DEC and arg4 the long at A5+0x4DF0; the type/id field
 * is fixed to 0x0118. 0x00393C then pops the object and runs the type-0x17
 * initialiser (0x1641B0), which offsets the spawn by 0x0E/-0x0A in X and by
 * 8/0x0A in Y depending on the staged flags and arms 0x3A4A. D0-D2/A0 are
 * preserved across the call. */
#include "ea_auto.h"

int Ea_14FD1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], a0 = r->a[0];

    r->a[7] = sp - 16u;                                /* 0x14FD1A movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 16u, d0);
    wr32(m, sp - 12u, d1);
    wr32(m, sp - 8u, d2);
    wr32(m, sp - 4u, a0);

    r->d[0] = (d0 & 0xFFFF0000u) | rd16(m, sp + 4u);   /* 0x14FD1E move.w $14(a7),d0 */
    r->d[1] = (d1 & 0xFFFF0000u) | rd16(m, sp + 6u);   /* 0x14FD22 move.w $16(a7),d1 */
    wr16(m, a5 + 0x4DEEu, rd16(m, sp + 8u));           /* 0x14FD26 move.w $18(a7),$4dee(a5) */
    wr16(m, a5 + 0x4DECu, rd16(m, sp + 10u));          /* 0x14FD2C move.w $1a(a7),$4dec(a5) */
    wr32(m, a5 + 0x4DF0u, rd32(m, sp + 12u));          /* 0x14FD32 move.l $1c(a7),$4df0(a5) */
    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);          /* 0x14FD38 */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);          /* 0x14FD3C */
    wr16(m, a5 - 0x60C2u, 0x0118u);                    /* 0x14FD40 */

    push_long(m, r, 0x14FD4Cu);                        /* 0x14FD46 jsr $393c.l */
    if (Ea_00393C(m, r) < 0)                           /* runs the 0x1641B0 initialiser */
        return -1;

    /* 0x14FD4C movem.l (a7)+,d0-d2/a0 */
    r->d[0] = rd32(m, sp - 16u);
    r->d[1] = rd32(m, sp - 12u);
    r->d[2] = rd32(m, sp - 8u);
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                                 /* 0x14FD50 rts */
    return 0;
}
