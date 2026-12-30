/* ROM 0x0902B2: start palette fade-out (2^7 steps) for stage sprite/BG palettes pointed to by table A4. */
#include "pb_auto.h"

int Pb_0902B2(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_3020[3] = { 0x000902C6u, 0x000902E0u, 0x000902FAu };
    static const uint16_t idx_3020[3] = { 0x01A0u, 0x01A1u, 0x01A2u };
    static const uint32_t ret_90340[4] = { 0x0009030Eu, 0x0009031Eu, 0x0009032Eu, 0x0009033Eu };
    static const uint16_t idx_90340[4] = { 0x0020u, 0x0024u, 0x0028u, 0x002Cu };
    uint32_t a4 = r->a[4];
    int i;

    for (i = 0; i < 3; i++) {                           /* 0x0902B2..0x0902FA */
        push_word(m, r, 0x0010u);
        push_word(m, r, 0x0007u);
        push_word(m, r, idx_3020[i]);
        push_long(m, r, rd32(m, a4 + (uint32_t)(i * 4)));
        push_long(m, r, ret_3020[i]);
        if (Pb_003020(m, r) < 0) {
            return -1;
        }
        r->a[7] += 0x0Au;
    }

    for (i = 0; i < 4; i++) {                           /* 0x0902FE..0x09033A */
        r->a[0] = rd32(m, a4 + 0x0Cu + (uint32_t)(i * 4));
        r->d[1] = set_word(r->d[1], idx_90340[i]);
        r->d[2] = set_word(r->d[2], 0x0007u);
        push_long(m, r, ret_90340[i]);
        if (Pb_090340(m, r) < 0) {
            return -1;
        }
    }

    r->a[7] += 4u;                                      /* 0x09033E rts */
    return 0;
}
