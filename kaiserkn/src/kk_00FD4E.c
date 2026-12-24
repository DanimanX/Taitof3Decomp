/* ROM 0x00FD5A: also translated in this file (lines with its addresses) */
/* ROM 0x00FD4E: per-frame part of a command throw: release the opponent A3 on script flag 1, hit it on flag 2, then draw through 0x0066DE; ends in 0x005D4A. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x007C68: add D0.w to the stun counter of A3 */
static int sub_007C68(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[3] + 0xEAu, rd16(m, r->a[3] + 0xEAu) + (uint16_t)r->d[0]); /* 0x007C68 add.w d0, $ea(a3) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007C6C rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x000C34: end the tasks with this ID, then start a new one (0x000C3E) */
static int sub_000C34(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));                          /* 0x000C34 move.w $4(a7), -(a7) */
    CALL(Kk_000B56, 0x000B56u, 0x000C3Cu);                           /* 0x000C38 jsr $b56(pc) */
    r->a[7] += 2u;                                                   /* 0x000C3C addq.l #$2, a7 */
    r->pc = 0x000C3Eu; return Kk_000C3E(m, r);
}

int Kk_00FD4E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00FE6Cu: goto L_00FE6C;
    case 0x007C68u: return sub_007C68(m, r);
    default: break;
    }
L_00FD4E:
    if (rd16(m, r->a[2] + 0x5Eu) == 0u) goto L_00FD68;               /* 0x00FD4E tst.w $5e(a2) ; 0x00FD52 beq.b $fd68 */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xFEu);              /* 0x00FD54 bclr.b #$0, $3(a2) */
    wr16(m, r->a[2] + 0x5Eu, 0u);                                    /* 0x00FD5A clr.w $5e(a2) */
    r->a[0] = rd32(m, r->a[2] + 0xAAu);                              /* 0x00FD5E movea.l $aa(a2), a0 */
    wr16(m, r->a[0], 0u);                                            /* 0x00FD62 clr.w (a0) */
    r->pc = 0x005D4Au; return 0;                                     /* 0x00FD64 jmp $5d4a.w */
L_00FD68:
    if ((uint16_t)r->d[7] != 0u) goto L_00FE4A;                      /* 0x00FD68 tst.w d7 ; 0x00FD6A bne.w $fe4a */
    if (rd8(m, r->a[4] + 6u) != 1u) goto L_00FDAA;                   /* 0x00FD6E cmpi.b #$1, $6(a4) ; 0x00FD74 bne.b $fdaa */
    wr32(m, r->a[3] + 8u, rd32(m, r->a[2] + 8u));                    /* 0x00FD76 move.l $8(a2), $8(a3) */
    wr16(m, r->a[3] + 0x1Au, 0x10u);                                 /* 0x00FD7C move.w #$10, $1a(a3) */
    r->d[0] = set_word(r->d[0], 0x28u);                              /* 0x00FD82 move.w #$28, d0 */
    CALL(sub_007C68, 0x007C68u, 0x00FD8Au);                           /* 0x00FD86 jsr $7c68.w */
    r->d[0] = set_word(r->d[0], 0x3Cu);                              /* 0x00FD8A move.w #$3c, d0 */
    CALL(Kk_007C6E, 0x007C6Eu, 0x00FD92u);                           /* 0x00FD8E jsr $7c6e.w */
    push_long(m, r, r->a[3]);                                        /* 0x00FD92 move.l a3, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + 0x14u));                       /* 0x00FD94 move.w $14(a3), -(a7) */
    CALL(sub_000C34, 0x000C34u, 0x00FD9Cu);                           /* 0x00FD98 jsr $c34.w */
    r->a[7] += 6u;                                                   /* 0x00FD9C addq.l #$6, a7 */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));              /* 0x00FD9E move.w $20(a2), $1e(a2) */
    r->d[7] = 0xFFFFFFFFu;                                           /* 0x00FDA4 moveq #$ff, d7 */
    wr8(m, r->a[5] + 0x3C25u, 0xFFu);                                /* 0x00FDA6 st.b $3c25(a5) */
L_00FDAA:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                   /* 0x00FDAA move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, r->a[2] + 0x62u)) goto L_00FDCA; /* 0x00FDAE cmp.w $62(a2), d0 ; 0x00FDB2 bne.b $fdca */
    r->a[1] = r->a[1] + 0xCu;                                        /* 0x00FDB4 lea.l $c(a1), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0xAu));            /* 0x00FDB8 move.w $a(a1), d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_00FDC6;          /* 0x00FDBC btst.b #$0, $c(a2) ; 0x00FDC2 beq.b $fdc6 */
    r->d[0] = set_word(r->d[0], (uint16_t)-(int32_t)r->d[0]);        /* 0x00FDC4 neg.w d0 */
