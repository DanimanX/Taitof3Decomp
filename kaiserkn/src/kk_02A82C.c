/* ROM 0x02A82C: Wait for action 43, then refresh the recovery counter and status until the fighter can resume. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02A82C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02A83Cu: goto L_02A83C;
    case 0x02A834u: goto L_02A834;
    case 0x02A85Cu: goto L_02A85C;
    case 0x02A866u: goto L_02A866;
    case 0x02A86Cu: goto L_02A86C;
    default: goto L_02A82C;
    }

L_02A82C:
    push_word(m, r, 1u);                                               /* 0x02A82C move.w #$1, -(a7) */
    push_long(m, r, 0x02A834u);                                        /* 0x02A830 jsr $a86.w */
    return leave(r, 0x000A86u);
L_02A834:
    r->a[7] += 2u;                                                     /* 0x02A834 addq.l #$2, a7 */
    push_long(m, r, 0x02A83Cu);                                        /* 0x02A836 jsr ([$104, a2]) */
    return leave(r, rd32(m, r->a[2] + 0x104u));
L_02A83C:
    if (rd16(m, r->a[2] + 0x58u) != 0x2Bu) goto L_02A82C;              /* 0x02A83C cmpi.w #$2b, $58(a2); 0x02A842 bne.b $2a82c */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02A844 clr.w $58(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x110u));            /* 0x02A848 move.w $110(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));             /* 0x02A84C addq.w #$4, d0 */
L_02A84E:
    wr16(m, r->a[2] + 0x88u, (uint16_t)r->d[0]);                       /* 0x02A84E move.w d0, $88(a2) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x02A852 subq.w #$1, d0 */
    push_word(m, r, 1u);                                               /* 0x02A854 move.w #$1, -(a7) */
    push_long(m, r, 0x02A85Cu);                                        /* 0x02A858 jsr $a86.w */
    return leave(r, 0x000A86u);
L_02A85C:
    r->a[7] += 2u;                                                     /* 0x02A85C addq.l #$2, a7 */
    push_long(m, r, r->d[1]);                                          /* 0x02A85E movem.l d0-d1, -(a7) */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x02A866u);                                        /* 0x02A862 jsr $2a804(pc) */
    return leave(r, 0x02A804u);
L_02A866:
    push_long(m, r, 0x02A86Cu);                                        /* 0x02A866 jsr ([$104, a2]) */
    return leave(r, rd32(m, r->a[2] + 0x104u));
L_02A86C:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x02A86C movem.l (a7)+, d0-d1 */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[2]);                                        /* 0x02A870 move.l $0(a2), d7 */
    r->d[6] = rd32(m, r->a[3]);                                        /* 0x02A874 move.l $0(a3), d6 */
    if ((r->d[7] & 0x40000u) != 0u) return leave(r, 0x02A7EEu);        /* 0x02A878 btst.b #$12, d7; 0x02A87C bne.w $2a7ee */
    if ((r->d[7] & 0x1000u) != 0u) {                                   /* 0x02A880 btst.b #$c, d7; 0x02A884 beq.b $2a88e */
        if ((r->d[6] & 0x400u) == 0u) {                                /* 0x02A886 btst.b #$a, d6; 0x02A88A bne.b $2a88e */
            goto L_02A84E;                                             /* 0x02A88C bra.b $2a84e */
        }
    }
    wr16(m, r->a[2] + 0x66u, 0xFFFFu);                                 /* 0x02A88E move.w #$ffff, $66(a2) */
    wr16(m, r->a[2] + 0x68u, 0xFFFFu);                                 /* 0x02A894 move.w #$ffff, $68(a2) */
    push_long(m, r, rd32(m, r->a[2] + 0x10Cu));                        /* 0x02A89A move.l $10c(a2), -(a7) */
    return leave(r, 0x02A8BEu);                                        /* 0x02A89E bra.w $2a8be */
}
