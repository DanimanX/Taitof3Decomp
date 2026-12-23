/* ROM 0x02B0FE: AI close/mid-range decision handler; branches on A3+0x1A, D2.w, and (A2+1)&3, either exiting to 0x02AE64 or yielding to 0x000A86 via 0x02AAB8 / 0x02B03E -> 0x02A8A2. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B0FE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B142u: goto L_02B142;   /* entry: handler in the weight table 0x02AEC0 */
    case 0x02B056u: goto L_02B056;
    case 0x02B120u: goto L_02B120;
    case 0x02B13Eu: goto L_02B13E;
    case 0x02B170u: goto L_02B170;
    default: break;
    }
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02B142;               /* 0x02B0FE tst.w $1a(a3) ; 0x02B102 bne.w $2b142 */
    r->d[0] = 0x22u;                                                 /* 0x02B106 moveq #$22, d0 */
    r->d[0] |= 0x50000u;                                             /* 0x02B108 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02B10E move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                             /* 0x02B114 move.l #$740048, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02B120u);                           /* 0x02B11A jsr $2aab8.l */
L_02B120:
    if (r->d[0] == 0u) { r->pc = 0x02AE64u; return 0; }              /* 0x02B120 beq.w $2ae64 */
    if ((int32_t)r->d[6] < 0) { r->pc = 0x02AE64u; return 0; }       /* 0x02B124 tst.l d6 ; 0x02B126 bmi.w $2ae64 */
    CALL(Kk_02AE04, 0x02AE04u, 0x02B130u);                           /* 0x02B12A jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02AE64u; return 0; }    /* 0x02B130 beq.w $2ae64 */
    r->d[0] = set_word(r->d[0], 0x1Du);                              /* 0x02B134 move.w #$1d, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02B13Eu);                           /* 0x02B138 jsr $2a96a.l */
L_02B13E:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B13E bra.w $2ae64 */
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
