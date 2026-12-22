/* ROM 0x02E5B2: roll aggressiveness via Kk_02AE04 (exit 0x02E83E on miss), then check range D2.w, opponent state A3+0x62, and projectile distance/flags via Kk_02ACB4 (exiting to 0x02E66C when guarded/out of range). */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02E5B2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02E5F8u: goto L_02E5F8;
    case 0x02E602u: goto L_02E602;
    case 0x02E612u: goto L_02E612;
    case 0x02E63Au: goto L_02E63A;
    case 0x02E668u: goto L_02E668;
    default: break;
    }
    CALL(Kk_02AE04, 0x02AE04u, 0x02E5B8u);                           /* 0x02E5B2 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02E83Eu; return 0; }    /* 0x02E5B8 beq.w $2e83e */
    if ((uint16_t)r->d[2] > 0xA8u) goto L_02E616;                    /* 0x02E5BC cmpi.w #$a8, d2 ; 0x02E5C0 bhi.b $2e616 */
    if ((int16_t)rd16(m, r->a[3] + 0x62u) > 6) { r->pc = 0x02E66Cu; return 0; } /* 0x02E5C2 cmpi.w #$6, $62(a3) ; 0x02E5C8 bgt.w $2e66c */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                  /* 0x02E5CC move.b #$fd, $67(a2) */
    CALL(Kk_001FFA, 0x001FFAu, 0x02E5D6u);                           /* 0x02E5D2 jsr $1ffa.w */
    r->d[0] &= 1u;                                                   /* 0x02E5D6 andi.l #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x23u));        /* 0x02E5DC addi.w #$23, d0 */
    r->d[0] |= 0x50000u;                                             /* 0x02E5E0 ori.l #$50000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02E5E6 move.l #$900030, d1 */
    r->d[4] = 0x900050u;                                             /* 0x02E5EC move.l #$900050, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02E5F8u);                           /* 0x02E5F2 jsr $2aab8.l */
L_02E5F8:
    r->d[0] = set_word(r->d[0], 0x10u);                              /* 0x02E5F8 move.w #$10, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02E602u);                           /* 0x02E5FC jsr $2a96a.l */
L_02E602:
    CALL(Kk_001FFA, 0x001FFAu, 0x02E606u);                           /* 0x02E602 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));           /* 0x02E606 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) { r->pc = 0x02D4D8u; return 0; }    /* 0x02E60A bne.w $2d4d8 */
    CALL(Kk_02D894, 0x02D894u, 0x02E612u);                           /* 0x02E60E jsr $2d894(pc) */
L_02E612:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E612 bra.w $2d4d8 */
L_02E616:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02E61Cu);                           /* 0x02E616 jsr $2acb4.l */
    if ((uint16_t)r->d[0] <= 0xA0u) { r->pc = 0x02E66Cu; return 0; } /* 0x02E61C cmpi.w #$a0, d0 ; 0x02E620 bls.w $2e66c */
    if (rd16(m, rd32(m, r->a[2] + 0x30u) + 0x5Au) != 0u) goto L_02E63A; /* 0x02E624 tst.w ([$30, a2], $5a) ; 0x02E62C bne.w $2e63a */
    r->d[0] = set_word(r->d[0], 0x45u);                              /* 0x02E630 move.w #$45, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02E63Au);                           /* 0x02E634 jsr $2a96a.l */
L_02E63A:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02E640u);                           /* 0x02E63A jsr $2acb4.l */
    if ((uint16_t)r->d[0] <= 0xA0u) { r->pc = 0x02E66Cu; return 0; } /* 0x02E640 cmpi.w #$a0, d0 ; 0x02E644 bls.w $2e66c */
    if (rd16(m, rd32(m, r->a[2] + 0x2Cu) + 0x58u) != 0u) { r->pc = 0x02E66Cu; return 0; } /* 0x02E648 tst.w ([$2c, a2], $58) ; 0x02E650 bne.w $2e66c */
    CALL(Kk_02AE04, 0x02AE04u, 0x02E65Au);                           /* 0x02E654 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) { r->pc = 0x02E66Cu; return 0; }    /* 0x02E65A beq.w $2e66c */
    r->d[0] = set_word(r->d[0], 0x42u);                              /* 0x02E65E move.w #$42, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02E668u);                           /* 0x02E662 jsr $2a96a.l */
L_02E668:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02E668 bra.w $2d4d8 */
}
