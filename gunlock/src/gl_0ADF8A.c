/* ROM 0x0ADF8A: Initialize the next task state and load three scene tables. */
#include "gl_auto.h"

int Gl_0ADF8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 4u, 0x0ADFCAu); /* 0x0ADF8A */
    wr16(m, a4 + 0x60u, 0u); /* 0x0ADF92 */
    r->a[0] = 0x413008u; /* 0x0ADF96 */
    r->a[1] = 0x0AEEB4u; /* 0x0ADF9C */
    r->d[6] = 0u; /* 0x0ADFA2 */
    r->d[7] = set_word(r->d[7], 0xB7u); /* 0x0ADFA4 */

    do {
        uint32_t row = r->a[0] + r->d[6];
        wr32(m, row + 0x310u, rd32(m, r->a[1])); /* 0x0ADFA8 */
        r->a[1] += 4u;
        wr32(m, row + 0x610u, rd32(m, r->a[1])); /* 0x0ADFAE */
        r->a[1] += 4u;
        wr16(m, row + 0x910u, 0xFCu); /* 0x0ADFB4 */
        wr16(m, row + 0x912u, rd16(m, r->a[1])); /* 0x0ADFBC */
        r->a[1] += 2u;
        r->d[6] += 4u; /* 0x0ADFC2 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u)); /* 0x0ADFC4 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);
    r->a[7] += 4u; /* 0x0ADFC8 */
    return 0;
}
