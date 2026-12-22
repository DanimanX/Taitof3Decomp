/* ROM 0x02BEF6: check AI aggressiveness via Kk_02AE04; on miss update A2+0x11E from difficulty table at 0x02C02A and exit to 0x02AE64. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02BEF6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02BF2Eu: goto L_02BF2E;
    case 0x02BF3Au: goto L_02BF3A;
    case 0x02BF48u: goto L_02BF48;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02BEFCu);                           /* 0x02BEF6 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02C01A;                      /* 0x02BEFC beq.w $2c01a */
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02BF32;               /* 0x02BF00 tst.w $1a(a3) ; 0x02BF04 bne.b $2bf32 */
    if ((int32_t)r->d[6] < 0) goto L_02BF3E;                         /* 0x02BF06 tst.l d6 ; 0x02BF08 bmi.w $2bf3e */
    if ((r->d[6] & 0x4000000u) != 0u) goto L_02BF3E;                 /* 0x02BF0C btst.b #$1a, d6 ; 0x02BF10 bne.b $2bf3e */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02BF12 move.b #$f7, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02BF22;          /* 0x02BF16 btst.b #$0, $c(a2) ; 0x02BF1C beq.b $2bf22 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02BF1E move.b #$fb, d0 */
L_02BF22:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02BF22 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                 /* 0x02BF24 move.w #$9, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02BF2Eu);                           /* 0x02BF28 jsr $2a902.l */
L_02BF2E:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BF2E bra.w $2ae64 */
L_02BF32:
    r->d[0] = 6u;                                                    /* 0x02BF32 moveq #$6, d0 */
    CALL(Kk_02AA3C, 0x02AA3Cu, 0x02BF3Au);                           /* 0x02BF34 jsr $2aa3c.l */
L_02BF3A:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BF3A bra.w $2ae64 */
L_02BF3E:
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02BF3E clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02BF48u);                           /* 0x02BF42 jsr $2a8a2.l */
L_02BF48:
    if ((int32_t)r->d[6] >= 0) { r->pc = 0x02AE64u; return 0; }      /* 0x02BF48 tst.l d6 ; 0x02BF4A bpl.w $2ae64 */
    goto L_02BF3E;                                                   /* 0x02BF4E bra.b $2bf3e */
L_02C01A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02C01A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02C01E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02C02Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02C020 move.w $2c02a(pc, d0.w), $11e(a2) */
    r->pc = 0x02AE64u; return 0;                                     /* 0x02C026 bra.w $2ae64 */
}
