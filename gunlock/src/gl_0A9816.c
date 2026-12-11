/* ROM 0x0A9816: queue ten palette copy commands via Gl_002C50 (D1 = 0x1E each). */
#include "gl_auto.h"

int Gl_0A9816(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t d0;
        uint32_t a0;
        uint32_t ret;
    } entries[] = {
        { 0x4B84u, 0x000A9BEEu, 0x000A982Au }, /* 0x0A9816..0x0A9824 */
        { 0x4C04u, 0x000A9C2Cu, 0x000A983Eu }, /* 0x0A982A..0x0A9838 */
        { 0x4C84u, 0x000A9C6Au, 0x000A9852u }, /* 0x0A983E..0x0A984C */
        { 0x4D04u, 0x000A9CA8u, 0x000A9866u }, /* 0x0A9852..0x0A9860 */
        { 0x4D84u, 0x000A9CE6u, 0x000A987Au }, /* 0x0A9866..0x0A9874 */
        { 0x4E04u, 0x000A9D24u, 0x000A988Eu }, /* 0x0A987A..0x0A9888 */
        { 0x4E84u, 0x000A9D62u, 0x000A98A2u }, /* 0x0A988E..0x0A989C */
        { 0x4F04u, 0x000A9DA0u, 0x000A98B6u }, /* 0x0A98A2..0x0A98B0 */
        { 0x4F84u, 0x000A9DDEu, 0x000A98CAu }, /* 0x0A98B6..0x0A98C4 */
        { 0x5004u, 0x000A9E1Cu, 0x000A98DEu }, /* 0x0A98CA..0x0A98D8 */
    };

    for (unsigned i = 0; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        r->d[0] = set_word(r->d[0], entries[i].d0);
        r->d[1] = set_word(r->d[1], 0x001Eu);
        r->a[0] = entries[i].a0;
        push_long(m, r, entries[i].ret);
        if (Gl_002C50(m, r) < 0)
            return -1;
    }

    /* 0x0A98DE rts */
    r->a[7] += 4u;
    return 0;
}
