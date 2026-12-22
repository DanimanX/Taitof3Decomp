/* ROM 0x02B81E: */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02B81E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02B84Cu: goto L_02B84C;
    default: break;
    }
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02B834; /* 0x02B81E tst.b ([$2c, a3], $1) ; 0x02B826 bmi.b $2b834 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02AE64u; return 0; } /* 0x02B828 tst.b ([$30, a3], $1) ; 0x02B830 bpl.w $2ae64 */
L_02B834:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02B83Au);                           /* 0x02B834 jsr $2acb4.l */
    if ((int16_t)r->d[0] <= 0xA0) { r->pc = 0x02B6B4u; return 0; }   /* 0x02B83A cmpi.w #$a0, d0 ; 0x02B83E ble.w $2b6b4 */
    r->d[0] = set_word(r->d[0], 0x31u);                              /* 0x02B842 move.w #$31, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02B84Cu);                           /* 0x02B846 jsr $2a96a.l */
L_02B84C:
    r->pc = 0x02AE64u; return 0;                                     /* 0x02B84C bra.w $2ae64 */
}
