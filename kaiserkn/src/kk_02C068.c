/* ROM 0x02C068: AI dispatcher; reset task SP from A2+0x120, call Kk_02C5EE (exit to 0x02C7AA if Z=1), test D6 bit 12 (exit to 0x02C4EE), set A2+0x67=0xFF, optionally call Kk_02A770 on Kk_02AE04 hit, and jump via weighted difficulty table 0x02C0C4. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02C068(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] = rd32(m, r->a[2] + 0x120u);                             /* 0x02C068 movea.l $120(a2), a7 */
    CALL(Kk_02C5EE, 0x02C5EEu, 0x02C070u);                           /* 0x02C06C jsr $2c5ee(pc) */
    if (r->d[0] == 0u) { r->pc = 0x02C7AAu; return 0; }              /* 0x02C070 beq.w $2c7aa */
    if ((r->d[6] & 0x1000u) != 0u) { r->pc = 0x02C4EEu; return 0; }  /* 0x02C074 btst.b #$c, d6 ; 0x02C078 bne.w $2c4ee */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                  /* 0x02C07C move.b #$ff, $67(a2) */
    CALL(Kk_02AE04, 0x02AE04u, 0x02C088u);                           /* 0x02C082 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02C090;                      /* 0x02C088 beq.b $2c090 */
    CALL(Kk_02A770, 0x02A770u, 0x02C090u);                           /* 0x02C08A jsr $2a770.l */
L_02C090:
    CALL(Kk_001FFA, 0x001FFAu, 0x02C094u);                           /* 0x02C090 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x02C094 andi.w #$ff, d0 */
    r->a[0] = 0x02C0C4u;                                             /* 0x02C098 lea.l $2c0c4(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));         /* 0x02C09C move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));  /* 0x02C0A0 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));           /* 0x02C0A2 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));         /* 0x02C0A6 move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02C0AA add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02C0AC add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));      /* 0x02C0AE add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x02C0B0 add.w d1, d1 */
L_02C0B2:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1]))); /* 0x02C0B2 sub.w (a0, d1.w), d0 */
    if ((uint16_t)r->d[0] > 0xFFFFu - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1])) goto L_02C0BE; /* 0x02C0B6 bcs.b $2c0be */
    r->a[0] = r->a[0] + 0x24u;                                       /* 0x02C0B8 lea.l $24(a0), a0 */
    goto L_02C0B2;                                                   /* 0x02C0BC bra.b $2c0b2 */
L_02C0BE:
    r->a[0] = rd32(m, r->a[0] + 0x20u);                              /* 0x02C0BE movea.l $20(a0), a0; DATA 0x02C0C4-0x02C1BF: 7 entries of 16 weights.w (each column adds up to 256 or more, so the scan ends inside) and a handler address.l at +0x20 */
    r->pc = r->a[0];                                                 /* 0x02C0C2 jmp (a0) */
    return 0;
}
