/* ROM 0x03F37C: pop 2-byte task-kill arg from stack and clear fighter match/round flags and timers (A5+0x31CC/0x33CC). */
#include "kk_auto.h"

int Kk_03F37C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x31CCu;                                    /* 0x03F386 lea.l $31cc(a5),a0 */
    uint32_t a1 = a5 + 0x33CCu;                                    /* 0x03F38A lea.l $33cc(a5),a1 */

    r->a[7] += 2u;                                                 /* 0x03F37C addq.l #$2,a7 (pops 0x0015 pushed before jsr $b56.w) */
    wr8(m, a5 + 0x139Au, 0u);                                      /* 0x03F37E sf.b $139a(a5) */
    wr8(m, a5 + 0x13A2u, 0u);                                      /* 0x03F382 sf.b $13a2(a5) */

    wr16(m, a0 + 0xE4u, 0u);                                       /* 0x03F38E clr.w $e4(a0) */
    wr16(m, a1 + 0xE4u, 0u);                                       /* 0x03F392 clr.w $e4(a1) */
    wr16(m, a0 + 0xEAu, 0u);                                       /* 0x03F396 clr.w $ea(a0) */
    wr16(m, a1 + 0xEAu, 0u);                                       /* 0x03F39A clr.w $ea(a1) */
    wr16(m, a0 + 0xECu, 0u);                                       /* 0x03F39E clr.w $ec(a0) */
    wr16(m, a1 + 0xECu, 0u);                                       /* 0x03F3A2 clr.w $ec(a1) */
    wr16(m, a5 - 0x1E96u, 0u);                                     /* 0x03F3A6 clr.w -$1e96(a5) */
    wr16(m, a5 - 0x1E90u, 0u);                                     /* 0x03F3AA clr.w -$1e90(a5) */

    r->a[0] = a0;
    r->a[1] = a1;
    return 0;                                                      /* 0x03F3AE rts (F3_EXIT=03F3AE stops before rts) */
}
