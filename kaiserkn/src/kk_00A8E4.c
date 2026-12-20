/* ROM 0x00A8E4: credit/enjoy HUD task loop; calls 0x00A878 and yields 1 frame via jsr 0x000A86 while A5[+0x13CB] == 0, else exits task via jsr 0x000CFE. */
#include "kk_auto.h"

int Kk_00A8E4(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0000A8E4u:
        goto L_00A8E4;
    case 0x0000A8F6u:
        goto L_00A8F6;
    default:
        return -1;
    }

L_00A8F6:
    /* 0x00A8F6  addq.l #$2, a7 */
    r->a[7] += 2u;
    /* 0x00A8F8  bra.b $a8e4 */

L_00A8E4:
    /* 0x00A8E4  tst.b $13cb(a5) ; 0x00A8E8  bne.b $a8fa */
    if (rd8(m, r->a[5] + 0x13CBu) != 0u) {
        /* 0x00A8FA (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0000A8FEu);
        r->pc = 0x00000CFEu;
        return 0;
    }
    /* 0x00A8EA  jsr $a878(pc) */
    push_long(m, r, 0x0000A8EEu);
    if (Kk_00A878(m, r) != 0)
        return -1;
    /* 0x00A8EE  move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);
    /* 0x00A8F2  jsr $a86.w */
    push_long(m, r, 0x0000A8F6u);
    r->pc = 0x00000A86u;
    return 0;
}
