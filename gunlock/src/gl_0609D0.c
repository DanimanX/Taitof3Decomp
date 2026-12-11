/* ROM 0x0609D0: initialize eight 0x20-byte part structures at A4+0x160. */
#include "gl_auto.h"

int Gl_0609D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4] + 0x160u;                      /* 0x0609D0 lea.l $160(a4), a2 */
    uint16_t d7 = 7u;                                    /* 0x0609D4 moveq #$7, d7 */
    uint16_t d6 = 0u;                                    /* 0x0609D6 moveq #$0, d6 */

    r->d[4] = 0u;                                        /* 0x0609D8 moveq #$0, d4 */
    r->d[5] = 0x00000018u;                               /* 0x0609DA..0x0609DC moveq #0, d5 ; move.w #$18, d5 */
    r->d[0] = 0u;                                        /* 0x0609F6 moveq #$0, d0 */
    r->a[0] = 0x000615F0u;                               /* 0x060A0E lea.l $615f0(pc), a0 */

    for (;;) {
        wr16(m, a2 + 0x00u, d6);                         /* 0x0609E0 move.w d6, (a2) */
        wr16(m, a2 + 0x14u, 0x0018u);                    /* 0x0609E2 move.w d5, $14(a2) */
        wr16(m, a2 + 0x16u, 0x0018u);                    /* 0x0609E6 move.w d5, $16(a2) */
        wr16(m, a2 + 0x18u, 0x0018u);                    /* 0x0609EA move.w d5, $18(a2) */
        wr16(m, a2 + 0x1Au, 0x0018u);                    /* 0x0609EE move.w d5, $1a(a2) */
        wr16(m, a2 + 0x0Au, 0u);                         /* 0x0609F2 clr.w $a(a2) */
        wr16(m, a2 + 0x02u, 0u);                         /* 0x0609F8 move.w d0, $2(a2) */
        wr16(m, a2 + 0x1Cu, 0u);                         /* 0x0609FC move.w d0, $1c(a2) */
        wr32(m, a2 + 0x10u, 0u);                         /* 0x060A00 move.l d0, $10(a2) */
        wr16(m, a2 + 0x0Eu, 0u);                         /* 0x060A04 move.w d0, $e(a2) */
        wr16(m, a2 + 0x0Cu, 7u);                         /* 0x060A08 move.w #7, $c(a2) */
        wr32(m, a2 + 0x04u, 0x000615F0u);                /* 0x060A12 move.l a0, $4(a2) */
        wr32(m, a2 + 0x08u, 0u);                         /* 0x060A16 move.l d0, $8(a2) */
        wr16(m, a2 + 0x1Eu, 0xFFFFu);                    /* 0x060A1A move.w #$ffff, $1e(a2) */
        d6 = (uint16_t)(d6 + 1u);                        /* 0x060A20 addq.w #1, d6 */
        a2 += 0x20u;                                     /* 0x060A22 adda.l #$20, a2 */
        if (d7-- == 0u)                                  /* 0x060A28 dbra d7, $609e0 */
            break;
    }

    r->d[6] = (uint32_t)d6;
    r->d[7] = 0x0000FFFFu;
    r->a[2] = a2;
    r->a[7] += 4u;                                       /* 0x060A2C rts */
    return 0;
}
