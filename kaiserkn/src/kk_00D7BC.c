/* ROM 0x00D7BC: fighter state handler (A2 = fighter, A4 = its animation script): electric knock-down flight: sparks around the body (offset tables 0x00D6B6) and effects 0x4F-0x51 every 16 frames, then action 0x1E.
 * It yields in 0x0066DE every frame and ends by loading a new action through 0x00CD80 or by going back to the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x00E678: voice of the last hit (table 0x00E6F4) when the energy A2+0x60 is negative */
static int sub_00E678(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[2] + 0x60u) >= 0) goto L_00E6C2;       /* 0x00E678 tst.w $60(a2) ; 0x00E67C bpl.b $e6c2 */
    r->a[0] = 0x00E6F4u;                                             /* 0x00E67E lea.l $e6f4(pc), a0 */
    r->pc = 0x00E6A0u; return Kk_00E6A0(m, r);                       /* 0x00E682 bra.b $e6a0 */
L_00E6C2:
    r->pc = rd32(m, r->a[7]);                                        /* 0x00E6C2 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00D7BC(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00D7C4u && r->pc != 0x00D882u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00D7C4u: goto L_00D7C4;          /* from 0x00D71C */
    case 0x00D882u: goto L_00D882;
    default: break;
    }
    wr32(m, r->a[2] + 8u, 0x10000u);                                 /* 0x00D7BC move.l #$10000, $8(a2) */
L_00D7C4:
    if ((rd8(m, r->a[2] + 0x84u) & 1u) != 0u) goto L_00D7DA;         /* 0x00D7C4 btst.b #$0, $84(a2) ; 0x00D7CA bne.b $d7da */
    wr32(m, r->a[2] + 0x34u, (uint32_t)-(int32_t)rd32(m, r->a[2] + 0x34u)); /* 0x00D7CC neg.l $34(a2) */
    goto L_00D7DA;                                                   /* 0x00D7D0 bra.b $d7da */
L_00D7D2:
    if ((int32_t)rd32(m, r->a[2] + 8u) <= 0) goto L_00D886;          /* 0x00D7D2 tst.l $8(a2) ; 0x00D7D6 ble.w $d886 */
L_00D7DA:
    if ((rd8(m, r->a[2] + 3u) & 8u) != 0u) goto L_00D7F4;            /* 0x00D7DA btst.b #$3, $3(a2) ; 0x00D7E0 bne.b $d7f4 */
    if (rd16(m, r->a[2] + 0x62u) != 6u) goto L_00D7F4;               /* 0x00D7E2 cmpi.w #$6, $62(a2) ; 0x00D7E8 bne.b $d7f4 */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x08u);              /* 0x00D7EA bset.b #$3, $3(a2) */
    CALL(sub_00E678, 0x00E678u, 0x00D7F4u);                           /* 0x00D7F0 jsr $e678(pc) */
L_00D7F4:
    r->a[0] = rd32(m, r->a[2] + 0xAAu);                              /* 0x00D7F4 movea.l $aa(a2), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));           /* 0x00D7F8 move.w $56(a2), d0 */
    r->d[6] = set_word(r->d[6], rd16(m, 0x00D6B6u + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00D7FC move.w $d6b6(tab, d0.w), d6 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x00D6B8u + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00D802 move.w $d6b8(tab, d0.w), d7 */
    if ((int16_t)rd16(m, r->a[2] + 0x62u) < 4) goto L_00D81C;        /* 0x00D808 cmpi.w #$4, $62(a2) ; 0x00D80E blt.b $d81c */
    r->d[6] = set_word(r->d[6], rd16(m, 0x00D6BAu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00D810 move.w $d6ba(tab, d0.w), d6 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x00D6BCu + (uint32_t)(int32_t)(int16_t)r->d[0] * 8u)); /* 0x00D816 move.w $d6bc(tab, d0.w), d7 */
L_00D81C:
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u) goto L_00D826;          /* 0x00D81C btst.b #$0, $c(a2) ; 0x00D822 bne.b $d826 */
    r->d[6] = set_word(r->d[6], (uint16_t)-(int32_t)r->d[6]);        /* 0x00D824 neg.w d6 */
L_00D826:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));           /* 0x00D826 move.w $62(a2), d0 */
    if ((r->d[0] & 1u) != 0u) goto L_00D850;                         /* 0x00D82A btst.b #$0, d0 ; 0x00D82E bne.b $d850 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)r->d[0] >> 1));  /* 0x00D830 asr.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x00D832 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x12E5u));      /* 0x00D836 addi.w #$12e5, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                             /* 0x00D83A move.w d0, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[6]);                             /* 0x00D83C move.w d6, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], (uint16_t)r->d[7]);                             /* 0x00D83E move.w d7, (a0)+ */
    r->a[0] += 2u;
    wr16(m, r->a[0], rd16(m, r->a[2] + 0x10u));                      /* 0x00D840 move.w $10(a2), (a0)+ */
    r->a[0] += 2u;
    r->d[0] = 6u;                                                    /* 0x00D844 moveq #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] | rd16(m, r->a[2] + 0xCu))); /* 0x00D846 or.w $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] ^ 0x100u));       /* 0x00D84A eori.w #$100, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                             /* 0x00D84E move.w d0, (a0) */
L_00D850:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));           /* 0x00D850 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x00D854 andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_00D87E;                      /* 0x00D858 bne.b $d87e */
    push_long(m, r, r->a[2]);                                        /* 0x00D85A move.l a2, -(a7) */
    push_word(m, r, 0x4Fu);                                          /* 0x00D85C move.w #$4f, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00D864u);                           /* 0x00D860 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00D864 addq.l #$6, a7 */
    push_long(m, r, r->a[2]);                                        /* 0x00D866 move.l a2, -(a7) */
    push_word(m, r, 0x50u);                                          /* 0x00D868 move.w #$50, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00D870u);                           /* 0x00D86C jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00D870 addq.l #$6, a7 */
    push_long(m, r, r->a[2]);                                        /* 0x00D872 move.l a2, -(a7) */
    push_word(m, r, 0x51u);                                          /* 0x00D874 move.w #$51, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00D87Cu);                           /* 0x00D878 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00D87C addq.l #$6, a7 */
L_00D87E:
    CALL(Kk_0066DE, 0x0066DEu, 0x00D882u);                           /* 0x00D87E jsr $66de.w */
L_00D882:
    goto L_00D7D2;                                                   /* 0x00D882 bra.w $d7d2 */
L_00D886:
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xF7u);              /* 0x00D886 bclr.b #$3, $3(a2) */
    CALL(Kk_00E78E, 0x00E78Eu, 0x00D890u);                           /* 0x00D88C jsr $e78e(pc) */
    r->d[0] = set_word(r->d[0], 0x1Eu);                              /* 0x00D890 move.w #$1e, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00D894 bra.w $cd80 */
}
