/* ROM 0x06EF2E: boss state dispatcher via $64(a4). */
#include "gl_auto.h"

int Gl_06EF2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t idx;

    wr32(m, a4 + 0x0004u, 0x0006EF3Au);                /* 0x06EF2E move.l #$6ef3a, $4(a4) */
    wr8(m, a4 + 0x0070u, 0u);                          /* 0x06EF36 sf.b $70(a4) */
    idx = rd16(m, a4 + 0x0064u);                       /* 0x06EF3A move.w $64(a4), d0 */
    r->d[0] = set_word(r->d[0], idx);
    switch (idx) {                                     /* 0x06EF3E jmp ([$6ef44,pc,d0.w*4]) */
    case 5u:
        return Gl_06EFD2(m, r);
    case 6u:
        return Gl_0705A4(m, r);                        /* 0x06EFF0 bra.w $705a4 */
    case 9u:
        return Gl_06EFFC(m, r);
    default:
        /* 0x06EF3E (other cases: no capture reaches them yet, not counted) */
        return -1;
    }
}
