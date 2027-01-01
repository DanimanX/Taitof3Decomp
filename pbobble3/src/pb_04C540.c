/* ROM 0x04C540: set bit 6 at A5+0x2E68 and call data tables at 0x12DB82 and 0x12DC0A (mid-routine segments via r->pc). */
#include "pb_auto.h"

int Pb_04C540(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;
    uint32_t a0;
    uint16_t d0w, d1w;

    switch (r->pc) {
    case 0x04C578u: goto L_04C578;
    case 0x04C59Au: goto L_04C59A;
    case 0x04C5BCu: goto L_04C5BC;
    default: break;
    }

    sp = r->a[7] - 12u;                             /* 0x04C540 movem.l d0-d1/a0, -(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->a[0]);

    a0 = a5 + 0x2E68u;                              /* 0x04C544 lea.l $2e68(a5), a0 */
    push_word(m, r, 0x0006u);                       /* 0x04C548 move.w #$6, -(a7) */
    d0w = rd16(m, r->a[7]);                         /* 0x04C54C move.w (a7)+, d0 */
    r->a[7] += 2u;
    r->d[0] = set_word(r->d[0], d0w);
    d1w = d0w;                                      /* 0x04C54E move.w d0, d1 */
    d1w >>= 3;                                      /* 0x04C550 lsr.w #$3, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x04C552 adda.w d1, a0 */
    d0w &= 0x0007u;                                 /* 0x04C554 andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr8(m, a0, rd8(m, a0) | (uint8_t)(1u << (d0w & 7u))); /* 0x04C558 bset.b d0, (a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x04C55A movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    push_word(m, r, 0x013Fu);                       /* 0x04C55E move.w #$13f, -(a7) */
    push_word(m, r, 0x00A0u);                       /* 0x04C562 move.w #$a0, -(a7) */
    push_word(m, r, 0x00E7u);                       /* 0x04C566 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04C56A move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04C56E move.w #$0, -(a7) */
    push_long(m, r, 0x0004C578u);                   /* 0x04C572 jsr $12db82.l */
    r->pc = 0x0012DB82u;                            /* 0x12DB82 holds data table (0288 0370...) */
    return 0;

L_04C578:
    r->a[7] += 10u;                                 /* 0x04C578 lea.l $a(a7), a7 */
    push_word(m, r, 0x0000u);                       /* 0x04C57C move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04C580 move.w #$0, -(a7) */
    push_word(m, r, 0x0001u);                       /* 0x04C584 move.w #$1, -(a7) */
    push_word(m, r, 0x00E7u);                       /* 0x04C588 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04C58C move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04C590 move.w #$0, -(a7) */
    push_long(m, r, 0x0004C59Au);                   /* 0x04C594 jsr $12dc0a.l */
    r->pc = 0x0012DC0Au;                            /* 0x12DC0A holds data table (0391 fff0...) */
    return 0;

L_04C59A:
    r->a[7] += 12u;                                 /* 0x04C59A lea.l $c(a7), a7 */
    push_word(m, r, 0x0000u);                       /* 0x04C59E move.w #$0, -(a7) */
    push_word(m, r, 0x0001u);                       /* 0x04C5A2 move.w #$1, -(a7) */
    push_word(m, r, 0x0001u);                       /* 0x04C5A6 move.w #$1, -(a7) */
    push_word(m, r, 0x00E7u);                       /* 0x04C5AA move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x04C5AE move.w #$0, -(a7) */
    push_word(m, r, 0x0001u);                       /* 0x04C5B2 move.w #$1, -(a7) */
    push_long(m, r, 0x0004C5BCu);                   /* 0x04C5B6 jsr $12dc0a.l */
    r->pc = 0x0012DC0Au;                            /* 0x12DC0A holds data table (0391 fff0...) */
    return 0;

L_04C5BC:
    r->a[7] += 12u;                                 /* 0x04C5BC lea.l $c(a7), a7 */
    r->pc = rd32(m, r->a[7]);                       /* 0x04C5C0 rts */
    r->a[7] += 4u;
    return 0;
}
