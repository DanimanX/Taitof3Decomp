/* ROM 0x098438: arm two 0x50-byte effect records at A4+0xC0 and A4+0x110
 * (state 1, timer 0x3C) and re-arm the caller's handler at A4+0x60 with
 * 0x98474, clearing the counters at A4+0x78 / A4+0x7A. */
#include "gl_auto.h"

int Gl_098438(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3;

    /* 0x098438 move.w #$0,$78(a4) */
    wr16(m, a4 + 0x0078u, 0u);
    /* 0x09843E move.w #$1,$64(a4) */
    wr16(m, a4 + 0x0064u, 1u);
    /* 0x098444 lea.l $c0(a4),a3 */
    a3 = a4 + 0x00C0u;
    r->a[3] = a3;
    wr16(m, a3, 1u);                                   /* 0x098448 move.w #$1,(a3) */
    wr16(m, a3 + 0x1Cu, 0x003Cu);                      /* 0x09844C move.w #$3c,$1c(a3) */
    a3 += 0x50u;                                       /* 0x098452 lea.l $50(a3),a3 */
    r->a[3] = a3;
    wr16(m, a3, 1u);                                   /* 0x098456 move.w #$1,(a3) */
    wr16(m, a3 + 0x1Cu, 0x003Cu);                      /* 0x09845A move.w #$3c,$1c(a3) */
    /* 0x098460 move.w #$46,$68(a4) */
    wr16(m, a4 + 0x0068u, 0x0046u);
    /* 0x098466 clr.w $7a(a4) */
    wr16(m, a4 + 0x007Au, 0u);
    /* 0x09846A move.l #$98474,$60(a4) */
    wr32(m, a4 + 0x0060u, 0x00098474u);

    r->a[7] += 4u;                                     /* 0x098472 rts */
    return 0;
}
