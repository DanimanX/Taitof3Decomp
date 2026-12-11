/* ROM 0x02621A: tail-dispatch through the function pointer kept at A4+0xC0
 * (0x0026240 or 0x002632A in the captured object states). */
#include "gl_auto.h"

int Gl_02621A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t t = rd32(m, r->a[4] + 0xC0u);          /* 0x02621A jmp ([$c0,a4]) */

    if (t == 0x00026240u) {
        if (Gl_026240(m, r) < 0)                    /* 0x026240 */
            return -1;
        return 0;
    }
    if (t == 0x0002632Au) {
        if (Gl_02632A(m, r) < 0)                    /* 0x02632A */
            return -1;
        return 0;
    }
    /* other A4+0xC0 targets (no capture reaches them yet, not counted) */
    return -1;
}
