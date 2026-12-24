/* ROM 0x027494: task segment: trigger sound command 0x020B via 0x096ED4, initialize
 * A5+0x40E2..0x40EA, yield 1 frame at 0x000A86, then set A5+0x40ED and exit via 0x000CFE. */
#include "kk_auto.h"

int Kk_027494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (r->pc == 0x0274C6u) {
        goto L_0274C6;
    }

    push_word(m, r, 0x020Bu);                                       /* 0x027494 move.w #$20b, -(a7) */
    push_long(m, r, 0x0002749Eu);                                   /* 0x027498 jsr $96ed4.l */
    if (Kk_096ED4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                  /* 0x02749E addq.l #$2, a7 */
    wr16(m, a5 + 0x40E4u, 0x5002u);                                 /* 0x0274A0 move.w #$5002, $40e4(a5) */
    wr16(m, a5 + 0x40E6u, 0x5005u);                                 /* 0x0274A6 move.w #$5005, $40e6(a5) */
    wr16(m, a5 + 0x40E8u, 0x5008u);                                 /* 0x0274AC move.w #$5008, $40e8(a5) */
    wr16(m, a5 + 0x40EAu, 0x5006u);                                 /* 0x0274B2 move.w #$5006, $40ea(a5) */
    wr16(m, a5 + 0x40E2u, 0x0000u);                                 /* 0x0274B8 move.w #$0, $40e2(a5) */
    push_word(m, r, 1u);                                            /* 0x0274BE move.w #$1, -(a7) */
    push_long(m, r, 0x000274C6u);                                   /* 0x0274C2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0274C6:
    r->a[7] += 2u;                                                  /* 0x0274C6 addq.l #$2, a7 */
    wr8(m, a5 + 0x40EDu, 0xFFu);                                    /* 0x0274C8 st.b $40ed(a5) */
    push_long(m, r, 0x000274D0u);                                   /* 0x0274CC jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
