/* ROM 0x02BC36: roll AI aggressiveness via Kk_02AE04; on miss update A2+0x11E from 0x02C02A, else test PRNG & 3 to check D6 bit 29 at 0x02BBEC or A3+0x5C != 4 and exit to 0x02AE64. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02BC36(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02BC66u: goto L_02BC66;
    case 0x02BC72u: goto L_02BC72;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02BC3Cu);                           /* 0x02BC36 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02C01A;                      /* 0x02BC3C beq.w $2c01a */
    CALL(Kk_001FFA, 0x001FFAu, 0x02BC44u);                           /* 0x02BC40 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02BC44 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02BBECu; return 0; }    /* 0x02BC48 beq.b $2bbec */
L_02BC4A:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) { r->pc = 0x02AE64u; return 0; } /* 0x02BC4A cmpi.w #$4, $5c(a3) ; 0x02BC50 bne.w $2ae64 */
    if ((uint16_t)r->d[2] <= 0x80u) goto L_02BC68;                   /* 0x02BC54 cmpi.w #$80, d2 ; 0x02BC58 bls.w $2bc68 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02BC5C clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02BC66u);                           /* 0x02BC60 jsr $2a8a2.l */
L_02BC66:
    goto L_02BC4A;                                                   /* 0x02BC66 bra.b $2bc4a */
L_02BC68:
    r->d[0] = set_word(r->d[0], 0x1Cu);                              /* 0x02BC68 move.w #$1c, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02BC72u);                           /* 0x02BC6C jsr $2a96a.l */
L_02BC72:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02BC72 bra.w $2ae64 */
L_02C01A:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));         /* 0x02C01A move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x02C01E add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x02C02Au + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x02C020 move.w $2c02a(pc, d0.w), $11e(a2) */
    r->pc = 0x02AE64u; return 0;                                     /* 0x02C026 bra.w $2ae64 */
}
