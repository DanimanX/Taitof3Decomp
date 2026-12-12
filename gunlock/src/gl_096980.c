/* ROM 0x096980: injected entry inside the bit test at 0x09697E. */
#include "gl_auto.h"

int Gl_096980(const f3mem_t *m, f3regs_t *r)
{
    /* The extension words decode as ORI when entered directly. */
    r->d[1] |= 0x75u;                               /* 0x096980 ori.b #$75,d1 */
    /* 0x096984 beq cannot be taken after ORI with a nonzero mask. */
    push_long(m, r, 0x09698Au);                     /* 0x096986 */
    if (Gl_096D7C(m, r) < 0) return -1;

    uint32_t a4 = r->a[4];
    uint16_t ticks = rd16(m, a4 + 0xCEu) + 1u;      /* 0x09698A */
    wr16(m, a4 + 0xCEu, ticks);
    if (ticks == 60u) {                             /* 0x09698E, 0x096994 */
        wr16(m, a4 + 0xE8u, rd16(m, a4 + 0xE8u) + 1u); /* 0x096996 */
        wr16(m, a4 + 0xEAu, 0u);                    /* 0x09699A */
    }                                               /* 0x09699E bra $969b0 */
    r->a[7] += 4u;                                  /* 0x0969B0 rts */
    return 0;
}
