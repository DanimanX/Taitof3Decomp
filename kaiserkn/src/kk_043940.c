/* ROM 0x043940: transform screen center (0xA0, 0x70) into scroll targets at A5-0x7EE4/-0x7EEC and queue palette DMA via 0x0481EE/0x048246. */
#include "kk_auto.h"

int Kk_043940(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[2] = set_word(r->d[2], 0x00A0u);                          /* 0x043940 move.w #$a0,d2 */
    r->d[3] = set_word(r->d[3], 0x0070u);                          /* 0x043944 move.w #$70,d3 */
    push_long(m, r, 0x0004394Eu);                                  /* 0x043948 jsr $481ee.l */
    Kk_0481EE(m, r);
    push_long(m, r, 0x00043954u);                                  /* 0x04394E jsr $48246.l */
    Kk_048246(m, r);
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                /* 0x043954 move.l d2,-$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                /* 0x043958 move.l d3,-$7eec(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x04395C rts */
    return 0;
}
