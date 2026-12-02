/* ROM 0x0C3E5C: advance the effect and switch to its ending animation at a wall. */
#include "bb_auto.h"

int Bb_0C3E5C(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[6] + 0x1u) & 0x2u) != 0u) /* 0x0C3E5C-0x0C3E62 */
        goto start_ending;
    if ((int16_t)rd16(m, r->a[6] + 0x6u) > (int16_t)0x140u) /* 0x0C3E64-0x0C3E6A */
        goto start_ending;
    if ((int16_t)rd16(m, r->a[6] + 0x6u) >= 0) /* 0x0C3E6C-0x0C3E70 */
        goto advance;

start_ending:
    wr32(m, r->a[4], 0xC3EDCu); /* 0x0C3E72 */
    wr8(m, r->a[6] + 0x1u, rd8(m, r->a[6] + 0x1u) | 0x80u); /* 0x0C3E78 */
    wr32(m, r->a[6] + 0x38u, 0xC3098u); /* 0x0C3E7E */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C3E86 */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C3E8C */
    if (rd8(m, r->a[5] - 0x7E62u) != 0u) /* 0x0C3E92-0x0C3E96 */
        goto play_sound;
    if (rd8(m, r->a[5] + 0x21Cu) == 0u) /* 0x0C3E98-0x0C3E9C */
        goto play_sound;
    if (rd8(m, r->a[5] - 0x326Bu) == 0x2u) /* 0x0C3E9E-0x0C3EA4 */
        goto play_sound;
    push_word(m, r, 0x43u); /* 0x0C3EA6 */
    r->a[7] += 0x2u; /* 0x0C3EAE */
    goto advance; /* 0x0C3EAA-0x0C3EB2 */

play_sound:
    wr16(m, r->a[5] - 0x32B4u, 0x43u); /* 0x0C3EB4 */
    push_word(m, r, 0x43u); /* 0x0C3EBA */
    push_long(m, r, 0x0C3EC4u); /* 0x0C3EBE */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 0x2u; /* 0x0C3EC4 */

advance:
    r->d[0] = rd32(m, r->a[6] + 0x2Cu); /* 0x0C3EC6 */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[6] + 0x6u) + r->d[0]); /* 0x0C3ECA */
    push_long(m, r, r->a[6]); /* 0x0C3ECE */
    push_long(m, r, 0x0C3ED6u); /* 0x0C3ED0 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C3ED6 */
    r->a[7] += 4u; /* 0x0C3EDA */
    return 0;
}
