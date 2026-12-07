/* ROM 0x0C3880: one full per-frame step of the actor at A4, run in the order
 * the actor update uses it:
 *
 *   0C3880  0x0BFA38  refresh the anim corners
 *   0C3886  0x0C00A2  advance the script records
 *   0C388C  0x0C05A2  run the car/elevator step and its frame selectors
 *   0C3892  0x0C03CC  apply the 2-bit motion mode of the script long +0x20
 *   0C3898  0x0BFA96  re-read the cell corners
 *   0C389E  0x0C0196  ease the target box towards its destination
 *   0C38A4  clr.l +0xC2/+0xC6 (the velocity pair)
 *   0C38AC  0x0C2390  floor/edge contact probe
 *   0C38B2  0x0C1A8C  integrate +0x48/+0x4A into +0xA0/+0xA4
 *   0C38B8  0x0C205A  camera block refresh (+0x816..0x822)
 *   0C38BE  0x0C38D4  drop +0x56 when the state flags carry 0x800
 *   0C38C2  0x0C2416  HUD strip, frame event, sprite emission
 *   0C38C8  0x0C2706  run the script record's +0xC 0x1000 hook
 *   0C38CE  jmp 0x0C24D4  floor-contact sound and exit (tail call)
 *
 * The helpers below carry the verified texts of the same ROM addresses from
 * src/ea_0C019E.c, src/ea_0C0426.c, src/ea_0C2062.c and src/ea_0C2DDA.c;
 * the 0x2F3A/0x34A0/0xBDE8C sound and map lookups are the ones those routines
 * use too. */
#include "ea_auto.h"

int Ea_0C3880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t e = r->a[7];
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x0C3886u);                      /* 0x0C3880 jsr $bfa38.l */
    Ea_0BFA38(m, r);
    push_long(m, r, 0x0C388Cu);                      /* 0x0C3886 jsr $c00a2.l */
    Ea_0C00A2(m, r);
    push_long(m, r, 0x0C3892u);                      /* 0x0C388C jsr $c05a2.l */
    Ea_0C05A2(m, r);
    push_long(m, r, 0x0C3898u);                      /* 0x0C3892 jsr $c03cc.l */
    Ea_0C03CC(m, r);
    push_long(m, r, 0x0C389Eu);                      /* 0x0C3898 jsr $bfa96.l */
    Ea_0BFA96(m, r);
    push_long(m, r, 0x0C38A4u);                      /* 0x0C389E jsr $c0196.l */
    Ea_0C0196(m, r);

    a4 = r->a[4];
    wr32(m, a4 + 0x00C2u, 0u);                       /* 0x0C38A4 clr.l $c2(a4) */
    wr32(m, a4 + 0x00C6u, 0u);                       /* 0x0C38A8 clr.l $c6(a4) */

    push_long(m, r, 0x0C38B2u);                      /* 0x0C38AC jsr $c2390.l */
    Ea_0C2390(m, r);
    push_long(m, r, 0x0C38B8u);                      /* 0x0C38B2 jsr $c1a8c.l */
    Ea_0C1A8C(m, r);
    push_long(m, r, 0x0C38BEu);                      /* 0x0C38B8 jsr $c205a.l */
    Ea_0C205A(m, r);
    push_long(m, r, 0x0C38C2u);                      /* 0x0C38BE bsr.w $c38d4 */
    Ea_0C38D4(m, r);
    push_long(m, r, 0x0C38C8u);                      /* 0x0C38C2 jsr $c2416.l */
    Ea_0C2416(m, r);
    push_long(m, r, 0x0C38CEu);                      /* 0x0C38C8 jsr $c2706.l */
    Ea_0C2706(m, r);

    /* 0x0C38CE jmp $c24d4.l: the tail target returns straight to our caller. */
    push_long(m, r, rd32(m, e));
    if (Ea_0C24D4(m, r) != 0) return -1;
    r->a[7] = e + 4u;
    return 0;
}
