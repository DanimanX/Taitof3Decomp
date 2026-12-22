/* ROM 0x01544E: initialize/reset an object at A2 — set flags, clear fields, call sub-init routines, check state */
#include "kk_auto.h"

int Kk_01544E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0154E0u: goto L_0154E0;
    default: goto L_01544E;
    }
L_01544E:
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) | 0x04u));         /* 0x01544E bset.b #$2, $3(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFDu));         /* 0x015454 bclr.b #$1, $3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01545A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01545E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x015462 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x015466 clr.l $40(a2) */
    wr16(m, a2 + 0x96u, 0u);                                           /* 0x01546A clr.w $96(a2) */
    wr16(m, a2 + 0x98u, 0u);                                           /* 0x01546E clr.w $98(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                           /* 0x015472 clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                           /* 0x015476 clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                           /* 0x01547A clr.w $a2(a2) */
    wr16(m, a2 + 0xA4u, 0u);                                           /* 0x01547E clr.w $a4(a2) */
    wr16(m, a2 + 0x5Au, 0x0047u);                                      /* 0x015482 move.w #$47, $5a(a2) */
    push_long(m, r, 0x01548Cu);                                        /* 0x015488 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01548C clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                      /* 0x015490 move.w #$a, $10(a2) */
    push_long(m, r, 0x01549Au);                                        /* 0x015496 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
L_01549A:
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x01549A bclr.b #$7, $0(a2) */
    push_long(m, r, 0x0154A4u);                                        /* 0x0154A0 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    wr8(m, a2, (uint8_t)(rd8(m, a2) | 0x80u));                         /* 0x0154A4 bset.b #$7, $0(a2) */
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_0154C2;             /* 0x0154AA..0x0154B0 btst.b #$5, $1(a2) ; beq.b $154c2 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0154B2 bclr.b #$5, $1(a2) */
    wr8(m, a2 + 0x03u, (uint8_t)(rd8(m, a2 + 0x03u) & 0xFBu));         /* 0x0154B8 bclr.b #$2, $3(a2) */
    r->d[0] = 0x0u;                                                    /* 0x0154BE moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x0154C0 rts */
    r->a[7] += 4u;
    return 0;
L_0154C2:
    if (rd16(m, a2 + 0x5Eu) == 0u) goto L_0154D6;                      /* 0x0154C2..0x0154C6 tst.w $5e(a2) ; beq.b $154d6 */
    wr8(m, a2, (uint8_t)(rd8(m, a2) & 0x7Fu));                         /* 0x0154C8 bclr.b #$7, $0(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x0154CE clr.w $5e(a2) */
    r->d[0] = 0xFFFFFFFFu;                                             /* 0x0154D2 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                          /* 0x0154D4 rts */
    r->a[7] += 4u;
    return 0;
L_0154D6:
    wr8(m, a2 + 0x67u, (uint8_t)(rd8(m, a2 + 0x67u) | 0x0Fu));         /* 0x0154D6 ori.b #$f, $67(a2) */
    push_long(m, r, 0x0154E0u);                                        /* 0x0154DC jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_0154E0:
    goto L_01549A;                                                     /* 0x0154E0 bra.b $1549a */
}
