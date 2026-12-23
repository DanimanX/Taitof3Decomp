/* ROM 0x01E9C8: execute fighter throw sequence, hit/shake/effect dispatch, respawn defender task, and jump to 0x005D4A. */
#include "kk_auto.h"

/* ROM 0x007C68: add D0.w to the word at A3+0xEA. */
static int sKk_007C68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xEAu;
    uint16_t val = (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0]);  /* 0x007C68 add.w d0, $ea(a3) */

    wr16(m, addr, val);
    r->a[7] += 4u;                                                 /* 0x007C6C rts */
    return 0;
}

/* ROM 0x04D7D6: trigger sound 0x1ED via 0x096D0A and fall through to Kk_04D7E2. */
static int sKk_04D7D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_word(m, r, 0x01EDu);                                      /* 0x04D7D6 move.w #$1ed, -(a7) */
    push_long(m, r, 0x0004D7E0u);                                  /* 0x04D7DA jsr $96d0a.l */
    if ((rd8(m, a5 + 0x1398u) & 0x80u) != 0u ||                    /* 0x096D0A..0x096D0E */
        (rd8(m, a5 + 0x3156u) & 0x40u) != 0u) {                    /* 0x096D10..0x096D16 */
        if (Kk_096D1A(m, r) < 0) {
            return -1;
        }
    } else {
        r->a[7] += 4u;                                             /* 0x096D18 rts (not run in this copy, not counted here: validated in another file) */
    }
    r->a[7] += 2u;                                                 /* 0x04D7E0 addq.l #$2, a7 */
    return Kk_04D7E2(m, r);
}

/* ROM 0x000C34: replace matching task and initialize its stack in the first free slot. */
static int sKk_000C34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t id = rd16(m, sp + 4u);
    uint32_t slot;

    push_word(m, r, id);                                           /* 0x000C34 move.w $4(a7), -(a7) */
    push_long(m, r, 0x00000C3Cu);                                  /* 0x000C38 jsr $b56(pc) */
    if (Kk_000B56(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x000C3C addq.l #$2, a7 */
    push_long(m, r, r->a[6]);                                      /* 0x000C3E move.l a6, -(a7) */
    push_long(m, r, r->d[1]);                                      /* 0x000C46 move.l d1, -(a7) */
    for (slot = 0x00408162u; slot < 0x0040E162u; slot += 0x200u) { /* 0x000C40..0x000C70 */
        if (rd16(m, slot) == 0u) {
            uint32_t stack = slot + 0x1BCu;                        /* 0x000C84 */
            push_word(m, r, (uint16_t)r->d[0]);                    /* 0x000C78 */
            push_long(m, r, r->a[0]);                              /* 0x000C7E */
            wr16(m, slot, 0xFF01u);                                /* 0x000C80 */
            wr32(m, slot + 2u, stack);                             /* 0x000C88 */
            wr16(m, slot + 6u, id);                                /* 0x000C8A */
            wr32(m, slot + 8u, 0u);                                /* 0x000C8C */
            wr16(m, slot + 14u, 0xFFFFu);                          /* 0x000C8E */
            for (unsigned i = 0; i < 15u; ++i) {                   /* 0x000C98..0x000C9E */
                wr32(m, stack + 4u * i, 0u);
            }
            wr32(m, stack + 52u, 0x00410000u);                     /* 0x000CA2 */
            wr32(m, stack + 60u, rd32(m, 0x00000FF6u + (int16_t)id * 4)); /* 0x000C92, 0x000CAA */
            wr32(m, stack + 64u, rd32(m, sp + 6u));                /* 0x000CAC */
            r->a[0] = rd32(m, r->a[7]);                            /* 0x000CB0 */
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));    /* 0x000CB2 */
            break;
        }
    }
    r->d[1] = rd32(m, sp - 8u);                                    /* 0x000C72 / 0x000CB4 */
    r->a[6] = rd32(m, sp - 4u);                                    /* 0x000C74 / 0x000CB6 */
    r->a[7] = sp + 4u;                                             /* 0x000C76 / 0x000CB8 */
    return 0;
}

static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t resume)
{
    push_long(m, r, r->d[0]);                                      /* 0x01EA58 / 0x01EA6A */
    r->d[0] = set_word(r->d[0], id);                               /* 0x01EA5C / 0x01EA6E */
    push_long(m, r, resume);                                       /* 0x01EA60 / 0x01EA72 */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01EA66 / 0x01EA78 */
    r->a[7] += 4u;
    return 0;
}

