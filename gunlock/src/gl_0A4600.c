/* ROM 0x0A4600: load 9 palette banks (15 entries each) via 0x002C50. */
#include "gl_auto.h"

int Gl_0A4600(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t dst;
        uint32_t src;
        uint32_t ret_pc;
    } banks[] = {
        { 0x0444u, 0x000A4D08u, 0x000A4614u },
        { 0x0484u, 0x000A4D26u, 0x000A4628u },
        { 0x04C4u, 0x000A4D62u, 0x000A463Cu },
        { 0x05C4u, 0x000A4E16u, 0x000A4650u },
        { 0x0604u, 0x000A4E34u, 0x000A4664u },
        { 0x0644u, 0x000A4E70u, 0x000A4678u },
        { 0x0684u, 0x000A4E8Eu, 0x000A468Cu },
        { 0x06C4u, 0x000A4DDAu, 0x000A46A0u },
        { 0x0704u, 0x000A4DF8u, 0x000A46B4u },
    };

    for (unsigned i = 0; i < sizeof(banks) / sizeof(banks[0]); ++i) {
        r->d[0] = set_word(r->d[0], banks[i].dst);         /* 0x0A4600..0x0A46A0 */
        r->d[1] = set_word(r->d[1], 0x000Eu);              /* 0x0A4604..0x0A46A4 */
        r->a[0] = banks[i].src;                            /* 0x0A4608..0x0A46A8 */
        push_long(m, r, banks[i].ret_pc);                  /* 0x0A460E..0x0A46AE jsr $2c50.l */
        if (Gl_002C50(m, r) < 0)
            return -1;
    }

    r->a[7] += 4u;                                         /* 0x0A46B4 rts */
    return 0;
}
