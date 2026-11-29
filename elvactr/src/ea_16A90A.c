/* ROM 0x16A90A: set the entity long at A4+0xF2 to the ROM address 0x372CA and
 * return. It is one of the family of ~30 one-liner stubs at 0x16A48C..0x16AA82
 * that all do `move.l #imm,$f2(a4) ; rts` (bytes 297c 000372ca 00f2 4e75) with a
 * different ROM pointer per stub (0x36D8A..0x373D6, one is 0); the object-entry
 * record at 0x16A906 holds this stub's address, a word 5 and 0x16A914 next.
 * No branches: the only effect is that dword, no register changes. */
#include "ea_auto.h"

int Ea_16A90A(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0xF2u, 0x000372CAu);      /* 0x16A90A move.l #$372ca,$f2(a4) */
    r->a[7] += 4u;                             /* 0x16A912 rts */
    return 0;
}
