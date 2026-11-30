/* ROM 0x0CBA5A: store 0x298 into A4+0xD0 when the SIGNED word at A4+0x66 is
 * >= 0x620, else store 0x260 (bge is a signed branch: 0x9000 takes 0x260).
 *
 * Its only call sites, 0xCBA2E and 0xCBA32 inside 0xCBA0E, pass
 *   A4 = A5-0x842 = 0x4077BE  ->  +0x66 = 0x407824 (A5-0x7DC), +0xD0 = 0x40788E (A5-0x772)
 *   A4 = A5+0x9A  = 0x40809A  ->  +0x66 = 0x408100 (A5+0x100), +0xD0 = 0x40816A (A5+0x16A)
 * i.e. it reloads two size/scale words next to the 0x7FFF the state stores there
 * (0xCBA0E move.w #$7fff,-$772(a5) / $16a(a5)) once the stage counter at A5+0x1BAC
 * is in 0x700..0x898. Reads one word, writes one word; no register changes
 * except SP (the rts pops the caller's return address). */
#include "ea_auto.h"

int Ea_0CBA5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t v;

    v = rd16(m, a4 + 0x0066u);                  /* 0x0CBA5A cmpi.w #$620,$66(A4) */

    if ((int16_t)v >= 0x620) {                  /* 0x0CBA60 bge.b */
        wr16(m, a4 + 0x00D0u, 0x0298u);         /* 0x0CBA6A move.w #$298,$D0(A4) */
    } else {
        wr16(m, a4 + 0x00D0u, 0x0260u);         /* 0x0CBA62 move.w #$260,$D0(A4) */
    }

    r->a[7] = sp + 4u;                          /* the rts pops the caller's PC */
    return 0;
}
