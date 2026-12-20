/* ROM 0x004EE0: clear six state flags relative to A5, push task ID 0x000C, and call Kk_000B56 (continues at 0x004F00 or yields at 0x000A86). */
#include "kk_auto.h"

int Kk_004EE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (r->pc != 0x004EE0u) {
        return -1;
    }

    wr8(m, a5 + 0x139Bu, 0u);                                      /* 0x004EE0 sf.b $139b(a5) */
    wr8(m, a5 + 0x139Cu, 0u);                                      /* 0x004EE4 sf.b $139c(a5) */
    wr8(m, a5 + 0x139Eu, 0u);                                      /* 0x004EE8 sf.b $139e(a5) */
    wr8(m, a5 + 0x13A0u, 0u);                                      /* 0x004EEC sf.b $13a0(a5) */
    wr8(m, a5 + 0x45B0u, 0u);                                      /* 0x004EF0 sf.b $45b0(a5) */
    wr8(m, a5 + 0x45B2u, 0u);                                      /* 0x004EF4 sf.b $45b2(a5) */
    push_word(m, r, 0x000Cu);                                      /* 0x004EF8 move.w #$c, -(a7) */
    push_long(m, r, 0x00004F00u);                                  /* 0x004EFC jsr $b56.w */
    if (Kk_000B56(m, r) < 0) {
        r->pc = 0x00000A86u;                                       /* 0x000B94 bra.w $a86 (yield) */
        return 0;
    }
    r->pc = 0x00004F00u;                                           /* 0x004F00 next segment */
    return 0;
}
