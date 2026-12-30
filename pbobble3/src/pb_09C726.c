/* ROM 0x09C726: tick D7 frame delay counter, re-arming 0x09C726 while D7.w != 0 or advancing to 0x09C73E. */
#include "pb_auto.h"

int Pb_09C726(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w = (uint16_t)r->d[7];

    if (d7w != 0u) {                                /* 0x09C726 dbra d7, $9c71c */
        r->d[7] = set_word(r->d[7], (uint16_t)(d7w - 1u));
        wr32(m, a5 - 0x03DAu, 0x0009C726u);         /* 0x09C71C move.l #$9c726, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x09C724 rts */
        return 0;
    }

    r->d[7] = set_word(r->d[7], 0xFFFFu);
    wr8(m, a5 + 0x30FDu, 0xFFu);                    /* 0x09C72A st.b $30fd(a5) */
    wr16(m, a5 - 0x03F6u, 0x0000u);                 /* 0x09C72E move.w #$0, -$3f6(a5) */
    wr32(m, a5 - 0x03DAu, 0x0009C73Eu);             /* 0x09C734 move.l #$9c73e, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09C73C rts */
    return 0;
}
