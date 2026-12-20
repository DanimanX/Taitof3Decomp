/* ROM 0x02B1E0: CPU fighter AI action: pops its return address into A4, picks
 * a random action 0x33..0x35 (RNG & 3, retrying on 3) and starts it through
 * 0x02A96A, which yields one frame (jsr $A86); afterwards it would jmp (a4). */
#include "kk_auto.h"

int Kk_02B1E0(const f3mem_t *m, f3regs_t *r)
{
    int i;

    if (r->pc != 0x02B1E0u) return -1;
    r->a[4] = rd32(m, r->a[7]);                    /* 0x02B1E0 movem.l (a7)+, a4 */
    r->a[7] += 4u;

    for (i = 0; i < 100000; i++) {
        push_long(m, r, 0x02B1E8u);                /* 0x02B1E4 jsr $1ffa.w */
        if (Kk_001FFA(m, r)) return -1;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u)); /* 0x02B1E8 andi.w #3,d0 */
        if ((uint16_t)r->d[0] != 3u) break;        /* 0x02B1EC cmpi.w #3,d0 ; beq $2b1e4 */
    }
    if (i == 100000) return -1;

    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x33u)); /* 0x02B1F2 addi.w #$33,d0 */
    push_long(m, r, 0x02B1FCu);                    /* 0x02B1F6 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);                        /* yields at 0x000A86 */
    /* 0x02B1FC jmp (a4): after the yield (no capture reaches it yet) */
}
