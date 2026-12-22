/* ROM 0x014016: choose attack animation according to horizontal velocity. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_014016(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x014070u: goto L_014070;   /* other entry of this span */
    case 0x014020u: goto L_014020;
    case 0x014040u: goto L_014040;
    case 0x014052u: goto L_014052;
    case 0x01407Au: goto L_01407A;
    case 0x01409Au: goto L_01409A;
    case 0x0140ACu: goto L_0140AC;
    default: goto L_014016;
    }

L_014016:
    if ((int8_t)rd8(m, r->a[2]) >= 0) return leave(r, 0x013D30u);      /* 0x014016 tst.b (a2); 0x014018 bpl.w $13d30 */
    push_long(m, r, 0x014020u);                                        /* 0x01401C jsr $74ee.w */
    return leave(r, 0x0074EEu);
L_014020:
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) {                        /* 0x014020 btst.b #$5, $1(a2); 0x014026 beq.b $14032 */
        wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & ~ 0x20u)); /* 0x014028 bclr.b #$5, $1(a2) */
        return leave(r, 0x013A98u);                                    /* 0x01402E bra.w $13a98 */
    }
    push_long(m, r, r->d[0]);                                          /* 0x014032 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xAEu);                                /* 0x014036 move.w #$ae, d0 */
    push_long(m, r, 0x014040u);                                        /* 0x01403A jsr $7c16.l */
    return leave(r, 0x007C16u);
L_014040:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x014040 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                          /* 0x014044 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x18u);                                /* 0x014048 move.w #$18, d0 */
    push_long(m, r, 0x014052u);                                        /* 0x01404C jsr $7c16.l */
    return leave(r, 0x007C16u);
L_014052:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x014052 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (rd32(m, r->a[2] + 0x34u) == 0u) {                              /* 0x014056 tst.l $34(a2); 0x01405A bne.b $14066 */
        wr16(m, r->a[2] + 0x5Au, 0x36u);                               /* 0x01405C move.w #$36, $5a(a2) */
        return leave(r, 0x005CC0u);                                    /* 0x014062 jmp $5cc0.w */
    }
    wr16(m, r->a[2] + 0x5Au, 0x40u);                                   /* 0x014066 move.w #$40, $5a(a2) */
    return leave(r, 0x005CC0u);                                        /* 0x01406C jmp $5cc0.w */
L_014070:
    if ((int8_t)rd8(m, r->a[2]) >= 0) return leave(r, 0x013D96u);      /* 0x014070 tst.b (a2); 0x014072 bpl.w $13d96 */
    push_long(m, r, 0x01407Au);                                        /* 0x014076 jsr $74ee.w */
    return leave(r, 0x0074EEu);
L_01407A:
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) {                        /* 0x01407A btst.b #$5, $1(a2); 0x014080 beq.b $1408c */
        wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & ~ 0x20u)); /* 0x014082 bclr.b #$5, $1(a2) */
        return leave(r, 0x013A98u);                                    /* 0x014088 bra.w $13a98 */
    }
    push_long(m, r, r->d[0]);                                          /* 0x01408C movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xAEu);                                /* 0x014090 move.w #$ae, d0 */
    push_long(m, r, 0x01409Au);                                        /* 0x014094 jsr $7c16.l */
    return leave(r, 0x007C16u);
L_01409A:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x01409A movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                          /* 0x01409E movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x19u);                                /* 0x0140A2 move.w #$19, d0 */
    push_long(m, r, 0x0140ACu);                                        /* 0x0140A6 jsr $7c16.l */
    return leave(r, 0x007C16u);
L_0140AC:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x0140AC movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (rd32(m, r->a[2] + 0x34u) == 0u) {                              /* 0x0140B0 tst.l $34(a2); 0x0140B4 bne.b $140c0 */
        wr16(m, r->a[2] + 0x5Au, 0x37u);                               /* 0x0140B6 move.w #$37, $5a(a2) */
        return leave(r, 0x005CCCu);                                    /* 0x0140BC jmp $5ccc.w */
    }
    wr16(m, r->a[2] + 0x5Au, 0x41u);                                   /* 0x0140C0 move.w #$41, $5a(a2) */
    return leave(r, 0x005CCCu);                                        /* 0x0140C6 jmp $5ccc.w */
}
