/* ROM 0x01551A: run fighter state 5 (forward jump) via 0x01544E or land/recover via 0x0058B8. */
#include "kk_auto.h"

int Kk_01551A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x015526u) {                                        /* back from 0x01544E, which waits several frames */
        goto resume;
    }
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x01551A..0x015520 btst.b #$7,$0(a2) ; bne.b $15532 */
        push_long(m, r, 0x00015526u);                              /* 0x015522 jsr $1544e(pc) */
        if ((r->pc = 0x01544Eu, Kk_01544E(m, r)) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded inside the callee */
resume:
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x015526..0x015528 tst.w d0 ; bpl.w $153a4 */
            r->pc = 0x0153A4u;
            return 0;                                              /* 0x0153A4 dispatcher (stack untouched) */
        }
        wr16(m, a2 + 0x58u, 0x0005u);                              /* 0x01552C move.w #$5,$58(a2) */
    }
    return (r->pc = 0x0058B8u, Kk_0058B8(m, r));                                       /* 0x015532 jmp $58b8.w */
}
