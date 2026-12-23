/* ROM 0x02B05A: if A3+0x1A != 0 check range/facing via 0x02B142, else roll non-zero 2-bit PRNG via 0x001FFA, check Kk_02AC2E <= 0x78, and roll PRNG sign to exit to 0x02AE64. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B05A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B03Eu: goto L_02B03E;   /* entry: handler in the weight table 0x02AEC0 */
    case 0x02B056u: goto L_02B056;
    case 0x02B07Au: goto L_02B07A;
    case 0x02B096u: goto L_02B096;
    case 0x02B170u: goto L_02B170;
    default: break;
    }
L_02B05A:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02B142;               /* 0x02B05A tst.w $1a(a3) ; 0x02B05E bne.w $2b142 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02B066u);                           /* 0x02B062 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02B066 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02B05A;                      /* 0x02B06A beq.b $2b05a */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 2));           /* 0x02B06C lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02B06E swap d0 */
    r->d[0] = set_word(r->d[0], 0x78u);                              /* 0x02B070 move.w #$78, d0 */
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x02B07Au);                           /* 0x02B074 jsr $2ac2e.l */
L_02B07A:
    if (r->d[0] == 0u) { r->pc = 0x02AE64u; return 0; }              /* 0x02B07A beq.w $2ae64 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02B082u);                           /* 0x02B07E jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) { r->pc = 0x02AE64u; return 0; }       /* 0x02B082 bmi.w $2ae64 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x02B086 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02B08A add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x02B09Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02B08C move.w $2b09a(pc, d0.w), d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02B096u);                           /* 0x02B090 jsr $2a96a.l */
L_02B096:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B096 bra.w $2ae64 */
L_02B142:
    if ((uint16_t)r->d[2] >= 0x80u) goto L_02B03E;                   /* 0x02B142 cmpi.w #$80, d2 ; 0x02B146 bcc.w $2b03e */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 1u)));    /* 0x02B14A move.b $1(a2), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 3u));            /* 0x02B14E andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) { r->pc = 0x02AE64u; return 0; }     /* 0x02B152 bne.w $2ae64 */
    r->d[0] = 0x22u;                                                 /* 0x02B156 moveq #$22, d0 */
    r->d[0] |= 0x60000u;                                             /* 0x02B158 ori.l #$60000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02B15E move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                             /* 0x02B164 move.l #$740048, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02B170u);                           /* 0x02B16A jsr $2aab8.l */
L_02B170:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B170 bra.w $2ae64 */
L_02B03E:
    CALL(Kk_02A770, 0x02A770u, 0x02B044u);                           /* 0x02B03E jsr $2a770.l */
    CALL(Kk_001FFA, 0x001FFAu, 0x02B048u);                           /* 0x02B044 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02B048 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02B03E;                      /* 0x02B04C beq.b $2b03e */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 3));           /* 0x02B04E lsl.w #$3, d0 */
    CALL(Kk_02AB16, 0x02AB16u, 0x02B056u);                           /* 0x02B050 jsr $2ab16.l */
L_02B056:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B056 bra.w $2ae64 */
}
