/* ROM 0x0358B6: initialize D0.w=0x1E and check signed word A3+0x62 against 0x0F; if less, save D0.l, update A2+0x67 via Kk_02A770, clear A2+0x58, and yield via 0x02A8A2; else set A2+0x58=1 and yield via 0x02A8A2 (jsr $A86). */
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

int Kk_0358B6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0358E2u: goto L_0358E2;
    case 0x0358DAu: goto L_0358DA;
    case 0x0358EEu: goto L_0358EE;
    case 0x03590Cu: goto L_03590C;
    default: goto L_0358B6;
    }

L_0358B6:
    r->d[0] = set_word(r->d[0], 0x1Eu);                                /* 0x0358B6 move.w #$1e, d0 */
L_0358BA:
    if ((int16_t)rd16(m, r->a[3] + 0x62u) >= 0xF) goto L_0358E2;       /* 0x0358BA cmpi.w #$f, $62(a3); 0x0358C0 bge.b $358e2 */
    push_long(m, r, r->d[0]);                                          /* 0x0358C2 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x1Eu);                                /* 0x0358C6 move.w #$1e, d0 */
    push_long(m, r, 0x0358D0u);                                        /* 0x0358CA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0358D0 clr.w $58(a2) */
    push_long(m, r, 0x0358DAu);                                        /* 0x0358D4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0358DA:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x0358DA movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));   /* 0x0358DE dbra d0, $358ba */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_0358BA;                   /* 0x0358DE dbra d0, $358ba */
L_0358E2:
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x0358E2 move.w #$1, $58(a2) */
    push_long(m, r, 0x0358EEu);                                        /* 0x0358E8 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0358EE:
    if ((int16_t)r->d[2] >= 0xC0) {                                    /* 0x0358EE cmpi.w #$c0, d2; 0x0358F2 blt.w $35902 */
        if ((r->d[6] & 0x20000000u) != 0u) goto L_0358E2;              /* 0x0358F6 btst.b #$1d, d6; 0x0358FA bne.w $358e2 */
        return leave(r, 0x0337C8u);                                    /* 0x0358FE bra.w $337c8 */
    }
    r->d[0] = set_word(r->d[0], 0x1Fu);                                /* 0x035902 move.w #$1f, d0 */
    push_long(m, r, 0x03590Cu);                                        /* 0x035906 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03590C:
    return leave(r, 0x0337C8u);                                        /* 0x03590C bra.w $337c8 */
}
