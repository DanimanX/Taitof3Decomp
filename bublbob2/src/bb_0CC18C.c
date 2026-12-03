/* ROM 0x0CC18C: drop boss vertically by 1.5 px/frame; on floor hit (+0x2
 * bit 1), spawn sparkle 1 via 0x0AFC24 and clear object header (A6). */
#include "bb_auto.h"

int Bb_0CC18C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + 0x00018000u); /* 0x0CC18C */
    if (rd8(m, a6 + 2u) & 2u) {                /* 0x0CC194 btst #1,$2(a6) ; beq */
        r->a[7] -= 2u; wr16(m, r->a[7], 1u);   /* 0x0CC19C */
        r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a6 + 6u)); /* 0x0CC1A0 */
        r->a[7] -= 2u; wr16(m, r->a[7], rd16(m, a6 + 0x0Au)); /* 0x0CC1A4 */
        push_long(m, r, 0x000CC1AEu);          /* 0x0CC1A8 jsr 0x0AFC24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0CC1AE adda.w #6,a7 */
        wr32(m, a6, 0u);                       /* 0x0CC1B2 clr.l (a6) */
    }
    r->a[7] += 4u;                             /* 0x0CC1B4 rts */
    return 0;
}
