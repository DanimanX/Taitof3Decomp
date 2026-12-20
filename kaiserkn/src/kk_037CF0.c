/* ROM 0x037CF0: draw nonzero RNG step (1..3) via Kk_001FFA, pack (step<<3)<<16 | 0xE0 into D0, call 0x02AC20 (yields at 0x000A86 via 0x02ABB0/0x02A8A2 when |D2.w| < 0xE0), else exit to 0x037B98. */
#include "kk_auto.h"

int Kk_037CF0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d2w;
    uint32_t d0;

    switch (r->pc) {
    case 0x037CF0u:
        goto L_037CF0;
    default:
        return -1;
    }

L_037CF0:
    for (;;) {
        push_long(m, r, 0x00037CF4u);                              /* 0x037CF0 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) return -1;
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x037CF4 andi.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x037CF8 beq.b $37cf0 */
            break;
        }
    }

    d0w = (uint16_t)(d0w << 3);                                    /* 0x037CFA lsl.w #$3, d0 */
    d0 = set_word(r->d[0], d0w);
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x037CFC swap d0 */
    d0 = set_word(d0, 0x00E0u);                                    /* 0x037CFE move.w #$e0, d0 */
    r->d[0] = d0;

    push_long(m, r, 0x00037D08u);                                  /* 0x037D02 jsr $2ac20.l */
    /* ROM 0x02AC20: compare |D2.w| with D0.w; yield via 0x02ABB0/0x02A8A2 if <, else return -1 */
    d2w = (uint16_t)r->d[2];
    if ((int16_t)d2w < 0) {                                        /* 0x02AC20..0x02AC22 tst.w d2 ; bpl.b $2ac26 (no capture reaches it yet) */
        d2w = (uint16_t)(-(int16_t)d2w);                           /* 0x02AC24 neg.w d2 */
        r->d[2] = set_word(r->d[2], d2w);
    }
    if (d2w >= 0x00E0u) {                                          /* 0x02AC26..0x02AC28 cmp.w d0, d2 ; bcc.w $2a516 (no capture reaches it yet) */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x02A516 moveq #$ff, d0 */
        r->a[7] += 4u;                                             /* 0x02A518 rts */
        r->pc = 0x037B98u;                                         /* 0x037D08 bra.w $37b98 */
        return 0;
    }

    /* 0x02AC2C bra.b $2abb0 -> 0x02ABB0..0x02ABC2 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x02ABB8 swap d0 */
    r->d[0] = d0;
    push_long(m, r, d0);                                           /* 0x02ABBA move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, 0x0002u);                             /* 0x02ABBC move.w #$2, $58(a2) */
    push_long(m, r, 0x0002ABC6u);                                  /* 0x02ABC2 jsr $2a8a2(pc) */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
