/* ROM 0x0AC7DA: set A4+4 handler pointer to 0x0AC804 and write bytes 0xFF, 0x00, 0xFF, 0x00 to 0x4000CC..0x4000CE and 0x4000D3. */
#include "gl_auto.h"

int Gl_0AC7DA(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 4u, 0x000AC804u);         /* 0x0AC7DA move.l #$ac804, $4(a4) */
    wr8(m, 0x004000CCu, 0xFFu);                 /* 0x0AC7E2 move.b #$ff, $4000cc.l */
    wr8(m, 0x004000CDu, 0x00u);                 /* 0x0AC7EA move.b #$0, $4000cd.l */
    wr8(m, 0x004000CEu, 0xFFu);                 /* 0x0AC7F2 move.b #$ff, $4000ce.l */
    wr8(m, 0x004000D3u, 0x00u);                 /* 0x0AC7FA move.b #$0, $4000d3.l */

    r->a[7] += 4u;                              /* 0x0AC802 rts */
    return 0;
}
