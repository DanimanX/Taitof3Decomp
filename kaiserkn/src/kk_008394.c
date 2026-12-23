/* ROM 0x008394: menu item of the coin page: edit the low nibble of A5+0x3158, then keep A5+0x3159 not above it, or 0 when there is no choice */
#include "kk_auto.h"

int Kk_008394(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, 0x00008396u);                                      /* 0x008394 bsr.b $837a */
    r->pc = 0x0000837Au;
    if (Kk_008374(m, r) < 0) return -1;
    r->a[0] = a5 + 0x3158u;                                            /* 0x008396 lea.l $3158(a5), a0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x00839A move.b (a0)+, d0 */
    r->a[0] += 1u;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0]);               /* 0x00839C move.b (a0), d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0xF0u); /* 0x00839E andi.b #$f0, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[1] & 0xF0u); /* 0x0083A2 andi.b #$f0, d1 */
    if ((uint8_t)r->d[0] >= (uint8_t)r->d[1]) goto L_0083B0;           /* 0x0083A6..0x0083A8 cmp.b d1, d0 ; bcc.b $83b0 */
    wr8(m, r->a[0], (uint8_t)(rd8(m, r->a[0]) & 0x0Fu));               /* 0x0083AA andi.b #$f, (a0) */
    wr8(m, r->a[0], (uint8_t)(rd8(m, r->a[0]) | (uint8_t)r->d[0]));    /* 0x0083AE or.b d0, (a0) */
L_0083B0:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0] - 0x1u);        /* 0x0083B0 move.b -$1(a0), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] & 0x0Fu); /* 0x0083B4 andi.b #$f, d0 */
    if ((uint8_t)r->d[0] == 0x01u) goto L_0083C0;                      /* 0x0083B8..0x0083BC cmpi.b #$1, d0 ; beq.b $83c0 */
    wr8(m, r->a[0], 0u);                                               /* 0x0083BE clr.b (a0) */
L_0083C0:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0083C0 rts  */
    return 0;
}
