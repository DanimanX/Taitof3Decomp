/* ROM 0x084912: frame handler of the camera A2 */
#include "kk_auto.h"



int Kk_084912(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x00084912u: goto L_084912;
    case 0x00084916u: goto L_084916;
    case 0x0008491Au: goto L_08491A;
    default: return -1;
    }

L_084912:
    push_long(m, r, 0x00084916u);                                      /* 0x084912 jsr $84bec(pc) */
    r->pc = 0x00084BECu;
    return 0;
L_084916:
    push_long(m, r, 0x0008491Au);                                      /* 0x084916 jsr $84e2a(pc) */
    r->pc = 0x00084E2Au;
    return 0;
L_08491A:
    wr16(m, r->a[2] + 0xCu, (uint16_t)(rd16(m, r->a[2] + 0xCu) + 0x0001u)); /* 0x08491A addq.w #$1, $c(a2) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x08491E rts  */
    return 0;
}
