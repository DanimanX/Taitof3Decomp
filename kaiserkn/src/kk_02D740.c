/* ROM 0x02D740: AI mid-range attack decision handler; when A3+0x1A != 0 checks (A2+1)&3 and exits to 0x02D4D8, else enters PRNG/approach/attack (0x02AC2E / 0x02A902). */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D740(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D760u: goto L_02D760;
    case 0x02D780u: goto L_02D780;
    case 0x02D7FAu: goto L_02D7FA;
    case 0x02D824u: goto L_02D824;
    case 0x02D82Au: goto L_02D82A;
    default: break;
    }
L_02D740:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02D7D4;               /* 0x02D740 tst.w $1a(a3) ; 0x02D744 bne.w $2d7d4 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02D74Cu);                           /* 0x02D748 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D74C andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02D740;                      /* 0x02D750 beq.b $2d740 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 4));           /* 0x02D752 lsl.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02D754 swap d0 */
    r->d[0] = set_word(r->d[0], 0x40u);                              /* 0x02D756 move.w #$40, d0 */
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x02D760u);                           /* 0x02D75A jsr $2ac2e.l */
L_02D760:
    if (r->d[0] == 0u) { r->pc = 0x02D4D8u; return 0; }              /* 0x02D760 beq.w $2d4d8 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02D764 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02D774;          /* 0x02D768 btst.b #$0, $c(a2) ; 0x02D76E beq.b $2d774 */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02D770 move.b #$f7, d0 */
L_02D774:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02D774 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                 /* 0x02D776 move.w #$9, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02D780u);                           /* 0x02D77A jsr $2a902.l */
L_02D780:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02D780 bra.w $2d4d8 */
L_02D7D4:
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 1u)));    /* 0x02D7D4 move.b $1(a2), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 3u));            /* 0x02D7D8 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) { r->pc = 0x02D4D8u; return 0; }     /* 0x02D7DC bne.w $2d4d8 */
    r->d[0] = 0x23u;                                                 /* 0x02D7E0 moveq #$23, d0 */
    r->d[0] |= 0x60000u;                                             /* 0x02D7E2 ori.l #$60000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02D7E8 move.l #$900030, d1 */
    r->d[4] = 0x7C004Eu;                                             /* 0x02D7EE move.l #$7c004e, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02D7FAu);                           /* 0x02D7F4 jsr $2aab8.l */
L_02D7FA:
    if (r->d[0] == 0u) { r->pc = 0x02D4D8u; return 0; }              /* 0x02D7FA beq.w $2d4d8 */
    CALL(Kk_02AE04, 0x02AE04u, 0x02D804u);                           /* 0x02D7FE jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02D4D8u; return 0; }    /* 0x02D804 beq.w $2d4d8 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02D80Cu);                           /* 0x02D808 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x02D80C andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) { r->pc = 0x02D4D8u; return 0; }    /* 0x02D810 bne.w $2d4d8 */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                  /* 0x02D814 move.b #$ff, $67(a2) */
    r->d[0] = set_word(r->d[0], 0x38u);                              /* 0x02D81A move.w #$38, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02D824u);                           /* 0x02D81E jsr $2a96a.l */
L_02D824:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02D82Au);                           /* 0x02D824 jsr $2a8a2.l */
L_02D82A:
    if ((int32_t)r->d[7] < 0) goto L_02D824;                         /* 0x02D82A tst.l d7 ; 0x02D82C bmi.b $2d824 */
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02D82E bra.w $2d4d8 */
}
