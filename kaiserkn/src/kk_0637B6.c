/* ROM 0x0637B6: update a group of animation slots. Injected directly. */
#include "kk_auto.h"

int Kk_0637B6(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000637BAu); /* 0x0637B6 */
    if (Kk_0638E2(m, r) < 0) return -1;
    push_long(m, r, 0x000637BEu); /* 0x0637BA */
    if (Kk_0638F0(m, r) < 0) return -1;
    push_long(m, r, 0x000637C2u); /* 0x0637BE */
    if (Kk_0638FE(m, r) < 0) return -1;
    push_long(m, r, 0x000637C6u); /* 0x0637C2 */
    if (Kk_06390C(m, r) < 0) return -1;
    push_long(m, r, 0x000637CAu); /* 0x0637C6 */
    if (Kk_06391A(m, r) < 0) return -1;
    push_long(m, r, 0x000637CEu); /* 0x0637CA */
    if (Kk_063928(m, r) < 0) return -1;
    push_long(m, r, 0x000637D2u); /* 0x0637CE */
    if (Kk_063936(m, r) < 0) return -1;
    push_long(m, r, 0x000637D6u); /* 0x0637D2 */
    if (Kk_063944(m, r) < 0) return -1;
    push_long(m, r, 0x000637DAu); /* 0x0637D6 */
    if (Kk_063952(m, r) < 0) return -1;
    push_long(m, r, 0x000637DEu); /* 0x0637DA */
    if (Kk_063960(m, r) < 0) return -1;
    push_long(m, r, 0x000637E2u); /* 0x0637DE */
    if (Kk_06396E(m, r) < 0) return -1;
    push_long(m, r, 0x000637E6u); /* 0x0637E2 */
    if (Kk_06397C(m, r) < 0) return -1;
    r->a[7] += 4u; /* 0x0637E6 */
    return 0;
}
