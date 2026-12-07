/* ROM 0x02E438: double signed D0.L (Q14 -> Q15) and saturate +-0x8000 to 0x7FFF / 0x8001 */
#include "gl_auto.h"

int Gl_02E438(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = (uint32_t)((int32_t)r->d[0] << 1);    /* 0x02E438 asl.l #$1, d0 */
    (void)m;

    r->d[0] = d0;
    if (d0 == 0x00008000u) {                            /* 0x02E43A cmpi.l #$8000, d0 ; beq.b $2e44c */
        /* 0x02E44C (no capture reaches it yet, not counted) */
        r->d[0] = set_word(d0, 0x7FFFu);
        r->a[7] += 4u;
        return 0;
    }
    if (d0 == 0xFFFF8000u) {                            /* 0x02E442 cmpi.l #$ffff8000, d0 ; beq.b $2e452 */
        /* 0x02E452 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(d0, 0x8001u);
        r->a[7] += 4u;
        return 0;
    }
    r->a[7] += 4u;                                      /* 0x02E44A rts */
    return 0;
}
