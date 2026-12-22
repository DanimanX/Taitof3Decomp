/* ROM 0x02EA90: AI fighter action step; pick non-zero PRNG range ((1..3)<<4)|0x40, call Kk_02AC2E, then choose Kk_02A96A (action 0x46) or Kk_02A902 (action 9, flag 0xFB/0xF7) and yield via 0x000A86. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02EA90(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02EAA8u: goto L_02EAA8;
    case 0x02EAD6u: goto L_02EAD6;
    case 0x02EAF6u: goto L_02EAF6;
    case 0x02EB00u: goto L_02EB00;
    default: break;
    }
L_02EA90:
    CALL(Kk_001FFA, 0x001FFAu, 0x02EA94u);                           /* 0x02EA90 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02EA94 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02EA90;                      /* 0x02EA98 beq.b $2ea90 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 4));           /* 0x02EA9A lsl.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02EA9C swap d0 */
    r->d[0] = set_word(r->d[0], 0x40u);                              /* 0x02EA9E move.w #$40, d0 */
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x02EAA8u);                           /* 0x02EAA2 jsr $2ac2e.l */
L_02EAA8:
    if (r->d[0] == 0u) { r->pc = 0x02E88Cu; return 0; }              /* 0x02EAA8 beq.w $2e88c */
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) > 0) goto L_02EADA;        /* 0x02EAAC tst.b $1398(a5) ; 0x02EAB0 bgt.b $2eada */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) goto L_02EADA;             /* 0x02EAB2 cmpi.w #$1, $13a6(a5) ; 0x02EAB8 beq.b $2eada */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) goto L_02EADA;     /* 0x02EABA cmpi.w #$22, $60(a2) ; 0x02EAC0 bgt.b $2eada */
    CALL(Kk_001FFA, 0x001FFAu, 0x02EAC6u);                           /* 0x02EAC2 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x02EAC6 andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_02EADA;                      /* 0x02EACA bne.b $2eada */
    r->d[0] = set_word(r->d[0], 0x46u);                              /* 0x02EACC move.w #$46, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02EAD6u);                           /* 0x02EAD0 jsr $2a96a.l */
L_02EAD6:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EAD6 bra.w $2e88c */
L_02EADA:
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02EADA move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02EAEA;          /* 0x02EADE btst.b #$0, $c(a2) ; 0x02EAE4 beq.b $2eaea */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02EAE6 move.b #$f7, d0 */
L_02EAEA:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02EAEA swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                 /* 0x02EAEC move.w #$9, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02EAF6u);                           /* 0x02EAF0 jsr $2a902.l */
L_02EAF6:
    r->d[0] = set_word(r->d[0], 6u);                                 /* 0x02EAF6 move.w #$6, d0 */
    CALL(Kk_02AA3C, 0x02AA3Cu, 0x02EB00u);                           /* 0x02EAFA jsr $2aa3c.l */
L_02EB00:
    r->pc = 0x02E88Cu; return 0;                                     /* 0x02EB00 bra.w $2e88c */
}
