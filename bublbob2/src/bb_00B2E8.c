/* ROM 0x00B2E8: select one of two 7-word music/sound ID tables at 0x00B32E
 * (A5+0x207 == 0) or 0x00B33C (A5+0x207 != 0) and copy into A5+0x1E6..0x1F4. */
#include "bb_auto.h"

int Bb_00B2E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (rd8(m, a5 + 0x207u) == 0u) ? 0xFFFFu : 0x0000u; /* 0x00B2E8-0x00B2EE tst.b ; seq ; ext.w */
    int32_t d0 = (int32_t)(int16_t)d0w * 0x000E; /* 0x00B2F0 muls.w #$e,d0 */
    uint32_t off = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;

    wr16(m, a5 + 0x1E6u, rd16(m, 0x0000B33Cu + off)); /* 0x00B2F4 */
    wr16(m, a5 + 0x1EAu, rd16(m, 0x0000B33Eu + off)); /* 0x00B2FC */
    wr16(m, a5 + 0x1ECu, rd16(m, 0x0000B340u + off)); /* 0x00B304 */
    wr16(m, a5 + 0x1EEu, rd16(m, 0x0000B342u + off)); /* 0x00B30C */
    wr16(m, a5 + 0x1F0u, rd16(m, 0x0000B344u + off)); /* 0x00B314 */
    wr16(m, a5 + 0x1F2u, rd16(m, 0x0000B346u + off)); /* 0x00B31C */
    wr16(m, a5 + 0x1F4u, rd16(m, 0x0000B348u + off)); /* 0x00B324 */

    r->d[0] = (uint32_t)d0;
    r->a[7] += 4u;                              /* 0x00B32C rts */
    return 0;
}
