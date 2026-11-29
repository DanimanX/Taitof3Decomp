/* ROM 0x154698: on-screen gate for the object at A4. D0 = +0x46 - A5+0x1BC4
 * (x) and D1 = +0x4A - A5+0x1BC6 (y) are compared with cmp2.w against
 * {0xFFF0,0x0150} and {0xFFF0,0x00EF} at 0x154690 / 0x154694; when either is
 * out of the box the script 0x1543DA is re-armed at A4+0x1C and +0x20 is set
 * to A4+0x34. Either way it tail-jumps through the A4 handler slots
 * (0x003A9A -> 0x003AA0 -> 0x003AA6 -> the task body at 0x003AAC).
 *
 *   154698  d0.w = +0x46 - A5+0x1BC4 ; cmp2.w {0xFFF0,0x0150} ; bcs 0x1546BC
 *   1546A8  d0.w = +0x4A - A5+0x1BC6 ; cmp2.w {0xFFF0,0x00EF} ; bcs 0x1546BC
 *   1546B8  jmp 0x003A9A
 *   1546BC  +0x1C = 0x1543DA ; +0x20 = A4+0x34 ; +0x44 = 0 ; jmp 0x003A9A
 */
#include "ea_auto.h"

/* cmp2.w (ea),Dn: true when v is outside the signed pair {lo,hi}. */
static int cmp2_outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

int Ea_154698(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    r->d[0] = set_word(r->d[0],                     /* 0x154698/0x15469C */
                       (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a5 + 0x1BC4u)));
    if (!cmp2_outside(m, 0x00154690u, (uint16_t)r->d[0])) { /* 0x1546A0 bcs */
        r->d[0] = set_word(r->d[0],                 /* 0x1546A8/0x1546AC */
                           (uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u)));
        if (cmp2_outside(m, 0x00154694u, (uint16_t)r->d[0])) /* 0x1546B0 bcs */
            goto L_1546BC;
        goto L_1546B8;
    }

L_1546BC:                                           /* 0x1546BC */
    wr32(m, a4 + 0x001Cu, 0x001543DAu);
    wr32(m, a4 + 0x0020u, a4 + 0x0034u);
    wr16(m, a4 + 0x0044u, 0u);

L_1546B8:                                           /* 0x1546B8 / 0x1546D0 jmp $3a9a */
    r->a[0] = rd32(m, a4 + 0x0010u);                /* 0x003A9A movea.l $10(a4),a0 */
    if (r->a[0] == 0x003AA0u)                       /* 0x003AA0 */
        r->a[0] = rd32(m, a4 + 0x0014u);
    if (r->a[0] == 0x003AA6u)                       /* 0x003AA6 */
        r->a[0] = rd32(m, a4 + 0x0018u);
    switch (r->a[0]) {                              /* 0x003A9E jmp (a0) */
    case 0x1546D4u: return Ea_1546D4(m, r);         /* idle/hold script */
    case 0x1550F4u: return Ea_1550F4(m, r);         /* controller hand-off */
    case 0x003AACu: return Ea_003AAC(m, r);         /* task body */
    case 0x003B96u: return Ea_003B96(m, r);         /* clr.l (a4) */
    default: return -1;                             /* handler not decompiled */
    }
}
