/* ROM 0x0C3D50: change the effect state according to the map and its parent. */
#include "bb_auto.h"

/* ROM 0x002160: read a cell in the 36-column map into the caller's result word. */
static void h_002160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0101u); /* 0x002160 */
    uint32_t map = rd32(m, sp + 4u); /* 0x002164 */
    uint16_t index = rd16(m, sp + 10u) * 0x24u + rd16(m, sp + 12u); /* 0x002168-0x002170 */
    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)(int16_t)index)); /* 0x002174-0x00217C */
    r->a[7] = sp + 4u; /* 0x002180, 0x002184 */
}

int Bb_0C3D50(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x101u); /* 0x0C3D50 */
    if ((rd8(m, r->a[6] + 0x2u) & 0x80u) == 0u) /* 0x0C3D54-0x0C3D5A */
        goto check_parent;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x6u)); /* 0x0C3D5E */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 0x3u); /* 0x0C3D62 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 0x2u); /* 0x0C3D64 */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0C3D66 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0xAu)); /* 0x0C3D68 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 0x3u); /* 0x0C3D6C */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 0x2u); /* 0x0C3D6E */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0C3D70 */
    push_word(m, r, 0x0u); /* 0x0C3D72 */
    push_long(m, r, r->a[5] - 0xAD8u); /* 0x0C3D76 */
    push_long(m, r, 0x0C3D80u); /* 0x0C3D7A */
    h_002160(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x4u)); /* 0x0C3D80 */
    r->a[7] = r->a[7] + 0xAu; /* 0x0C3D84 */
    if ((uint16_t)r->d[0] == 0u) /* 0x0C3D88-0x0C3D8A */
        goto start_ending;
    if ((int32_t)rd32(m, r->a[6] + 0x2Cu) >= 0) /* 0x0C3D8C-0x0C3D90 */
        goto right_neighbor;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x6u)); /* 0x0C3D92 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 0x3u); /* 0x0C3D96 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 0x3u); /* 0x0C3D98 */
    goto probe_neighbor; /* 0x0C3D9A */

right_neighbor:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0x6u)); /* 0x0C3D9C */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 0x3u); /* 0x0C3DA0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 0x1u); /* 0x0C3DA2 */

probe_neighbor:
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0C3DA4 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[6] + 0xAu)); /* 0x0C3DA6 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 0x3u); /* 0x0C3DAA */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 0x2u); /* 0x0C3DAC */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0C3DAE */
    push_word(m, r, 0x0u); /* 0x0C3DB0 */
    push_long(m, r, r->a[5] - 0xAD8u); /* 0x0C3DB4 */
    push_long(m, r, 0x0C3DBEu); /* 0x0C3DB8 */
    h_002160(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 0x4u)); /* 0x0C3DBE */
    r->a[7] = r->a[7] + 0xAu; /* 0x0C3DC2 */
    if ((uint16_t)r->d[0] != 0u) /* 0x0C3DC6-0x0C3DC8 */
        goto start_travel;

start_ending:
    wr32(m, r->a[6] + 0x38u, 0xC3098u); /* 0x0C3DCA */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C3DD2 */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C3DD8 */
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) & ~ 0x80u); /* 0x0C3DDE */
    wr32(m, r->a[4], 0xC3EDCu); /* 0x0C3DE4 */
    if (rd8(m, r->a[5] - 0x7E62u) != 0u) /* 0x0C3DEA-0x0C3DEE */
        goto play_sound;
    if (rd8(m, r->a[5] + 0x21Cu) == 0u) /* 0x0C3DF0-0x0C3DF4 */
        goto play_sound;
    if (rd8(m, r->a[5] - 0x326Bu) == 0x2u) /* 0x0C3DF6-0x0C3DFC */
        goto play_sound;
    push_word(m, r, 0x43u); /* 0x0C3DFE */
    r->a[7] += 0x2u; /* 0x0C3E06 */
    goto after_sound; /* 0x0C3E02-0x0C3E0A */

play_sound:
    wr16(m, r->a[5] - 0x32B4u, 0x43u); /* 0x0C3E0C */
    push_word(m, r, 0x43u); /* 0x0C3E12 */
    push_long(m, r, 0x0C3E1Cu); /* 0x0C3E16 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 0x2u; /* 0x0C3E1C */

after_sound:
    goto animate; /* 0x0C3E1E */

start_travel:
    wr32(m, r->a[4], 0xC3E5Cu); /* 0x0C3E20 */
    wr32(m, r->a[6] + 0x38u, 0xC3084u); /* 0x0C3E26 */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C3E2E */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C3E34 */
    goto animate; /* 0x0C3E3A */

check_parent:
    r->a[0] = rd32(m, r->a[6] + 0x30u); /* 0x0C3E3C */
    if (rd16(m, r->a[0] + 0x3Eu) != 0x0u) /* 0x0C3E40-0x0C3E46 */
        goto animate;
    wr32(m, r->a[6], 0u); /* 0x0C3E48 */

animate:
    push_long(m, r, r->a[6]); /* 0x0C3E4A */
    push_long(m, r, 0x0C3E52u); /* 0x0C3E4C */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C3E52 */
    r->d[0] = rd32(m, r->a[7]); /* 0x0C3E56 */
    r->a[0] = rd32(m, r->a[7] + 0x4u); /* 0x0C3E56 */
    r->a[7] += 8u; /* 0x0C3E56 */
    r->a[7] += 4u; /* 0x0C3E5A */
    return 0;
}
