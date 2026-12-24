/* ROM 0x03268C: wait for active projectile via Kk_032042, compute range threshold via 0x02ADD8, and return -1 in D0.w if 8-frame projected delta <= threshold. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_03268C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0326AEu: goto L_0326AE;
    case 0x0326E2u: goto L_0326E2;
    default: goto L_03268C;
    }

L_03268C:
    wr16(m, r->a[2] + 0x132u, 0x60u);                                  /* 0x03268C move.w #$60, $132(a2) */
L_032692:
    push_long(m, r, 0x032698u);                                        /* 0x032692 jsr $32042.l */
    if (Kk_032042(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_0326B2;                           /* 0x032698 bmi.w $326b2 */
    wr16(m, r->a[2] + 0x132u, (uint16_t)(rd16(m, r->a[2] + 0x132u) - 1u)); /* 0x03269C subq.w #$1, $132(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x132u) < 0) goto L_0326EC;         /* 0x0326A0 bmi.w $326ec */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0326A4 clr.w $58(a2) */
    push_long(m, r, 0x0326AEu);                                        /* 0x0326A8 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_0326AE:
    goto L_032692;                                                     /* 0x0326AE bra.w $32692 */
L_0326B2:
    push_long(m, r, 0x0326B8u);                                        /* 0x0326B2 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x132u, (uint16_t)r->d[0]);                      /* 0x0326B8 move.w d0, $132(a2) */
L_0326BC:
    push_long(m, r, 0x0326C2u);                                        /* 0x0326BC jsr $32042.l */
    if (Kk_032042(m, r) < 0) return -1;
    if (((int8_t)rd8(m, r->a[0] + 1u) < 0 ? (uint16_t)r->d[0] : rd8(m, r->a[0] + 1u)) == 0u) goto L_0326EC; /* 0x0326C2 beq.w $326ec */
    r->d[0] = set_word(r->d[0], 8u);                                   /* 0x0326C6 move.w #$8, d0 */
    push_long(m, r, 0x0326D0u);                                        /* 0x0326CA jsr $2ac72.l */
    if (Kk_02AC72(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[2] + 0x132u)) goto L_0326E6; /* 0x0326D0 cmp.w $132(a2), d0; 0x0326D4 ble.w $326e6 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0326D8 clr.w $58(a2) */
    push_long(m, r, 0x0326E2u);                                        /* 0x0326DC jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_0326E2:
    goto L_0326BC;                                                     /* 0x0326E2 bra.w $326bc */
L_0326E6:
    r->d[0] = set_word(r->d[0], 0xFFFFu);                              /* 0x0326E6 move.w #$ffff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x0326EA rts */
L_0326EC:
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x0326EC move.w #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x0326F0 rts */
}
