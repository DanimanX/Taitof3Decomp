/* ROM 0x137522: initialise the text-plane scratch area for the current screen
 * mode and yield the task. A5-0x7EC2 selects the direction: 0 fills the text
 * region from 0x627630 upwards, otherwise from 0x6277D0 downwards; both write
 * the single marker word 0x16AE (the DBRA count is 0, so the loop body runs
 * once). Then the two work words A5+0x1C22 / A5+0x1C14 are cleared and the
 * task yields with TRAP #5 -- the capture stops at that trap, so the rest of
 * the body (a second TRAP #5, the 0x006CA2 / 0x1332BA clears, TRAP #A with
 * 0x100 on the stack, 0x132CF8 and the final rts) is not reached here.
 *
 *   137522  tst.w A5-0x7EC2 ; bne 0x137542
 *   13752A  A0 = 0x627630 ; D0.w = 0 ; D1.w = 0x16AE
 *   137538  word D1 -> (A0)+ ; dbra D0
 *   13753E  bra 0x137556
 *   137542  A0 = 0x6277D0 ; D0.w = 0 ; D1.w = 0x16AE
 *   137550  word D1 -> -(A0) ; dbra D0
 *   137556  word 0 -> A5+0x1C22 ; word 0 -> A5+0x1C14 ; 137562 trap #5 */
#include "ea_auto.h"

int Ea_137522(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t n;

    if (rd16(m, a5 - 0x7EC2u) == 0u) {                 /* 0x137522 tst.w ; bne */
        a0 = 0x00627630u;                              /* 0x13752A lea $627630.l,a0 */
        r->d[0] = set_word(r->d[0], 0u);               /* 0x137530 move.w #$0,d0 */
        r->d[1] = set_word(r->d[1], 0x16AEu);          /* 0x137534 move.w #$16ae,d1 */
        n = 0u;
        do {
            wr16(m, a0, 0x16AEu);                      /* 0x137538 move.w d1,(a0)+ */
            a0 += 2u;
            n--;                                       /* 0x13753A dbra d0 */
            r->d[0] = set_word(r->d[0], n);
        } while (n != 0xFFFFu);
    } else {
        a0 = 0x006277D0u;                              /* 0x137542 lea $6277d0.l,a0 */
        r->d[0] = set_word(r->d[0], 0u);               /* 0x137548 */
        r->d[1] = set_word(r->d[1], 0x16AEu);          /* 0x13754C */
        n = 0u;
        do {
            a0 -= 2u;                                  /* 0x137550 move.w d1,-(a0) */
            wr16(m, a0, 0x16AEu);
            n--;                                       /* 0x137552 dbra d0 */
            r->d[0] = set_word(r->d[0], n);
        } while (n != 0xFFFFu);
    }
    r->a[0] = a0;

    wr16(m, a5 + 0x1C22u, 0u);                         /* 0x137556 */
    wr16(m, a5 + 0x1C14u, 0u);                         /* 0x13755C */
    return 0;                                          /* 0x137562 trap #5 (capture exit) */
}
