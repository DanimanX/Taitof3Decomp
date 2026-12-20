/* ROM 0x02AE2E: CPU fighter AI entry and decision loop; pop A2, init via Kk_02A522, install callbacks at A2+0x100..0x10C, wait via 0x02A596/0x02A8A2 (yielding at 0x000A86), then reset SP from A2+0x120, run Kk_02B3E6, check D6 bit 12, optionally call Kk_02A770, and dispatch through weighted table at 0x02AEC0. */
#include "kk_auto.h"

int Kk_02AE2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0w, d1w, d4w;

    switch (r->pc) {
    case 0x0002AE2Eu:
        goto L_02AE2E;
    case 0x0002AE64u:
        goto L_02AE64;
    default:
        return -1;
    }

L_02AE2E:
    a2 = rd32(m, r->a[7]);                                         /* 0x02AE2E movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;

    push_long(m, r, 0x0002AE36u);                                  /* 0x02AE30 jsr $2a522.l */
    if (Kk_02A522(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x100u, 0x0002B3E6u);                             /* 0x02AE36 move.l #$2b3e6, $100(a2) */
    wr32(m, a2 + 0x104u, 0x0002B3A0u);                             /* 0x02AE3E move.l #$2b3a0, $104(a2) */
    wr32(m, a2 + 0x108u, 0x0002B21Cu);                             /* 0x02AE46 move.l #$2b21c, $108(a2) */
    wr32(m, a2 + 0x10Cu, 0x0002B21Cu);                             /* 0x02AE4E move.l #$2b21c, $10c(a2) */
    wr16(m, a2 + 0x11Eu, 0u);                                      /* 0x02AE56 clr.w $11e(a2) */

    push_long(m, r, 0x0002AE60u);                                  /* 0x02AE5A jsr $2a596.l */
    push_long(m, r, 0x0002A59Au);                                  /* 0x02A596 jsr $2a8a2(pc) */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_02AE64:
    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x02AE64 movea.l $120(a2), a7 */

    push_long(m, r, 0x0002AE6Cu);                                  /* 0x02AE68 jsr $2b3e6(pc) */
    if (Kk_02B3E6(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02AE6C beq.w $2b5b0 */
        r->pc = 0x0002B5B0u;
        return 0;
    }

    if ((r->d[6] & (1u << 12)) != 0u) {                            /* 0x02AE70..0x02AE74 btst #$c, d6 ; bne.w $2b2e4 */
        /* 0x02AE74 (no capture reaches it yet, not counted) */
        r->pc = 0x0002B2E4u;
        return 0;
    }

    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x02AE78 move.b #$ff, $67(a2) */

    push_long(m, r, 0x0002AE84u);                                  /* 0x02AE7E jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x02AE84 beq.b $2ae8c */
        push_long(m, r, 0x0002AE8Cu);                              /* 0x02AE86 jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
    }

    push_long(m, r, 0x0002AE90u);                                  /* 0x02AE8C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x02AE90 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    a0 = 0x0002AEC0u;                                              /* 0x02AE94 lea.l $2aec0(pc), a0 */
    d1w = rd16(m, a5 + 0x13BEu);                                   /* 0x02AE98 move.w $13be(a5), d1 */
    d1w = (uint16_t)((int16_t)d1w >> 3);                           /* 0x02AE9C asr.w #$3, d1 */
    d1w &= 0x0003u;                                                /* 0x02AE9E andi.w #$3, d1 */
    d4w = rd16(m, a5 + 0x13BCu);                                   /* 0x02AEA2 move.w $13bc(a5), d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x02AEA6 add.w d4, d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x02AEA8 add.w d4, d4 */
    d1w = (uint16_t)(d1w + d4w);                                   /* 0x02AEAA add.w d4, d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x02AEAC add.w d1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {
        uint16_t w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w);/* 0x02AEAE sub.w (a0, d1.w), d0 */
        uint16_t next = (uint16_t)(d0w - w);
        uint32_t borrow = (d0w < w) ? 1u : 0u;
        d0w = next;
        r->d[0] = set_word(r->d[0], d0w);
        if (borrow) {                                              /* 0x02AEB2 bcs.b $2aeba */
            break;
        }
        a0 += 0x24u;                                               /* 0x02AEB4 lea.l $24(a0), a0 */
    }

    a0 = rd32(m, a0 + 0x20u);                                      /* 0x02AEBA movea.l $20(a0), a0 */
    r->a[0] = a0;
    r->pc = a0;                                                    /* 0x02AEBE jmp (a0) */
    return 0;
}
