/* ROM 0x0C5490: drop the effect and start its ending animation at the floor. */
#include "bb_auto.h"

int Bb_0C5490(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6] + 0xAu, rd32(m, r->a[6] + 0xAu) + 0x20000u); /* 0x0C5490 */
    if ((int16_t)rd16(m, r->a[6] + 0xAu) < (int16_t)0xD4u) /* 0x0C5498-0x0C549E */
        goto animate;
    wr32(m, r->a[4], 0xC5500u); /* 0x0C54A0 */
    wr32(m, r->a[6] + 0x38u, 0xC3280u); /* 0x0C54A6 */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C54AE */
    wr16(m, r->a[6] + 0x3Cu, 0u); /* 0x0C54B4 */
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) & ~ 0x80u); /* 0x0C54B8 */
    if (rd8(m, r->a[5] - 0x7E62u) != 0u) /* 0x0C54BE-0x0C54C2 */
        goto play_sound;
    if (rd8(m, r->a[5] + 0x21Cu) == 0u) /* 0x0C54C4-0x0C54C8 */
        goto play_sound;
    if (rd8(m, r->a[5] - 0x326Bu) == 0x2u) /* 0x0C54CA-0x0C54D0 */
        goto play_sound;
    push_word(m, r, 0x5Eu); /* 0x0C54D2 */
    r->a[7] += 0x2u; /* 0x0C54DA */
    goto animate; /* 0x0C54D6-0x0C54DE */

play_sound:
    wr16(m, r->a[5] - 0x32B4u, 0x5Eu); /* 0x0C54E0 */
    push_word(m, r, 0x5Eu); /* 0x0C54E6 */
    push_long(m, r, 0x0C54F0u); /* 0x0C54EA */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 0x2u; /* 0x0C54F0 */

animate:
    push_long(m, r, r->a[6]); /* 0x0C54F2 */
    push_long(m, r, 0x0C54FAu); /* 0x0C54F4 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C54FA */
    r->a[7] += 4u; /* 0x0C54FE */
    return 0;
}
