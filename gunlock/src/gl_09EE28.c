/* ROM 0x09EE28: cooperative task that sleeps 0x78 frames via 0x0014F2, then polls A5-0x2964 < 0x1AE000 via 0x03A4A4 and exits via 0x0016D0. */
#include "gl_auto.h"

int Gl_09EE28(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0078u);                      /* 0x09EE28 move.w #$78, -(a7) */
    push_long(m, r, 0x0009EE32u);                  /* 0x09EE2C jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x0009EE32u)                      /* yielded to scheduler */
        return 0;

    /* 0x09EE32..0x09EE70 (no capture reaches it yet, not counted) */
    return -1;
}
