/* ROM 0x02D4D8: AI decision loop dispatching via Kk_02DAD0, D6 bit 12, optional Kk_02A770 (via Kk_02AE04), and weighted table 0x02D534. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02D4D8(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] = rd32(m, r->a[2] + 0x120u);                             /* 0x02D4D8 movea.l $120(a2), a7 */
    CALL(Kk_02DAD0, 0x02DAD0u, 0x02D4E0u);                           /* 0x02D4DC jsr $2dad0(pc) */
    if (r->d[0] == 0u) { r->pc = 0x02DC58u; return 0; }              /* 0x02D4E0 beq.w $2dc58 */
    if ((r->d[6] & 0x1000u) != 0u) { r->pc = 0x02D9DAu; return 0; }  /* 0x02D4E4 btst.b #$c, d6 ; 0x02D4E8 bne.w $2d9da */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                  /* 0x02D4EC move.b #$ff, $67(a2) */
    CALL(Kk_02AE04, 0x02AE04u, 0x02D4F8u);                           /* 0x02D4F2 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02D500;                      /* 0x02D4F8 beq.b $2d500 */
    CALL(Kk_02A770, 0x02A770u, 0x02D500u);                           /* 0x02D4FA jsr $2a770.l */
L_02D500:
    CALL(Kk_001FFA, 0x001FFAu, 0x02D504u);                           /* 0x02D500 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x02D504 andi.w #$ff, d0 */
    r->a[0] = 0x02D534u;                                             /* 0x02D508 lea.l $2d534(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));         /* 0x02D50C move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));  /* 0x02D510 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));           /* 0x02D512 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));         /* 0x02D516 move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02D51A add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02D51C add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));      /* 0x02D51E add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x02D520 add.w d1, d1 */
L_02D522:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1]))); /* 0x02D522 sub.w (a0, d1.w), d0 */
    if ((uint16_t)r->d[0] > 0xFFFFu - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1])) goto L_02D52E; /* 0x02D526 bcs.b $2d52e */
    r->a[0] = r->a[0] + 0x24u;                                       /* 0x02D528 lea.l $24(a0), a0 */
    goto L_02D522;                                                   /* 0x02D52C bra.b $2d522 */
L_02D52E:
    r->a[0] = rd32(m, r->a[0] + 0x20u);                              /* 0x02D52E movea.l $20(a0), a0; DATA 0x02D534-0x02D62F: 7 entries of 16 weights.w (each column adds up to 256 or more, so the scan ends inside) and a handler address.l at +0x20 */
    r->pc = r->a[0];                                                 /* 0x02D532 jmp (a0) */
    return 0;
}
