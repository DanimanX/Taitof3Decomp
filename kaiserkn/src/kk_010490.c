/* ROM 0x010490: initialize/reset an object at A2 — clear fields, set flags, call sub-init routines */
#include "kk_auto.h"

int Kk_010490(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0104F8u: goto L_0104F8;
    default: goto L_010490;
    }
L_010490:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x04u));         /* 0x010490 bset.b #$2, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFDu));         /* 0x010496 bclr.b #$1, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01049C clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x0104A0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x0104A4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x0104A8 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                           /* 0x0104AC clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                           /* 0x0104B0 clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                           /* 0x0104B4 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                           /* 0x0104B8 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x0104BC clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                           /* 0x0104C0 clr.w $a4(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                      /* 0x0104C4 move.w #$47, $5a(a2) */
    push_long(m, r, 0x0104CEu);                                        /* 0x0104CA jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x0104CE clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x0104D2 move.w #$a, $10(a2) */
    push_long(m, r, 0x0104DCu);                                        /* 0x0104D8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_0104DC:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_0104EE;                      /* 0x0104DC..0x0104E0 tst.w $5e(a2) ; beq.b $104ee */
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x0104E2 bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x0104E8 clr.w $5e(a2) */
    r->pc = rd32(m, r->a[7]);                                          /* 0x0104EC rts */
    r->a[7] += 4u;
    return 0;
L_0104EE:
    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));         /* 0x0104EE ori.b #$f, $67(a2) */
    push_long(m, r, 0x0104F8u);                                        /* 0x0104F4 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0104F8:
    goto L_0104DC;                                                     /* 0x0104F8 bra.b $104dc */
}
