/* ROM 0x0B8DCA: tail of the confirm-sparkle spawner: drop the four argument
 * words already on the stack, spawn object 0x88 at (0,0) with value 0x14C
 * through 0x0AFC24, and when a pool slot was free set its +0x2C to 0xA8. */
#include "bb_auto.h"

int Bb_0B8DCA(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 0x10u;                          /* 0x0B8DCA adda.w #$10,a7 */
    push_word(m, r, 0x014Cu);                  /* 0x0B8DCE move.w #$14c,-(a7) */
    push_word(m, r, 0u);                       /* 0x0B8DD2 move.w #0,-(a7) */
    push_word(m, r, 0u);                       /* 0x0B8DD6 move.w #0,-(a7) */
    push_long(m, r, 0x0B8DE0u);                /* 0x0B8DDA jsr 0x0AFC24 */
    Bb_0AFC24(m, r);
    r->a[7] += 6u;                             /* 0x0B8DE0 lea $6(a7),a7 */
    if (!(r->sr & 1u))                         /* 0x0B8DE4 bcs $b8dec */
        wr16(m, r->a[3] + 0x2Cu, 0x00A8u);     /* 0x0B8DE6 move.w #$a8,$2c(a3) */
    r->a[7] += 4u;                             /* 0x0B8DEC rts */
    return 0;
}
