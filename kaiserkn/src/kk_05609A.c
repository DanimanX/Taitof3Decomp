/* ROM 0x05609A: compute scaled scroll coordinates for layer 0 (0x99, 0x80) into A5-0x7EE4/-0x7EEC and queue DMA via 0x0481EE/0x048246. */
#include "kk_auto.h"

int Kk_05609A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[4] = 0x0000FF00u;                                         /* 0x05609A move.l #$ff00,d4 */
    r->d[2] = set_word(r->d[2], 0x0099u);                          /* 0x0560A0 move.w #$99,d2 */
    r->d[3] = set_word(r->d[3], 0x0080u);                          /* 0x0560A4 move.w #$80,d3 */
    push_long(m, r, 0x000560AEu);                                  /* 0x0560A8 jsr $481ee.l */
    Kk_0481EE(m, r);
    push_long(m, r, 0x000560B4u);                                  /* 0x0560AE jsr $48246.l */
    Kk_048246(m, r);
    wr32(m, a5 - 0x7EE4u, r->d[2]);                                /* 0x0560B4 move.l d2,-$7ee4(a5) */
    wr32(m, a5 - 0x7EECu, r->d[3]);                                /* 0x0560B8 move.l d3,-$7eec(a5) */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x0560BC rts */
    return 0;
}
