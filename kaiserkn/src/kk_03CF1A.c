/* ROM 0x03CF1A: add word (A0+0x18) to long score (A1+0xE0) clamped to 99,999,999 (0x05F5E0FF) unless (A1+2) is negative. */
#include "kk_auto.h"

int Kk_03CF1A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                                                       /* 0x03CF1A moveq #$0,d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x18u));              /* 0x03CF1C move.w $18(a0),d0 */
    if ((int8_t)rd8(m, r->a[1] + 0x2u) < 0) goto L_03CF3C;              /* 0x03CF20 tst.b $2(a1); 0x03CF24 bmi $3cf3c */
    wr32(m, r->a[1] + 0xE0u, rd32(m, r->a[1] + 0xE0u) + r->d[0]);       /* 0x03CF26 add.l d0,$e0(a1) */
    if (rd32(m, r->a[1] + 0xE0u) <= 0x05F5E0FFu) goto L_03CF3C;         /* 0x03CF2A cmpi.l #$5f5e0ff,$e0(a1); 0x03CF32 bls $3cf3c */
    wr32(m, r->a[1] + 0xE0u, 0x05F5E0FFu);                              /* 0x03CF34 move.l #$5f5e0ff,$e0(a1) */
L_03CF3C:
    r->a[7] += 4u; return 0;                                            /* 0x03CF3C rts */
}
