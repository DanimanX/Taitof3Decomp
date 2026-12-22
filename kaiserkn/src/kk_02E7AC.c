/* ROM 0x02E7AC: roll aggressiveness check via Kk_02AE04 and exit to 0x02E83E on miss; on hit, enter guard/counter task yield via 0x02A8A2/0x02AA3C/0x02A902. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02E7AC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02E7E2u: goto L_02E7E2;
    case 0x02E7EEu: goto L_02E7EE;
    case 0x02E7FCu: goto L_02E7FC;
    case 0x02E804u: goto L_02E804;          /* entered by a branch from another fragment */
    case 0x02E82Eu: goto L_02E82E;
    case 0x02E83Au: goto L_02E83A;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02E7B2u);                           /* 0x02E7AC jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02E83Eu; return 0; }    /* 0x02E7B2 beq.w $2e83e */
    if ((int32_t)r->d[6] < 0) goto L_02E7F2;                         /* 0x02E7B6 tst.l d6 ; 0x02E7B8 bmi.b $2e7f2 */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02E7E6;               /* 0x02E7BA tst.w $1a(a3) ; 0x02E7BE bne.b $2e7e6 */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_02E7F2;                 /* 0x02E7C0 btst.b #$1a, d6 ; 0x02E7C4 bne.b $2e7f2 */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02E7C6 move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02E7D6;          /* 0x02E7CA btst.b #$0, $c(a2) ; 0x02E7D0 beq.b $2e7d6 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02E7D2 move.b #$fb, d0 */
L_02E7D6:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02E7D6 swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                              /* 0x02E7D8 move.w #$18, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02E7E2u);                           /* 0x02E7DC jsr $2a902.l */
L_02E7E2:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E7E2 bra.w $2d4d8 */
L_02E7E6:
    r->d[0] = 6u;                                                    /* 0x02E7E6 moveq #$6, d0 */
    CALL(Kk_02AA3C, 0x02AA3Cu, 0x02E7EEu);                           /* 0x02E7E8 jsr $2aa3c.l */
L_02E7EE:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E7EE bra.w $2d4d8 */
L_02E7F2:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02E7F2 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02E7FCu);                           /* 0x02E7F6 jsr $2a8a2.l */
L_02E7FC:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02D4D8u; return 0; }      /* 0x02E7FC tst.l d6 ; 0x02E7FE bpl.w $2d4d8 */
    goto L_02E7F2;                                                   /* 0x02E802 bra.b $2e7f2 */
L_02E804:
    CALL(Kk_02AE04, 0x02AE04u, 0x02E80Au);                           /* 0x02E804 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02E83Eu; return 0; }    /* 0x02E80A beq.b $2e83e */
L_02E80C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x16u));           /* 0x02E80C move.w $16(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xECu));        /* 0x02E810 addi.w #$ec, d0 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[3] + 0x18u)) goto L_02E830; /* 0x02E814 cmp.w $18(a3), d0 ; 0x02E818 beq.b $2e830 */
    if (rd16(m, r->a[3] + 0x5Cu) != 0xFu) { r->pc = 0x02D4D8u; return 0; } /* 0x02E81A cmpi.w #$f, $5c(a3) ; 0x02E820 bne.w $2d4d8 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02E824 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02E82Eu);                           /* 0x02E828 jsr $2a8a2.l */
L_02E82E:
    goto L_02E80C;                                                   /* 0x02E82E bra.b $2e80c */
L_02E830:
    r->d[0] = set_word(r->d[0], 0x35u);                              /* 0x02E830 move.w #$35, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02E83Au);                           /* 0x02E834 jsr $2a96a.l */
L_02E83A:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E83A bra.w $2d4d8 */
}
