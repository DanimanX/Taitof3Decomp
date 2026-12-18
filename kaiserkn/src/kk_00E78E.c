/* ROM 0x00E78E: set A2+0x12 to 0x10 if A2+0x14 == 6, else 0x12. */
#include "kk_auto.h"

int Kk_00E78E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (rd16(m, a2 + 0x14u) == 6u) {                               /* 0x00E78E..0x00E794 cmpi.w #$6,$14(a2) ; bne.b $e79e */
        wr16(m, a2 + 0x12u, 0x0010u);                              /* 0x00E796 move.w #$10,$12(a2) */
    } else {
        wr16(m, a2 + 0x12u, 0x0012u);                              /* 0x00E79E move.w #$12,$12(a2) */
    }
    r->a[7] += 4u;                                                 /* 0x00E79C / 0x00E7A4 rts */
    return 0;
}
