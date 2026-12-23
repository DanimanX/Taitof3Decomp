#include "kk_auto.h"

/* ROM 0x08521E: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_08521E(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x0008521Eu: goto L08521E;
    case 0x00085244u: goto L085244;
    case 0x00085246u: goto L085246;   /* stored in -$c(a2) by 0x085226 */
    case 0x0008524Cu: goto L08524C;
    case 0x00085264u: goto L085264;
    case 0x0008526Au: goto L08526A;
    case 0x00085282u: goto L085282;
    case 0x00085286u: goto L085286;
    case 0x00085290u: goto L085290;
    case 0x000852ACu: goto L0852AC;
    case 0x000852B4u: goto L0852B4;
    case 0x000852BAu: goto L0852BA;
    case 0x000852CAu: goto L0852CA;
    case 0x000852E2u: goto L0852E2;
    case 0x0008530Cu: goto L08530C;
    default: return -1;
    }
L08521E:
    /* 0x08521E move.l #$e0e0fffa, $2(a2) */ wr32(m, r->a[2] + 0x2u, 0xE0E0FFFAu);
    /* 0x085226 move.l #$85246, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x00085246u);
    /* 0x08522E move.w #$60, $8(a2) */ wr16(m, r->a[2] + 0x8u, 0x60u);
    /* 0x085234 clr.w (a2) */ wr16(m, r->a[2], 0u);
    /* 0x085236 clr.w $a(a2) */ wr16(m, r->a[2] + 0xAu, 0u);
    /* 0x08523A move.w #$93, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x93u);
    /* 0x08523E jsr $96d0a.l */ push_long(m, r, 0x00085244u); r->pc = 0x00096D0Au; return 0;
L085244:
    /* 0x085244 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
L085246:
    /* 0x085246 subq.w #$1, $8(a2) */ wr16(m, r->a[2] + 0x8u, rd16(m, r->a[2] + 0x8u) - 0x1u); take = rd16(m, r->a[2] + 0x8u) != 0u;
    /* 0x08524A bne.b $8525a */ if (take) goto L08525A;
L08524C:
    /* 0x08524C move.l #$852b4, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x000852B4u);
    /* 0x085254 move.w #$60, $8(a2) */ wr16(m, r->a[2] + 0x8u, 0x60u);
L08525A:
    /* 0x08525A bchg.b #$0, $6(a2) */ take = (rd8(m, r->a[2] + 0x6u) & (1u << (0x0u & 7u))) == 0u; wr8(m, r->a[2] + 0x6u, rd8(m, r->a[2] + 0x6u) ^ (1u << (0x0u & 7u)));
    /* 0x085260 beq.w $8530c */ if (take) goto L08530C;
L085264:
    /* 0x085264 tst.w $a(a2) */ take = rd16(m, r->a[2] + 0xAu) != 0u;
    /* 0x085268 bne.b $85292 */ if (take) goto L085292;
L08526A:
    /* 0x08526A move.w #$22, $a(a2) */ wr16(m, r->a[2] + 0xAu, 0x22u);
    /* 0x085270 cmpi.w #$b, $3222(a5) */ take = rd16(m, r->a[5] + 0x3222u) == 0xBu;
    /* 0x085276 beq.b $85286 */ if (take) goto L085286;
    /* 0x085278 move.w #$16d, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x16Du);
    /* 0x08527C jsr $96d0a.l */ push_long(m, r, 0x00085282u); r->pc = 0x00096D0Au; return 0;
L085282:
    /* 0x085282 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
    /* 0x085284 bra.b $85292 */ goto L085292;
L085286:
    /* 0x085286 move.w #$7d, -(a7) */ r->a[7] -= 2u; wr16(m, r->a[7], 0x7Du);
    /* 0x08528A jsr $96d0a.l */ push_long(m, r, 0x00085290u); r->pc = 0x00096D0Au; return 0;
L085290:
    /* 0x085290 addq.l #$2, a7 */ r->a[7] = r->a[7] + 0x2u;
