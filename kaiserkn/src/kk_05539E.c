/* ROM 0x05539E: clear the palettes: 0x05C712 in Japan (region 1), else 0x055382 */
#include "kk_auto.h"

int Kk_05539E(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x0005539Eu: goto L_05539E;
    case 0x000553AEu: goto L_0553AE;
    case 0x000553ACu: goto L_0553AC;
    case 0x000553B4u: goto L_0553B4;
    default: goto L_05539E;
    }

L_05539E:
    if (rd16(m, 0x001FFFFEu) == 0x0001u) goto L_0553AE;                /* 0x05539E..0x0553A6 cmpi.w #$1, $1ffffe.l ; beq.b $553ae */
    push_long(m, r, 0x000553ACu);                                      /* 0x0553A8 jsr $55382(pc) */
    if (Kk_055382(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0553AC:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0553AC rts  */
    return 0;
L_0553AE:
    push_long(m, r, 0x000553B4u);                                      /* 0x0553AE jsr $5c712.l */
    if (Kk_05C712(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_0553B4:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x0553B4 rts  */
    return 0;
}
