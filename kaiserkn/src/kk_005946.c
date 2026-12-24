/* ROM 0x005960: other entry (forward), also translated in this file */
/* ROM 0x005946: air jump up (0x005960 forward, 0x00597A back): start it once, or go on with it; land at 0x005A70. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_005946(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        if (r->pc != 0x005960u && r->pc != 0x00597Au && r->pc != 0x005A02u) return 0;   /* rts to another caller of 0x0066DE */
    }
    switch (r->pc) {
    case 0x005A0Cu: goto L_005A0C;                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x005960u: goto L_005960;          /* forward and back */
    case 0x00597Au: goto L_00597A;          /* forward and back */
    case 0x005A02u: goto L_005A02;
    default: break;
    }
    if ((rd8(m, r->a[2] + 3u) & 2u) != 0u) goto L_0059E4;            /* 0x005946 btst.b #$1, $3(a2) ; 0x00594C bne.w $59e4 */
    wr16(m, r->a[2] + 0x5Au, 5u);                                    /* 0x005950 move.w #$5, $5a(a2) */
    wr32(m, r->a[2] + 0x34u, 0u);                                    /* 0x005956 clr.l $34(a2) */
    wr16(m, r->a[2] + 0xA2u, 0u);                                    /* 0x00595A clr.w $a2(a2) */
    goto L_0059A0;                                                   /* 0x00595E bra.b $59a0 */
L_005960:
    if ((rd8(m, r->a[2] + 3u) & 2u) != 0u) goto L_0059E4;            /* 0x005960 btst.b #$1, $3(a2) ; 0x005966 bne.w $59e4 */
    wr16(m, r->a[2] + 0x5Au, 6u);                                    /* 0x00596A move.w #$6, $5a(a2) */
    wr16(m, r->a[2] + 0xA2u, 0u);                                    /* 0x005970 clr.w $a2(a2) */
    r->d[0] = rd32(m, r->a[2] + 0x48u);                              /* 0x005974 move.l $48(a2), d0 */
    goto L_005992;                                                   /* 0x005978 bra.b $5992 */
L_00597A:
    if ((rd8(m, r->a[2] + 3u) & 2u) != 0u) goto L_0059E4;            /* 0x00597A btst.b #$1, $3(a2) ; 0x005980 bne.b $59e4 */
    wr16(m, r->a[2] + 0x5Au, 7u);                                    /* 0x005982 move.w #$7, $5a(a2) */
    wr16(m, r->a[2] + 0xA2u, 0u);                                    /* 0x005988 clr.w $a2(a2) */
    r->d[0] = rd32(m, r->a[2] + 0x48u);                              /* 0x00598C move.l $48(a2), d0 */
    r->d[0] = (uint32_t)-(int32_t)r->d[0];                           /* 0x005990 neg.l d0 */
L_005992:
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_00599C;          /* 0x005992 btst.b #$0, $c(a2) ; 0x005998 beq.b $599c */
    r->d[0] = (uint32_t)-(int32_t)r->d[0];                           /* 0x00599A neg.l d0 */
L_00599C:
    wr32(m, r->a[2] + 0x34u, r->d[0]);                               /* 0x00599C move.l d0, $34(a2) */
L_0059A0:
    CALL(Kk_0066D0, 0x0066D0u, 0x0059A4u);                           /* 0x0059A0 jsr $66d0(pc) */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) | 0x02u);              /* 0x0059A4 bset.b #$1, $3(a2) */
    push_long(m, r, r->d[0]);                                        /* 0x0059AA movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x91u);                              /* 0x0059AE move.w #$91, d0 */
    CALL(Kk_007C16, 0x007C16u, 0x0059B8u);                           /* 0x0059B2 jsr $7c16.l */
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x0059B8 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    wr32(m, r->a[2] + 0x38u, 0u);                                    /* 0x0059BC clr.l $38(a2) */
    wr32(m, r->a[2] + 0x3Cu, rd32(m, r->a[2] + 0x4Cu));              /* 0x0059C0 move.l $4c(a2), $3c(a2) */
    wr16(m, r->a[2] + 0x3Cu, rd16(m, r->a[2] + 0x3Cu) - 1u);         /* 0x0059C6 subq.w #$1, $3c(a2) */
    wr32(m, r->a[2] + 0x40u, rd32(m, r->a[2] + 0x50u));              /* 0x0059CA move.l $50(a2), $40(a2) */
    wr16(m, r->a[2] + 0x10u, 0xAu);                                  /* 0x0059D0 move.w #$a, $10(a2) */
    wr16(m, r->a[2] + 0x1Eu, rd16(m, r->a[2] + 0x20u));              /* 0x0059D6 move.w $20(a2), $1e(a2) */
    wr16(m, r->a[2] + 0xA8u, 0x30u);                                 /* 0x0059DC move.w #$30, $a8(a2) */
    goto L_0059F8;                                                   /* 0x0059E2 bra.b $59f8 */
L_0059E4:
    if ((int32_t)rd32(m, r->a[2] + 8u) > 0) goto L_0059F8;           /* 0x0059E4 tst.l $8(a2) ; 0x0059E8 bgt.b $59f8 */
    wr8(m, r->a[2] + 3u, rd8(m, r->a[2] + 3u) & 0xFDu);              /* 0x0059EA bclr.b #$1, $3(a2) */
    wr32(m, r->a[2] + 8u, 0u);                                       /* 0x0059F0 clr.l $8(a2) */
    r->pc = 0x005A70u; return 0;                                     /* 0x0059F4 bra.w $5a70 */
L_0059F8:
    wr16(m, r->a[2] + 0x62u, rd16(m, r->a[2] + 0xA2u));              /* 0x0059F8 move.w $a2(a2), $62(a2) */
    CALL(Kk_0066DE, 0x0066DEu, 0x005A02u);                           /* 0x0059FE jsr $66de(pc) */
L_005A02:
    wr16(m, r->a[2] + 0xA2u, rd16(m, r->a[2] + 0x62u));              /* 0x005A02 move.w $62(a2), $a2(a2) */
    r->a[0] = rd32(m, r->a[2] + 0x78u);                              /* 0x005A08 movea.l $78(a2), a0 */
L_005A0C:
    r->pc = r->a[0];                                                 /* 0x005A0C jmp (a0) */
    return 0;
}
