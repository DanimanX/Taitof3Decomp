/* ROM 0x0AEE4E: one step of a sub-state counter at A4+0x94 (bail out at 8);
 * on step 3 latch event 0x4DA6, then point the script/anim long at 0x0AF76A,
 * the cursor at A4+0x34 and clear the word at A4+0x44. */
#include "ea_auto.h"

int Ea_0AEE4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t c;

    c = (uint16_t)(rd16(m, a4 + 0x94u) + 1u);      /* 0x0AEE4E addq.w #1,$94(a4) */
    wr16(m, a4 + 0x94u, c);
    if ((int16_t)c >= 8)                           /* 0x0AEE52 cmpi.w #$8 ; bge */
        goto done;                                 /* 0x0AEE7E rts */
    if (c == 3u)                                   /* 0x0AEE5A cmpi.w #$3 ; bne */
        wr32(m, a4 + 0x10u, 0x00004DA6u);          /* 0x0AEE62 move.l #$4da6,$10(a4) */
    wr32(m, a4 + 0x1Cu, 0x000AF76Au);              /* 0x0AEE6A move.l #$af76a,$1c(a4) */
    r->a[0] = a4 + 0x34u;                          /* 0x0AEE72 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x0AEE76 move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                       /* 0x0AEE7A clr.w $44(a4) */
done:
    r->a[7] += 4u;                                 /* 0x0AEE7E rts */
    return 0;
}
