/* ROM 0x0ABFD4: initialize item state 0x4F, set a 60-frame timer, and update its flags. */
#include "bb_auto.h"

int Bb_0ABFD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];

    wr8(m, item, (uint8_t)(rd8(m, item) & ~0x04u)); /* 0x0ABFD4 bclr */
    wr16(m, item + 0x26u, 0x003Cu);           /* 0x0ABFD8 move.w */
    wr8(m, item + 0x24u, 0x4Fu);              /* 0x0ABFDE move.b */
    /* 0x0ABFE4 bra.b 0x0ABFC6 */
    wr8(m, item + 1u, (uint8_t)(rd8(m, item + 1u) | 0x80u)); /* 0x0ABFC6 bset */
    wr8(m, item + 2u, (uint8_t)(rd8(m, item + 2u) | 0x40u)); /* 0x0ABFCC bset */
    r->a[7] += 4u;                            /* 0x0ABFD2 rts */
    return 0;
}
