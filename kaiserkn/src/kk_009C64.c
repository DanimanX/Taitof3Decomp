/* ROM 0x009C64: palette viewer of the test menu: choose the part red, green or blue (0 to 2). */
#include "kk_auto.h"

int Kk_009C64(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x3019u) & 8u) != 0u) goto L_009C80;       /* 0x009C64 btst.b #$3, $3019(a5) ; 0x009C6A bne.b $9c80 */
    wr16(m, r->a[5] + 0x27FCu, rd16(m, r->a[5] + 0x27FCu) + 1u);     /* 0x009C6C addq.w #$1, $27fc(a5) */
    if (rd16(m, r->a[5] + 0x27FCu) != 3u) goto L_009C7E;             /* 0x009C70 cmpi.w #$3, $27fc(a5) ; 0x009C76 bne.b $9c7e */
    wr16(m, r->a[5] + 0x27FCu, 0u);                                  /* 0x009C78 move.w #$0, $27fc(a5) */
L_009C7E:
    r->pc = rd32(m, r->a[7]);                                        /* 0x009C7E rts */
    r->a[7] += 4u;
    return 0;
L_009C80:
    if ((rd8(m, r->a[5] + 0x3019u) & 4u) != 0u) goto L_009C94;       /* 0x009C80 btst.b #$2, $3019(a5) ; 0x009C86 bne.b $9c94 */
    wr16(m, r->a[5] + 0x27FCu, rd16(m, r->a[5] + 0x27FCu) - 1u);     /* 0x009C88 subq.w #$1, $27fc(a5) */
    if ((int16_t)rd16(m, r->a[5] + 0x27FCu) >= 0) goto L_009C94;     /* 0x009C8C bpl.b $9c94 */
    wr16(m, r->a[5] + 0x27FCu, 2u);                                  /* 0x009C8E move.w #$2, $27fc(a5) */
L_009C94:
    r->pc = rd32(m, r->a[7]);                                        /* 0x009C94 rts */
    r->a[7] += 4u;
    return 0;
}
