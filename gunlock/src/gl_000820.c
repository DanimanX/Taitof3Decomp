/* ROM 0x000820: pop return address into A0, copy (D0.w + 1) longs from (A2)+ to (A1)+, and jump to (A0). */
#include "gl_auto.h"

int Gl_000820(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[7]);                 /* 0x000820 movea.l (a7)+,a0 */
    uint32_t a2 = r->a[2];
    uint32_t a1 = r->a[1];
    uint16_t d0 = (uint16_t)r->d[0];

    r->a[7] += 4u;
    r->a[0] = a0;

    /* 0x000822 bra.b $836 */
    do {
        wr32(m, a1, rd32(m, a2));                   /* 0x000836 move.l (a2)+,(a1)+ */
        a2 += 4u;
        a1 += 4u;
        d0 = (uint16_t)(d0 - 1u);                   /* 0x000838 dbra d0,$836 */
    } while (d0 != 0xFFFFu);

    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[2] = a2;
    r->a[1] = a1;
    r->pc = a0;                                     /* 0x00083C jmp (a0) */
    return 0;
}
