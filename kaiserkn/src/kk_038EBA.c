/* ROM 0x038EBA: AI decision loop entry; reset task SP from A2+0x120, run reaction check Kk_039304, handle D6 bit 12 or roll RNG via Kk_001FFA (optional Kk_02A770) and dispatch through weighted table at 0x038F18. */
#include "kk_auto.h"

int Kk_038EBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d4w;
    uint32_t a0;

    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x038EBA movea.l $120(a2), a7 */

    push_long(m, r, 0x00038EC2u);                                  /* 0x038EBE jsr $39304(pc) */
    if (Kk_039304(m, r) < 0) return -1;
    if ((int32_t)r->d[0] == 0) {                                   /* 0x038EC2 beq.w $3949e */
        r->pc = 0x0003949Eu;
        return 0;
    }

    if ((r->d[6] & (1u << 12)) != 0u) {                            /* 0x038EC6..0x038ECA btst #$c, d6 ; bne.w $39252 */
        r->pc = 0x00039252u;
        return 0;
    }

    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x038ECE move.b #$ff, $67(a2) */

    push_long(m, r, 0x00038ED8u);                                  /* 0x038ED4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    d0w = (uint16_t)(r->d[0] & 0x0003u);                           /* 0x038ED8 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                               /* 0x038EDC beq.b $38ee4 */
        push_long(m, r, 0x00038EE4u);                              /* 0x038EDE jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) return -1;
    }

    push_long(m, r, 0x00038EE8u);                                  /* 0x038EE4 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x038EE8 andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    a0 = 0x00038F18u;                                              /* 0x038EEC lea.l $38f18(pc), a0 */
    d1w = rd16(m, a5 + 0x13BEu);                                   /* 0x038EF0 move.w $13be(a5), d1 */
    d1w = (uint16_t)((int16_t)d1w >> 3);                           /* 0x038EF4 asr.w #$3, d1 */
    d1w &= 0x0003u;                                                /* 0x038EF6 andi.w #$3, d1 */
    d4w = rd16(m, a5 + 0x13BCu);                                   /* 0x038EFA move.w $13bc(a5), d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x038EFE add.w d4, d4 */
    d4w = (uint16_t)(d4w + d4w);                                   /* 0x038F00 add.w d4, d4 */
    d1w = (uint16_t)(d1w + d4w);                                   /* 0x038F02 add.w d4, d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x038F04 add.w d1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {
        uint16_t w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w);/* 0x038F06 sub.w (a0, d1.w), d0 */
        uint16_t next = (uint16_t)(d0w - w);
        uint32_t borrow = (d0w < w) ? 1u : 0u;
        d0w = next;
        r->d[0] = set_word(r->d[0], d0w);
        if (borrow) {                                              /* 0x038F0A bcs.b $38f12 */
            break;
        }
        a0 += 0x24u;                                               /* 0x038F0C lea.l $24(a0), a0 */
    }

    a0 = rd32(m, a0 + 0x20u);                                      /* 0x038F12 movea.l $20(a0), a0 */
    r->a[0] = a0;
    r->pc = a0;                                                    /* 0x038F16 jmp (a0) */
    return 0;
}
