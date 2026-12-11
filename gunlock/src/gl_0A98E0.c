/* ROM 0x0A98E0: queue eight palette copy commands via Gl_002C50 (D1 = 0x1E each). */
#include "gl_auto.h"

int Gl_0A98E0(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t d0;
        uint32_t a0;
        uint32_t ret;
    } entries[] = {
        { 0x4B84u, 0x000A9E5Au, 0x000A98F4u }, /* 0x0A98E0..0x0A98EE */
        { 0x4C04u, 0x000A9E98u, 0x000A9908u }, /* 0x0A98F4..0x0A9902 */
        { 0x4C84u, 0x000A9ED6u, 0x000A991Cu }, /* 0x0A9908..0x0A9916 */
        { 0x4D04u, 0x000A9F14u, 0x000A9930u }, /* 0x0A991C..0x0A992A */
        { 0x4D84u, 0x000A9F52u, 0x000A9944u }, /* 0x0A9930..0x0A993E */
        { 0x4E04u, 0x000A9F90u, 0x000A9958u }, /* 0x0A9944..0x0A9952 */
        { 0x4E84u, 0x000A9FCEu, 0x000A996Cu }, /* 0x0A9958..0x0A9966 */
        { 0x4F04u, 0x000AA00Cu, 0x000A9980u }, /* 0x0A996C..0x0A997A */
    };

    for (unsigned i = 0; i < sizeof(entries) / sizeof(entries[0]); ++i) {
        r->d[0] = set_word(r->d[0], entries[i].d0);
        r->d[1] = set_word(r->d[1], 0x001Eu);
        r->a[0] = entries[i].a0;
        push_long(m, r, entries[i].ret);
        if (Gl_002C50(m, r) < 0)
            return -1;
    }

    /* 0x0A9980 rts */
    r->a[7] += 4u;
    return 0;
}
