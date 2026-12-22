/* ROM 0x02B3A0: update fighter status byte via Kk_02A770 and decrement timer A2+0x11E. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B3A0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B3E0u: goto L_02B3E0;
    default: break;
    }
    if (rd8(m, r->a[2] + 0x67u) == 0xFFu) goto L_02B3BE;             /* 0x02B3A0 cmpi.b #$ff, $67(a2) ; 0x02B3A6 beq.b $2b3be */
    if (rd8(m, r->a[2] + 0x67u) == 0xF7u) goto L_02B3BE;             /* 0x02B3A8 cmpi.b #$f7, $67(a2) ; 0x02B3AE beq.b $2b3be */
    if (rd8(m, r->a[2] + 0x67u) == 0xFBu) goto L_02B3BE;             /* 0x02B3B0 cmpi.b #$fb, $67(a2) ; 0x02B3B6 beq.b $2b3be */
    CALL(Kk_02A770, 0x02A770u, 0x02B3BEu);                           /* 0x02B3B8 jsr $2a770.l */
L_02B3BE:
    if (rd16(m, r->a[2] + 0x11Eu) == 0u) goto L_02B3C8;              /* 0x02B3BE tst.w $11e(a2) ; 0x02B3C2 beq.b $2b3c8 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, r->a[2] + 0x11Eu) - 1u);       /* 0x02B3C4 subq.w #$1, $11e(a2) */
L_02B3C8:
    if ((int8_t)rd8(m, r->a[2]) < 0) goto L_02B3E4;                  /* 0x02B3C8 tst.b $0(a2) ; 0x02B3CC bmi.b $2b3e4 */
    if (rd8(m, r->a[5] + 0x139Au) == 0u) goto L_02B3E4;              /* 0x02B3CE tst.b $139a(a5) ; 0x02B3D2 beq.b $2b3e4 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02B3D4 clr.w $58(a2) */
L_02B3D8:
    push_word(m, r, 1u);                                             /* 0x02B3D8 move.w #$1, -(a7) */
    push_long(m, r, 0x02B3E0u);                                      /* 0x02B3DC jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_02B3E0:
    r->a[7] += 2u;                                                   /* 0x02B3E0 addq.l #$2, a7 */
    goto L_02B3D8;                                                   /* 0x02B3E2 bra.b $2b3d8 */
L_02B3E4:
    r->pc = rd32(m, r->a[7]);                                        /* 0x02B3E4 rts */
    r->a[7] += 4u;
    return 0;
}
