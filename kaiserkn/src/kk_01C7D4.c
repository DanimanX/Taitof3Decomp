/* ROM 0x01C7D4: clear A2+0x54, face opponent via Kk_0076F0, tick animation via Kk_0066DE until A2+0x5E is non-zero, clear A2+0x5E, and branch to 0x01B8B8. */
#include "kk_auto.h"

int Kk_01C7D4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01C7E6u: goto L_01C7E6;
    default: goto L_01C7D4;
    }
L_01C7D4:
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01C7D4 clr.w $54(a2) */
    push_long(m, r, 0x01C7DCu);                                        /* 0x01C7D8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_01C7DC:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01C7E8;                      /* 0x01C7DC..0x01C7E0 tst.w $5e(a2) ; bne.b $1c7e8 */
    push_long(m, r, 0x01C7E6u);                                        /* 0x01C7E2 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01C7E6:
    goto L_01C7DC;                                                     /* 0x01C7E6 bra.b $1c7dc */
L_01C7E8:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01C7E8..0x01C7EC clr.w $5e(a2) ; bra.w $1b8b8 */
    r->pc = 0x01B8B8u; return 0;
}
