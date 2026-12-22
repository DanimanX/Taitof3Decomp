/* ROM 0x02BC76: roll AI aggressiveness via Kk_02AE04; on miss update A2+0x11E from 0x02C02A, else check distance D2.w and opponent state A3+0x56/A3+0x5C and exit to 0x02AE64 (or yield via 0x000A86). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02BC76(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02BC96u: goto L_02BC96;
    case 0x02BCA4u: goto L_02BCA4;
    case 0x02BCB4u: goto L_02BCB4;
    case 0x02BCC8u: goto L_02BCC8;
    case 0x02BCE0u: goto L_02BCE0;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02BC7Cu);                           /* 0x02BC76 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02C01A;                      /* 0x02BC7C beq.w $2c01a */
    if ((uint16_t)r->d[2] > 0xA0u) goto L_02BC96;                    /* 0x02BC80 cmpi.w #$a0, d2 ; 0x02BC84 bhi.b $2bc96 */
    if ((uint16_t)r->d[2] <= 0x74u) goto L_02BCB6;                   /* 0x02BC86 cmpi.w #$74, d2 ; 0x02BC8A bls.b $2bcb6 */
    r->d[0] = set_word(r->d[0], 6u);                                 /* 0x02BC8C move.w #$6, d0 */
    CALL(Kk_02AA3C, 0x02AA3Cu, 0x02BC96u);                           /* 0x02BC90 jsr $2aa3c.l */
L_02BC96:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) { r->pc = 0x02AE64u; return 0; } /* 0x02BC96 cmpi.w #$5, $5c(a3) ; 0x02BC9C bne.w $2ae64 */
    CALL(Kk_02B174, 0x02B174u, 0x02BCA4u);                           /* 0x02BCA0 jsr $2b174(pc) */
L_02BCA4:
    if (r->d[0] == 0u) goto L_02BCAA;                                /* 0x02BCA4 beq.b $2bcaa */
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BCA6 bra.w $2ae64 */
L_02BCAA:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02BCAA clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02BCB4u);                           /* 0x02BCAE jsr $2a8a2.l */
L_02BCB4:
    goto L_02BC96;                                                   /* 0x02BCB4 bra.b $2bc96 */
L_02BCB6:
    if (rd16(m, r->a[3] + 0x56u) == 4u) goto L_02BCCC;               /* 0x02BCB6 cmpi.w #$4, $56(a3) ; 0x02BCBC beq.b $2bccc */
    r->d[0] = set_word(r->d[0], 0x1Cu);                              /* 0x02BCBE move.w #$1c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02BCC8u);                           /* 0x02BCC2 jsr $2a96a.l */
L_02BCC8:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BCC8 bra.w $2ae64 */
L_02BCCC:
    if (rd16(m, r->a[3] + 0x5Cu) != 5u) { r->pc = 0x02AE64u; return 0; } /* 0x02BCCC cmpi.w #$5, $5c(a3) ; 0x02BCD2 bne.w $2ae64 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02BCD6 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02BCE0u);                           /* 0x02BCDA jsr $2a8a2.l */
L_02BCE0:
    goto L_02BCCC;                                                   /* 0x02BCE0 bra.b $2bccc */
L_02C01A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02C01A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02C01E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02C02Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02C020 move.w $2c02a(pc, d0.w), $11e(a2) */
    r->pc = 0x02AE64u; return 0;                                     /* 0x02C026 bra.w $2ae64 */
}
