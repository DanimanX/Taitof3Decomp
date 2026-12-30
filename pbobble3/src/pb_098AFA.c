/* ROM 0x098AFA: decrement D7 countdown; re-arm A5-0x3DA to 0x098AFA until -1, then set A5+0x30D4=0xFF and advance to 0x098B0C. */
#include "pb_auto.h"

int Pb_098AFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)(r->d[7] - 1u);        /* 0x098AFA dbra d7, $98af0 */

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x00098AFAu);         /* 0x098AF0 move.l #$98afa, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x098AF8 rts */
        return 0;
    }

    wr8(m, a5 + 0x30D4u, 0xFFu);                    /* 0x098AFE st.b $30d4(a5) */
    wr32(m, a5 - 0x03DAu, 0x00098B0Cu);             /* 0x098B02 move.l #$98b0c, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x098B0A rts */
    return 0;
}
