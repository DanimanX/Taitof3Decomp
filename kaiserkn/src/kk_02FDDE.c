/* ROM 0x02FDDE: AI decision loop dispatching via Kk_030326, D6 bit 12, optional Kk_02A770 (via Kk_02AE04), and weighted table 0x02FE3A. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02FDDE(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] = rd32(m, r->a[2] + 0x120u);                             /* 0x02FDDE movea.l $120(a2), a7 */
    CALL(Kk_030326, 0x030326u, 0x02FDE6u);                           /* 0x02FDE2 jsr $30326(pc) */
    if (r->d[0] == 0u) { r->pc = 0x0304CAu; return 0; }              /* 0x02FDE6 beq.w $304ca */
    if ((r->d[6] & 0x1000u) != 0u) { r->pc = 0x030230u; return 0; }  /* 0x02FDEA btst.b #$c, d6 ; 0x02FDEE bne.w $30230 */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                  /* 0x02FDF2 move.b #$ff, $67(a2) */
    CALL(Kk_02AE04, 0x02AE04u, 0x02FDFEu);                           /* 0x02FDF8 jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02FE06;                      /* 0x02FDFE beq.b $2fe06 */
    CALL(Kk_02A770, 0x02A770u, 0x02FE06u);                           /* 0x02FE00 jsr $2a770.l */
L_02FE06:
    CALL(Kk_001FFA, 0x001FFAu, 0x02FE0Au);                           /* 0x02FE06 jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x02FE0A andi.w #$ff, d0 */
    r->a[0] = 0x02FE3Au;                                             /* 0x02FE0E lea.l $2fe3a(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));         /* 0x02FE12 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));  /* 0x02FE16 asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));           /* 0x02FE18 andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));         /* 0x02FE1C move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02FE20 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02FE22 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));      /* 0x02FE24 add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x02FE26 add.w d1, d1 */
L_02FE28:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1]))); /* 0x02FE28 sub.w (a0, d1.w), d0 */
    if ((uint16_t)r->d[0] > 0xFFFFu - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1])) goto L_02FE34; /* 0x02FE2C bcs.b $2fe34 */
    r->a[0] = r->a[0] + 0x24u;                                       /* 0x02FE2E lea.l $24(a0), a0 */
    goto L_02FE28;                                                   /* 0x02FE32 bra.b $2fe28 */
L_02FE34:
    r->a[0] = rd32(m, r->a[0] + 0x20u);                              /* 0x02FE34 movea.l $20(a0), a0; DATA 0x02FE3A-0x02FF35: 7 entries of 16 weights.w (each column adds up to 256 or more, so the scan ends inside) and a handler address.l at +0x20 */
    r->pc = r->a[0];                                                 /* 0x02FE38 jmp (a0) */
    return 0;
}
