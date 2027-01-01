/* ROM 0x0AA8E8: UNVERIFIED (0x0AA8E8..0x0AA90F is ROM sprite-descriptor data and 0x0AA910..0x0AA93D tail-branches to 0x0AA00C expecting saved a0-a4 on stack): queue 0x150DA sprite at (0x18, 0x50, 0x12E) via Pb_002A70 and exit through 0x0AA00C. */
#include "pb_auto.h"

int Pb_0AA8E8(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    /* DATA 0x0AA8E8-0x0AA910: two 20-byte sprite/animation descriptor entries (0x0AA8FC is referenced by 0x0AA860). */

    r->d[1] = set_word(r->d[1], 0x0018u);           /* 0x0AA910 move.w #$18, d1 */
    r->d[2] = set_word(r->d[2], 0x0050u);           /* 0x0AA914 move.w #$50, d2 */
    r->d[3] = set_word(r->d[3], 0x012Eu);           /* 0x0AA918 move.w #$12e, d3 */

    push_word(m, r, 0x0000u);                       /* 0x0AA91C move.w #$0, -(a7) */
    push_word(m, r, 0x012Eu);                       /* 0x0AA920 move.w d3, -(a7) */
    push_word(m, r, 0x0050u);                       /* 0x0AA922 move.w d2, -(a7) */
    push_word(m, r, 0x0018u);                       /* 0x0AA924 move.w d1, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0AA926 move.w #$0, -(a7) */
    push_long(m, r, 0x000150DAu);                   /* 0x0AA92A move.l #$150da, -(a7) */
    push_long(m, r, 0x000AA936u);                   /* 0x0AA930 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x0AA936 lea.l $e(a7), a7 */

    /* 0x0AA93A bra.w $aa00c -> 0x0AA00C movem.l (a7)+, a0-a4 ; 0x0AA010 rts */
    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;
    return 0;
}
