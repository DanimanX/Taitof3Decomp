/* ROM 0x037EFA: pop return address into A4, roll Kk_001FFA until (D0.w & 7) < 5, add 0x2E, and call Kk_02A96A (yields at 0x000A86). */
#include "kk_auto.h"

int Kk_037EFA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    /* 0x037EFA  movem.l (a7)+, a4 */
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    do {
        /* 0x037EFE  jsr $1ffa.w */
        push_long(m, r, 0x00037F02u);
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        /* 0x037F02  andi.w #$7, d0 */
        d0w = (uint16_t)(r->d[0] & 0x0007u);
        r->d[0] = set_word(r->d[0], d0w);
        /* 0x037F06  cmpi.w #$5, d0 ; 0x037F0A  bge.b $37efe */
    } while ((int16_t)d0w >= 5);

    /* 0x037F0C  addi.w #$2e, d0 */
    d0w = (uint16_t)(d0w + 0x002Eu);
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x037F10  jsr $2a96a.l */
    push_long(m, r, 0x00037F16u);
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);

    /* 0x037F16  jmp (a4) (no capture reaches it yet, not counted) */
}
