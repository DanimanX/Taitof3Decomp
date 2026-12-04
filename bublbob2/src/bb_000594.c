/* ROM 0x000594: continuation of the "wait" state after a 0x3C-frame Line-A
 * pause: clear the busy byte A5-0x32B7, and unless a demo/menu override
 * (A5-0x7E62, A5+0x21C, A5-0x326B=2) is active, arm A5-0x32B4 with sound
 * 0xB1 and start it; then fall into the shared tail at 0x0005CE. */
#include "bb_auto.h"

int Bb_000594(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int quiet;

    r->a[7] += 2u;                              /* 0x000594 addq.l #2,a7 */
    wr8(m, a5 - 0x32B7u, 0u);                   /* 0x000596 clr.b -0x32b7(a5) */

    /* 0x00059A tst.b -0x7e62(a5) ; bne.b $5bc */
    quiet = rd8(m, a5 - 0x7E62u) != 0u;
    /* 0x0005A0 tst.b $21c(a5) ; beq.b $5bc */
    if (!quiet && rd8(m, a5 + 0x21Cu) == 0u)
        quiet = 1;
    /* 0x0005A6 cmpi.b #$2,-0x326b(a5) ; beq.b $5bc */
    if (!quiet && rd8(m, a5 - 0x326Bu) == 2u)
        quiet = 1;

    if (quiet) {
        wr16(m, a5 - 0x32B4u, 0x00B1u);         /* 0x0005BC move.w #$b1,-0x32b4(a5) */
        push_word(m, r, 0x00B1u);               /* 0x0005C2 move.w #$b1,-(a7) */
        push_long(m, r, 0x0005CCu);             /* 0x0005C6 jsr $f42e6.l */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                          /* 0x0005CC addq.l #2,a7 */
    } else {
        /* 0x0005AE move.w #$b1,-(a7) ; 0x0005B2 cmpi.w #$8b,(a7) never
         * matches ; 0x0005B6 adda.w #$2,a7 ; 0x0005BA bne.b $5ce */
        push_word(m, r, 0x00B1u);
        r->a[7] += 2u;
    }

    return 0;                                   /* captured exit 0x0005CE */
}
