/* ROM 0x02E88C: AI dispatcher; reset task SP from A2+0x120, call Kk_02EF0C (exit to 0x02F07E if Z=1), test D6 bit 12 (exit to 0x02EE0C), set A2+0x67=0xFF, optionally call Kk_02A770 on Kk_02AE04 hit, and jump via weighted difficulty table 0x02E8E8. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02E88C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] = rd32(m, r->a[2] + 0x120u);                             /* 0x02E88C movea.l $120(a2), a7 */
    CALL(Kk_02EF0C, 0x02EF0Cu, 0x02E894u);                           /* 0x02E890 jsr $2ef0c(pc) */
    if (r->d[0] == 0u) { r->pc = 0x02F07Eu; return 0; }              /* 0x02E894 beq.w $2f07e */
    if ((r->d[6] & 0x1000u) != 0u) { r->pc = 0x02EE0Cu; return 0; }  /* 0x02E898 btst.b #$c, d6 ; 0x02E89C bne.w $2ee0c */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                  /* 0x02E8A0 move.b #$ff, $67(a2) */
    CALL(Kk_02AE04, 0x02AE04u, 0x02E8ACu);                           /* 0x02E8A6 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02E8B4;                      /* 0x02E8AC beq.b $2e8b4 */
    CALL(Kk_02A770, 0x02A770u, 0x02E8B4u);                           /* 0x02E8AE jsr $2a770.l */
L_02E8B4:
    CALL(Kk_001FFA, 0x001FFAu, 0x02E8B8u);                           /* 0x02E8B4 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x02E8B8 andi.w #$ff, d0 */
    r->a[0] = 0x02E8E8u;                                             /* 0x02E8BC lea.l $2e8e8(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));         /* 0x02E8C0 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));  /* 0x02E8C4 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));           /* 0x02E8C6 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));         /* 0x02E8CA move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02E8CE add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02E8D0 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));      /* 0x02E8D2 add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x02E8D4 add.w d1, d1 */
L_02E8D6:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1]))); /* 0x02E8D6 sub.w (a0, d1.w), d0 */
    if ((uint16_t)r->d[0] > 0xFFFFu - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1])) goto L_02E8E2; /* 0x02E8DA bcs.b $2e8e2 */
    r->a[0] = r->a[0] + 0x24u;                                       /* 0x02E8DC lea.l $24(a0), a0 */
    goto L_02E8D6;                                                   /* 0x02E8E0 bra.b $2e8d6 */
L_02E8E2:
    r->a[0] = rd32(m, r->a[0] + 0x20u);                              /* 0x02E8E2 movea.l $20(a0), a0; DATA 0x02E8E8-0x02E9E3: 7 entries of 16 weights.w (each column adds up to 256 or more, so the scan ends inside) and a handler address.l at +0x20 */
    r->pc = r->a[0];                                                 /* 0x02E8E6 jmp (a0) */
    return 0;
}
