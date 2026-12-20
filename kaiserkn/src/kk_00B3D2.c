/* ROM 0x00B3D2: copy D6.w into D0.w and fall through to Kk_00B3D4 to unpack two RLE tilemap blocks. */
#include "kk_auto.h"

int Kk_00B3D2(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]); /* 0x00B3D2 move.w d6, d0 */
    return Kk_00B3D4(m, r);                         /* fall through to 0x00B3D4 */
}
