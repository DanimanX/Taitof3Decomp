/* ROM 0x02AE2E: CPU fighter AI entry and decision loop; pop A2, init via Kk_02A522, install callbacks at A2+0x100..0x10C, wait via 0x02A596/0x02A8A2 (yielding at 0x000A86), then reset SP from A2+0x120, run Kk_02B3E6, check D6 bit 12, optionally call Kk_02A770, and dispatch through weighted table at 0x02AEC0. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02AE2E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02AE60u: goto L_02AE60;
    case 0x02AE64u: goto L_02AE64;          /* the AI task restarts here for every decision */
    default: break;
    }
    r->a[2] = rd32(m, r->a[7]);                                      /* 0x02AE2E movea.l (a7)+, a2 */
    r->a[7] += 4u;
    CALL(Kk_02A522, 0x02A522u, 0x02AE36u);                           /* 0x02AE30 jsr $2a522.l */
    wr32(m, r->a[2] + 0x100u, 0x2B3E6u);                             /* 0x02AE36 move.l #$2b3e6, $100(a2) */
    wr32(m, r->a[2] + 0x104u, 0x2B3A0u);                             /* 0x02AE3E move.l #$2b3a0, $104(a2) */
    wr32(m, r->a[2] + 0x108u, 0x2B21Cu);                             /* 0x02AE46 move.l #$2b21c, $108(a2) */
    wr32(m, r->a[2] + 0x10Cu, 0x2B21Cu);                             /* 0x02AE4E move.l #$2b21c, $10c(a2) */
    wr16(m, r->a[2] + 0x11Eu, 0u);                                   /* 0x02AE56 clr.w $11e(a2) */
    CALL(Kk_02A596, 0x02A596u, 0x02AE60u);                           /* 0x02AE5A jsr $2a596.l */
L_02AE60:
    wr32(m, r->a[2] + 0x120u, r->a[7]);                              /* 0x02AE60 move.l a7, $120(a2) */
L_02AE64:
    r->a[7] = rd32(m, r->a[2] + 0x120u);                             /* 0x02AE64 movea.l $120(a2), a7 */
    CALL(Kk_02B3E6, 0x02B3E6u, 0x02AE6Cu);                           /* 0x02AE68 jsr $2b3e6(pc) */
    if (r->d[0] == 0u) { r->pc = 0x02B5B0u; return 0; }              /* 0x02AE6C beq.w $2b5b0 */
    if ((r->d[6] & 0x1000u) != 0u) { r->pc = 0x02B2E4u; return 0; }  /* 0x02AE70 btst.b #$c, d6 ; 0x02AE74 bne.w $2b2e4 */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                  /* 0x02AE78 move.b #$ff, $67(a2) */
    CALL(Kk_02AE04, 0x02AE04u, 0x02AE84u);                           /* 0x02AE7E jsr $2ae04.l */
    if ((uint16_t)r->d[0] == 0u) goto L_02AE8C;                      /* 0x02AE84 beq.b $2ae8c */
    CALL(Kk_02A770, 0x02A770u, 0x02AE8Cu);                           /* 0x02AE86 jsr $2a770.l */
L_02AE8C:
    CALL(Kk_001FFA, 0x001FFAu, 0x02AE90u);                           /* 0x02AE8C jsr $1ffa.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFFu));        /* 0x02AE90 andi.w #$ff, d0 */
    r->a[0] = 0x02AEC0u;                                             /* 0x02AE94 lea.l $2aec0(pc), a0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x13BEu));         /* 0x02AE98 move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)r->d[1] >> 3));  /* 0x02AE9C asr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));           /* 0x02AE9E andi.w #$3, d1 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[5] + 0x13BCu));         /* 0x02AEA2 move.w $13bc(a5), d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02AEA6 add.w d4, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + r->d[4]));      /* 0x02AEA8 add.w d4, d4 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[4]));      /* 0x02AEAA add.w d4, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[1]));      /* 0x02AEAC add.w d1, d1 */
L_02AEAE:
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1]))); /* 0x02AEAE sub.w (a0, d1.w), d0 */
    if ((uint16_t)r->d[0] > 0xFFFFu - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[1])) goto L_02AEBA; /* 0x02AEB2 bcs.b $2aeba */
    r->a[0] = r->a[0] + 0x24u;                                       /* 0x02AEB4 lea.l $24(a0), a0 */
    goto L_02AEAE;                                                   /* 0x02AEB8 bra.b $2aeae */
L_02AEBA:
    r->a[0] = rd32(m, r->a[0] + 0x20u);                              /* 0x02AEBA movea.l $20(a0), a0 */
    r->pc = r->a[0];                                                 /* 0x02AEBE jmp (a0) */
    return 0;
}
