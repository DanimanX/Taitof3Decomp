/* ROM 0x034BEA: wait for active projectile via Kk_0347FC, compute range threshold via 0x02ADD8, and return -1 in D0.w if 4-frame projected delta <= threshold. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_034BEA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x034C0Cu: goto L_034C0C;
    case 0x034C40u: goto L_034C40;
    default: goto L_034BEA;
    }

L_034BEA:
    wr16(m, r->a[2] + 0x132u, 0x60u);                                  /* 0x034BEA move.w #$60, $132(a2) */
L_034BF0:
    push_long(m, r, 0x034BF6u);                                        /* 0x034BF0 jsr $347fc.l */
    if (Kk_0347FC(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) goto L_034C10;                           /* 0x034BF6 bmi.w $34c10 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x034BFA clr.w $58(a2) */
    wr16(m, r->a[2] + 0x132u, (uint16_t)(rd16(m, r->a[2] + 0x132u) - 1u)); /* 0x034BFE subq.w #$1, $132(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x132u) < 0) goto L_034C4A;         /* 0x034C02 bmi.w $34c4a */
    push_long(m, r, 0x034C0Cu);                                        /* 0x034C06 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034C0C:
    goto L_034BF0;                                                     /* 0x034C0C bra.w $34bf0 */
L_034C10:
    push_long(m, r, 0x034C16u);                                        /* 0x034C10 jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x132u, (uint16_t)r->d[0]);                      /* 0x034C16 move.w d0, $132(a2) */
L_034C1A:
    push_long(m, r, 0x034C20u);                                        /* 0x034C1A jsr $347fc.l */
    if (Kk_0347FC(m, r) < 0) return -1;
    if (((int8_t)rd8(m, r->a[0] + 1u) < 0 ? (uint16_t)r->d[0] : rd8(m, r->a[0] + 1u)) == 0u) goto L_034C4A; /* 0x034C20 beq.w $34c4a */
    r->d[0] = set_word(r->d[0], 4u);                                   /* 0x034C24 move.w #$4, d0 */
    push_long(m, r, 0x034C2Eu);                                        /* 0x034C28 jsr $2ac72.l */
    if (Kk_02AC72(m, r) < 0) return -1;
    if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[2] + 0x132u)) goto L_034C44; /* 0x034C2E cmp.w $132(a2), d0; 0x034C32 ble.w $34c44 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x034C36 clr.w $58(a2) */
    push_long(m, r, 0x034C40u);                                        /* 0x034C3A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_034C40:
    goto L_034C1A;                                                     /* 0x034C40 bra.w $34c1a */
L_034C44:
    r->d[0] = set_word(r->d[0], 0xFFFFu);                              /* 0x034C44 move.w #$ffff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x034C48 rts */
L_034C4A:
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x034C4A move.w #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x034C4E rts */
}
