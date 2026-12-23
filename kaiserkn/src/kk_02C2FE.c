/* ROM 0x02C2FE: AI branch on opponent state A3+0x1A: check range D2.w and A2+1 bits 1..0 (exiting to 0x02C22E or 0x02C068), or call 0x02AAB8 (which enters 0x02AA22/0x02A8A2 and yields at 0x000A86). */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C2FE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C346u: goto L_02C346;   /* entry: handler in the weight table 0x02C0C4 */
    case 0x02C324u: goto L_02C324;
    case 0x02C342u: goto L_02C342;
    case 0x02C374u: goto L_02C374;
    default: break;
    }
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02C346;               /* 0x02C2FE tst.w $1a(a3) ; 0x02C302 bne.b $2c346 */
    wr8(m, r->a[2] + 0x67u, 0xFBu);                                  /* 0x02C304 move.b #$fb, $67(a2) */
    r->d[0] = 0x22u;                                                 /* 0x02C30A moveq #$22, d0 */
    r->d[0] |= 0x50000u;                                             /* 0x02C30C ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02C312 move.l #$900030, d1 */
    r->d[4] = 0x740048u;                                             /* 0x02C318 move.l #$740048, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02C324u);                           /* 0x02C31E jsr $2aab8.l */
L_02C324:
    if (r->d[0] == 0u) { r->pc = 0x02C068u; return 0; }              /* 0x02C324 beq.w $2c068 */
    if ((int32_t)r->d[6] < 0) { r->pc = 0x02C068u; return 0; }       /* 0x02C328 tst.l d6 ; 0x02C32A bmi.w $2c068 */
    CALL(Kk_02AE04, 0x02AE04u, 0x02C334u);                           /* 0x02C32E jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02C068u; return 0; }    /* 0x02C334 beq.w $2c068 */
    r->d[0] = set_word(r->d[0], 0x1Du);                              /* 0x02C338 move.w #$1d, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02C342u);                           /* 0x02C33C jsr $2a96a.l */
L_02C342:
    r->pc = 0x02C068u; return 0;                                     /* 0x02C342 bra.w $2c068 */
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
