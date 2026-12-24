/* ROM 0x02ECB8: pop return address into A4, roll Kk_001FFA mod 2 + 0x3E, and call 0x02A9E0 (yields at 0x000A86 via 0x02A8A2). */
#include "kk_auto.h"

int Kk_02ECB8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    if (r->pc == 0x02ECCEu) {                                      /* back from 0x02A9E0, a frame later */
        r->pc = r->a[4];                                           /* 0x02ECCE jmp (a4) */
        return 0;
    }

    r->a[4] = rd32(m, r->a[7]);                                    /* 0x02ECB8 movem.l (a7)+, a4 */
    r->a[7] += 4u;

    push_long(m, r, 0x0002ECC0u);                                  /* 0x02ECBC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    d0w = (uint16_t)((r->d[0] & 0x0001u) + 0x003Eu);               /* 0x02ECC0..0x02ECC4 andi.w #$1, d0 ; addi.w #$3e, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    push_long(m, r, 0x0002ECCEu);                                  /* 0x02ECC8 jsr $2a9e0.l */
    return (r->pc = 0x02A9E0u, Kk_02A9E0(m, r));                                    /* yields at 0x000A86 */
}
