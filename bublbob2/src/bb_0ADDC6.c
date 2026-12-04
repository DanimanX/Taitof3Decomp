/* ROM 0x0ADDC6: countdown A4+0x26; while it does not borrow, drive the
 * palette step (0x0ADE28) and the sparkle spawner (0x0ADE60); when it
 * borrows, go to state 0x40. */
#include "bb_auto.h"

/* ROM 0x0ADE28: step A5+0x6B9C by 0x10 and run 0x0431AE on A4 (its Line-A
 * 0xA037 palette call touches palette RAM only, see bb_0ADE28.c). */
static int s0ADE28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t v = (uint16_t)(rd16(m, a5 + 0x6B9Cu) + 0x10u); /* 0x0ADE28 */

    if ((int16_t)v > 0x5FF)                      /* 0x0ADE2E / 0x0ADE34 / 0x0ADE36 */
        v = (uint16_t)(v - 0x5FFu);
    wr16(m, a5 + 0x6B9Cu, v);
    push_long(m, r, a4);                         /* 0x0ADE52 pea.l (a4) */
    push_long(m, r, 0x000ADE5Au);                /* 0x0ADE54 jsr $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0ADE5A */
    r->a[7] += 4u;                               /* 0x0ADE5E rts */
    return 0;
}

int Bb_0ADDC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t t = (uint16_t)(rd16(m, a4 + 0x26u) - 1u); /* 0x0ADDC6 subq.w #1,$26(a4) */

    wr16(m, a4 + 0x26u, t);
    if (t == 0xFFFFu) {                          /* 0x0ADDCA bcs.b $addd6 */
        wr8(m, a4 + 0x24u, 0x40u);               /* 0x0ADDD6 move.b #$40,$24(a4) */
        r->a[7] += 4u;                           /* 0x0ADDDC rts */
        return 0;
    }
    push_long(m, r, 0x000ADDCCu);                /* 0x0ADDCC bsr.w $ade28 */
    if (s0ADE28(m, r) < 0)
        return -1;
    push_long(m, r, 0x000ADDD0u);                /* 0x0ADDD0 bsr.w $ade60 */
    if (Bb_0ADE60(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0ADDD4 rts */
    return 0;
}
