/* ROM 0x0043A6: mark eleven task IDs inactive. */
#include "gl_auto.h"

int Gl_0043A6(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t ids[] = {6, 9, 0xA, 0x13, 8, 4, 7, 1, 0xB, 0x11, 0xC};

    /* 0x0043A6..0x004428: repeated move.w #id,-(a7); jsr $1576.l; addq.l #2,a7. */
    for (unsigned i = 0; i < sizeof(ids) / sizeof(ids[0]); ++i) {
        push_word(m, r, ids[i]);
        push_long(m, r, 0x0043B0u + 12u * i);
        if (Gl_001576(m, r) != 0)
            return -1;
        r->a[7] += 2u;
    }
    r->a[7] += 4u;                               /* 0x00442A */
    return 0;
}
