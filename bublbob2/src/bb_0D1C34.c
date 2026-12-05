/* ROM 0x0D1C34: first step of the stage-transition task — 0x01C6F2 blanks the
 * 0xE0-word text row for the current column, then 0x0F456E (sound-chip wait at
 * 0xC00000, not translated) and the rest (0x01C7AE/0x0D1D50/0x00D486 setup,
 * the A5+0x20CA/0x20CE/0x20D0 writes, 0x045C7C and the 0xA042 traps) follow.
 * The capture ends at 0x0D1C3A (the jsr 0x0F456E) with the text row cleared. */
#include "bb_auto.h"

int Bb_0D1C34(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000D1C3Au);              /* 0x0D1C34 jsr $1c6f2.l */
    if (Bb_01C6F2(m, r) < 0)
        return -1;
    /* 0x0D1C3A jsr $f456e.l: the capture's post state is taken here. */
    r->pc = 0x000D1C3Au;
    return 0;
}
