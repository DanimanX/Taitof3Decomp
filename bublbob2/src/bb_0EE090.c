/* ROM 0x0EE090: resolve a line-scroll RAM address into the caller's local slot. */
#include "bb_auto.h"

int Bb_0EE090(const f3mem_t *m, f3regs_t *r)
{
    uint32_t frame = r->a[6];
    uint16_t selector = rd16(m, frame + 0xEu);                 /* 0x0EE092-0x0EE094 */
    uint16_t offset = (uint16_t)((selector & 0x700u) << 4);    /* 0x0EE098-0x0EE09C */
    offset += (uint16_t)((selector & 3u) << 9);                /* 0x0EE09E-0x0EE0AA */
    offset += (uint16_t)((rd16(m, frame + 0xCu) & 0xFFu) << 1); /* 0x0EE0AC-0x0EE0B6 */

    unsigned mirror = rd16(m, r->a[5] - 0x8000u) != 0;        /* 0x0EE0B8-0x0EE0C0 */
    offset += rd16(m, 0x0EE0D8u + 2u * mirror);                 /* 0x0EE0C2 */
    r->d[0] = 0x624000u + offset;                             /* 0x0EE0C6-0x0EE0CA */
    wr32(m, frame - 8u, r->d[0]);                             /* 0x0EE0D0 */
    r->a[7] += 4u;                                            /* 0x0EE090/0x0EE0D4-0x0EE0D6 */
    return 0;
}
