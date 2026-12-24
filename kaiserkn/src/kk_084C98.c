/* ROM 0x084C98: update boss/stage-object effect step (calls 0x05C6D8/0x056CE4, draws layered sprites via 0x003E3C, and triggers sound via 0x096D0A). */
#include "kk_auto.h"

/* The callee refused: the ROM writes an error code and hangs at 0x003E26 (D0 not a sprite code) or 0x003E30 (list full) */
static int sprite_error(const f3mem_t *m, f3regs_t *r)
{
    r->pc = (uint16_t)r->d[0] >= 0x1527u ? 0x003E1Eu : 0x003E28u;
    return Kk_003E1E(m, r);
}

/* ROM 0x0024D6: clear the text layer and its attribute rows. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                          /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                   /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                          /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x0024F4 move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                         /* 0x0024F8 jmp $1fc6.l */
}

int Kk_084C98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    /* $10(a2) holds the handler of the effect: 0x084C98, 0x084CBC or 0x084CE6 */
    switch (r->pc) {
    case 0x00084CBCu: goto L_084CBC;
    case 0x00084CE6u: goto L_084CE6;
    case 0x00084CA0u: goto L_084CA0;
    default: break;
    }

    r->d[0] = 0u;                                                  /* 0x084C98 moveq #$0,d0 */
    push_long(m, r, 0x00084CA0u);                                  /* 0x084C9A jsr $5c6d8.l */
    if (Kk_05C6D8(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;                            /* the text is full: 0x056E24 yields */
L_084CA0:
    if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {                        /* 0x084CA0 tst.w d0 / 0x084CA2 bpl.w $84d3e */
        r->d[0] = set_word(r->d[0], 0xFF00u);                      /* 0x084CA6 move.w #$ff00,d0 */
        push_long(m, r, 0x00084CB0u);                              /* 0x084CAA jsr $5c3f8.l */
        if ((r->pc = 0x05C3F8u, Kk_05C3F8(m, r)) < 0) {
            return -1;
        }
        wr32(m, a2 + 0x10u, 0x00084CBCu);                          /* 0x084CB0 move.l #$84cbc,$10(a2) ; 0x084CB8 bra.w $84d3e */
    }
    goto L_084D3E;

L_084CBC:
    if (rd16(m, a2 + 0x14u) != 0u) {                               /* 0x084CBC..0x084CC0 tst.w $14(a2) ; beq.b $84cca */
        wr16(m, a2 + 0x14u, (uint16_t)(rd16(m, a2 + 0x14u) - 1u)); /* 0x084CC2..0x084CC6 subq.w #$1,$14(a2) ; bra.w $84d3e */
        goto L_084D3E;
    }
    r->d[0] = 0u;                                                  /* 0x084CCA moveq #$0,d0 */
    push_long(m, r, 0x00084CD2u);                                  /* 0x084CCC jsr $5c3f8.l */
    if ((r->pc = 0x05C3F8u, Kk_05C3F8(m, r)) < 0) {
        return -1;
    }
    if ((int16_t)(r->d[0] & 0xFFFFu) >= 0) {                       /* 0x084CD2..0x084CD4 tst.w d0 ; bpl.b $84d3e */
        goto L_084D3E;
    }
    push_long(m, r, 0x00084CDCu);                                  /* 0x084CD6 jsr $24d6.l */
    if (sKk_0024D6(m, r) < 0) {
        return -1;
    }
    wr32(m, a2 + 0x10u, 0x00084CE6u);                              /* 0x084CDC..0x084CE4 move.l #$84ce6,$10(a2) ; bra.b $84d3e */
    goto L_084D3E;

L_084CE6:
    wr16(m, a2 + 0x0Eu, 0x000Fu);                                  /* 0x084CE6 move.w #$f,$e(a2) */
    r->a[0] = 0x0062B000u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x084CEC..0x084CF2 lea.l $62b000.l,a0 ; adda.w -$7ef8(a5),a0 */
    r->d[0] = 0xB00CB00Cu;                                         /* 0x084CF6 move.l #$b00cb00c,d0 */
    for (int i = 0; i < 0x70; i++) {                               /* 0x084CFC move.w #$6f,d7 */
        wr32(m, r->a[0], r->d[0]);                                 /* 0x084D00..0x084D02 move.l d0,(a0)+ ; dbra d7,$84d00 */
        r->a[0] += 4u;
    }
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    wr32(m, a5 - 0x7EE4u, 0u);                                     /* 0x084D06 clr.l -$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, 0u);                                     /* 0x084D0A clr.l -$7eec(a5) */
    push_word(m, r, 0xC4E8u);                                      /* 0x084D0E move.w #$c4e8,-(a7) */
    push_long(m, r, 0x00610750u);                                  /* 0x084D12 pea.l $610750.l */
    push_long(m, r, 0x0010A472u);                                  /* 0x084D18 pea.l $10a472.l */
    push_long(m, r, 0x00084D24u);                                  /* 0x084D1E jsr $3fbe.l */
    if (Kk_003FBE(m, r) < 0) {
        return -1;
    }
    r->a[7] += 10u;                                                /* 0x084D24 lea.l $a(a7),a7 */
    wr16(m, a2 + 0x14u, 0x0019u);                                  /* 0x084D28 move.w #$19,$14(a2) */
    wr32(m, a2 - 0x0Cu, 0x00084912u);                              /* 0x084D2E move.l #$84912,-$c(a2) */
    wr32(m, a2 + 0x10u, 0x00084BF2u);                              /* 0x084D36 move.l #$84bf2,$10(a2) */

L_084D3E:;
    uint16_t idx = (uint16_t)(rd16(m, a2 + 0x0Cu) & 3u);           /* 0x084D3E moveq #$3,d0 / 0x084D40 and.w $c(a2),d0 */
    r->d[0] = rd16(m, 0x00084DC2u + (uint32_t)idx * 2u); /* 0x084D44 move.w $7c(a16,d0.w*2),d0 */
    uint16_t d2w = (uint16_t)(0x0150u - rd16(m, a5 - 0x7EC4u));    /* 0x084D4A move.w #$150,d2 / 0x084D4E sub.w -$7ec4(a5),d2 */
    uint16_t d3w = (uint16_t)(0x0100u - rd16(m, a5 - 0x7ECCu));    /* 0x084D52 move.w #$100,d3 / 0x084D56 sub.w -$7ecc(a5),d3 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = 0x0000FFFAu;                                         /* 0x084D5A move.l #$fffa,d4 */
    r->d[5] = set_word(r->d[5], 0x03F8u);                          /* 0x084D60 move.w #$3f8,d5 */
    push_long(m, r, 0x00084D6Au);                                  /* 0x084D64 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return sprite_error(m, r);

    r->d[0] = set_word(r->d[0], 0x1078u);                          /* 0x084D6A move.w #$1078,d0 */
    int16_t d6w = (int16_t)(rd16(m, a2 + 0x0Cu) & 0x3Fu);          /* 0x084D6E moveq #$3f,d6 / 0x084D70 and.w $c(a2),d6 */
    d6w = (int16_t)(d6w >> 1);                                     /* 0x084D74 asr.w #$1,d6 */
    uint16_t d7w = (uint16_t)(r->d[3] & 0xFFFFu);                  /* 0x084D76 move.w d3,d7 */
    r->d[7] = set_word(r->d[7], d7w);
    r->d[4] = 0x0000FFFBu;                                         /* 0x084D78 move.l #$fffb,d4 */
    r->d[5] = set_word(r->d[5], 0x03FAu);                          /* 0x084D7E move.w #$3fa,d5 */
    do {
        r->d[3] = set_word(r->d[3], (uint16_t)(d7w + (uint16_t)d6w)); /* 0x084D82 move.w d7,d3 / 0x084D84 add.w d6,d3 */
        push_long(m, r, 0x00084D8Cu);                              /* 0x084D86 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) return sprite_error(m, r);
        d6w = (int16_t)(d6w + 0x0020);                             /* 0x084D8C addi.w #$20,d6 */
    } while ((uint16_t)d6w < 0x0050u);                             /* 0x084D90 cmpi.w #$50,d6 / 0x084D94 bcs.b $84d82 */
    r->d[6] = (uint32_t)(uint16_t)d6w;                             /* d6 upper word cleared by moveq #$3f,d6 */

    if (rd32(m, a2 + 0x10u) != 0x00084BF2u) {                      /* 0x084D96 cmpi.l #$84bf2,$10(a2) / 0x084D9E beq.b $84dc0 */
        r->d[0] = rd16(m, a2 + 0x0Cu) & 7u;
        if (r->d[0] == 0u) {                                       /* 0x084DA0 moveq #$7,d0 / 0x084DA2 and.w $c(a2),d0 / 0x084DA6 bne.b $84dc0 */
            uint32_t sidx = (uint32_t)(rd8(m, a5 + 0x5E9Au) & 7u); /* 0x084DA8 moveq #$7,d0 / 0x084DAA and.b $5e9a(a5),d0 */
            uint16_t snd = rd16(m, 0x00084E0Au + sidx * 2u);       /* 0x084DAE move.w $5a(a16,d0.w*2),d0 */
            r->d[0] = (uint32_t)snd;
            if (snd != 0u) {                                       /* 0x084DB4 beq.b $84dc0 */
                push_word(m, r, snd);                              /* 0x084DB6 move.w d0,-(a7) */
                push_long(m, r, 0x00084DBEu);                      /* 0x084DB8 jsr $96d0a.l */
                if (Kk_096D0A(m, r) < 0) {
                    return -1;
                }
                r->a[7] += 2u;                                     /* 0x084DBE addq.l #$2,a7 */
            }
        }
    }

    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x084DC0 rts */
    return 0;
}
