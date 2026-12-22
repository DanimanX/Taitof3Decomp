/* ROM 0x02A770: set fighter status byte A2+0x67 (0xF3/0xEF/0xF1/0xED) from D6 bits 31..30 and A5+0x3161 bit 5. */
#include "kk_auto.h"

int Kk_02A770(const f3mem_t *m, f3regs_t *r)
{
    if ((r->d[6] & 0x80000000u) != 0u) goto L_02A77C;                /* 0x02A770 btst.b #$1f, d6 ; 0x02A774 bne.b $2a77c */
    if ((r->d[6] & 0x40000000u) != 0u) goto L_02A794;                /* 0x02A776 btst.b #$1e, d6 ; 0x02A77A bne.b $2a794 */
L_02A77C:
    if ((rd8(m, r->a[5] + 0x3161u) & 0x20u) != 0u) goto L_02A78C;    /* 0x02A77C btst.b #$5, $3161(a5) ; 0x02A782 bne.b $2a78c */
    wr8(m, r->a[2] + 0x67u, 0xF3u);                                  /* 0x02A784 move.b #$f3, $67(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A78A rts */
    r->a[7] += 4u;
    return 0;
L_02A78C:
    wr8(m, r->a[2] + 0x67u, 0xEFu);                                  /* 0x02A78C move.b #$ef, $67(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A792 rts */
    r->a[7] += 4u;
    return 0;
L_02A794:
    if ((rd8(m, r->a[5] + 0x3161u) & 0x20u) != 0u) goto L_02A7A4;    /* 0x02A794 btst.b #$5, $3161(a5) ; 0x02A79A bne.b $2a7a4 */
    wr8(m, r->a[2] + 0x67u, 0xF1u);                                  /* 0x02A79C move.b #$f1, $67(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A7A2 rts */
    r->a[7] += 4u;
    return 0;
L_02A7A4:
    wr8(m, r->a[2] + 0x67u, 0xEDu);                                  /* 0x02A7A4 move.b #$ed, $67(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A7AA rts */
    r->a[7] += 4u;
    return 0;
}
