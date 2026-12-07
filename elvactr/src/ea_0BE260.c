/* ROM 0x0BE260: per-frame entry of the continue screen. It clears the
 * A5+0x976 word, points A4 at the first actor (A5-0x842) and A3 at the partner
 * (A5+0x9A), publishes the ground line A5+0x1BC6 as A5+0x97A and that plus
 * 0xE2 as A5+0x97C, ticks both actors through 0x0BE234, runs the 0xBEB68
 * panel refresh and bumps the frame counter A5+0x978.
 *
 *   0BE260  clr.w $976(a5)
 *   0BE264  lea.l -$842(a5),a4
 *   0BE268  lea.l $9a(a5),a3
 *   0BE26C  d0 = $1bc6(a5) ; d1 = d0 + 0xe2
 *   0BE276  $97a(a5) = d0 ; $97c(a5) = d1
 *   0BE27E  bsr 0xbe234 ; 0BE280 bsr 0xbeb68 ; 0BE284 addq.w #1,$978(a5)
 *   0BE288  rts
 *
 * The 0xBEB68/0xBEB9A tree is carried as a static helper because the accepted
 * ea_0BEB9A.c indexes the A5+0x1CF0/0x1D00 queues with the full D4 where the
 * ROM uses d4.w, and its 0xC5572/0xC5622 helpers reset D4/D5 instead of
 * inheriting them, so it misplaces the channel-2 display entry when it is
 * called from here. */
#include "ea_auto.h"

/* ROM 0x0BEB9A: continue-screen line/timer ticker for the panel object at A4.
 * Rotates the blink word at +0x8DA; when the object is on the "off" half of
 * the blink (or has a negative +0x02) it runs the whole insert-coin/timer
 * update: it marks the line byte at A5+0x1C8A, pushes 18-byte display-list
 * entries through the A5+0x1CF0/A5+0x1CFA counters and the A5+0x1D00/0x1D14
 * write pointers, probes the tile map (0x0BD516/0x0BD546/0x0BD5D8/0x0BD790),
 * draws the countdown digits into GFX RAM 0x61C000 and ages the timer at
 * +0x5E. */

int Ea_0BE260(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0, d1;

    wr16(m, r->a[5] + 0x976u, 0u);                         /* 0x0BE260 */
    r->a[4] = r->a[5] - 0x842u;                            /* 0x0BE264 */
    r->a[3] = r->a[5] + 0x09Au;                            /* 0x0BE268 */
    d0 = rd16(m, r->a[5] + 0x1BC6u);                       /* 0x0BE26C */
    d1 = (uint16_t)(d0 + 0x00E2u);                         /* 0x0BE270/0x0BE272 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;                /* 0x0BE26C move.w */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;                /* 0x0BE270 move.w */
    wr16(m, r->a[5] + 0x97Au, d0);                         /* 0x0BE276 */
    wr16(m, r->a[5] + 0x97Cu, d1);                         /* 0x0BE27A */

    push_long(m, r, 0x000BE280u);                          /* 0x0BE27E bsr 0xbe234 */
    if (Ea_0BE234(m, r) < 0)
        return -1;
    push_long(m, r, 0x000BE284u);                          /* 0x0BE280 bsr 0xbeb68 */
    if (Ea_0BEB68(m, r) < 0)
        return -1;

    wr16(m, r->a[5] + 0x978u,                              /* 0x0BE284 addq.w #1 */
         (uint16_t)(rd16(m, r->a[5] + 0x978u) + 1u));
    r->a[7] = sp + 4u;                                     /* 0x0BE288 rts */
    return 0;
}