L085292:
    /* 0x085292 subq.w #$1, $a(a2) */ wr16(m, r->a[2] + 0xAu, rd16(m, r->a[2] + 0xAu) - 0x1u);
    /* 0x085296 move.w (a2), d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2]));
    /* 0x085298 addq.w #$1, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x1u);
    /* 0x08529A andi.w #$1f, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] & 0x1Fu);
    /* 0x08529E move.w d1, (a2) */ wr16(m, r->a[2], (uint16_t)r->d[1]);
    /* 0x0852A0 move.w $6c(a16, d1.w * 2), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x0008530Eu + (uint32_t)(int16_t)r->d[1] * 2u));
    /* 0x0852A6 tst.w $2(a2) */ take = rd16(m, r->a[2] + 0x2u) == 0u;
    /* 0x0852AA beq.b $852ee */ if (take) goto L0852EE;
L0852AC:
    /* 0x0852AC subi.w #$2020, $2(a2) */ wr16(m, r->a[2] + 0x2u, rd16(m, r->a[2] + 0x2u) - 0x2020u);
    /* 0x0852B2 bra.b $852ee */ goto L0852EE;
L0852B4:
    /* 0x0852B4 subq.w #$1, $8(a2) */ wr16(m, r->a[2] + 0x8u, rd16(m, r->a[2] + 0x8u) - 0x1u); take = rd16(m, r->a[2] + 0x8u) != 0u;
    /* 0x0852B8 bne.b $852c2 */ if (take) goto L0852C2;
L0852BA:
    /* 0x0852BA move.l #$8530c, -$c(a2) */ wr32(m, r->a[2] - 0xCu, 0x0008530Cu);
L0852C2:
    /* 0x0852C2 bchg.b #$0, $6(a2) */ take = (rd8(m, r->a[2] + 0x6u) & (1u << (0x0u & 7u))) == 0u; wr8(m, r->a[2] + 0x6u, rd8(m, r->a[2] + 0x6u) ^ (1u << (0x0u & 7u)));
    /* 0x0852C8 beq.b $8530c */ if (take) goto L08530C;
L0852CA:
    /* 0x0852CA move.w (a2), d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, r->a[2]));
    /* 0x0852CC addq.w #$1, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x1u);
    /* 0x0852CE andi.w #$1f, d1 */ r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] & 0x1Fu);
    /* 0x0852D2 move.w d1, (a2) */ wr16(m, r->a[2], (uint16_t)r->d[1]);
    /* 0x0852D4 move.w $38(a16, d1.w * 2), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x0008530Eu + (uint32_t)(int16_t)r->d[1] * 2u));
    /* 0x0852DA cmpi.w #$40, $8(a2) */ take = rd16(m, r->a[2] + 0x8u) >= 0x40u;
    /* 0x0852E0 bcc.b $852ee */ if (take) goto L0852EE;
L0852E2:
    /* 0x0852E2 moveq #$ff, d1 */ r->d[1] = 0xFFFFFFFFu;
    /* 0x0852E4 sub.b $2(a2), d1 */ r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] - rd8(m, r->a[2] + 0x2u));
    /* 0x0852E8 lsr.b #$3, d1 */ r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint32_t)(uint8_t)r->d[1] >> 0x3u);
    /* 0x0852EA add.b d1, $2(a2) */ wr8(m, r->a[2] + 0x2u, rd8(m, r->a[2] + 0x2u) + (uint8_t)r->d[1]);
L0852EE:
    /* 0x0852EE move.w #$150, d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(0x150u);
    /* 0x0852F2 sub.w -$7ec4(a5), d2 */ r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] - rd16(m, r->a[5] - 0x7EC4u));
    /* 0x0852F6 move.w #$100, d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(0x100u);
    /* 0x0852FA sub.w -$7ecc(a5), d3 */ r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[3] - rd16(m, r->a[5] - 0x7ECCu));
    /* 0x0852FE move.l $2(a2), d4 */ r->d[4] = rd32(m, r->a[2] + 0x2u);
    /* 0x085302 move.w #$3f0, d5 */ r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(0x3F0u);
    /* 0x085306 jsr $3e3c.l */ push_long(m, r, 0x0008530Cu); r->pc = 0x3E3Cu; return 0;
L08530C:
    /* 0x08530C rts  */ r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
