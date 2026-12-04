/* ROM 0x0ADB98: wait for the word timer at A4+0x26; on underflow run the
 * boss "attack over" routine 0x0AFED8, reload the timer to 0x258 and move to
 * state +0x24 = 0x39.  The 0x0AFED8 path is not translated: that routine
 * uses Line-A system calls ($A01F), so it cannot be modelled by the harness
 * (no capture reaches it yet, not counted). */
#include "bb_auto.h"

int Bb_0ADB98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd16(m, a4 + 0x26u) != 0u) {            /* 0x0ADB98 subq.w ; 0x0ADB9C bcs */
        wr16(m, a4 + 0x26u, (uint16_t)(rd16(m, a4 + 0x26u) - 1u));
        r->a[7] += 4u;                          /* 0x0ADB9E rts */
        return 0;
    }
    wr16(m, a4 + 0x26u, 0xFFFFu);               /* 0x0ADB98 subq.w on 0 */
    (void)0;                                    /* 0x0ADBA0 jsr 0x0AFED8 (Line-A, untranslated) */
    return -1;
}
