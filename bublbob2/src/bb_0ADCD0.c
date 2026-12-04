/* ROM 0x0ADCD0: countdown A4+0x26; while it does not borrow, drive the
 * palette step (0x0ADE28) and the sparkle spawner (0x0ADE60); when it
 * borrows, go to state 0x3D. */
#include "bb_auto.h"

/* ROM 0x0ADE28: step A5+0x6B9C by 0x10 and run 0x0431AE on A4 (its Line-A
 * 0xA037 palette call touches palette RAM only, see bb_0ADE28.c). */
static int s0ADE28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t v = (uint16_t)(rd16(m, a5 + 0x6B9Cu) + 0x10u); /* 0x0ADE28 */

    if ((int16_t)v > 0x5FF)
        v = (uint16_t)(v - 0x5FFu);              /* 0x0ADE36 */
    wr16(m, a5 + 0x6B9Cu, v);                    /* 0x0ADE28/0x0ADE36 */
    push_long(m, r, a4);                         /* 0x0ADE52 pea.l (a4) */
    push_long(m, r, 0x000ADE5Au);                /* 0x0ADE54 jsr $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0ADE5A */
    r->a[7] += 4u;                               /* 0x0ADE5E rts */
    return 0;
}

int Bb_0ADCD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t t = (uint16_t)(rd16(m, a4 + 0x26u) - 1u); /* 0x0ADCD0 subq.w #1,$26(a4) */

    wr16(m, a4 + 0x26u, t);
    if (t == 0xFFFFu) {                          /* 0x0ADCD4 bcs.b $adce0 */
        wr8(m, a4 + 0x24u, 0x3Du);               /* 0x0ADCE0 move.b #$3d,$24(a4) */
        r->a[7] += 4u;                           /* 0x0ADCE6 rts */
        return 0;
    }
    push_long(m, r, 0x000ADCD6u);                /* 0x0ADCD6 bsr.w $ade28 */
    if (s0ADE28(m, r) < 0)
        return -1;
    push_long(m, r, 0x000ADCDAu);                /* 0x0ADCDA bsr.w $ade60 */
    if (Bb_0ADE60(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0ADCDE rts */
    return 0;
}
