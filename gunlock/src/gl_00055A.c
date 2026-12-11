/* ROM 0x00055A: clear 32 words at (A1) and (A1 + 0x800) with D1.w, advancing A1 by 0x40. */
#include "gl_auto.h"

int Gl_00055A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = 0x001Fu;                          /* 0x00055A move.w #$1f,d2 */
    uint32_t a1 = r->a[1];

    do {
        wr16(m, a1 + 0x0800u, d1);                  /* 0x00055E move.w d1,$800(a1) */
        wr16(m, a1, d1);                            /* 0x000562 move.w d1,(a1)+ */
        a1 += 2u;
        d2 = (uint16_t)(d2 - 1u);                   /* 0x000564 dbra d2,$55e */
    } while (d2 != 0xFFFFu);

    r->d[2] = set_word(r->d[2], 0xFFFFu);
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x000568 rts */
    return 0;
}
