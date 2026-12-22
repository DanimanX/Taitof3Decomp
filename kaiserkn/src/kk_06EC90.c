/* ROM 0x06EC90: if A5+0x6A83 or A5+0x6A85 is negative, queue two packed palette uploads from 0x06D542 and 0x06D582 via Kk_0027FA. */
#include "kk_auto.h"

int Kk_06EC90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x6A83u) < 0) {                        /* 0x06EC90..0x06EC94 tst.b $6a83(a5) ; bmi.b $6ec9e */
        r->a[0] = 0x0006D542u;                                     /* 0x06EC9E lea.l $6d542.l,a0 */
        r->d[0] = 0x05C0001Fu;                                     /* 0x06ECA4 move.l #$5c0001f,d0 */
        push_long(m, r, 0x0006ECB0u);                              /* 0x06ECAA jsr $27fa.l */
        if (Kk_0027FA(m, r) < 0) {
            return -1;
        }
        r->a[0] = 0x0006D582u;                                     /* 0x06ECB0 lea.l $6d582.l,a0 */
        r->d[0] = 0x15A0001Fu;                                     /* 0x06ECB6 move.l #$15a0001f,d0 */
        push_long(m, r, 0x0006ECC2u);                              /* 0x06ECBC jsr $27fa.l ; 0x06ECC2 bra.b $6ec9c */
        if (Kk_0027FA(m, r) < 0) {
            return -1;
        }
    } else if ((int8_t)rd8(m, a5 + 0x6A85u) < 0) {                 /* 0x06EC96..0x06EC9A tst.b $6a85(a5) ; bmi.b $6ecc4 */
        r->a[0] = 0x0006D542u;                                     /* 0x06ECC4 lea.l $6d542.l,a0 */
        r->d[0] = 0x05E0001Fu;                                     /* 0x06ECCA move.l #$5e0001f,d0 */
        push_long(m, r, 0x0006ECD6u);                              /* 0x06ECD0 jsr $27fa.l */
        if (Kk_0027FA(m, r) < 0) {
            return -1;
        }
        r->a[0] = 0x0006D582u;                                     /* 0x06ECD6 lea.l $6d582.l,a0 */
        r->d[0] = 0x15A0001Fu;                                     /* 0x06ECDC move.l #$15a0001f,d0 */
        push_long(m, r, 0x0006ECE8u);                              /* 0x06ECE2 jsr $27fa.l ; 0x06ECE8 bra.b $6ec9c */
        if (Kk_0027FA(m, r) < 0) {
            return -1;
        }
    }
    r->a[7] += 4u;                                                 /* 0x06EC9C rts */
    return 0;
}
