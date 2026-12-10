/* ROM 0x08DAAC: Step two component states toward their targets on independent timers. */
#include "gl_auto.h"

/* 0x08DAB0–0x08DAE6 / 0x08DAEE–0x08DB24 */
static void step_component(const f3mem_t *m, uint32_t state, uint8_t target)
{
    uint8_t position = rd8(m, state);
    if (position == 5u || (int8_t)rd8(m, state + 1u) >= 0)
        return;

    wr8(m, state + 1u, 2);
    if (target == 0) {
        --position;
        wr8(m, state, (int8_t)position < 0 ? 0 : position);
    } else {
        ++position;
        wr8(m, state, (int8_t)position > 4 ? 4 : position);
    }
}

int Gl_08DAAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    uint16_t targets = rd16(m, obj + 0x1F0u); /* 0x08DAAC */
    r->d[0] = set_word(r->d[0], targets);
    step_component(m, obj + 0x1F4u, (uint8_t)targets);
    r->d[0] = set_word(r->d[0], targets >> 8); /* 0x08DAEC */
    step_component(m, obj + 0x1F2u, (uint8_t)r->d[0]);

    wr8(m, obj + 0x1F5u, (uint8_t)(rd8(m, obj + 0x1F5u) - 1u)); /* 0x08DB2A */
    wr8(m, obj + 0x1F3u, (uint8_t)(rd8(m, obj + 0x1F3u) - 1u)); /* 0x08DB2E */
    r->a[7] += 4u; /* 0x08DB32 */
    return 0;
}
