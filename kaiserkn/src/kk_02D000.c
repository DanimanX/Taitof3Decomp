/* ROM 0x02D000: AI aggressiveness check via Kk_02AE04 and PRNG roll to set cooldown A2+0x11E or exit to 0x02C068. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D000(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02D030u: goto L_02D030;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02D006u);                           /* 0x02D000 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02D48A;                      /* 0x02D006 beq.w $2d48a */
    CALL(Kk_001FFA, 0x001FFAu, 0x02D00Eu);                           /* 0x02D00A jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02D00E andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02CF60u; return 0; }    /* 0x02D012 beq.w $2cf60 */
L_02D016:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) { r->pc = 0x02C068u; return 0; } /* 0x02D016 cmpi.w #$4, $5c(a3) ; 0x02D01C bne.w $2c068 */
    if ((uint16_t)r->d[2] <= 0x40u) { r->pc = 0x02CFE4u; return 0; } /* 0x02D020 cmpi.w #$40, d2 ; 0x02D024 bls.b $2cfe4 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02D026 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02D030u);                           /* 0x02D02A jsr $2a8a2.l */
L_02D030:
    goto L_02D016;                                                   /* 0x02D030 bra.b $2d016 */
L_02D48A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02D48A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02D48E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02D49Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02D490 move.w $2d49a(pc, d0.w), $11e(a2) */
    r->pc = 0x02C068u; return 0;                                     /* 0x02D496 bra.w $2c068 */
}
