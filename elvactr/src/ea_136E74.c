/* ROM 0x136E74: stage-1 background rebuild.  The routine writes one strip
 * selector word (0x1DAE) into 0x627630 (or down from 0x6277D0, when the stage
 * flag A5-0x7EC2 at 0x40013E is non-zero) and then runs the whole tile-map
 * clear 0x132D2E.  Past that call it would copy four strip blocks of GFX RAM
 * 0x612000 from the ROM tables 0x62706/0x6284A through 0x132902 (mask long
 * 0x200, type word 0xE8, row base 0x0000/0x0400/0x0800/0x0C00), seed the A4
 * motion/size block (A4+0x00..0x42), yield once (TRAP #5 at 0x136FE4) and post
 * four "block these tasks" requests (TRAP #8: 0x10, 0x20, 0x40, 0x100).
 *
 *   136E74  tst.w A5-0x7EC2 ; bne 0x136E94
 *   136E7C  a0 = 0x627630, d0 = 0, d1 = 0x1DAE, move.w d1,(a0)+ / dbra
 *   136E94  the descending half: a0 = 0x6277D0, move.w d1,-(a0) / dbra
 *   136EA8  jsr 0x132D2E
 *   136EAE  four 0x132902 strip copies, then the A4 block, the traps, rts
 *
 * The capture (recipes/136E74.env: F3_INJECT_REGS=A4=40B50A, F3_POKE32=
 * 40013C=00000000, F3_NOIRQ=1) is an ABORT slice with F3_EXIT=13322A, the
 * first TRAP #8 inside the 0x132D2E callee: the recorded post state is the
 * jsr's return-address stack (SP = entry-4) with the callee's fills done, so
 * this file models the slice up to that exit PC.  The part after 0x136EA8's
 * call is documented above but is outside the capture, like 0x0A3768 at its
 * TRAP #5. */
#include "ea_auto.h"

int Ea_136E74(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp0 = r->a[7];
    uint32_t a0, d0 = r->d[0], d1 = r->d[1];

    /* 0x136E74 tst.w A5-0x7EC2 / bne.w 0x136E94 ; the dbf counter is 0, so the
     * loop body runs exactly once and leaves D0.w = -1. */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        a0 = 0x00627630u;                        /* 0x136E7C lea.l */
        d0 = (d0 & 0xFFFF0000u) | 0x0000u;       /* 0x136E82 move.w #0,d0 */
        d1 = (d1 & 0xFFFF0000u) | 0x1DAEu;       /* 0x136E86 move.w #$1dae,d1 */
        wr16(m, a0, (uint16_t)d1);               /* 0x136E8A move.w d1,(a0)+ */
        a0 += 2u;
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;       /* 0x136E8C dbra d0 */
    } else {
        a0 = 0x006277D0u;                        /* 0x136E94 lea.l */
        d0 = (d0 & 0xFFFF0000u) | 0x0000u;       /* 0x136E9A */
        d1 = (d1 & 0xFFFF0000u) | 0x1DAEu;       /* 0x136E9E */
        a0 -= 2u;                                /* 0x136EA2 move.w d1,-(a0) */
        wr16(m, a0, (uint16_t)d1);
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;       /* 0x136EA4 dbra d0 */
    }
    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;

    /* 0x136EA8 jsr $132d2e.l.  No arguments: the callee reads only A5.  The
     * capture's exit PC (0x13322A) is inside it, so the return address the jsr
     * pushed is still on the stack at the post snapshot (SP = entry-4).  The
     * callee's own translation (Ea_132D2E) runs one instruction further, the
     * 0x13322A move.l #$8,-(a7), so take that long back. */
    r->a[7] = sp0 - 4u;
    Ea_132D2E(m, r);
    r->a[7] += 4u;
    return 0;
}
