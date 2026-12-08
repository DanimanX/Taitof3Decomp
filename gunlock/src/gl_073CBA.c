/* ROM 0x073CBA: integrate one object: ramp A3+0x1C by 0x0A up to 0x200, add the
 * three velocity longs A3+0x14/0x18/0x1C into the position A3+0x8/0xC/0x10,
 * then tail-jump to 0x029BD8 with A0 = 0x0C37AA (tile gfx source),
 * D3 = word A4+0x46 and D5 = byte A3+2. */
#include "gl_auto.h"

int Gl_073CBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    /* 0x073CBA addi.l #$a,$1c(a3) ; 0x073CC2 cmpi.l #$200,$1c(a3) ; ble */
    d0 = rd32(m, a3 + 0x001Cu) + 0x0000000Au;
    wr32(m, a3 + 0x001Cu, d0);
    /* 0x073CCA ble.b $73cd4 is signed: keep the clamp branch signed */
    if ((int32_t)d0 <= (int32_t)0x00000200)
        ;
    else
        wr32(m, a3 + 0x001Cu, 0x00000200u);    /* 0x073CCC move.l #$200,$1c(a3) */

    /* 0x073CD4 movem.l $14(a3),d0-d2 */
    d0 = rd32(m, a3 + 0x0014u);
    d1 = rd32(m, a3 + 0x0018u);
    d2 = rd32(m, a3 + 0x001Cu);
    /* 0x073CDA add.l d0,$8(a3) ; 0x073CDE add.l d1,$c(a3) ; 0x073CE2 add.l d2,$10(a3) */
    wr32(m, a3 + 0x0008u, rd32(m, a3 + 0x0008u) + d0);
    wr32(m, a3 + 0x000Cu, rd32(m, a3 + 0x000Cu) + d1);
    wr32(m, a3 + 0x0010u, rd32(m, a3 + 0x0010u) + d2);

    /* 0x073CE6 lea.l $c37aa.l,a0 ; 0x073CEC movem.l $8(a3),d0-d2 */
    r->a[0] = 0x000C37AAu;
    d0 = rd32(m, a3 + 0x0008u);
    d1 = rd32(m, a3 + 0x000Cu);
    d2 = rd32(m, a3 + 0x0010u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    /* 0x073CF2 move.w $46(a4),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);
    /* 0x073CF6 moveq #$0,d5 ; 0x073CF8 move.b $2(a3),d5 */
    r->d[5] = rd8(m, a3 + 0x0002u);
    /* 0x073CFC jmp $29bd8.l (tail call: its rts returns to our caller) */
    return Gl_029BD8(m, r);
}
