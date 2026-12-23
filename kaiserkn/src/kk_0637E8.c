/* ROM 0x0637E8: update a group of animation slots. Injected directly. */
#include "kk_auto.h"

int Kk_0637E8(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0x80800000u; /* 0x0637E8 */
    push_long(m, r, 0x000637F2u); /* 0x0637EE */
    if (Kk_063B2C(m, r) < 0) return -1;
    push_long(m, r, 0x000637F6u); /* 0x0637F2 */
    if (Kk_063B40(m, r) < 0) return -1;
    push_long(m, r, 0x000637FAu); /* 0x0637F6 */
    if (Kk_063B54(m, r) < 0) return -1;
    push_long(m, r, 0x000637FEu); /* 0x0637FA */
    if (Kk_063B68(m, r) < 0) return -1;
    push_long(m, r, 0x00063802u); /* 0x0637FE */
    if (Kk_063B7C(m, r) < 0) return -1;
    r->d[4] = 0x68680000u; /* 0x063802 */
    push_long(m, r, 0x0006380Cu); /* 0x063808 */
    if (Kk_063A56(m, r) < 0) return -1;
    push_long(m, r, 0x00063810u); /* 0x06380C */
    if (Kk_063A6A(m, r) < 0) return -1;
    push_long(m, r, 0x00063814u); /* 0x063810 */
    if (Kk_063A7E(m, r) < 0) return -1;
    push_long(m, r, 0x00063818u); /* 0x063814 */
    if (Kk_063A92(m, r) < 0) return -1;
    push_long(m, r, 0x0006381Cu); /* 0x063818 */
    if (Kk_063AA6(m, r) < 0) return -1;
    r->d[4] = 0x50500000u; /* 0x06381C */
    push_long(m, r, 0x00063826u); /* 0x063822 */
    if (Kk_063AC8(m, r) < 0) return -1;
    push_long(m, r, 0x0006382Au); /* 0x063826 */
    if (Kk_063ADC(m, r) < 0) return -1;
    push_long(m, r, 0x0006382Eu); /* 0x06382A */
    if (Kk_063AF0(m, r) < 0) return -1;
    push_long(m, r, 0x00063832u); /* 0x06382E */
    if (Kk_063B04(m, r) < 0) return -1;
    push_long(m, r, 0x00063836u); /* 0x063832 */
    if (Kk_063B18(m, r) < 0) return -1;
    r->a[7] += 4u; /* 0x063836 */
    return 0;
}
