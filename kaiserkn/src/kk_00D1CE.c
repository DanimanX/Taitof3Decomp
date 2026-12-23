/* ROM 0x00D1CE: fighter state handler (A2 = fighter, A4 = its animation script): K.O. flight (vy 7, vx 2) with a freeze of 0x1E frames; character 9 beaten by an unhurt opponent goes to its own ending actions 0x3B / 0x3C.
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

int Kk_00D1CE(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00D216u && r->pc != 0x00D2BEu) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00D202u: goto L_00D202;
    case 0x00D216u: goto L_00D216;
    case 0x00D2BEu: goto L_00D2BE;
    default: break;
    }
    if (rd16(m, r->a[2] + 0x56u) != 9u) goto L_00D202;               /* 0x00D1CE cmpi.w #$9, $56(a2) ; 0x00D1D4 bne.b $d202 */
    if (rd8(m, rd32(m, r->a[2] + 0x6Cu) + 0xE4u) == 0u) goto L_00D202; /* 0x00D1D6 tst.b ([$6c, a2], $e4) ; 0x00D1DE beq.b $d202 */
    if ((int16_t)rd16(m, rd32(m, r->a[2] + 0x6Cu) + 0x60u) < 0) goto L_00D202; /* 0x00D1E0 tst.w ([$6c, a2], $60) ; 0x00D1E8 bmi.b $d202 */
    push_long(m, r, r->a[2]);                                        /* 0x00D1EA move.l a2, -(a7) */
    push_word(m, r, 0x69u);                                          /* 0x00D1EC move.w #$69, -(a7) */
    CALL(Kk_000CC4, 0x000CC4u, 0x00D1F4u);                           /* 0x00D1F0 jsr $cc4.w */
    r->a[7] += 6u;                                                   /* 0x00D1F4 addq.l #$6, a7 */
    wr8(m, r->a[5] + 0x3C26u, 0xFFu);                                /* 0x00D1F6 st.b $3c26(a5) */
    r->d[0] = set_word(r->d[0], 0x3Bu);                              /* 0x00D1FA move.w #$3b, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00D1FE bra.w $cd80 */
L_00D202:
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00D202 bclr.b #$7, $3(a2) */
    if (rd8(m, r->a[5] + 0x3C25u) == 0u) goto L_00D218;              /* 0x00D208 tst.b $3c25(a5) ; 0x00D20C beq.b $d218 */
    push_word(m, r, 1u);                                             /* 0x00D20E move.w #$1, -(a7) */
    push_long(m, r, 0x00D216u);                                      /* 0x00D212 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00D216:
    r->a[7] += 2u;                                                   /* 0x00D216 addq.l #$2, a7 */
L_00D218:
    wr16(m, r->a[5] + 0x13A8u, 0x200u);                              /* 0x00D218 move.w #$200, $13a8(a5) */
    if ((int8_t)rd8(m, r->a[5] + 0x139Au) < 0) goto L_00D24A;        /* 0x00D21E tst.b $139a(a5) ; 0x00D222 bmi.b $d24a */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                /* 0x00D224 st.b $139a(a5) */
    wr16(m, r->a[2] + 0x64u, 0x1Eu);                                 /* 0x00D228 move.w #$1e, $64(a2) */
    wr16(m, rd32(m, r->a[2] + 0x6Cu) + 0x64u, 0x1Eu);                /* 0x00D22E move.w #$1e, ([$6c, a2], $64) */
    if ((rd8(m, r->a[2] + 3u) & 0x40u) != 0u) goto L_00D24A;         /* 0x00D238 btst.b #$6, $3(a2) ; 0x00D23E bne.b $d24a */
    r->a[0] = rd32(m, rd32(m, r->a[2] + 0x6Cu) + 0xAAu);             /* 0x00D240 movea.l ([$6c, a2], $aa), a0 */
    wr16(m, r->a[0], 0u);                                            /* 0x00D248 clr.w (a0) */
L_00D24A:
    CALL(Kk_007C74, 0x007C74u, 0x00D24Eu);                           /* 0x00D24A jsr $7c74.w */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00D24E clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0x70000u);                              /* 0x00D252 move.l #$70000, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0xFFFFC000u);                           /* 0x00D25A move.l #$ffffc000, $40(a2) */
    wr32(m, r->a[2] + 0x7Cu, 0u);                                    /* 0x00D262 clr.l $7c(a2) */
    wr32(m, r->a[2] + 0x80u, 0u);                                    /* 0x00D266 clr.l $80(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00D26A clr.w $62(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));              /* 0x00D26E move.w $20(a2), $1e(a2) */
    wr16(m, r->a[2] + 0xA8u, 0x20u);                                 /* 0x00D274 move.w #$20, $a8(a2) */
    if ((int32_t)rd32(m, r->a[2] + 8u) >= 0x10000) goto L_00D28C;    /* 0x00D27A cmpi.l #$10000, $8(a2) ; 0x00D282 bge.b $d28c */
    wr32(m, r->a[2] + 8u, 0x10000u);                                 /* 0x00D284 move.l #$10000, $8(a2) */
L_00D28C:
    if ((rd8(m, r->a[2] + 0x84u) & 1u) == 0u) goto L_00D29E;         /* 0x00D28C btst.b #$0, $84(a2) ; 0x00D292 beq.b $d29e */
    wr32(m, r->a[2] + 0x34u, 0x20000u);                              /* 0x00D294 move.l #$20000, $34(a2) */
    goto L_00D2BA;                                                   /* 0x00D29C bra.b $d2ba */
L_00D29E:
    wr32(m, r->a[2] + 0x34u, 0xFFFE0000u);                           /* 0x00D29E move.l #$fffe0000, $34(a2) */
    goto L_00D2BA;                                                   /* 0x00D2A6 bra.b $d2ba */
L_00D2A8:
    if ((int32_t)rd32(m, r->a[2] + 8u) <= 0) goto L_00D2C0;          /* 0x00D2A8 tst.l $8(a2) ; 0x00D2AC ble.b $d2c0 */
    if (rd16(m, r->a[2] + 0x62u) != 6u) goto L_00D2BA;               /* 0x00D2AE cmpi.w #$6, $62(a2) ; 0x00D2B4 bne.b $d2ba */
    CALL(sub_00E678, 0x00E678u, 0x00D2BAu);                           /* 0x00D2B6 jsr $e678(pc) */
L_00D2BA:
    CALL(Kk_0066DE, 0x0066DEu, 0x00D2BEu);                           /* 0x00D2BA jsr $66de.w */
L_00D2BE:
    goto L_00D2A8;                                                   /* 0x00D2BE bra.b $d2a8 */
L_00D2C0:
    if (rd8(m, r->a[5] + 0x3C26u) != 0u) goto L_00D2CE;              /* 0x00D2C0 tst.b $3c26(a5) ; 0x00D2C4 bne.b $d2ce */
    r->d[0] = set_word(r->d[0], 0x1Fu);                              /* 0x00D2C6 move.w #$1f, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00D2CA bra.w $cd80 */
L_00D2CE:
    r->d[0] = set_word(r->d[0], 0x3Cu);                              /* 0x00D2CE move.w #$3c, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00D2D2 bra.w $cd80 */
}
