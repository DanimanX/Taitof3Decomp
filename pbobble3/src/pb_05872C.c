/* ROM 0x05872C: look up level tables via Pb_0587BC and 0x13A236/0x13A22E/0x13A2AE for A5+0x306E, store into A5+0x3066..0x306C, and jump to 0x12BB50 (ROM data). */
#include "pb_auto.h"

int Pb_05872C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t a0;
    uint16_t d0w;
    int rc;

    switch (r->pc) {
    case 0x0005877Au:
        goto L_05877A;
    default:
        break;
    }

    r->a[7] = save_sp;                              /* 0x05872C movem.l d0/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->a[0]);

    d0w = rd16(m, a5 + 0x306Eu);                    /* 0x058730 move.w $306e(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00058738u);                   /* 0x058734 bsr.w $587bc */
    if ((rc = Pb_0587BC(m, r)) < 0) {
        return rc;
    }

    wr16(m, a5 + 0x3068u, (uint16_t)r->d[0]);       /* 0x058738 move.w d0, $3068(a5) */
    wr16(m, a5 + 0x306Au, (uint16_t)r->d[1]);       /* 0x05873C move.w d1, $306a(a5) */

    d0w = rd16(m, a5 + 0x306Eu);                    /* 0x058740 move.w $306e(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a0 = 0x0013A236u;                               /* 0x058744 lea.l $13a236.l, a0 */
    wr16(m, a5 + 0x3066u, rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 2))); /* 0x05874A move.w (a0, d0.w * 2), $3066(a5) */

    a0 = 0x0013A22Eu;                               /* 0x058750 lea.l $13a22e.l, a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x058756 movea.l (a0, d0.w * 4), a0 */
    d0w = (uint16_t)rd8(m, a0);                     /* 0x05875A..0x05875C move.b (a0), d0 ; andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 + 0x306Cu, d0w);                     /* 0x058760 move.w d0, $306c(a5) */

    a0 = 0x0013A2AEu;                               /* 0x058764 lea.l $13a2ae.l, a0 */
    r->a[0] = a0;
    push_long(m, r, 0x0040B05Au);                   /* 0x05876A move.l #$40b05a, -(a7) */
    push_long(m, r, rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4))); /* 0x058770 move.l (a0, d0.w * 4), -(a7) */
    push_long(m, r, 0x0005877Au);                   /* 0x058774 jsr $12bb50.l (ROM data, not code) */
    r->pc = 0x0012BB50u;
    return 0;

L_05877A:
    r->a[7] += 8u;                                  /* 0x05877A addq.w #$8, a7 */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x05877C movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->pc = rd32(m, r->a[7]);                       /* 0x058780 rts */
    r->a[7] += 4u;
    return 0;
}
