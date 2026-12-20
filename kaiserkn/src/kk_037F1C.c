/* ROM 0x037F1C: pop return address into A4, roll Kk_001FFA until (D0.w & 3) != 3, add 0x33, and call Kk_02A96A (yields at 0x000A86). */
#include "kk_auto.h"

int Kk_037F1C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    /* 0x037F1C  movem.l (a7)+, a4 */
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    do {
        /* 0x037F20  jsr $1ffa.w */
        push_long(m, r, 0x00037F24u);
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        /* 0x037F24  andi.w #$3, d0 */
        d0w = (uint16_t)(r->d[0] & 0x0003u);
        r->d[0] = set_word(r->d[0], d0w);
        /* 0x037F28  cmpi.w #$3, d0 ; 0x037F2C  beq.b $37f20 */
    } while (d0w == 3u);

    /* 0x037F2E  addi.w #$33, d0 */
    d0w = (uint16_t)(d0w + 0x0033u);
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x037F32  jsr $2a96a.l */
    push_long(m, r, 0x00037F38u);
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);

    /* 0x037F38  jmp (a4) (no capture reaches it yet, not counted) */
}
