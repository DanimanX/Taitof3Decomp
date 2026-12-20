/* ROM 0x02C400: pop return address into A4, pick random action ID 0x3C..0x3E using RNG (0x001FFA), call Kk_02A96A (which yields via jsr $A86). */
#include "kk_auto.h"

int Kk_02C400(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    r->a[4] = rd32(m, r->a[7]);                                      /* 0x02C400 movem.l (a7)+,a4 */
    r->a[7] += 4u;

    for (;;) {
        push_long(m, r, 0x0002C408u);                                /* 0x02C404 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) return -1;
        d0w = (uint16_t)(r->d[0] & 0x0003u);                         /* 0x02C408 andi.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0x0003u) {                                        /* 0x02C40C cmpi.w #$3,d0 ; 0x02C410 beq.b $2c404 */
            break;
        }
    }

    d0w = (uint16_t)(d0w + 0x003Cu);                                 /* 0x02C412 addi.w #$3c,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x0002C41Cu);                                    /* 0x02C416 jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);
}
