/* ROM 0x005BF0: play the ground action A2+0x5A (A2 = fighter); while its script allows it the action is cancelled by a command or by a change of the buttons. Ends in the control routine A2+0x78. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_005BF0(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x005C72u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x005C72u: goto L_005C72;
    default: break;
    }
    CALL(Kk_0066D0, 0x0066D0u, 0x005BF4u);                           /* 0x005BF0 jsr $66d0(pc) */
    CALL(Kk_0076F0, 0x0076F0u, 0x005BF8u);                           /* 0x005BF4 jsr $76f0(pc) */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x005BF8 clr.l $34(a2) */
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x005BFC clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, 0u);                                    /* 0x005C00 clr.l $3c(a2) */
    wr32(m, r->a[2] + 0x40u, 0u);                                    /* 0x005C04 clr.l $40(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                    /* 0x005C08 clr.w $62(a2) */
    wr16(m, r->a[2] + 0x10u, 0xBu);                                  /* 0x005C0C move.w #$b, $10(a2) */
    wr16(m, r->a[2] + 0x54u, 0u);                                    /* 0x005C12 clr.w $54(a2) */
    r->d[7] = rd32(m, r->a[2] + 0x66u);                              /* 0x005C16 move.l $66(a2), d7 */
    r->d[7] &= 0x70700707u;                                          /* 0x005C1A andi.l #$70700707, d7 */
L_005C20:
    if (rd16(m, r->a[2] + 0x5Eu) != 0u) goto L_005C4C;               /* 0x005C20 tst.w $5e(a2) ; 0x005C24 bne.b $5c4c */
    if ((uint16_t)r->d[6] != 0u) goto L_005C6E;                      /* 0x005C26 tst.w d6 ; 0x005C28 bne.b $5c6e */
    if (rd32(m, r->a[4] + 0xCu) != 0u) goto L_005C6E;                /* 0x005C2A tst.l $c(a4) ; 0x005C2E bne.b $5c6e */
    if ((int16_t)rd16(m, r->a[2] + 0x62u) >= 2) goto L_005C6E;       /* 0x005C30 cmpi.w #$2, $62(a2) ; 0x005C36 bge.b $5c6e */
    push_long(m, r, r->d[7]);                                        /* 0x005C38 movem.l d7, -(a7) */
    CALL(Kk_006A32, 0x006A32u, 0x005C40u);                           /* 0x005C3C jsr $6a32(pc) */
    r->d[7] = rd32(m, r->a[7]);                                      /* 0x005C40 movem.l (a7)+, d7 */
    r->a[7] += 4u;
    if ((rd8(m, r->a[2] + 1u) & 0x20u) == 0u) goto L_005C6E;         /* 0x005C44 btst.b #$5, $1(a2) ; 0x005C4A beq.b $5c6e */
L_005C4C:
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) & 0xDFu);              /* 0x005C4C bclr.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0x9Au, 0u);                                    /* 0x005C52 clr.w $9a(a2) */
    if ((rd8(m, r->a[2]) & 0x40u) == 0u) goto L_005C64;              /* 0x005C56 btst.b #$6, $0(a2) ; 0x005C5C beq.b $5c64 */
    wr16(m, r->a[2] + 0x9Au, 0x32u);                                 /* 0x005C5E move.w #$32, $9a(a2) */
L_005C64:
    wr16(m, r->a[2] + 0x5Eu, 0u);                                    /* 0x005C64 clr.w $5e(a2) */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x005C68 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                 /* 0x005C6C jmp (a0) */
    return 0;
L_005C6E:
    CALL(Kk_0066DE, 0x0066DEu, 0x005C72u);                           /* 0x005C6E jsr $66de(pc) */
L_005C72:
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_005C20;              /* 0x005C72 tst.b $139a(a5) ; 0x005C76 bne.b $5c20 */
    if (rd8(m, r->a[4] + 6u) == 0u) goto L_005C20;                   /* 0x005C78 tst.b $6(a4) ; 0x005C7C beq.b $5c20 */
    if ((rd8(m, r->a[2] + 1u) & 0x20u) != 0u) goto L_005C4C;         /* 0x005C7E btst.b #$5, $1(a2) ; 0x005C84 bne.b $5c4c */
    r->d[0] = rd32(m, r->a[2] + 0x66u);                              /* 0x005C86 move.l $66(a2), d0 */
    r->d[0] &= 0x70700707u;                                          /* 0x005C8A andi.l #$70700707, d0 */
    if (r->d[7] != r->d[0]) goto L_005C20;                           /* 0x005C90 cmp.l d0, d7 ; 0x005C92 bne.b $5c20 */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x005C94 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                 /* 0x005C98 jmp (a0) */
    return 0;
}
