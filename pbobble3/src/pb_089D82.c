/* ROM 0x089D82: draw sprite entry A5-0x410 (1-based) from table *(A5-0x41C) at (A5-0x404, A5-0x402) with attr 0x100 via Pb_002A70. */
#include "pb_auto.h"

int Pb_089D82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0, d2;
    uint16_t d1w;
    int rc;

    a0 = rd32(m, a5 - 0x041Cu);                     /* 0x089D82 movea.l -$41c(a5), a0 */
    r->a[0] = a0;
    d0 = rd32(m, a5 - 0x0410u);                     /* 0x089D86 move.l -$410(a5), d0 */
    d0 = set_word(d0, rd16(m, a5 - 0x0404u));       /* 0x089D8A move.w -$404(a5), d0 */
    r->d[0] = d0;
    d1w = rd16(m, a5 - 0x0402u);                    /* 0x089D8E move.w -$402(a5), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    d2 = rd32(m, a5 - 0x0410u);                     /* 0x089D92 move.l -$410(a5), d2 */
    d2 -= 1u;                                       /* 0x089D96 subq.l #$1, d2 */
    d2 &= 0xFFFFFFFFu;                              /* 0x089D98 andi.l #$ffffffff, d2 */
    d2 <<= 2;                                       /* 0x089D9E lsl.l #$2, d2 */
    r->d[2] = d2;

    push_word(m, r, 0u);                            /* 0x089DA0 move.w #$0, -(a7) */
    push_word(m, r, 0x0100u);                       /* 0x089DA4 move.w #$100, -(a7) */
    push_word(m, r, d1w);                           /* 0x089DA8 move.w d1, -(a7) */
    push_word(m, r, (uint16_t)d0);                  /* 0x089DAA move.w d0, -(a7) */
    push_word(m, r, 0u);                            /* 0x089DAC move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a0 + d2));              /* 0x089DB0 move.l (a0, d2.l), -(a7) */
    push_long(m, r, 0x00089DBAu);                   /* 0x089DB4 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 0x0Eu;                               /* 0x089DBA lea.l $e(a7), a7 */
    r->a[7] += 4u;                                  /* 0x089DBE rts */
    return 0;
}
