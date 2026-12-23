/* ROM 0x01E10E: fighter code, one entry per move (A2+0x58 = move number, reached with jmp through a word table); table
 * 0x01E0A2: 0x01E10E (move 0), 0x01E112 (move 1), 0x01E116 (move 2), 0x01E11A (move 3), 0x01E18A (move 4), 0x01E1A0 (move 5),
 * 0x01E1B6 (move 6). */
#include "kk_auto.h"

int Kk_01E10E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01E196u: goto L_01E196;
    case 0x01E1ACu: goto L_01E1AC;
    case 0x01E1C2u: goto L_01E1C2;
    case 0x01E112u: goto L_01E112;
    case 0x01E116u: goto L_01E116;
    case 0x01E11Au: goto L_01E11A;
    case 0x01E18Au: goto L_01E18A;
    case 0x01E1A0u: goto L_01E1A0;
    case 0x01E1B6u: goto L_01E1B6;
    case 0x01E188u: goto L_01E188;
    default: goto L_01E10E;
    }
L_01E10E:
    r->pc = 0x005606u; return 0;                                       /* 0x01E10E jmp $5606.w */
L_01E112:
    r->pc = 0x005690u; return 0;                                       /* 0x01E112 jmp $5690.w */
L_01E116:
    r->pc = 0x00569Cu; return 0;                                       /* 0x01E116 jmp $569c.w */
L_01E11A:
    r->pc = 0x005768u; return 0;                                       /* 0x01E11A jmp $5768.w */
L_01E11E:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x04u));         /* 0x01E11E bset.b #$2, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFDu));         /* 0x01E124 bclr.b #$1, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01E12A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01E12E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01E132 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01E136 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                           /* 0x01E13A clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                           /* 0x01E13E clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                           /* 0x01E142 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                           /* 0x01E146 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x01E14A clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                           /* 0x01E14E clr.w $a4(a2) */
    push_long(m, r, 0x01E156u);                                        /* 0x01E152 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr16(m, a2 + 0x5Au, 0x0047u);                                      /* 0x01E156 move.w #$47, $5a(a2) */
    push_long(m, r, 0x01E160u);                                        /* 0x01E15C jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01E160 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01E164 move.w #$a, $10(a2) */
L_01E16A:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01E17E;                      /* 0x01E16A..0x01E16E tst.w $5e(a2) ; beq.b $1e17e */
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x01E170 bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01E176 clr.w $5e(a2) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x01E17A moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x01E17C rts */
    r->a[7] += 4u;
    if (r->pc == 0x01E196u) goto L_01E196;
    if (r->pc == 0x01E1ACu) goto L_01E1AC;
    if (r->pc == 0x01E1C2u) goto L_01E1C2;
    return 0;
L_01E17E:
    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));         /* 0x01E17E ori.b #$f, $67(a2) */
    push_long(m, r, 0x01E188u);                                        /* 0x01E184 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01E188:
    goto L_01E16A;                                                     /* 0x01E188 bra.b $1e16a */
L_01E18A:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01E19C;                     /* 0x01E18A..0x01E190 btst.b #$7, $0(a2) ; bne.b $1e19c */
    push_long(m, r, 0x01E196u);                                        /* 0x01E192 jsr $1e11e(pc) */
    goto L_01E11E;
L_01E196:
    wr16(m, a2 + 0x58u, 0x0004u);                                      /* 0x01E196 move.w #$4, $58(a2) */
L_01E19C:
    r->pc = 0x0058A2u; return 0;                                       /* 0x01E19C jmp $58a2.w */
L_01E1A0:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01E1B2;                     /* 0x01E1A0..0x01E1A6 btst.b #$7, $0(a2) ; bne.b $1e1b2 */
    push_long(m, r, 0x01E1ACu);                                        /* 0x01E1A8 jsr $1e11e(pc) */
    goto L_01E11E;
L_01E1AC:
    wr16(m, a2 + 0x58u, 0x0005u);                                      /* 0x01E1AC move.w #$5, $58(a2) */
L_01E1B2:
    r->pc = 0x0058B8u; return 0;                                       /* 0x01E1B2 jmp $58b8.w */
L_01E1B6:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_01E1C8;                     /* 0x01E1B6..0x01E1BC btst.b #$7, $0(a2) ; bne.b $1e1c8 */
    push_long(m, r, 0x01E1C2u);                                        /* 0x01E1BE jsr $1e11e(pc) */
    goto L_01E11E;
L_01E1C2:
    wr16(m, a2 + 0x58u, 0x0006u);                                      /* 0x01E1C2 move.w #$6, $58(a2) */
L_01E1C8:
    r->pc = 0x0058CCu; return 0;                                       /* 0x01E1C8 jmp $58cc.w */
}
