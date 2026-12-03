/* ROM 0x01005E: clear flag bit 2 in both records. */
#include "bb_auto.h"

int Bb_01005E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t first = r->a[5] - 0x6C98u;
    uint32_t second = r->a[5] - 0x6C78u;

    wr8(m, first, (uint8_t)(rd8(m, first) & ~4u));   /* 0x01005E bclr */
    wr8(m, second, (uint8_t)(rd8(m, second) & ~4u)); /* 0x010064 bclr */
    r->a[7] += 4u;                                 /* 0x01006A rts */
    return 0;
}
