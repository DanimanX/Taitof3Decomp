/* ROM 0x0550C8: start palette fade task via 0x0028AA (D0=0x0700001F, D1=0x20880010, A0=0x0A2E00). */
#include "kk_auto.h"

int Kk_0550C8(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x0700001Fu;                                         /* 0x0550C8 move.l #$700001f,d0 */
    r->d[1] = 0x20880010u;                                         /* 0x0550CE move.l #$20880010,d1 */
    r->a[0] = 0x000A2000u + 0x0E00u;                               /* 0x0550D4..0x0550DA lea.l $a2000.l,a0 ; adda.w #$e00,a0 */
    push_long(m, r, 0x000550E4u);                                  /* 0x0550DE jsr $28aa.l */
    if (Kk_0028AA(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x0550E4 rts */
    return 0;
}
