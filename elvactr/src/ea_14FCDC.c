/* ROM 0x14FCDC: stage an object spawn record from the caller's stack arguments
 * and create it: the words at SP+4/+6 become the x/y at A5-0x60C6/-0x60C4, the
 * words at SP+8/+10/+12 the three fields at A5+0x4DC2/+0x4DC0/+0x4DBE, the long
 * at SP+14 the pointer at A5+0x4DC4, and the type word 0x13E closes the record;
 * Ea_00393C then builds the object from it. Every register is restored. */
#include "ea_auto.h"

int Ea_14FCDC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t entry_sp = r->a[7];
    uint32_t d0, d1;

    /* 0x14FCDC movem.l d0-d2/a0,-(a7) */
    r->a[7] = entry_sp - 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);

    d0 = set_word(r->d[0], rd16(m, entry_sp + 4u));   /* 0x14FCE0 move.w $14(a7),d0 */
    d1 = set_word(r->d[1], rd16(m, entry_sp + 6u));   /* 0x14FCE4 move.w $16(a7),d1 */
    wr16(m, a5 + 0x4DC2u, rd16(m, entry_sp + 8u));    /* 0x14FCE8 */
    wr16(m, a5 + 0x4DC0u, rd16(m, entry_sp + 10u));   /* 0x14FCEE */
    wr16(m, a5 + 0x4DBEu, rd16(m, entry_sp + 12u));   /* 0x14FCF4 */
    wr32(m, a5 + 0x4DC4u, rd32(m, entry_sp + 14u));   /* 0x14FCFA move.l $1e(a7) */

    wr16(m, a5 - 0x60C6u, (uint16_t)d0);              /* 0x14FD00 */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);              /* 0x14FD04 */
    wr16(m, a5 - 0x60C2u, 0x013Eu);                   /* 0x14FD08 */

    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x14FD14u);                       /* 0x14FD0E jsr $393c.l */
    if (Ea_00393C(m, r) != 0) return -1;

    /* 0x14FD14 movem.l (a7)+,d0-d2/a0 */
    r->d[0] = rd32(m, entry_sp - 16u + 0u);
    r->d[1] = rd32(m, entry_sp - 16u + 4u);
    r->d[2] = rd32(m, entry_sp - 16u + 8u);
    r->a[0] = rd32(m, entry_sp - 16u + 12u);
    r->a[7] = entry_sp + 4u;                          /* 0x14FD18 rts */
    return 0;
}
