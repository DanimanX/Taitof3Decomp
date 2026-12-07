/* ROM 0x137F66: check flag at A5+0x34FE, if zero spawn two objects via 0x12C348 */
#include "ea_auto.h"

int Ea_137F66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x137F66 */
    if (rd16(m, a5 + 0x34FEu) != 0) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x137F70 */
    push_word(m, r, 1u);
    push_word(m, r, 0u);
    push_word(m, r, 0x80u);
    push_word(m, r, 0u);
    push_word(m, r, 0x1cu);
    push_word(m, r, 0x40u);
    push_word(m, r, 0xa0u);
    push_long(m, r, 0x138890u);
    push_long(m, r, 0x137F94u);
    if (Ea_12C348(m, r) != 0) return -1;
    r->a[7] += 12u;

    /* 0x137F9C */
    push_word(m, r, 1u);
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0u);
    push_word(m, r, 0x1cu);
    push_word(m, r, 0x60u);
    push_word(m, r, 0xa0u);
    push_long(m, r, 0x13889au);
    push_long(m, r, 0x137FC0u);
    if (Ea_12C348(m, r) != 0) return -1;
    r->a[7] += 12u;

    r->a[7] = sp + 4u;
    return 0;
}
