/* ROM 0x0B0DF0: Upload ending text and background palette rows via 0x002C50. */
#include "gl_auto.h"

int Gl_0B0DF0(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t dst;
        uint32_t src;
        uint32_t ret;
    } rows[] = {
        { 0x2404u, 0x000B1A44u, 0x000B0E02u }, /* 0x0B0DF0 */
        { 0x2484u, 0x000B1D6Au, 0x000B0E14u }, /* 0x0B0E02 */
        { 0x2504u, 0x000B1B7Au, 0x000B0E26u }, /* 0x0B0E14 */
        { 0x2584u, 0x000B1C34u, 0x000B0E38u }, /* 0x0B0E26 */
        { 0x2604u, 0x000B1D6Au, 0x000B0E4Au }, /* 0x0B0E38 */
        { 0x2684u, 0x000B1BF6u, 0x000B0E5Cu }, /* 0x0B0E4A */
        { 0x2704u, 0x000B1DA8u, 0x000B0E6Eu }, /* 0x0B0E5C */
        { 0x2784u, 0x000B1D6Au, 0x000B0E80u }, /* 0x0B0E6E */
        { 0x2804u, 0x000B1D2Cu, 0x000B0E92u }, /* 0x0B0E80 */
        { 0x2904u, 0x000B1CB0u, 0x000B0EA4u }, /* 0x0B0E92 */
        { 0x2984u, 0x000B1CEEu, 0x000B0EB6u }, /* 0x0B0EA4 */
    };

    for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); ++i) {
        r->d[0] = set_word(r->d[0], rows[i].dst);
        r->d[1] = 0x1Eu;
        r->a[0] = rows[i].src;
        push_long(m, r, rows[i].ret);
        if (Gl_002C50(m, r) < 0)
            return -1;
    }

    r->a[7] += 4u;                                          /* 0x0B0EB6 rts */
    return 0;
}
