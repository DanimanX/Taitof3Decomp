/* ROM 0x033ADC: AI distance gate; D2.w > 0x58 exits to 0x0337C8, otherwise falls into 0x033AE4 */
#include "kk_auto.h"

int Kk_033ADC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    if (r->pc != 0x033ADCu) return -1;

    if ((uint16_t)r->d[2] > 0x0058u) {             /* 0x033ADC cmpi.w #$58,d2 ; 0x033AE0 bhi.w $337c8 */
        r->pc = 0x0337C8u;
    } else {
        r->pc = 0x033AE4u;                         /* falls into the next routine */
    }
    return 0;
}
