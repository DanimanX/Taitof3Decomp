/* ROM 0x02C24A: AI branch on A3+0x1A: check facing/distance via A2+1 or Kk_02AC2E + PRNG, exiting to 0x02C068 or yielding via 0x02A96A/0x02AAB8/0x02AB1E. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C24A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C26Au: goto L_02C26A;
    case 0x02C286u: goto L_02C286;
    case 0x02C374u: goto L_02C374;
    default: break;
    }
L_02C24A:
    if (rd16(m, r->a[3] + 0x1Au) != 0u) goto L_02C346;               /* 0x02C24A tst.w $1a(a3) ; 0x02C24E bne.w $2c346 */
    CALL(Kk_001FFA, 0x001FFAu, 0x02C256u);                           /* 0x02C252 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02C256 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02C24A;                      /* 0x02C25A beq.b $2c24a */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 2));           /* 0x02C25C lsl.w #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                     /* 0x02C25E swap d0 */
    r->d[0] = set_word(r->d[0], 0x68u);                              /* 0x02C260 move.w #$68, d0 */
    CALL(Kk_02AC2E, 0x02AC2Eu, 0x02C26Au);                           /* 0x02C264 jsr $2ac2e.l */
L_02C26A:
    if (r->d[0] == 0u) { r->pc = 0x02C068u; return 0; }              /* 0x02C26A beq.w $2c068 */
L_02C26E:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C272u);                           /* 0x02C26E jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) { r->pc = 0x02C068u; return 0; }       /* 0x02C272 bmi.w $2c068 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));         /* 0x02C276 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02C27A add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x02C290u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02C27C move.w $2c290(pc, d0.w), d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02C286u);                           /* 0x02C280 jsr $2a96a.l */
L_02C286:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C28Au);                           /* 0x02C286 jsr $1ffa.w */
    if ((int16_t)r->d[0] < 0) goto L_02C26E;                         /* 0x02C28A bmi.b $2c26e */
    r->pc = 0x02C068u; return 0;                                     /* 0x02C28C bra.w $2c068 */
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
