/* ROM 0x016E86: close and distant attack selection and sounds. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_016E86(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x016E90u: goto L_016E90;   /* other entry of this span */
    case 0x016EF6u: goto L_016EF6;   /* other entry of this span */
    case 0x016E9Eu: goto L_016E9E;
    case 0x016EBEu: goto L_016EBE;
    case 0x016ED0u: goto L_016ED0;
    case 0x016ED8u: goto L_016ED8;
    case 0x016EDCu: goto L_016EDC;
    case 0x016F04u: goto L_016F04;
    case 0x016F24u: goto L_016F24;
    case 0x016F2Cu: goto L_016F2C;
    case 0x016F30u: goto L_016F30;
    case 0x016F44u: goto L_016F44;
    case 0x016F60u: goto L_016F60;
    default: goto L_016E86;
    }

L_016E86:
    wr16(m, r->a[2] + 0x5Au, 0x17u);                                   /* 0x016E86 move.w #$17, $5a(a2) */
    return leave(r, 0x005B72u);                                        /* 0x016E8C jmp $5b72.w */
L_016E90:
    if ((rd8(m, r->a[2]) & 0x80u) != 0u) return leave(r, 0x017122u);   /* 0x016E90 btst.b #$7, $0(a2); 0x016E96 bne.w $17122 */
    push_long(m, r, 0x016E9Eu);                                        /* 0x016E9A jsr $6a32.w */
    return leave(r, 0x006A32u);
L_016E9E:
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) {                        /* 0x016E9E btst.b #$5, $1(a2); 0x016EA4 beq.b $16eb0 */
        wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & ~ 0x20u)); /* 0x016EA6 bclr.b #$5, $1(a2) */
        return leave(r, 0x016B3Eu);                                    /* 0x016EAC bra.w $16b3e */
    }
    push_long(m, r, r->d[0]);                                          /* 0x016EB0 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xAEu);                                /* 0x016EB4 move.w #$ae, d0 */
    push_long(m, r, 0x016EBEu);                                        /* 0x016EB8 jsr $7c16.l */
    return leave(r, 0x007C16u);
L_016EBE:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x016EBE movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                          /* 0x016EC2 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x5Bu);                                /* 0x016EC6 move.w #$5b, d0 */
    push_long(m, r, 0x016ED0u);                                        /* 0x016ECA jsr $7c16.l */
    return leave(r, 0x007C16u);
L_016ED0:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x016ED0 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x016ED8u);                                        /* 0x016ED4 jsr $76f0.w */
    return leave(r, 0x0076F0u);
L_016ED8:
    push_long(m, r, 0x016EDCu);                                        /* 0x016ED8 jsr $7722.w */
    return leave(r, 0x007722u);
L_016EDC:
    if ((int16_t)r->d[0] > 0x49) {                                     /* 0x016EDC cmpi.w #$49, d0; 0x016EE0 ble.b $16eec */
        wr16(m, r->a[2] + 0x5Au, 0x22u);                               /* 0x016EE2 move.w #$22, $5a(a2) */
        return leave(r, 0x005B76u);                                    /* 0x016EE8 jmp $5b76.w */
    }
    wr16(m, r->a[2] + 0x5Au, 0x18u);                                   /* 0x016EEC move.w #$18, $5a(a2) */
    return leave(r, 0x005B76u);                                        /* 0x016EF2 jmp $5b76.w */
L_016EF6:
    if ((rd8(m, r->a[2]) & 0x80u) != 0u) return leave(r, 0x017166u);   /* 0x016EF6 btst.b #$7, $0(a2); 0x016EFC bne.w $17166 */
    push_long(m, r, 0x016F04u);                                        /* 0x016F00 jsr $6a32.w */
    return leave(r, 0x006A32u);
L_016F04:
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) {                        /* 0x016F04 btst.b #$5, $1(a2); 0x016F0A beq.b $16f16 */
        wr8(m, r->a[2] + 1u, (uint8_t)(rd8(m, r->a[2] + 1u) & ~ 0x20u)); /* 0x016F0C bclr.b #$5, $1(a2) */
        return leave(r, 0x016B3Eu);                                    /* 0x016F12 bra.w $16b3e */
    }
    push_long(m, r, r->d[0]);                                          /* 0x016F16 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xAEu);                                /* 0x016F1A move.w #$ae, d0 */
    push_long(m, r, 0x016F24u);                                        /* 0x016F1E jsr $7c16.l */
    return leave(r, 0x007C16u);
L_016F24:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x016F24 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x016F2Cu);                                        /* 0x016F28 jsr $76f0.w */
    return leave(r, 0x0076F0u);
L_016F2C:
    push_long(m, r, 0x016F30u);                                        /* 0x016F2C jsr $7722.w */
    return leave(r, 0x007722u);
L_016F30:
    if ((int16_t)r->d[0] <= 0x55) goto L_016F52;                       /* 0x016F30 cmpi.w #$55, d0; 0x016F34 ble.b $16f52 */
    push_long(m, r, r->d[0]);                                          /* 0x016F36 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x59u);                                /* 0x016F3A move.w #$59, d0 */
    push_long(m, r, 0x016F44u);                                        /* 0x016F3E jsr $7c16.l */
    return leave(r, 0x007C16u);
L_016F44:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x016F44 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, r->a[2] + 0x5Au, 0x23u);                                   /* 0x016F48 move.w #$23, $5a(a2) */
    return leave(r, 0x005B7Au);                                        /* 0x016F4E jmp $5b7a.w */
L_016F52:
    push_long(m, r, r->d[0]);                                          /* 0x016F52 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x5Fu);                                /* 0x016F56 move.w #$5f, d0 */
    push_long(m, r, 0x016F60u);                                        /* 0x016F5A jsr $7c16.l */
    return leave(r, 0x007C16u);
L_016F60:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x016F60 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr16(m, r->a[2] + 0x5Au, 0x19u);                                   /* 0x016F64 move.w #$19, $5a(a2) */
    return leave(r, 0x005B7Au);                                        /* 0x016F6A jmp $5b7a.w */
}
