/* ROM 0x01A196: initialize/reset an object at A2, call sub-routines, and
 * conditionally handle a bit-5 flag in byte $01(A2). */
#include "kk_auto.h"

int Kk_01A196(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01A222u: goto L_01A222;
    default: goto L_01A196;
    }
L_01A196:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x04u));         /* 0x01A196 bset.b #$2, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01A19C clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01A1A0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01A1A4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01A1A8 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                           /* 0x01A1AC clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                           /* 0x01A1B0 clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                           /* 0x01A1B4 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                           /* 0x01A1B8 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x01A1BC clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                           /* 0x01A1C0 clr.w $a4(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                      /* 0x01A1C4 move.w #$47, $5a(a2) */
    push_long(m, r, 0x01A1CEu);                                        /* 0x01A1CA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01A1CE clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x01A1D2 move.w #$a, $10(a2) */
    push_long(m, r, 0x01A1DCu);                                        /* 0x01A1D8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_01A1DC:
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x01A1DC bclr.b #$7, $0(a2) */
    push_long(m, r, 0x01A1E6u);                                        /* 0x01A1E2 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x80u));                         /* 0x01A1E6 bset.b #$7, $0(a2) */
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_01A204;             /* 0x01A1EC..0x01A1F2 btst.b #$5, $1(a2) ; beq.b $1a204 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x01A1F4 bclr.b #$5, $1(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x01A1FA bclr.b #$2, $3(a2) */
    r->d[0] = 0x0u;                                                    /* 0x01A200 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x01A202 rts */
    r->a[7] += 4u;
    return 0;
L_01A204:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_01A218;                      /* 0x01A204..0x01A208 tst.w $5e(a2) ; beq.b $1a218 */
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x01A20A bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01A210 clr.w $5e(a2) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x01A214 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x01A216 rts */
    r->a[7] += 4u;
    return 0;
L_01A218:
    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));         /* 0x01A218 ori.b #$f, $67(a2) */
    push_long(m, r, 0x01A222u);                                        /* 0x01A21E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01A222:
    goto L_01A1DC;                                                     /* 0x01A222 bra.b $1a1dc */
}
