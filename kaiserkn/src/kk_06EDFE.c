/* ROM 0x06EDFE: check byte at (A0) for 0x2F/0x23, replace with 0x20 if matched,
 * otherwise call helper at 0x06EE32 and conditionally call 0x06EE20. */
#include "kk_auto.h"

int Kk_06EDFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sp = r->a[7];
    uint8_t  byte0;

    byte0 = rd8(m, a0);                            /* 0x06EDFE cmpi.b #$2f,(a0) */

    if (byte0 == 0x2F || byte0 == 0x23) {          /* 0x06EDFE..0x06EE08 cmpi.b #$2f,(a0) ; beq ; cmpi.b #$23,(a0) ; beq */
        wr8(m, a0, 0x20);                          /* 0x06EE1A move.b #$20,(a0) ; 0x06EE1E bra.b $6ee18 */
    } else {
        /* 0x06EE0A jsr $6EE32 */
        push_long(m, r, 0x06EE0E);
        Kk_06EE32(m, r);
        /* 0x06EE0E tst.b d0 ; 0x06EE10 bmi.b $6EE18 */
        if ((int8_t)(r->d[0] & 0xFF) >= 0) {
            /* 0x06EE12 jsr $6EE20 */
            push_long(m, r, 0x06EE18); /* 0x06EE12 jsr $6ee20.l */
            Kk_06EE20(m, r);
        }
    }

    /* 0x06EE18 rts */
    r->a[7] = sp + 4u;
    return 0;
}
