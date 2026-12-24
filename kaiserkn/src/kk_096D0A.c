/* ROM 0x096D0A: shared routine (was private in 87 files) */
#include "kk_auto.h"

/* ROM 0x096D0A: sound request gate; returns immediately when A5+0x1398 is non-negative and bit 6 of A5+0x3156 is clear. */
int Kk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) >= 0 &&                       /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
        (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {                    /* 0x096D10..0x096D16 btst.b #$6,$3156(a5) ; bne.b $96d1a */
        r->a[7] += 4u;                                             /* 0x096D18 rts */
        return 0;
    }
    return Kk_096D1A(m, r);
}
