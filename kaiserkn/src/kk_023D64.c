/* ROM 0x023D64: clamp horizontal velocity $34(A2) to +/-0x34000 when D0.w >= 0x40, then call 0x023F8A and yield inside 0x024688 via 0x000A86. */
#include "kk_auto.h"

int Kk_023D64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x00023D8Au) {                                    /* 0x024688 returned */
        r->pc = 0x00023D52u;                                       /* 0x023D8A bra.b $23d52 */
        return 0;
    }
    if ((int16_t)r->d[0] >= 0x0040) {                              /* 0x023D64..0x023D68 cmpi.w #$40, d0 ; blt.b $23d82 */
        if ((int16_t)rd16(m, a2 + 0x34u) < 0) {                    /* 0x023D6A..0x023D6E tst.w $34(a2) ; bmi.b $23d7a */
            wr32(m, a2 + 0x34u, 0xFFFCC000u);                      /* 0x023D7A move.l #$fffcc000, $34(a2) */
        } else {
            wr32(m, a2 + 0x34u, 0x00034000u);                      /* 0x023D70..0x023D78 move.l #$34000, $34(a2) ; bra.b $23d82 */
        }
    }
    push_long(m, r, 0x00023D86u);                                  /* 0x023D82 jsr $23f8a(pc) */
    if (Kk_023F8A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00023D8Au);                                  /* 0x023D86 jsr $24688(pc) */
    return (r->pc = 0x024688u, Kk_023A9E(m, r));
}
