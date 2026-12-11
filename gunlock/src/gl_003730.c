/* ROM 0x003730: add *(int16_t*)(A4+2) to D0.w, clamp signed to 9, and store in *(uint16_t*)A2. */
#include "gl_auto.h"

int Gl_003730(const f3mem_t *m, f3regs_t *r)
{
    int16_t d0 = (int16_t)((uint16_t)r->d[0] + rd16(m, r->a[4] + 2u)); /* 0x003730 add.w $2(a4), d0 */

    if (d0 > 9) {                               /* 0x003734 cmpi.w #$9, d0 ; 0x003738 ble.b $373e */
        d0 = 9;                                 /* 0x00373A move.w #$9, d0 */
    }

    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    wr16(m, r->a[2], (uint16_t)d0);             /* 0x00373E move.w d0, (a2) */

    r->a[7] += 4u;                              /* 0x003740 rts */
    return 0;
}
