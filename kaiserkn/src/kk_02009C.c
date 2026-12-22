/* ROM 0x02009C: Reset motion and select either of two action states. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02009C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002017Cu: goto L_02017C;   /* other entry of this span */
    case 0x000200A6u: goto L_0200A6;
    case 0x00020186u: goto L_020186;
    default: goto L_02009C;
    }

L_02009C:
    wr16(m, r->a[2] + 0x5Au, 0x4Au);                                   /* 0x02009C move.w #$4a, $5a(a2) */
    push_long(m, r, 0x000200A6u);                                        /* 0x0200A2 jsr $66d0.w */
    return leave(r, 0x000066D0u);
L_0200A6:
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x0200A6 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x0200AA clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x0200AE clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x0200B2 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x0200B6 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x10u, 0xBu);                                    /* 0x0200BA move.w #$b, $10(a2) */
    return leave(r, 0x000200C0u);
L_02017C:
    wr16(m, r->a[2] + 0x5Au, 0x4Bu);                                   /* 0x02017C move.w #$4b, $5a(a2) */
    push_long(m, r, 0x00020186u);                                        /* 0x020182 jsr $66d0.w */
    return leave(r, 0x000066D0u);
L_020186:
    wr32(m, r->a[2] + 0x34u, 0u);                                      /* 0x020186 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                      /* 0x02018A clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                      /* 0x02018E clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                      /* 0x020192 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x020196 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x10u, 0xBu);                                    /* 0x02019A move.w #$b, $10(a2) */
    r->d[7] = 0u;                                                      /* 0x0201A0 moveq #$0, d7 */
    if ((rd8(m, r->a[2] + 2u) & 0x8u) == 0u) return leave(r, 0x000201AEu); /* 0x0201A2 btst.b #$3, $2(a2); 0x0201A8 beq.b $201ae */
    return leave(r, 0x0000000Cu);                                        /* 0x0201AA jmp $c.w */
}
