/* ROM 0x08E64E: decrement frame countdown D7.w until -1, re-arming A5-0x3DA to 0x08E64E, then set A5-0x3F0 = 0xFF and advance A5-0x3DA to 0x08E660. */
#include "pb_auto.h"

int Pb_08E64E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)((r->d[7] & 0xFFFFu) - 1u); /* 0x08E64E dbra d7, $8e644 */

    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x0008E64Eu);             /* 0x08E644 move.l #$8e64e, -$3da(a5) */
        r->a[7] += 4u;                                  /* 0x08E64C rts */
        return 0;
    }

    wr8(m, a5 - 0x03F0u, 0xFFu);                        /* 0x08E652 st.b -$3f0(a5) */
    wr32(m, a5 - 0x03DAu, 0x0008E660u);                 /* 0x08E656 move.l #$8e660, -$3da(a5) */
    r->a[7] += 4u;                                      /* 0x08E65E rts */
    return 0;
}
