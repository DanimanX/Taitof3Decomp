/* ROM 0x0CD3D2: select boss sprite animation script in A6+0x26/+0x2A based on HP threshold A5+0x6EF0 and facing state A6+0x62. */
#include "bb_auto.h"

int Bb_0CD3D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t thresh = rd16(m, a5 + 0x6EF0u);   /* 0x0CD3D2 */
    uint16_t hp = rd16(m, a6 + 0x60u);
    uint32_t anim;

    r->d[0] = set_word(r->d[0], thresh);
    if ((int16_t)thresh > (int16_t)hp) {       /* 0x0CD3D6-0x0CD3DA bgt */
        anim = 0x000CC34Cu;                    /* 0x0CD42C-0x0CD446 */
    } else {
        uint8_t idx = rd8(m, a6 + 0x62u);      /* 0x0CD3DC-0x0CD3DE */

        r->d[0] = (uint32_t)idx;
        r->a[0] = 0x000CD44Cu;                 /* 0x0CD3E2 */
        if (rd8(m, 0x000CD44Cu + idx) == 0u)   /* 0x0CD3E6-0x0CD3EA */
            anim = 0x000CC2D8u;                /* 0x0CD3EC-0x0CD40A */
        else
            anim = 0x000CC2E4u;                /* 0x0CD40C-0x0CD42A */
    }
    if (rd32(m, a6 + 0x26u) != anim) {
        wr32(m, a6 + 0x26u, anim);
        wr32(m, a6 + 0x2Au, anim);
        wr16(m, a6 + 0x2Eu, 0u);
    }
    r->a[7] += 4u;                             /* 0x0CD44A rts */
    return 0;
}
