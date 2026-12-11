/* ROM 0x073FA0: initialize and step sub-object slot A3, then branch to 0x0740A0. */
#include "gl_auto.h"

int Gl_073FA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    /* 0x073FA0 move.l #$73fda,$4(a3) */
    wr32(m, a3 + 0x0004u, 0x00073FDAu);
    /* 0x073FA8 move.l #$10,$14(a3) ; 0x073FB0 move.l #$ffffffe0,$18(a3) */
    wr32(m, a3 + 0x0014u, 0x00000010u);
    wr32(m, a3 + 0x0018u, 0xFFFFFFE0u);
    /* 0x073FB8 move.l $20(a4),$1c(a3) ; 0x073FBE move.w $19e(a4),$2(a3) */
    wr32(m, a3 + 0x001Cu, rd32(m, a4 + 0x0020u));
    wr16(m, a3 + 0x0002u, rd16(m, a4 + 0x019Eu));
    /* 0x073FC4 movem.l $190(a4),d0-d1 ; 0x073FCA move.l $10(a4),d2 ; 0x073FCE addi.l #$400,d2 */
    d0 = rd32(m, a4 + 0x0190u);
    d1 = rd32(m, a4 + 0x0194u);
    d2 = rd32(m, a4 + 0x0010u) + 0x00000400u;
    /* 0x073FD4 movem.l d0-d2,$8(a3) */
    wr32(m, a3 + 0x0008u, d0);
    wr32(m, a3 + 0x000Cu, d1);
    wr32(m, a3 + 0x0010u, d2);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    /* 0x073FDA subi.l #$8,$18(a3) ; 0x073FE2 cmpi.l #$ffffff00,$18(a3) ; 0x073FEA bge.w $740a0 */
    d0 = rd32(m, a3 + 0x0018u) - 8u;
    wr32(m, a3 + 0x0018u, d0);
    if ((int32_t)d0 < -0x0100) {
        /* 0x073FEE (no capture reaches it yet, not counted) */
        wr32(m, a3 + 0x0018u, 0xFFFFFF00u);
        wr32(m, a3 + 0x0004u, 0x00074002u);
    }

    /* 0x073FEA / 0x073FFE -> 0x0740A0 */
    return Gl_0740A0(m, r);
}
