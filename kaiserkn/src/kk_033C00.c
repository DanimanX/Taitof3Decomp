/* ROM 0x033C00: AI handlers 0x033C00-0x033C25 (reached by call 0x033C14), ending in 0x033C36 */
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

/* ROM 0x02ABB0: walk forward/backward until |dx| reaches D0.w; up to its first yield. */
static int s_02ABB0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d2w = (uint16_t)r->d[2];
    if (d2w == d0w) return Kk_02A516(m, r);                            /* 0x02ABB0 cmp.w d0, d2; 0x02ABB4 beq.w $2a516 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x02ABB8 / 0x02ABEC swap d0 */
    push_long(m, r, r->d[0]);                                          /* 0x02ABBA / 0x02ABEE move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, d2w > d0w ? 1u : 2u);                     /* 0x02ABF0 move.w #$1, $58(a2) / 0x02ABBC move.w #$2, $58(a2) */
    push_long(m, r, d2w > d0w ? 0x02ABFAu : 0x02ABC6u);                /* 0x02ABF6 / 0x02ABC2 jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

/* ROM 0x02AC2E: done (D0 = -1) when |D2.w| <= D0.w, else walk; r->pc = 0x000A86 when it yields. */
static int s_02AC2E(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)r->d[2] < 0) r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]); /* 0x02AC2E tst.w d2; 0x02AC32 neg.w d2 */
    if ((uint16_t)r->d[2] <= (uint16_t)r->d[0]) return Kk_02A516(m, r); /* 0x02AC34 cmp.w d0, d2; 0x02AC36 bls.w $2a516 */
    return s_02ABB0(m, r);                                             /* 0x02AC3A bra.w $2abb0 */
}

int Kk_033C00(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033C1Au: goto L_033C1A;
    case 0x033C36u: goto L_033C36;
    default: goto L_033C00;
    }

L_033C00:
    wr32(m, r->a[2] + 0x134u, r->a[0]);                                /* 0x033C00 move.l a0, $134(a2) */
L_033C04:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 2u));                /* 0x033C04 move.w $2(a1), d0 */
    r->d[0] = r->d[0] & 0xFFFFu;                                       /* 0x033C08 andi.l #$ffff, d0 */
    r->d[0] = r->d[0] + 0xC00000u;                                     /* 0x033C0E addi.l #$c00000, d0 */
    push_long(m, r, 0x033C1Au);                                        /* 0x033C14 jsr $2ac2e.l */
    if (s_02AC2E(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033C1A:
    if ((r->sr & 8u) == 0u) {                                          /* 0x033C1A bmi.b $33c22 */
        if ((r->sr & 4u) != 0u) goto L_033C36;                         /* 0x033C1C beq.b $33c36 */
        goto L_033C04;                                                 /* 0x033C1E bra.w $33c04 */
    }
    r->a[0] = rd32(m, r->a[2] + 0x134u);                               /* 0x033C22 movea.l $134(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                     /* 0x033C26 move.w (a1), d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x033C28 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x033C2A move.w (a0), d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                                   /* 0x033C2C move.l $2(a0), d1 */
    push_long(m, r, 0x033C36u);                                        /* 0x033C30 jsr $2aa50.l */
    r->pc = 0x02AA50u;
    if (Kk_02AA50(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033C36:
    return rts(m, r);                                                  /* 0x033C36 rts */
}
