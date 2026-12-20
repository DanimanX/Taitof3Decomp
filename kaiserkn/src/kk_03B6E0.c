/* ROM 0x03B6E0: AI decision loop dispatching via Kk_03BBC8, D6 bit 12, optional Kk_02A770, and weighted table 0x03B736. */
#include "kk_auto.h"

int Kk_03B6E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w, d1w, tbl;

    r->a[7] = rd32(m, a2 + 0x120u);                                /* 0x03B6E0 movea.l $120(a2), a7 */
    push_long(m, r, 0x0003B6E8u);                                  /* 0x03B6E4 jsr $3bbc8(pc) */
    if (Kk_03BBC8(m, r) < 0) {
        return -1;
    }
    if ((r->d[0] & 0xFFFFu) == 0u) {                               /* 0x03B6E8 beq.w $3bca2 */
        return 0;
    }
    if ((r->d[6] & 0x1000u) != 0u) {                               /* 0x03B6EC..0x03B6F0 btst #$c, d6 ; bne.w $3bac8 */
        return 0;
    }

    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x03B6F4 move.b #$ff, $67(a2) */
    push_long(m, r, 0x0003B6FEu);                                  /* 0x03B6FA jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    if ((r->d[0] & 0xFFFFu) != 0u) {                               /* 0x03B6FE beq.b $3b706 */
        push_long(m, r, 0x0003B706u);                              /* 0x03B700 jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
    }

    r->a[0] = 0x0003B736u;                                         /* 0x03B706 lea.l $3b736(pc), a0 */
    push_long(m, r, 0x0003B70Eu);                                  /* 0x03B70A jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) {
        return -1;
    }
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x03B70E andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    d1w = rd16(m, r->a[5] + 0x13BCu);                              /* 0x03B712 move.w $13bc(a5), d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x03B716 add.w d1, d1 */
    d1w = (uint16_t)(d1w + d1w);                                   /* 0x03B718 add.w d1, d1 */
    if ((int16_t)rd16(m, a2 + 0x60u) <= 0x0022) {                  /* 0x03B71A..0x03B720 cmpi.w #$22, $60(a2) ; bgt.b $3b724 */
        r->d[1] = 2u;                                              /* 0x03B722 moveq #$2, d1 */
        d1w = 2u;
    } else {
        r->d[1] = set_word(r->d[1], d1w);
    }

    for (;;) {
        tbl = rd16(m, (uint32_t)((int32_t)r->a[0] + (int32_t)(int16_t)d1w)); /* 0x03B724 sub.w (a0, d1.w), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(d0w - tbl));
        if (d0w < tbl) {                                           /* 0x03B728 bcs.b $3b730 */
            break;
        }
        d0w = (uint16_t)(d0w - tbl);
        r->a[0] += 0x24u;                                          /* 0x03B72A lea.l $24(a0), a0 */
    }                                                              /* 0x03B72E bra.b $3b724 */

    r->a[0] = rd32(m, r->a[0] + 0x20u);                            /* 0x03B730 movea.l $20(a0), a0 */
    return 0;                                                      /* 0x03B734 jmp (a0) */
}
