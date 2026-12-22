/* ROM 0x02C2B0: AI branch on A3+0x1A: if non-zero and D2.w < 0x80 with (A2+1 & 3) != 0 exit to 0x02C068, else yield via 0x02AAB8/0x02A902 -> 0x000A86. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C2B0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C2D0u: goto L_02C2D0;
    case 0x02C2F0u: goto L_02C2F0;
    case 0x02C2FAu: goto L_02C2FA;
    case 0x02C374u: goto L_02C374;
    default: break;
    }
L_02C2B0:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02C346;               /* 0x02C2B0 tst.w $1a(a3) ; 0x02C2B4 bne.w $2c346 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02C2BCu);                           /* 0x02C2B8 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02C2BC andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02C2B0;                      /* 0x02C2C0 beq.b $2c2b0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 4));           /* 0x02C2C2 lsl.w #$4, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02C2C4 swap d0 */
    r->d[0] = set_word(r->d[0], 0x3Eu);                              /* 0x02C2C6 move.w #$3e, d0 */
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x02C2D0u);                           /* 0x02C2CA jsr $2ac2e.l */
L_02C2D0:
    if (r->d[0] == 0u) { r->pc = 0x02C068u; return 0; }              /* 0x02C2D0 beq.w $2c068 */
    r->d[0] = set_byte(r->d[0], 0xFBu);                              /* 0x02C2D4 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02C2E4;          /* 0x02C2D8 btst.b #$0, $c(a2) ; 0x02C2DE beq.b $2c2e4 */
    r->d[0] = set_byte(r->d[0], 0xF7u);                              /* 0x02C2E0 move.b #$f7, d0 */
L_02C2E4:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02C2E4 swap d0 */
    r->d[0] = set_word(r->d[0], 0x17u);                              /* 0x02C2E6 move.w #$17, d0 */
    CALL(Kk_02A902, 0x02A902u, 0x02C2F0u);                           /* 0x02C2EA jsr $2a902.l */
L_02C2F0:
    r->d[0] = set_word(r->d[0], 6u);                                 /* 0x02C2F0 move.w #$6, d0 */
    CALL(Kk_02AA3C, 0x02AA3Cu, 0x02C2FAu);                           /* 0x02C2F4 jsr $2aa3c.l */
L_02C2FA:
    r->pc = 0x02C068u; return 0;                                     /* 0x02C2FA bra.w $2c068 */
L_02C346:
    if ((uint16_t)r->d[2] >= 0x80u) { r->pc = 0x02C22Eu; return 0; } /* 0x02C346 cmpi.w #$80, d2 ; 0x02C34A bcc.w $2c22e */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 1u)));    /* 0x02C34E move.b $1(a2), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] & 3u));            /* 0x02C352 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) { r->pc = 0x02C068u; return 0; }     /* 0x02C356 bne.w $2c068 */
    r->d[0] = 0x22u;                                                 /* 0x02C35A moveq #$22, d0 */
    r->d[0] |= 0x60000u;                                             /* 0x02C35C ori.l #$60000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02C362 move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                             /* 0x02C368 move.l #$740048, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02C374u);                           /* 0x02C36E jsr $2aab8.l */
L_02C374:
    r->pc = 0x02C068u; return 0;                                     /* 0x02C374 bra.w $2c068 */
}
