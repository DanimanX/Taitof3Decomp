/* ROM 0x0260C6: clear P1 special/command input state and reset buffer flags off A5. */
#include "kk_auto.h"

int Kk_0260C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0u;                                                  /* 0x0260C6 moveq #$0,d0 */
    wr32(m, a5 - 0x7ED4u, 0u);                                     /* 0x0260C8 move.l d0,-$7ed4(a5) */
    wr32(m, a5 - 0x7ED0u, 0u);                                     /* 0x0260CC move.l d0,-$7ed0(a5) */
    wr32(m, a5 - 0x7EDCu, 0u);                                     /* 0x0260D0 move.l d0,-$7edc(a5) */
    wr8(m, a5 + 0x40CAu, 0u);                                      /* 0x0260D4 move.b d0,$40ca(a5) */
    wr8(m, a5 + 0x40CFu, 0x80u);                                   /* 0x0260D8 move.b #$80,$40cf(a5) */
    wr8(m, a5 + 0x40D2u, 0u);                                      /* 0x0260DE move.b d0,$40d2(a5) */
    wr8(m, a5 + 0x40D7u, 0x80u);                                   /* 0x0260E2 move.b #$80,$40d7(a5) */
    r->a[7] += 4u;                                                 /* 0x0260E8 rts */
    return 0;
}
