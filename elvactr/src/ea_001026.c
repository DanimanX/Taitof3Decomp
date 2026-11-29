/* ROM 0x001026: autovector 25 (level-1 interrupt) request handshake. When the
 * "IRQ1 pending" byte at A5-0x7EB8 (0x400148) is set, acknowledge it: raise the
 * A5-0x7EB7 (0x400149) flag, clear the request and rte. When it is clear the
 * handler has nothing to do and falls into the scheduler at 0x0017D8 (it never
 * returns through this rte).
 *
 *   001026  tst.b -$7eb8(a5)
 *   00102A  beq.w $1038          -> jmp $17d8 (scheduler)
 *   00102E  st.b -$7eb7(a5)      (0xFF)
 *   001032  sf.b -$7eb8(a5)      (0x00)
 *   001036  rte
 *
 * No general register changes; only those two bytes. */
#include "ea_auto.h"

int Ea_001026(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7EB8u) == 0u) {              /* 0x001026 tst.b ; 0x00102A beq */
        /* 0x001038 jmp $17d8: the kernel scheduler takes over with the
         * exception frame still on the stack; the capture stops there. */
        return 0;
    }

    wr8(m, a5 - 0x7EB7u, 0xFFu);                   /* 0x00102E st.b */
    wr8(m, a5 - 0x7EB8u, 0x00u);                   /* 0x001032 sf.b */
    r->a[7] += 8u;                                 /* 0x001036 rte pops the format-0 frame */
    return 0;
}