L_00FDC6:
    wr16(m, r->a[2] + 4u, rd16(m, r->a[2] + 4u) + (uint16_t)r->d[0]); /* 0x00FDC6 add.w d0, $4(a2) */
L_00FDCA:
    r->a[0] = rd32(m, r->a[2] + 0xAAu);                              /* 0x00FDCA movea.l $aa(a2), a0 */
    CALL(Kk_0075F8, 0x0075F8u, 0x00FDD2u);                           /* 0x00FDCE jsr $75f8.w */
    if ((rd8(m, r->a[2] + 3u) & 1u) != 0u) goto L_00FE4A;            /* 0x00FDD2 btst.b #$0, $3(a2) ; 0x00FDD8 bne.b $fe4a */
    if (rd8(m, r->a[4] + 6u) != 2u) goto L_00FE4A;                   /* 0x00FDDA cmpi.b #$2, $6(a4) ; 0x00FDE0 bne.b $fe4a */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 0xCu)));  /* 0x00FDE2 move.b $c(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));           /* 0x00FDE6 andi.w #$1, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x00FDEA swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x14u));           /* 0x00FDEC move.w $14(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 6u));           /* 0x00FDF0 subq.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xEu));         /* 0x00FDF2 addi.w #$e, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0xAEu));           /* 0x00FDF6 move.w $ae(a2), d2 */
    r->d[3] = 0x48u;                                                 /* 0x00FDFA moveq #$48, d3 */
    push_long(m, r, r->a[1]);                                        /* 0x00FDFC movem.l a1, -(a7) */
    CALL(Kk_03D3EE, 0x03D3EEu, 0x00FE06u);                           /* 0x00FE00 jsr $3d3ee.l */
    r->a[1] = rd32(m, r->a[7]);                                      /* 0x00FE06 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x01u);              /* 0x00FE0A bset.b #$0, $3(a2) */
    push_long(m, r, r->d[0]);                                        /* 0x00FE10 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xD6u);                              /* 0x00FE14 move.w #$d6, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00FE1Eu);                           /* 0x00FE18 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00FE1E movem.l (a7)+, d0 */
    r->a[7] += 4u;
    CALL(Kk_007BC2, 0x007BC2u, 0x00FE26u);                           /* 0x00FE22 jsr $7bc2.w */
    r->a[0] = r->a[4];                                               /* 0x00FE26 movea.l a4, a0 */
    push_long(m, r, r->a[1]);                                        /* 0x00FE28 movem.l a1, -(a7) */
    r->a[1] = rd32(m, r->a[2] + 0x6Cu);                              /* 0x00FE2C movea.l $6c(a2), a1 */
    CALL(Kk_03CF3E, 0x03CF3Eu, 0x00FE36u);                           /* 0x00FE30 jsr $3cf3e.l */
    r->a[1] = rd32(m, r->a[7]);                                      /* 0x00FE36 movem.l (a7)+, a1 */
    r->a[7] += 4u;
    if ((int16_t)rd16(m, r->a[3] + 0x60u) >= 0) goto L_00FE4A;       /* 0x00FE3A tst.w $60(a3) ; 0x00FE3E bpl.b $fe4a */
    wr16(m, r->a[2] + 0x64u, 0x1Eu);                                 /* 0x00FE40 move.w #$1e, $64(a2) */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                /* 0x00FE46 st.b $139a(a5) */
L_00FE4A:
    if (rd16(m, r->a[2] + 0x62u) != 0x11u) goto L_00FE64;            /* 0x00FE4A cmpi.w #$11, $62(a2) ; 0x00FE50 bne.b $fe64 */
    push_long(m, r, r->d[0]);                                        /* 0x00FE52 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x80u);                              /* 0x00FE56 move.w #$80, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x00FE60u);                           /* 0x00FE5A jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00FE60 movem.l (a7)+, d0 */
    r->a[7] += 4u;
L_00FE64:
    push_long(m, r, r->a[3]);                                        /* 0x00FE64 movem.l d6/a1/a3, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x00FE6Cu);                                      /* 0x00FE68 jsr $66de.w */
    r->pc = 0x0066DEu;
    return 0;
L_00FE6C:
    r->d[6] = rd32(m, r->a[7]);                                      /* 0x00FE6C movem.l (a7)+, d6/a1/a3 */
    r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_00FD4E;                 /* 0x00FE70 cmpi.w #$ffff, d7 ; 0x00FE74 bne.w $fd4e */
    r->d[7] = 0xFFFFFFFEu;                                           /* 0x00FE78 moveq #$fe, d7 */
    wr8(m, r->a[2] + 2u, rd8(m, r->a[2] + 2u) & 0xFBu);              /* 0x00FE7A bclr.b #$2, $2(a2) */
    goto L_00FD4E;                                                   /* 0x00FE80 bra.w $fd4e */
}
