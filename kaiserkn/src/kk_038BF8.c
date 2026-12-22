/* ROM 0x038BF8: AI aggressiveness check via Kk_02AE04 (on miss update A2+0x11E from 0x038E7C and exit to 0x037B98); else roll PRNG mod 4 and check opponent state A3+0x5C and range D2.w/D3.w, exiting to 0x037B98 or yielding at 0x000A86 via Kk_02A770/0x02A8A2 or Kk_02A96A. */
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

int Kk_038BF8(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038C30u: goto L_038C30;
    case 0x038C3Cu: goto L_038C3C;
    case 0x038C64u: goto L_038C64;
    case 0x038C70u: goto L_038C70;
    default: goto L_038BF8;
    }

L_038BF8:
    push_long(m, r, 0x038BFEu);                                        /* 0x038BF8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_038E6C;                        /* 0x038BFE beq.w $38e6c */
L_038C02:
    push_long(m, r, 0x038C06u);                                        /* 0x038C02 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x038C06 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_038C40;                        /* 0x038C0A beq.b $38c40 */
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x037B98u);    /* 0x038C0C tst.w $5c(a3); 0x038C10 beq.w $37b98 */
    if ((uint16_t)r->d[2] <= 0x5Eu) {                                  /* 0x038C14 cmpi.w #$5e, d2; 0x038C18 bhi.b $38c20 */
        if ((int16_t)r->d[3] <= 0x54) goto L_038C32;                   /* 0x038C1A cmpi.w #$54, d3; 0x038C1E ble.b $38c32 */
    }
    push_long(m, r, 0x038C26u);                                        /* 0x038C20 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038C26 clr.w $58(a2) */
    push_long(m, r, 0x038C30u);                                        /* 0x038C2A jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038C30:
    goto L_038C02;                                                     /* 0x038C30 bra.b $38c02 */
L_038C32:
    r->d[0] = set_word(r->d[0], 0x36u);                                /* 0x038C32 move.w #$36, d0 */
    push_long(m, r, 0x038C3Cu);                                        /* 0x038C36 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038C3C:
    return leave(r, 0x037B98u);                                        /* 0x038C3C bra.w $37b98 */
L_038C40:
    if (rd16(m, r->a[3] + 0x5Cu) == 0u) return leave(r, 0x037B98u);    /* 0x038C40 tst.w $5c(a3); 0x038C44 beq.w $37b98 */
    if ((uint16_t)r->d[2] <= 0x5Eu) {                                  /* 0x038C48 cmpi.w #$5e, d2; 0x038C4C bhi.b $38c54 */
        if ((int16_t)r->d[3] <= 0x58) goto L_038C66;                   /* 0x038C4E cmpi.w #$58, d3; 0x038C52 ble.b $38c66 */
    }
    push_long(m, r, 0x038C5Au);                                        /* 0x038C54 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038C5A clr.w $58(a2) */
    push_long(m, r, 0x038C64u);                                        /* 0x038C5E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038C64:
    goto L_038C40;                                                     /* 0x038C64 bra.b $38c40 */
L_038C66:
    r->d[0] = set_word(r->d[0], 0x3Du);                                /* 0x038C66 move.w #$3d, d0 */
    push_long(m, r, 0x038C70u);                                        /* 0x038C6A jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038C70:
    return leave(r, 0x037B98u);                                        /* 0x038C70 bra.w $37b98 */
L_038E6C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x038E6C move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x038E70 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x038E7Cu + (uint32_t)(int16_t)r->d[0])); /* 0x038E72 move.w $38e7c(pc, d0.w), $11e(a2) */
    return leave(r, 0x037B98u);                                        /* 0x038E78 bra.w $37b98 */
}
