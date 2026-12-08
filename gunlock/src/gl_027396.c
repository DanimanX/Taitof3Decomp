/* ROM 0x027396: fill eight $20-spaced word pairs at 0x404D28 with $FFFF and clear/set three status bytes at 0x404F38. */
#include "gl_auto.h"

int Gl_027396(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, d0, d7;
    int i;

    a0 = a5 - 0x32D8u;              /* 0x027396 lea.l -$32d8(a5),a0 -> 0x404D28 */
    d0 = 0xFFFFFFFFu;               /* 0x02739A moveq #$ff,d0 (sign-extended) */
    d7 = 0x00000007u;               /* 0x02739C moveq #$7,d7 */

    for (i = 0; i < 8; i++) {
        wr16(m, a0, (uint16_t)d0);                 /* 0x02739E move.w d0,(a0) */
        wr16(m, a0 + 0x0110u, (uint16_t)d0);       /* 0x0273A0 move.w d0,$110(a0) */
        a0 += 0x0020u;                             /* 0x0273A4 lea.l $20(a0),a0 */

        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 - 1u); /* 0x0273A8 dbra d7 */
        if ((uint16_t)d7 == 0xFFFFu) break;
    }

    d0 = 0x00000000u;                              /* 0x0273AC moveq #$0,d0 */
    wr16(m, a5 - 0x30C8u, 0u);                     /* 0x0273AE move.w d0,-$30c8(a5) */
    wr16(m, a5 - 0x30C6u, 0u);                     /* 0x0273B2 move.w d0,-$30c6(a5) */
    wr8(m, a5 - 0x30C4u, 0xFFu);                   /* 0x0273B6 st.b -$30c4(a5) */

    r->a[0] = a0;                                  /* 0x00404E28 */
    r->d[0] = d0;                                  /* 0x00000000 */
    r->d[7] = d7;                                  /* 0x0000FFFF */
    r->a[7] = sp + 4u;                             /* 0x0273BA rts */
    return 0;
}
