/* ROM 0x03CF3E: if A5+0x139A is 0, score, apply damage, and accumulate stun via defender (A1+0x6C). */
#include "kk_auto.h"

int Kk_03CF3E(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_03CF5E;                 /* 0x03CF3E tst.b $139a(a5); 0x03CF42 bne $3cf5e */
    push_long(m, r, r->a[2]);                                           /* 0x03CF44 move.l a2,-(a7) */
    r->a[2] = rd32(m, r->a[1] + 0x6Cu);                                 /* 0x03CF46 movea.l $6c(a1),a2 */
    { uint32_t v = r->a[1]; r->a[1] = r->a[2]; r->a[2] = v; }           /* 0x03CF4A exg a1,a2 */
    push_long(m, r, 0x0003CF50u); if (Kk_03CF1A(m, r) < 0) return -1;   /* 0x03CF4C jsr $3cf1a(pc) */
    push_long(m, r, 0x0003CF54u); if (Kk_03CDEA(m, r) < 0) return -1;   /* 0x03CF50 jsr $3cdea(pc) */
    if ((uint16_t)r->d[0] == 0xFFFFu) goto L_03CF5A;                    /* 0x03CF54 bcs $3cf5a */
    push_long(m, r, 0x0003CF5Au); if (Kk_03CEAA(m, r) < 0) return -1;   /* 0x03CF56 jsr $3ceaa(pc) */
L_03CF5A:
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x03CF5A movea.l (a7)+,a2 */
    { uint32_t v = r->a[2]; r->a[2] = r->a[1]; r->a[1] = v; }           /* 0x03CF5C exg a2,a1 */
L_03CF5E:
    r->a[7] += 4u; return 0;                                            /* 0x03CF5E rts */
}
