/* ROM 0x013BF2: attack selection with close-range throw check. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_013BF2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x013C46u: goto L_013C46;   /* other entry of this span */
    case 0x013C00u: goto L_013C00;
    case 0x013C20u: goto L_013C20;
    case 0x013C28u: goto L_013C28;
    case 0x013C2Cu: goto L_013C2C;
    case 0x013C54u: goto L_013C54;
    case 0x013C6Au: goto L_013C6A;
    case 0x013C78u: goto L_013C78;
    case 0x013C8Cu: goto L_013C8C;
    case 0x013C94u: goto L_013C94;
    case 0x013C98u: goto L_013C98;
    default: goto L_013BF2;
    }

L_013BF2:
    if ((rd8(m, r->a[2]) & 0x80u) != 0u) return leave(r, 0x013F2Cu);   /* 0x013BF2 btst.b #$7, $0(a2); 0x013BF8 bne.w $13f2c */
    push_long(m, r, 0x013C00u);                                        /* 0x013BFC jsr $6a32.w */
    return leave(r, 0x006A32u);
L_013C00:
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) {                        /* 0x013C00 btst.b #$5, $1(a2); 0x013C06 beq.b $13c12 */
        wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & ~ 0x20u)); /* 0x013C08 bclr.b #$5, $1(a2) */
        return leave(r, 0x013A98u);                                    /* 0x013C0E bra.w $13a98 */
    }
    push_long(m, r, r->d[0]);                                          /* 0x013C12 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xABu);                                /* 0x013C16 move.w #$ab, d0 */
    push_long(m, r, 0x013C20u);                                        /* 0x013C1A jsr $7c16.l */
    return leave(r, 0x007C16u);
L_013C20:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x013C20 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x013C28u);                                        /* 0x013C24 jsr $76f0.w */
    return leave(r, 0x0076F0u);
L_013C28:
    push_long(m, r, 0x013C2Cu);                                        /* 0x013C28 jsr $7722.w */
    return leave(r, 0x007722u);
L_013C2C:
    if ((int16_t)r->d[0] > 0x42) {                                     /* 0x013C2C cmpi.w #$42, d0; 0x013C30 ble.b $13c3c */
        wr16(m, r->a[2] + 0x5Au, 0x1Fu);                               /* 0x013C32 move.w #$1f, $5a(a2) */
        return leave(r, 0x005BF0u);                                    /* 0x013C38 jmp $5bf0.w */
    }
    wr16(m, r->a[2] + 0x5Au, 0x15u);                                   /* 0x013C3C move.w #$15, $5a(a2) */
    return leave(r, 0x005BF0u);                                        /* 0x013C42 jmp $5bf0.w */
L_013C46:
    if ((rd8(m, r->a[2]) & 0x80u) != 0u) return leave(r, 0x013F74u);   /* 0x013C46 btst.b #$7, $0(a2); 0x013C4C bne.w $13f74 */
    push_long(m, r, 0x013C54u);                                        /* 0x013C50 jsr $6a32.w */
    return leave(r, 0x006A32u);
L_013C54:
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) {                        /* 0x013C54 btst.b #$5, $1(a2); 0x013C5A beq.b $13c66 */
        wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & ~ 0x20u)); /* 0x013C5C bclr.b #$5, $1(a2) */
        return leave(r, 0x013A98u);                                    /* 0x013C62 bra.w $13a98 */
    }
    push_long(m, r, 0x013C6Au);                                        /* 0x013C66 jsr $7722.w */
    return leave(r, 0x007722u);
L_013C6A:
    if ((int16_t)r->d[0] > 0x44) goto L_013C7E;                        /* 0x013C6A cmpi.w #$44, d0; 0x013C6E bgt.b $13c7e */
    r->d[0] = 0xBu;                                                    /* 0x013C70 moveq #$b, d0 */
    r->d[1] = 0u;                                                      /* 0x013C72 moveq #$0, d1 */
    push_long(m, r, 0x013C78u);                                        /* 0x013C74 jsr $7a58.w */
    return leave(r, 0x007A58u);
L_013C78:
    if ((int16_t)r->d[0] >= 0) return leave(r, 0x0147B8u);             /* 0x013C78 tst.w d0; 0x013C7A bpl.w $147b8 */
L_013C7E:
    push_long(m, r, r->d[0]);                                          /* 0x013C7E movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xACu);                                /* 0x013C82 move.w #$ac, d0 */
    push_long(m, r, 0x013C8Cu);                                        /* 0x013C86 jsr $7c16.l */
    return leave(r, 0x007C16u);
L_013C8C:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x013C8C movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x013C94u);                                        /* 0x013C90 jsr $76f0.w */
    return leave(r, 0x0076F0u);
L_013C94:
    push_long(m, r, 0x013C98u);                                        /* 0x013C94 jsr $7722.w */
    return leave(r, 0x007722u);
L_013C98:
    if ((int16_t)r->d[0] > 0x4D) {                                     /* 0x013C98 cmpi.w #$4d, d0; 0x013C9C ble.b $13ca8 */
        wr16(m, r->a[2] + 0x5Au, 0x20u);                               /* 0x013C9E move.w #$20, $5a(a2) */
        return leave(r, 0x005B6Eu);                                    /* 0x013CA4 jmp $5b6e.w */
    }
    wr16(m, r->a[2] + 0x5Au, 0x16u);                                   /* 0x013CA8 move.w #$16, $5a(a2) */
    return leave(r, 0x005B6Eu);                                        /* 0x013CAE jmp $5b6e.w */
}
