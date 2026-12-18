/* ROM 0x0550E6: start palette fade task via 0x0028AA (D0=0x8680001F, D1=0x13030020, A0=0x0A2D00). */
#include "kk_auto.h"

int Kk_0550E6(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x8680001Fu;                                         /* 0x0550E6 move.l #$8680001f,d0 */
    r->d[1] = 0x13030020u;                                         /* 0x0550EC move.l #$13030020,d1 */
    r->a[0] = 0x000A2000u + 0x0D00u;                               /* 0x0550F2..0x0550F8 lea.l $a2000.l,a0 ; adda.w #$d00,a0 */
    push_long(m, r, 0x00055102u);                                  /* 0x0550FC jsr $28aa.l */
    if (Kk_0028AA(m, r) != 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* 0x055102 rts */
    return 0;
}
