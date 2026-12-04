/* ROM 0x0005DC: continuation of the "wait" state after a Line-A pause: clear
 * the busy byte A5-0x32B7, and unless a demo/menu override (A5-0x7E62,
 * A5+0x21C, A5-0x326B=2) is active, arm A5-0x32B4 with sound 0 and start it;
 * the shared tail continues at 0x000616. */
#include "bb_auto.h"

int Bb_0005DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int quiet;

    r->a[7] += 2u;                              /* 0x0005DC addq.l #2,a7 */
    wr8(m, a5 - 0x32B7u, 0u);                   /* 0x0005DE clr.b -0x32b7(a5) */

    /* 0x0005E2 tst.b -0x7e62(a5) ; bne.b $604 */
    quiet = rd8(m, a5 - 0x7E62u) != 0u;
    /* 0x0005E8 tst.b $21c(a5) ; beq.b $604 */
    if (!quiet && rd8(m, a5 + 0x21Cu) == 0u)
        quiet = 1;
    /* 0x0005EE cmpi.b #$2,-0x326b(a5) ; beq.b $604 */
    if (!quiet && rd8(m, a5 - 0x326Bu) == 2u)
        quiet = 1;

    if (quiet) {
        wr16(m, a5 - 0x32B4u, 0u);              /* 0x000604 move.w #$0,-0x32b4(a5) */
        push_word(m, r, 0u);                    /* 0x00060A move.w #$0,-(a7) */
        push_long(m, r, 0x000614u);             /* 0x00060E jsr $f42e6.l */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                          /* 0x000614 addq.l #2,a7 */
    } else {
        /* 0x0005F6 move.w #$0,-(a7) ; 0x0005FA cmpi.w #$8b,(a7) never
         * matches ; 0x0005FE adda.w #$2,a7 ; 0x000602 bne.b $616 */
        push_word(m, r, 0u);
        r->a[7] += 2u;
    }

    return 0;                                   /* captured exit 0x000616 */
}
