/* ROM 0x009C34: palette viewer of the test menu: choose the colour (0 to 0x1F). */
#include "kk_auto.h"

int Kk_009C34(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x3019u) & 0x20u) != 0u) goto L_009C40;    /* 0x009C34 btst.b #$5, $3019(a5) ; 0x009C3A bne.b $9c40 */
    wr16(m, r->a[5] + 0x27F8u, rd16(m, r->a[5] + 0x27F8u) + 1u);     /* 0x009C3C addq.w #$1, $27f8(a5) */
L_009C40:
    if ((rd8(m, r->a[5] + 0x3019u) & 0x10u) != 0u) goto L_009C4C;    /* 0x009C40 btst.b #$4, $3019(a5) ; 0x009C46 bne.b $9c4c */
    wr16(m, r->a[5] + 0x27F8u, rd16(m, r->a[5] + 0x27F8u) - 1u);     /* 0x009C48 subq.w #$1, $27f8(a5) */
L_009C4C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27F8u));         /* 0x009C4C move.w $27f8(a5), d0 */
    if ((int16_t)r->d[0] >= 0) goto L_009C56;                        /* 0x009C50 bpl.b $9c56 */
    r->d[0] = set_word(r->d[0], 0x1Fu);                              /* 0x009C52 move.w #$1f, d0 */
L_009C56:
    if ((int16_t)r->d[0] <= 0x1F) goto L_009C5E;                     /* 0x009C56 cmpi.w #$1f, d0 ; 0x009C5A ble.b $9c5e */
    r->d[0] = set_word(r->d[0], 0u);                                 /* 0x009C5C clr.w d0 */
L_009C5E:
    wr16(m, r->a[5] + 0x27F8u, (uint16_t)r->d[0]);                   /* 0x009C5E move.w d0, $27f8(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009C62 rts */
    r->a[7] += 4u;
    return 0;
}
