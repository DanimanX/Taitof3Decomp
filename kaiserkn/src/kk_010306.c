/* ROM 0x010306: throw 0x0101EE, after the frame wait: end the hold once the victim was released */
#include "kk_auto.h"

int Kk_010306(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    r->d[6] = rd32(m, r->a[7]);                                        /* 0x010306 movem.l (a7)+, d6/a1/a3 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    if ((uint16_t)r->d[7] != 0xFFFFu) { r->pc = 0x0101EEu; return 0; } /* 0x01030A..0x01030E cmpi.w #$ffff, d7 ; bne.w $101ee */
    r->d[7] = 0xFFFFFFFEu;                                             /* 0x010312 moveq #$fe, d7 */
    wr8(m, a2 + 0x02u, (uint8_t)(rd8(m, a2 + 0x02u) & 0xFBu));         /* 0x010314..0x01031A bclr.b #$2, $2(a2) ; bra.w $101ee */
    r->pc = 0x0101EEu; return 0;
}
