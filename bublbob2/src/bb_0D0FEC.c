/* ROM 0x0D0FEC: dispatch child A6's moving phase using the parent A0 state at +0x6C. */
#include "bb_auto.h"

/* ROM 0x0D1212: position child A6 relative to parent A0 using the two word offsets. */
static void position_child(const f3mem_t *m, f3regs_t *r)
{
    uint32_t parent = r->a[0];
    uint32_t child = r->a[6];
    uint16_t x, y;

    x = (uint16_t)(rd16(m, parent + 6u) + rd16(m, child + 0x62u)); /* 0x0D1212-0x0D1216 */
    wr16(m, child + 6u, x);                                              /* 0x0D121A */
    y = (uint16_t)(rd16(m, parent + 0x0Au) + rd16(m, child + 0x64u)); /* 0x0D121E-0x0D1222 */
    wr16(m, child + 0x0Au, y);                                           /* 0x0D1226 */
    r->d[0] = set_word(r->d[0], y);
    r->a[7] += 4u;                                                      /* 0x0D122A rts */
}

int Bb_0D0FEC(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd8(m, r->a[0] + 0x6Cu);                 /* 0x0D0FEC moveq; 0x0D0FEE move.b */
    switch (r->d[0]) {                                  /* 0x0D0FF2 jsr via table 0x0D0FFC */
    case 0u:
        push_long(m, r, 0x000D0FF8u);
        if (Bb_0D1174(m, r) < 0)
            return -1;
        break;
    case 1u:
        push_long(m, r, 0x000D0FF8u);
        if (Bb_0D11BE(m, r) < 0)
            return -1;
        break;
    case 2u:
        push_long(m, r, 0x000D0FF8u);
        position_child(m, r);
        break;
    default:
        return -1;
    }
    /* 0x0D0FF8 nop */
    r->a[7] += 4u;                                      /* 0x0D0FFA rts */
    return 0;
}
