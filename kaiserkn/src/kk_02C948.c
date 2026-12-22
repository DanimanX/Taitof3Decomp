/* ROM 0x02C948: compute projectile reaction thresholds D4.w/D5.w via 0x02ADD8 (+0x00/-0x04), exit to 0x02C068 if neither projectile is active, else check facing delta via Kk_02ACB4 and exit to 0x02C916 when D0.w <= D5.w. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C948(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02C982u: goto L_02C982;
    case 0x02C9B8u: goto L_02C9B8;
    case 0x02C9CAu: goto L_02C9CA;
    case 0x02C9D6u: goto L_02C9D6;
    case 0x02C9DCu: goto L_02C9DC;
    case 0x02C9FAu: goto L_02C9FA;
    default: break;
    }
    CALL(Kk_02ADD8, 0x02ADD8u, 0x02C94Eu);                           /* 0x02C948 jsr $2add8.l */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                  /* 0x02C94E move.w d0, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                  /* 0x02C950 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));           /* 0x02C952 subq.w #$4, d5 */
L_02C954:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02C96A; /* 0x02C954 tst.b ([$2c, a3], $1) ; 0x02C95C bmi.b $2c96a */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02C068u; return 0; } /* 0x02C95E tst.b ([$30, a3], $1) ; 0x02C966 bpl.w $2c068 */
L_02C96A:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02C970u);                           /* 0x02C96A jsr $2acb4.l */
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) { r->pc = 0x02C916u; return 0; } /* 0x02C970 cmp.w d5, d0 ; 0x02C972 ble.b $2c916 */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_02C984;         /* 0x02C974 cmp.w d4, d0 ; 0x02C976 ble.b $2c984 */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02C978 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02C982u);                           /* 0x02C97C jsr $2a8a2.l */
L_02C982:
    goto L_02C954;                                                   /* 0x02C982 bra.b $2c954 */
L_02C984:
    if (rd16(m, r->a[3] + 0x56u) == 0xAu) goto L_02C9CE;             /* 0x02C984 cmpi.w #$a, $56(a3) ; 0x02C98A beq.b $2c9ce */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                  /* 0x02C98C move.b #$fd, $67(a2) */
    CALL(Kk_001FFA, 0x001FFAu, 0x02C996u);                           /* 0x02C992 jsr $1ffa.w */
    r->d[0] &= 3u;                                                   /* 0x02C996 andi.l #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x21u));        /* 0x02C99C addi.w #$21, d0 */
    r->d[0] |= 0x40000u;                                             /* 0x02C9A0 ori.l #$40000, d0 */
    r->d[1] = 0x900030u;                                             /* 0x02C9A6 move.l #$900030, d1 */
    r->d[4] = 0x800050u;                                             /* 0x02C9AC move.l #$800050, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02C9B8u);                           /* 0x02C9B2 jsr $2aab8.l */
L_02C9B8:
    if ((uint16_t)r->d[2] > 0x40u) { r->pc = 0x02C068u; return 0; }  /* 0x02C9B8 cmpi.w #$40, d2 ; 0x02C9BC bhi.w $2c068 */
    r->d[0] = set_word(r->d[0], 0x33u);                              /* 0x02C9C0 move.w #$33, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02C9CAu);                           /* 0x02C9C4 jsr $2a96a.l */
L_02C9CA:
    r->pc = 0x02C068u; return 0;                                     /* 0x02C9CA bra.w $2c068 */
L_02C9CE:
    r->d[0] = 4u;                                                    /* 0x02C9CE moveq #$4, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02C9D6u);                           /* 0x02C9D0 jsr $2aa22.l */
L_02C9D6:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02C9DCu);                           /* 0x02C9D6 jsr $2a8a2.l */
L_02C9DC:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02C068u; return 0; }      /* 0x02C9DC tst.l d7 ; 0x02C9DE bpl.w $2c068 */
    if (rd16(m, r->a[3] + 0x5Cu) == 9u) goto L_02C9F0;               /* 0x02C9E2 cmpi.w #$9, $5c(a3) ; 0x02C9E8 beq.b $2c9f0 */
    if ((uint16_t)r->d[2] > 0x70u) goto L_02C9D6;                    /* 0x02C9EA cmpi.w #$70, d2 ; 0x02C9EE bhi.b $2c9d6 */
L_02C9F0:
    r->d[0] = set_word(r->d[0], 0x23u);                              /* 0x02C9F0 move.w #$23, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02C9FAu);                           /* 0x02C9F4 jsr $2a9e0.l */
L_02C9FA:
    r->pc = 0x02C068u; return 0;                                     /* 0x02C9FA bra.w $2c068 */
}
