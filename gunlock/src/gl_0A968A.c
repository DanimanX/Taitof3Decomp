/* ROM 0x0A968A: queue ten palette copy commands via Gl_002C50 (D1 = 0x1E each). */
#include "gl_auto.h"

int Gl_0A968A(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t d0;
        uint32_t a0;
        uint32_t ret;
    } entries[] = {
        { 0x4804u, 0x000A9982u, 0x000A969Eu }, /* 0x0A968A..0x0A9698 */
        { 0x4884u, 0x000A9A3Cu, 0x000A96B2u }, /* 0x0A969E..0x0A96AC */
        { 0x4904u, 0x000A9A7Au, 0x000A96C6u }, /* 0x0A96B2..0x0A96C0 */
        { 0x4984u, 0x000A9AB8u, 0x000A96DAu }, /* 0x0A96C6..0x0A96D4 */
        { 0x4A04u, 0x000A9AF6u, 0x000A96EEu }, /* 0x0A96DA..0x0A96E8 */
        { 0x4A84u, 0x000A9B34u, 0x000A9702u }, /* 0x0A96EE..0x0A96FC */
        { 0x4B04u, 0x000A9BB0u, 0x000A9716u }, /* 0x0A9702..0x0A9710 */
        { 0x2004u, 0x000AA04Au, 0x000A972Au }, /* 0x0A9716..0x0A9724 */
        { 0x2084u, 0x000AA088u, 0x000A973Eu }, /* 0x0A972A..0x0A9738 */
        { 0x2104u, 0x000AA0C6u, 0x000A9752u }, /* 0x0A973E..0x0A974C */
    };

    for (unsigned i = 0; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        r->d[0] = set_word(r->d[0], entries[i].d0);
        r->d[1] = set_word(r->d[1], 0x001Eu);
        r->a[0] = entries[i].a0;
        push_long(m, r, entries[i].ret);
        if (Gl_002C50(m, r) < 0)
            return -1;
    }

    /* 0x0A9752 rts */
    r->a[7] += 4u;
    return 0;
}
