/* ROM 0x0741E2: integrate the object at A3 (velocity A3+0x14/0x18/0x1C into
 * the position A3+0x8/0xC/0x10) and draw it twice through 0x029BD8: once with
 * the position biased by (-0x800, -0x1000) from gfx 0x0C3A86, then at the plain
 * position from gfx 0x0C3A80 (tail jump). */
#include "gl_auto.h"

int Gl_0741E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    /* 0x0741E2 movem.l $14(a3),d0-d2 ; 0x0741E8..0x0741F0 add.l dn,$n(a3) */
    d0 = rd32(m, a3 + 0x0014u);
    d1 = rd32(m, a3 + 0x0018u);
    d2 = rd32(m, a3 + 0x001Cu);
    wr32(m, a3 + 0x0008u, rd32(m, a3 + 0x0008u) + d0);
    wr32(m, a3 + 0x000Cu, rd32(m, a3 + 0x000Cu) + d1);
    wr32(m, a3 + 0x0010u, rd32(m, a3 + 0x0010u) + d2);

    /* 0x0741F4 lea.l $c3a86.l,a0 ; 0x0741FA movem.l $8(a3),d0-d2 */
    r->a[0] = 0x000C3A86u;
    d0 = rd32(m, a3 + 0x0008u);
    d1 = rd32(m, a3 + 0x000Cu);
    d2 = rd32(m, a3 + 0x0010u);
    /* 0x074200 subi.l #$800,d0 ; 0x074206 subi.l #$1000,d1 */
    d0 -= 0x00000800u;
    d1 -= 0x00001000u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    /* 0x07420C move.w $46(a4),d3 ; 0x074210 moveq #$0,d5 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);
    r->d[5] = 0u;
    /* 0x074212 jsr $29bd8.l */
    push_long(m, r, 0x074218u);
    if (Gl_029BD8(m, r) < 0)
        return -1;

    /* 0x074218 lea.l $c3a80.l,a0 ; 0x07421E movem.l $8(a3),d0-d2 */
    r->a[0] = 0x000C3A80u;
    r->d[0] = rd32(m, a3 + 0x0008u);
    r->d[1] = rd32(m, a3 + 0x000Cu);
    r->d[2] = rd32(m, a3 + 0x0010u);
    /* 0x074224 move.w $46(a4),d3 ; 0x074228 moveq #$0,d5 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);
    r->d[5] = 0u;
    /* 0x07422A jmp $29bd8.l */
    return Gl_029BD8(m, r);
}
