/* ROM 0x02B0C2: roll PRNG via 0x001FFA; if (D0.w & 3) == 0 and A3+0x1A != 0 with D2.w < 0x80 and (A2+1 & 3) != 0, exit to 0x02AE64. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B0C2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B0BAu: goto L_02B0BA;   /* entry: handler in the weight table 0x02AEC0 */
    case 0x02B056u: goto L_02B056;
    case 0x02B0DAu: goto L_02B0DA;
    case 0x02B0FAu: goto L_02B0FA;
    case 0x02B170u: goto L_02B170;
    default: break;
    }
L_02B0C2:
    CALL(Kk_001FFA, 0x001FFAu, 0x02B0C6u);                           /* 0x02B0C2 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02B0C6 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02B0BA;                      /* 0x02B0CA beq.b $2b0ba */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 4));           /* 0x02B0CC lsl.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02B0CE swap d0 */
    r->d[0] = set_word(r->d[0], 0x42u);                              /* 0x02B0D0 move.w #$42, d0 */
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x02B0DAu);                           /* 0x02B0D4 jsr $2ac2e.l */
L_02B0DA:
    if (r->d[0] == 0u) { r->pc = 0x02AE64u; return 0; }              /* 0x02B0DA beq.w $2ae64 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02B0DE move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02B0EE;          /* 0x02B0E2 btst.b #$0, $c(a2) ; 0x02B0E8 beq.b $2b0ee */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02B0EA move.b #$f7, d0 */
L_02B0EE:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02B0EE swap d0 */
    r->d[0] = set_word(r->d[0], 0x18u);                              /* 0x02B0F0 move.w #$18, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02B0FAu);                           /* 0x02B0F4 jsr $2a902.l */
L_02B0FA:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B0FA bra.w $2ae64 */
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
L_02B0BA:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02B142;               /* 0x02B0BA tst.w $1a(a3) ; 0x02B0BE bne.w $2b142 */
    goto L_02B0C2;
}
