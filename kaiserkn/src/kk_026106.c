/* ROM 0x026106: clear P2 special/command input state and reset buffer flags off A5. */
#include "kk_auto.h"

int Kk_026106(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0u;                                                  /* 0x026106 moveq #$0,d0 */
    wr32(m, a5 - 0x7EB4u, 0u);                                     /* 0x026108 move.l d0,-$7eb4(a5) */
    wr32(m, a5 - 0x7EB0u, 0u);                                     /* 0x02610C move.l d0,-$7eb0(a5) */
    wr32(m, a5 - 0x7EBCu, 0u);                                     /* 0x026110 move.l d0,-$7ebc(a5) */
    wr8(m, a5 + 0x40CEu, 0u);                                      /* 0x026114 move.b d0,$40ce(a5) */
    wr8(m, a5 + 0x40CBu, 0x80u);                                   /* 0x026118 move.b #$80,$40cb(a5) */
    wr8(m, a5 + 0x40D6u, 0u);                                      /* 0x02611E move.b d0,$40d6(a5) */
    wr8(m, a5 + 0x40D3u, 0x80u);                                   /* 0x026122 move.b #$80,$40d3(a5) */
    r->a[7] += 4u;                                                 /* 0x026128 rts */
    return 0;
}
