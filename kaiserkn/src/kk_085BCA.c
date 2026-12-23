/* ROM 0x085BCA: rest of the task start 0x085BBC: copy the 0x28 bytes at 0x085F24 to A2 and point A3 / A4 at the start and the end of the copy, then go on at 0x085BE6. The task resumes at 0x085BE0, without the copy. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_085BCA(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00085BE0u) goto L_085BE0;                            /* resume address set at 0x085BC2 */
    r->d[7] = 0u;                                                       /* 0x085BCA moveq #$0, d7 */
    r->a[0] = 0x00085F24u;                                              /* 0x085BCC lea.l $85f24.l, a0 */
    r->a[3] = r->a[2];                                                  /* 0x085BD2 movea.l a2, a3 */
    r->a[4] = r->a[2] + 0x28u;                                          /* 0x085BD4 lea.l $28(a2), a4 */
L_085BD8:
    wr32(m, r->a[3], rd32(m, r->a[0]));                                 /* 0x085BD8 move.l (a0)+, (a3)+ */
    wr32(m, r->a[3] + 4u, rd32(m, r->a[0] + 4u));                       /* 0x085BDA move.l (a0)+, (a3)+ */
    r->a[0] += 8u;
    r->a[3] += 8u;
    if (r->a[3] < r->a[4]) goto L_085BD8;                               /* 0x085BDC cmpa.l a4, a3 ; 0x085BDE bcs.b $85bd8 */
L_085BE0:
    r->a[3] = r->a[2];                                                  /* 0x085BE0 movea.l a2, a3 */
    r->a[4] = r->a[2] + 0x28u;                                          /* 0x085BE2 lea.l $28(a2), a4 */
    return leave(r, 0x085BE6u);
}
