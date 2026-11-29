/* ROM 0x1329F6: check flag at A5+0x3500, clear A5+0x34FE if zero, then return */
#include "ea_auto.h"

int Ea_1329F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x1329F6 tst.w $3500(a5) */
    if (rd16(m, a5 + 0x3500u) != 0) {
        /* 0x1329FA bne.w $132a50 */
        return 0;
    }

    /* 0x1329FE clr.w $34fe(a5) */
    wr16(m, a5 + 0x34FEu, 0u);

    /* 0x132A02 rts */
    r->a[7] = sp + 4u;
    return 0;
}
