/* ROM 0x0740A0: per-frame step of the object at A3: decay A3+0x1C by 0x06
 * (floor 0), integrate the velocity A3+0x14/0x18/0x1C into the position
 * A3+0x8/0xC/0x10 and tail-jump to 0x029BD8 with A0 = 0x0C3A8C,
 * D3 = word A4+0x46 and D5 = word A3+2. */
#include "gl_auto.h"

int Gl_0740A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    /* 0x0740A0 subi.l #$6,$1c(a3) ; 0x0740A8 bpl.b $740ae ; 0x0740AA clr.l */
    d0 = rd32(m, a3 + 0x001Cu) - 0x00000006u;
    wr32(m, a3 + 0x001Cu, d0);
    if ((d0 & 0x80000000u) != 0u)
        wr32(m, a3 + 0x001Cu, 0u);

    /* 0x0740AE movem.l $14(a3),d0-d2 ; 0x0740B4..0x0740BC add.l dn,$n(a3) */
    d0 = rd32(m, a3 + 0x0014u);
    d1 = rd32(m, a3 + 0x0018u);
    d2 = rd32(m, a3 + 0x001Cu);
    wr32(m, a3 + 0x0008u, rd32(m, a3 + 0x0008u) + d0);
    wr32(m, a3 + 0x000Cu, rd32(m, a3 + 0x000Cu) + d1);
    wr32(m, a3 + 0x0010u, rd32(m, a3 + 0x0010u) + d2);

    /* 0x0740C0 lea.l $c3a8c.l,a0 ; 0x0740C6 movem.l $8(a3),d0-d2 */
    r->a[0] = 0x000C3A8Cu;
    r->d[0] = rd32(m, a3 + 0x0008u);
    r->d[1] = rd32(m, a3 + 0x000Cu);
    r->d[2] = rd32(m, a3 + 0x0010u);
    /* 0x0740CC move.w $46(a4),d3 ; 0x0740D0 move.w $2(a3),d5 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a3 + 0x0002u);
    /* 0x0740D4 jmp $29bd8.l */
    return Gl_029BD8(m, r);
}
