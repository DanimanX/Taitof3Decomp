/* ROM 0x13379C: stage reset chain — runs 0x1337C6, passes 0x1338DC to
 * 0x12D824, clears via 0x006C0E, then runs 0x133908's fills; 0x133908 ends on
 * the TRAP #5 suspension at 0x1343D6, so the tail calls are only reached if it
 * ever returns.
 *
 *   13379C  bsr.w    $1337c6
 *   1337A0  move.l   #$1338dc, -(a7) ; 1337A6 jsr $12d824 ; 1337AC addq.w #4,a7
 *   1337AE  jsr      $006c0e
 *   1337B4  bsr.w    $133908        ; suspends inside, at 0x1343D6
 *   1337B8  bsr.w    $134b58
 *   1337BC  bsr.w    $13448a
 *   1337C0  bsr.w    $13384c
 *   1337C4  rts
 *
 * A callee that returns normally pops its own return address, so SP is back at
 * its entry value; 0x133908 instead suspends on TRAP #5 and leaves the pushed
 * 0x1337B8 word on the stack (capture: SP = entry SP - 4, PC = 0x1343D6). */
#include "ea_auto.h"

int Ea_13379C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, 0x001337A0u);                  /* 0x13379C bsr.w $1337c6 */
    if (Ea_1337C6(m, r) < 0)
        return -1;

    push_long(m, r, 0x001338DCu);                  /* 0x1337A0 move.l #$1338dc,-(a7) */
    push_long(m, r, 0x001337ACu);                  /* 0x1337A6 jsr $12d824 */
    if (Ea_12D824(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                 /* 0x1337AC addq.w #$4,a7 */

    push_long(m, r, 0x001337B4u);                  /* 0x1337AE jsr $6c0e */
    if (Ea_006C0E(m, r) < 0)
        return -1;

    push_long(m, r, 0x001337B8u);                  /* 0x1337B4 bsr.w $133908 */
    if (Ea_133908(m, r) < 0)
        return -1;
    if (r->a[7] != sp)                             /* suspended at 0x1343D6 */
        return 0;

    push_long(m, r, 0x001337BCu);                  /* 0x1337B8 bsr.w $134b58 */
    if (Ea_134B58(m, r) < 0)
        return -1;

    push_long(m, r, 0x001337C0u);                  /* 0x1337BC bsr.w $13448a */
    if (Ea_13448A(m, r) < 0)
        return -1;

    push_long(m, r, 0x001337C4u);                  /* 0x1337C0 bsr.w $13384c */
    if (Ea_13384C(m, r) < 0)
        return -1;

    r->a[7] = sp + 4u;                             /* 0x1337C4 rts: pop caller PC */
    return 0;
}
