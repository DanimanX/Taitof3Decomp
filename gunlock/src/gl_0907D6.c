/* ROM 0x0907D6: spawn the two 0x300-byte sub-objects of the object at A4
 * (left at D0-0x3340/D1-0x1e00, right at D0+0x3340/D1-0x1e00) with type 0x18. */
#include "gl_auto.h"

int Gl_0907D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x154u, 0xFFFFFFFFu);          /* 0x0907D6 */
    wr32(m, a4 + 0x158u, 0xFFFFFFFFu);          /* 0x0907DE */
    r->d[0] = rd32(m, a4 + 0x08u);             /* 0x0907E6 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] -= 0x3340u;                        /* 0x0907EC subi.l #$3340,d0 */
    r->d[1] -= 0x1E00u;                        /* 0x0907F2 addi.l #$ffffe200,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0018u;   /* 0x0907F8 move.w #$18,d3 */
    r->d[4] = 0x00010100u;                     /* 0x0907FC move.l #$10100,d4 */
    push_long(m, r, 0x00090808u);              /* 0x090802 jsr $3a42e.l */
    Gl_03A42E(m, r);
    if (r->a[1] == 0u) {                       /* 0x090808 beq.w $9083e (tst.l a1 at callee rts) (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                         /* 0x09083E rts */
        return 0;
    }
    wr32(m, r->a[1] + 0x60u, a4);              /* 0x09080C move.l a4,$60(a1) */
    wr32(m, a4 + 0x154u, r->a[1]);             /* 0x090810 move.l a1,$154(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);             /* 0x090814 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += 0x3340u;                        /* 0x09081A addi.l #$3340,d0 */
    r->d[1] -= 0x1E00u;                        /* 0x090820 addi.l #$ffffe200,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0018u;   /* 0x090826 move.w #$18,d3 */
    r->d[4] = 0u;                              /* 0x09082A moveq #$0,d4 */
    push_long(m, r, 0x00090832u);              /* 0x09082C jsr $3a42e.l */
    Gl_03A42E(m, r);
    if (r->a[1] == 0u) {                       /* 0x090832 beq.w $9083e (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                         /* 0x09083E rts */
        return 0;
    }
    wr32(m, r->a[1] + 0x60u, a4);              /* 0x090836 move.l a4,$60(a1) */
    wr32(m, a4 + 0x158u, r->a[1]);             /* 0x09083A move.l a1,$158(a4) */
    r->a[7] += 4u;                             /* 0x09083E rts */
    return 0;
}
