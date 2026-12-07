/* ROM 0x142B32: decrement A1+0x0C, increment A1+0x0A if it was <=0, then call 0x142B44 */
#include "ea_auto.h"

static int ea_142b32_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t v = rd16(m, a1 + 12);
    wr16(m, a1 + 12, v - 1);                          /* 0x142B32 subq.w #$1, $c(a1) */
    if ((int16_t)(v - 1) > 0) {                        /* 0x142B36 bgt.w $142b42 */
        /* branch taken: fall through to rts */
    } else {
        uint16_t v2 = rd16(m, a1 + 10);
        wr16(m, a1 + 10, v2 + 1);                      /* 0x142B3A addq.w #$1, $a(a1) */
        push_long(m, r, 0x142B42);                     /* 0x142B3E bsr.w $142b44 */
        Ea_142B44(m, r);
    }
    return 0;                                          /* 0x142B42 rts */
}

/* 0x142B32 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_142B32(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_142b32_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
