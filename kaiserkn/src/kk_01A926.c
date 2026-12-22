/* ROM 0x01A926: attack that slides forward: speed 4 pixels per frame, 0x2000 less each frame, until the script marks the stop at A4+6. */
#include "kk_auto.h"

int Kk_01A926(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01A982u: goto L_01A982;
    default: goto L_01A926;
    }
L_01A926:
    push_long(m, r, 0x01A92Au);                                        /* 0x01A926 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x01A92Eu);                                        /* 0x01A92A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    wr32(m, a2 + 0x34u, 0x40000u);                                     /* 0x01A92E move.l #$40000, $34(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFE000u);                                  /* 0x01A936 move.l #$ffffe000, $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                           /* 0x01A93E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                           /* 0x01A942 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01A946 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01A94A move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01A950 clr.w $54(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01A964;             /* 0x01A954..0x01A95A btst.b #$0, $c(a2) ; beq.b $1a964 */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01A95C neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x01A960 neg.l $38(a2) */
L_01A964:
    if (rd16(m, a2 + 0x5Eu) != 0u) goto L_01A984;                      /* 0x01A964..0x01A968 tst.w $5e(a2) ; bne.b $1a984 */
    if (rd32(m, a2 + 0x38u) == 0u) goto L_01A97E;                      /* 0x01A96A..0x01A96E tst.l $38(a2) ; beq.b $1a97e */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01A97E;                  /* 0x01A970..0x01A974 tst.b $6(a4) ; beq.b $1a97e */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01A976 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01A97A clr.l $38(a2) */
L_01A97E:
    push_long(m, r, 0x01A982u);                                        /* 0x01A97E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01A982:
    goto L_01A964;                                                     /* 0x01A982 bra.b $1a964 */
L_01A984:
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01A984 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x01A988 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x01A98C jmp (a0) */
    return 0;
}
