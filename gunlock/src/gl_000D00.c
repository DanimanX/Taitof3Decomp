/* ROM 0x000D00: flush pending sprite-slot clears via Gl_0B5890 and fall through to Gl_000D06. */
#include "gl_auto.h"

int Gl_000D00(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00000D06u);              /* 0x000D00 jsr $b5890.l */
    if (Gl_0B5890(m, r) < 0)
        return -1;
    return Gl_000D06(m, r);                    /* 0x000D06 fall through */
}
