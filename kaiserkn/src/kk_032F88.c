/* ROM 0x032F88: AI distance branch; <=0x60 queues anim 0x0C, <=0x80 queues anim 0x10, >0x80 with A3+0x62 > 5 queues anim 0x0C, else sets D0.w=0x28, updates A2+0x67 via 0x02A770, clears A2+0x58, and yields via 0x02A8A2 (0x000A86). */
#include "kk_auto.h"

int Kk_032F88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d2w = (uint16_t)r->d[2];

    if (d2w <= 0x0060u) {                                          /* 0x032F88..0x032F8C cmpi.w #$60, d2 ; bls.w $32f7a */
        goto L_032F7A;
    }
    if (d2w <= 0x0080u) {                                          /* 0x032F90..0x032F94 cmpi.w #$80, d2 ; bls.w $32fca */
        r->d[0] = set_word(r->d[0], 0x0010u);                      /* 0x032FCA move.w #$10, d0 */
        push_long(m, r, 0x00032FD4u);                              /* 0x032FCE jsr $2a96a.l */
        r->pc = 0x0002A96Au;
        return Kk_02A96A(m, r);                                    /* yields at 0x000A86 via 0x02A8A2 */
    }

    r->d[0] = set_word(r->d[0], 0x0028u);                          /* 0x032F98 move.w #$28, d0 */
    if (rd16(m, a3 + 0x62u) > 0x0005u) {                           /* 0x032F9C..0x032FA2 cmpi.w #$5, $62(a3) ; bhi.w $32f7a */
        goto L_032F7A;
    }

    push_long(m, r, r->d[0]);                                      /* 0x032FA6 movem.l d0, -(a7) */
    push_long(m, r, 0x00032FB0u);                                  /* 0x032FAA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x032FB0 clr.w $58(a2) */
    push_long(m, r, 0x00032FBAu);                                  /* 0x032FB4 jsr $2a8a2.l */
    /* 0x02A8A2 move.w #$1, -(a7) ; 0x02A8A6 jsr $a86.w */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x00000A86u;
    return 0;

L_032F7A:
    r->d[0] = set_word(r->d[0], 0x000Cu);                          /* 0x032F7A move.w #$c, d0 */
    push_long(m, r, 0x00032F84u);                                  /* 0x032F7E jsr $2a96a.l */
    r->pc = 0x0002A96Au;
    return Kk_02A96A(m, r);                                        /* yields at 0x000A86 via 0x02A8A2 */
}
