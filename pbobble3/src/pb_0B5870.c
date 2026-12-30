/* ROM 0x0B5870: CPU opponent aim-towards-target state handler, calls Pb_0B04CA and exits at 0x0B50F4. */
#include "pb_auto.h"

int Pb_0B5870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t cur = (uint8_t)(rd8(m, a0 + 0x10u) + 0x40u); /* 0x0B5870..0x0B5878 */
    uint8_t tgt = (uint8_t)(rd8(m, a0 + 0xA6u) + 0x40u); /* 0x0B5874..0x0B587C */
    int rc;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cur;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | tgt;

    if (cur == tgt) {                                   /* 0x0B5880..0x0B5882 */
        wr8(m, 0x0041F832u, (uint8_t)(rd8(m, 0x0041F832u) | 0x10u)); /* 0x0B589A bset.b #$4,$41f832.l */
    } else if (cur < tgt) {                             /* 0x0B5884 bcs.b $b5890 */
        wr8(m, 0x0041F831u, (uint8_t)(rd8(m, 0x0041F831u) | 0x08u)); /* 0x0B5890 bset.b #$3,$41f831.l */
    } else {
        wr8(m, 0x0041F831u, (uint8_t)(rd8(m, 0x0041F831u) | 0x04u)); /* 0x0B5886 bset.b #$2,$41f831.l */
    }

    push_long(m, r, 0x000B58A8u);                       /* 0x0B58A2 jsr $b04ca.l */
    if ((rc = Pb_0B04CA(m, r)) < 0) return rc;

    /* 0x0B58A8 bra.w $b50f4: stops at 0x0B50F4 (F3_EXIT=0B50F4 F3_INJECT_ABORT=1), SP stays at entry_SP */
    return 0;
}
