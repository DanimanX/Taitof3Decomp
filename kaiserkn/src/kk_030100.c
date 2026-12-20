/* ROM 0x030100: pop return address into A4, pick action 7 if A2+0x2C projectile has bit 7 at +1 else random 0x2E..0x32 via Kk_001FFA, and tail-call Kk_02A96A (yields via 0x02A8A2 -> 0x000A86). */
#include "kk_auto.h"

int Kk_030100(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->a[4] = rd32(m, r->a[7]);                                    /* 0x030100 movem.l (a7)+, a4 */
    r->a[7] += 4u;

    if ((rd8(m, rd32(m, a2 + 0x2Cu) + 1u) & 0x80u) != 0u) {        /* 0x030104..0x03010C tst.b ([$2c, a2], $1) ; bmi.b $30128 */
        r->d[0] = 7u;                                              /* 0x030128 moveq #$7, d0 */
        push_long(m, r, 0x00030130u);                              /* 0x03012A jsr $2a96a.l */
        r->pc = 0x02A96Au;
        return Kk_02A96A(m, r);
    }

    do {
        push_long(m, r, 0x00030112u);                              /* 0x03010E jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) {
            return -1;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));     /* 0x030112 andi.w #$7, d0 */
    } while ((int16_t)(uint16_t)r->d[0] >= 5);                     /* 0x030116..0x03011A cmpi.w #$5, d0 ; bge.b $3010e */

    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x002Eu));    /* 0x03011C addi.w #$2e, d0 */
    push_long(m, r, 0x00030126u);                                  /* 0x030120 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);
}