int Kk_01E9C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];

    if (r->pc == 0x01EB24u) goto L_01EB24;                           /* back from the call, which yielded */
    if (r->pc == 0x01EB00u) goto L_01EB00;                           /* back from the call, which yielded */
    if (r->pc == 0x01EA46u) goto L_01EA46;                           /* back from the call, which yielded */
    if (r->pc == 0x01EA80u || r->pc == 0x01EA8Au) {                /* back from 0x01EB46, a frame later ; 0x01EA8A bra.b $1ea80 */
        goto L_01EA80;
    }
    push_long(m, r, r->d[0]);                                      /* 0x01E9C8 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x14u));              /* 0x01E9CC move.w $14(a3), d0 */
    push_long(m, r, 0x0001E9D6u);                                  /* 0x01E9D0 jsr $7c2e.l */
    if (Kk_007C2E(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01E9D6 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr16(m, a3 + 0x1Au, 0x0028u);                                  /* 0x01E9DA move.w #$28, $1a(a3) */
    wr8(m, a3 + 0u, rd8(m, a3 + 0u) | 0x04u);                      /* 0x01E9E0 bset.b #$2, $0(a3) */
    wr8(m, a3 + 0u, rd8(m, a3 + 0u) | 0x01u);                      /* 0x01E9E6 bset.b #$0, $0(a3) */
    wr8(m, a2 + 2u, rd8(m, a2 + 2u) | 0x04u);                      /* 0x01E9EC bset.b #$2, $2(a2) */
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & (uint8_t)~0x08u);            /* 0x01E9F2 bclr.b #$3, $3(a2) */
    wr16(m, a2 + 0x5Au, 0x0050u);                                  /* 0x01E9F8 move.w #$50, $5a(a2) */
    wr16(m, a3 + 0x5Au, 0u);                                       /* 0x01E9FE clr.w $5a(a3) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01EA02 move.w #$b, $10(a2) */
    wr16(m, a3 + 0x10u, 0x000Au);                                  /* 0x01EA08 move.w #$a, $10(a3) */
    wr16(m, a3 + 0x0Cu, rd16(m, a2 + 0x0Cu));                      /* 0x01EA0E move.w $c(a2), $c(a3) */
    wr32(m, a3 + 4u, rd32(m, a2 + 4u));                            /* 0x01EA14 move.l $4(a2), $4(a3) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01EA1A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01EA1E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01EA22 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01EA26 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01EA2A clr.w $62(a2) */
    r->d[6] = set_word(r->d[6], rd16(m, a2 + 0x1Cu));              /* 0x01EA2E move.w $1c(a2), d6 */
    wr16(m, a2 + 0x1Eu, 0u);                                       /* 0x01EA32 clr.w $1e(a2) */

    push_long(m, r, 0x0001EA3Au);                                  /* 0x01EA36 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    while (rd8(m, r->a[4] + 6u) != 3u) {                           /* 0x01EA3A..0x01EA46 cmpi.b #$3, $6(a4) ; beq.b $1ea48 */
        push_long(m, r, 0x0001EA46u);                              /* 0x01EA42 jsr $1eb46(pc) */
        if (Kk_01EB46(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded inside the callee */
L_01EA46: ;
    }

    wr32(m, a2 + 0x3Cu, 0x000A0000u);                              /* 0x01EA48 move.l #$a0000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFA000u);                              /* 0x01EA50 move.l #$ffffa000, $40(a2) */
    if (play_sound(m, r, 0x00ADu, 0x0001EA66u) < 0 ||              /* 0x01EA58..0x01EA66 */
        play_sound(m, r, 0x0063u, 0x0001EA78u) < 0) {              /* 0x01EA6A..0x01EA78 */
        return -1;
    }

    push_long(m, r, 0x0001EA80u);                                  /* 0x01EA7C jsr $1eb46(pc) */
    if (Kk_01EB46(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded inside the callee */
L_01EA80:
    while ((int32_t)rd32(m, a2 + 8u) > 0) {                        /* 0x01EA80..0x01EA8A tst.l $8(a2) ; ble.b $1ea8c */
        push_long(m, r, 0x0001EA8Au);                              /* 0x01EA86 jsr $1eb46(pc) */
        if (Kk_01EB46(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded inside the callee */
    }

    push_long(m, r, r->a[1]);                                      /* 0x01EA8C move.l a1, -(a7) */
    r->a[0] = r->a[4];                                             /* 0x01EA8E movea.l a4, a0 */
    r->a[1] = a3;                                                  /* 0x01EA90 movea.l a3, a1 */
    push_long(m, r, 0x0001EA98u);                                  /* 0x01EA92 jsr $3cf3e.l */
    if (Kk_03CF3E(m, r) < 0) {
        return -1;
    }

    r->d[0] = set_word(r->d[0], 0x0032u);                          /* 0x01EA98 move.w #$32, d0 */
    push_long(m, r, 0x0001EAA2u);                                  /* 0x01EA9C jsr $7c68.l */
    if (sKk_007C68(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], 0x003Cu);                          /* 0x01EAA2 move.w #$3c, d0 */
    push_long(m, r, 0x0001EAACu);                                  /* 0x01EAA6 jsr $7c6e.l */
    if (Kk_007C6E(m, r) < 0) {
        return -1;
    }

    {
        uint16_t d0w = rd16(m, a2 + 0x14u);                        /* 0x01EAAC..0x01EAB8 */
        d0w = (uint16_t)(d0w - 6u);
        d0w ^= 1u;
        d0w = (uint16_t)(d0w + 0x0010u);
        r->d[0] = (uint32_t)d0w;
    }
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u));                 /* 0x01EABC move.w $4(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 8u));                 /* 0x01EAC0 move.w $8(a2), d3 */
    push_long(m, r, 0x0001EACAu);                                  /* 0x01EAC4 jsr $3d3ee.l */
    if (Kk_03D3EE(m, r) < 0) {
        return -1;
    }

    wr8(m, a2 + 3u, rd8(m, a2 + 3u) | 0x01u);                      /* 0x01EACA bset.b #$0, $3(a2) */
    wr16(m, a5 + 0x6166u, 0x0010u);                                /* 0x01EAD0 move.w #$10, $6166(a5) */
    r->d[0] = 0u;                                                  /* 0x01EAD6 moveq #$0, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0xAEu));              /* 0x01EAD8 move.w $ae(a2), d1 */
    push_long(m, r, 0x0001EAE2u);                                  /* 0x01EADC jsr $4d7d6.l */
    if (sKk_04D7D6(m, r) < 0) {
        return -1;
    }

    r->a[1] = rd32(m, r->a[7]);                                    /* 0x01EAE2 movea.l (a7)+, a1 */
    r->a[7] += 4u;
    wr32(m, a2 + 8u, 0u);                                          /* 0x01EAE4 clr.l $8(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01EAE8 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01EAEC clr.l $40(a2) */
    wr16(m, a2 + 0x64u, 0x0014u);                                  /* 0x01EAF0 move.w #$14, $64(a2) */
    push_long(m, r, 0x0001EAFCu);                                  /* 0x01EAF6 jsr $1e9b0.l */
    if (Kk_01E9B0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0001EB00u);                                  /* 0x01EAFC jsr $1eb46(pc) */
    if (Kk_01EB46(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded inside the callee */
L_01EB00:
    push_long(m, r, 0x0001EB04u);                                  /* 0x01EB00 jsr $1e98c(pc) */
    if (Kk_01E98C(m, r) < 0) {
        return -1;
    }

    wr16(m, a3 + 0x1Au, 0x0028u);                                  /* 0x01EB04 move.w #$28, $1a(a3) */
    push_long(m, r, a3);                                           /* 0x01EB0A move.l a3, -(a7) */
    push_word(m, r, rd16(m, a3 + 0x14u));                          /* 0x01EB0C move.w $14(a3), -(a7) */
    push_long(m, r, 0x0001EB14u);                                  /* 0x01EB10 jsr $c34.w */
    if (sKk_000C34(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x01EB14 addq.l #$6, a7 */

    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x01EB16 move.w $20(a2), $1e(a2) */
    wr8(m, a5 + 0x3C25u, 0xFFu);                                   /* 0x01EB1C st.b $3c25(a5) */
    push_long(m, r, 0x0001EB24u);                                  /* 0x01EB20 jsr $1eb46(pc) */
    if (Kk_01EB46(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded inside the callee */

L_01EB24:
    wr16(m, a2 + 0x1Cu, (uint16_t)r->d[6]);                        /* 0x01EB24 move.w d6, $1c(a2) */
    wr8(m, a2 + 2u, rd8(m, a2 + 2u) & (uint8_t)~0x04u);            /* 0x01EB28 bclr.b #$2, $2(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x01EB2E clr.w $5e(a2) */
    wr8(m, a2 + 3u, rd8(m, a2 + 3u) & (uint8_t)~0x01u);            /* 0x01EB32 bclr.b #$0, $3(a2) */
    wr16(m, a3 + 0x0Cu, (uint16_t)(rd16(m, a3 + 0x0Cu) ^ 1u));     /* 0x01EB38 eori.w #$1, $c(a3) */
    wr16(m, a2 + 0x5Cu, 0u);                                       /* 0x01EB3E clr.w $5c(a2) */
    r->pc = 0x00005D4Au;                                           /* 0x01EB42 jmp $5d4a.w */
    return 0;
}
