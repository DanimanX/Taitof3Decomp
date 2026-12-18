/* ROM 0x0260EA: reset camera/scroll offsets (A5-0x7ECC/-0x7EC4/-0x7EC0) and set scale defaults (A5+0x40CC/+0x40D4 = 0x80). */
#include "kk_auto.h"

int Kk_0260EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0u;                                  /* 0x0260EA moveq #$0, d0 */
    wr32(m, a5 - 0x7EC4u, 0u);                     /* 0x0260EC move.l d0, -$7ec4(a5) */
    wr32(m, a5 - 0x7EC0u, 0u);                     /* 0x0260F0 move.l d0, -$7ec0(a5) */
    wr32(m, a5 - 0x7ECCu, 0u);                     /* 0x0260F4 move.l d0, -$7ecc(a5) */
    wr16(m, a5 + 0x40CCu, 0x0080u);                /* 0x0260F8 move.w #$80, $40cc(a5) */
    wr16(m, a5 + 0x40D4u, 0x0080u);                /* 0x0260FE move.w #$80, $40d4(a5) */
    r->a[7] += 4u;                                 /* 0x026104 rts */
    return 0;
}
