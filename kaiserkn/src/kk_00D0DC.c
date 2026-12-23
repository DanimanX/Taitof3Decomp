/* ROM 0x00D0FE: also translated in this file (lines with its addresses) */
/* ROM 0x00D0DC, 0x00D100: fighter state handler (A2 = fighter, A4 = its animation script): knock-down (vx 4, vy 6); on a K.O. (negative energy) both fighters freeze for 0x1E frames. Lands in action 0x1E.
 * ROM 0x00D100: Ghidra's entry on an operand word.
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

int Kk_00D0DC(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x00D102u && r->pc != 0x00D124u && r->pc != 0x00D1BEu) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00D102u: goto L_00D102;
    case 0x00D124u: goto L_00D124;          /* flight, from 0x00D0A2 */
    case 0x00D1BEu: goto L_00D1BE;
    default: break;
    }
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0x7Fu);              /* 0x00D0DC bclr.b #$7, $3(a2) */
    r->d[0] = 0x40000u;                                              /* 0x00D0E2 move.l #$40000, d0 */
    r->d[1] = 0x60000u;                                              /* 0x00D0E8 move.l #$60000, d1 */
    r->d[2] = 0xFFFFC000u;                                           /* 0x00D0EE move.l #$ffffc000, d2 */
    if (rd8(m, r->a[5] + 0x3C25u) == 0u) goto L_00D104;              /* 0x00D0F4 tst.b $3c25(a5) ; 0x00D0F8 beq.b $d104 */
    push_word(m, r, 1u);                                             /* 0x00D0FA move.w #$1, -(a7) */
    push_long(m, r, 0x00D102u);                                      /* 0x00D0FE jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00D102:
    r->a[7] += 2u;                                                   /* 0x00D102 addq.l #$2, a7 */
L_00D104:
    if ((int16_t)rd16(m, r->a[2] + 0x60u) >= 0) goto L_00D124;       /* 0x00D104 tst.w $60(a2) ; 0x00D108 bpl.b $d124 */
    wr16(m, r->a[5] + 0x13A8u, 0x200u);                              /* 0x00D10A move.w #$200, $13a8(a5) */
    wr8(m, r->a[5] + 0x139Au, 0xFFu);                                /* 0x00D110 st.b $139a(a5) */
    wr16(m, r->a[2] + 0x64u, 0x1Eu);                                 /* 0x00D114 move.w #$1e, $64(a2) */
    wr16(m, rd32(m, r->a[2] + 0x6Cu) + 0x64u, 0x1Eu);                /* 0x00D11A move.w #$1e, ([$6c, a2], $64) */
L_00D124:
    push_long(m, r, r->d[2]);                                        /* 0x00D124 movem.l d0-d2, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    CALL(Kk_007C74, 0x007C74u, 0x00D12Cu);                           /* 0x00D128 jsr $7c74.w */
    if (rd16(m, r->a[2] + 0x64u) == 0u) goto L_00D136;               /* 0x00D12C tst.w $64(a2) ; 0x00D130 beq.b $d136 */
    CALL(Kk_00E66C, 0x00E66Cu, 0x00D136u);                           /* 0x00D132 jsr $e66c(pc) */
L_00D136:
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x00D136 movem.l (a7)+, d0-d2 */
    r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    if ((rd8(m, r->a[2] + 1u) & 0x10u) == 0u) goto L_00D148;         /* 0x00D13A btst.b #$4, $1(a2) ; 0x00D140 beq.b $d148 */
    wr16(m, r->a[5] + 0x13A8u, 0x28u);                               /* 0x00D142 move.w #$28, $13a8(a5) */
L_00D148:
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x00D148 clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, r->d[1]);                               /* 0x00D14C move.l d1, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, r->d[2]);                               /* 0x00D150 move.l d2, $40(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));              /* 0x00D154 move.w $20(a2), $1e(a2) */
    wr16(m, r->a[2] + 0xA8u, 0u);                                    /* 0x00D15A clr.w $a8(a2) */
    wr32(m, r->a[2] + 0x7Cu, 0u);                                    /* 0x00D15E clr.l $7c(a2) */
    wr32(m, r->a[2] + 0x80u, 0u);                                    /* 0x00D162 clr.l $80(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x00D166 clr.w $62(a2) */
    if ((int32_t)rd32(m, r->a[2] + 8u) >= 0x10000) goto L_00D17C;    /* 0x00D16A cmpi.l #$10000, $8(a2) ; 0x00D172 bge.b $d17c */
    wr32(m, r->a[2] + 8u, 0x10000u);                                 /* 0x00D174 move.l #$10000, $8(a2) */
L_00D17C:
    if ((rd8(m, r->a[2] + 0x84u) & 1u) == 0u) goto L_00D18A;         /* 0x00D17C btst.b #$0, $84(a2) ; 0x00D182 beq.b $d18a */
    wr32(m, r->a[2] + 0x34u, r->d[0]);                               /* 0x00D184 move.l d0, $34(a2) */
    goto L_00D198;                                                   /* 0x00D188 bra.b $d198 */
L_00D18A:
    r->d[0] = (uint32_t)-(int32_t)r->d[0];                           /* 0x00D18A neg.l d0 */
    wr32(m, r->a[2] + 0x34u, r->d[0]);                               /* 0x00D18C move.l d0, $34(a2) */
    goto L_00D198;                                                   /* 0x00D190 bra.b $d198 */
L_00D192:
    if ((int32_t)rd32(m, r->a[2] + 8u) <= 0) goto L_00D1C0;          /* 0x00D192 tst.l $8(a2) ; 0x00D196 ble.b $d1c0 */
L_00D198:
    if (rd16(m, r->a[2] + 0x1Au) == 0x10u) goto L_00D1BA;            /* 0x00D198 cmpi.w #$10, $1a(a2) ; 0x00D19E beq.b $d1ba */
    if ((rd8(m, r->a[2] + 3u) & 8u) != 0u) goto L_00D1BA;            /* 0x00D1A0 btst.b #$3, $3(a2) ; 0x00D1A6 bne.b $d1ba */
    if (rd16(m, r->a[2] + 0x62u) != 6u) goto L_00D1BA;               /* 0x00D1A8 cmpi.w #$6, $62(a2) ; 0x00D1AE bne.b $d1ba */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x08u);              /* 0x00D1B0 bset.b #$3, $3(a2) */
    CALL(sub_00E678, 0x00E678u, 0x00D1BAu);                           /* 0x00D1B6 jsr $e678(pc) */
L_00D1BA:
    CALL(Kk_0066DE, 0x0066DEu, 0x00D1BEu);                           /* 0x00D1BA jsr $66de.w */
L_00D1BE:
    goto L_00D192;                                                   /* 0x00D1BE bra.b $d192 */
L_00D1C0:
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xF7u);              /* 0x00D1C0 bclr.b #$3, $3(a2) */
    r->d[0] = set_word(r->d[0], 0x1Eu);                              /* 0x00D1C6 move.w #$1e, d0 */
    r->pc = 0x00CD80u; return 0;                                     /* 0x00D1CA bra.w $cd80 */
}
