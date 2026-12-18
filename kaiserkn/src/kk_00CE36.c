/* ROM 0x00CE36: run knockdown/KO state (0x00E672 sound, maybe spawn tasks 0x3F/0x26, exit via jmp ($78(A2))). */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG at A5-0x1E40 and return new value in D0.w. */
static void sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2,d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

/* ROM 0x00E672: set A0 to sound table 0x00E6DC and tail-branch to Kk_00E6A0. */
static int sKk_00E672(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0000E6DCu;                                         /* 0x00E672 lea.l $e6dc(pc),a0 */
    return Kk_00E6A0(m, r);                                        /* 0x00E676 bra.b $e6a0 */
}

int Kk_00CE36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0000CE3Au);                                  /* 0x00CE36 jsr $e672(pc) */
    if (sKk_00E672(m, r) < 0) {
        return -1;
    }

    if (rd16(m, a2 + 0x1Au) == 4u) {                               /* 0x00CE3A..0x00CE40 cmpi.w #$4,$1a(a2) ; bne.b $ce58 */
        uint16_t d0w;
        push_long(m, r, 0x0000CE46u);                              /* 0x00CE42 jsr $1ffa.w */
        sKk_001FFA(m, r);
        d0w = (uint16_t)(r->d[0] & 1u);                            /* 0x00CE46 andi.w #$1,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x00CE4A beq.b $ce58 */
            push_long(m, r, a2);                                   /* 0x00CE4C move.l a2,-(a7) */
            push_word(m, r, 0x003Fu);                              /* 0x00CE4E move.w #$3f,-(a7) */
            push_long(m, r, 0x0000CE56u);                          /* 0x00CE52 jsr $cc4.w */
            if (Kk_000CC4(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x00CE56 addq.l #$6,a7 */
        }
    }

    if ((int16_t)rd16(m, a5 + 0x13A8u) <= 0x28) {                  /* 0x00CE58..0x00CE5E cmpi.w #$28,$13a8(a5) ; bgt.b $ce6e */
        if ((rd8(m, a2 + 1u) & 0x10u) != 0u) {                     /* 0x00CE60..0x00CE66 btst.b #$4,$1(a2) ; beq.b $ce6e */
            wr16(m, a5 + 0x13A8u, 0x0028u);                        /* 0x00CE68 move.w #$28,$13a8(a5) */
        }
    }

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x80u));          /* 0x00CE6E bclr.b #$7,$3(a2) */
    wr32(m, a2 + 8u, 0u);                                          /* 0x00CE74 clr.l $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x00CE78 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00CE7C clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00CE80 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00CE84 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x00CE88 clr.w $62(a2) */

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x00CE8C..0x00CE90 tst.w $5e(a2) ; bne.b $ceb2 */
        uint16_t d0w;
        push_long(m, r, 0x0000CE96u);                              /* 0x00CE92 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        d0w = (uint16_t)(rd16(m, a2 + 0x62u) & 7u);                /* 0x00CE96..0x00CE9A move.w $62(a2),d0 ; andi.w #$7,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x00CE9E bne.b $ce8c */
            /* 0x00CEA0 (no capture reaches it yet, not counted) */
            d0w = rd16(m, a2 + 4u);
            r->d[0] = set_word(r->d[0], d0w);
            push_long(m, r, r->d[0]);
            push_word(m, r, 0x0026u);
            push_long(m, r, 0x0000CEAEu);
            if (Kk_000CC4(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;
        }
    }

    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x00CEB2 clr.w $5e(a2) */
    wr16(m, a2 + 0xA6u, 0x0014u);                                  /* 0x00CEB6 move.w #$14,$a6(a2) */
    push_long(m, r, 0x0000CEC0u);                                  /* 0x00CEBC jsr $7c74.w (bare rts) */
    r->a[7] += 4u;                                                 /* 0x007C74 rts */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x00CEC0 movea.l $78(a2),a0 */
    return 0;                                                      /* 0x00CEC4 jmp (a0) (stack untouched) */
}
