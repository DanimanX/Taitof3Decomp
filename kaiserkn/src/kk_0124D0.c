/* ROM 0x0124D0: fighter move code reached through the jump table at 0x012392: 0x0124D0. */
#include "kk_auto.h"

int Kk_0124D0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (r->pc == 0x0124DCu) goto L_0124DC;                           /* back from the call, which yielded */
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_0124E8;                     /* 0x0124D0..0x0124D6 btst.b #$7, $0(a2) ; bne.b $124e8 */
    push_long(m, r, 0x0124DCu);                                        /* 0x0124D8 jsr $1243c(pc) */
    if (Kk_01243C(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                             /* yielded inside the callee: the task goes on there */
L_0124DC:
    if ((int16_t)(uint16_t)r->d[0] >= 0) { r->pc = 0x012384u; return 0; } /* 0x0124DC..0x0124DE tst.w d0 ; bpl.w $12384 */
    wr16(m, a2 + 0x58u, 0x0004u);                                      /* 0x0124E2 move.w #$4, $58(a2) */
L_0124E8:
    r->pc = 0x0058A2u; return 0;                                       /* 0x0124E8 jmp $58a2.w */
}
