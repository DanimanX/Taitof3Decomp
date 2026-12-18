/* ROM 0x096C28: assert sound reset (0xC80100), clear 0x800-byte sound DPRAM at 0xC00000, reset A5+0x761C/0x7620, and release reset (0xC80000). */
#include "kk_auto.h"

int Kk_096C28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 60u;                                   /* 0x096C28 movem.l d0-d7/a0-a6,-(a7) */
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00C00000u;                                     /* 0x096C32 lea.l $c00000.l,a0 */
    uint16_t d0w = 0x01FFu;                                        /* 0x096C38 move.w #$1ff,d0 */
    uint32_t i;

    r->a[7] = sp;
    for (i = 0u; i < 8u; ++i) {
        wr32(m, sp + i * 4u, r->d[i]);
    }
    for (i = 0u; i < 7u; ++i) {
        wr32(m, sp + 32u + i * 4u, r->a[i]);
    }

    wr16(m, 0x00C80100u, 0u);                                      /* 0x096C2C clr.w $c80100.l */
    for (;;) {
        wr32(m, a0, 0u);                                           /* 0x096C3C..0x096C3E moveq #$0,d1 ; move.l d1,(a0)+ */
        a0 += 4u;
        d0w = (uint16_t)(d0w - 1u);                                /* 0x096C40 dbra d0,$96c3e */
        if (d0w == 0xFFFFu) {
            break;
        }
    }
    wr32(m, a5 + 0x761Cu, 0x0010D460u);                            /* 0x096C44 move.l #$10d460,$761c(a5) */
    wr8(m, a5 + 0x7620u, 0u);                                      /* 0x096C4C clr.b $7620(a5) */
    wr16(m, 0x00C80000u, 0u);                                      /* 0x096C50 clr.w $c80000.l */

    for (i = 0u; i < 8u; ++i) {                                    /* 0x096C56 movem.l (a7)+,d0-d7/a0-a6 */
        r->d[i] = rd32(m, sp + i * 4u);
    }
    for (i = 0u; i < 7u; ++i) {
        r->a[i] = rd32(m, sp + 32u + i * 4u);
    }
    r->a[7] = sp + 60u + 4u;                                       /* 0x096C5A rts */
    return 0;
}
