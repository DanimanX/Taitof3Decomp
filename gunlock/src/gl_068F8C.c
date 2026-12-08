/* ROM 0x068F8C: count zero-initialized 0x20-byte blocks starting at A4+0x80,
 * up to the limit stored at A4+0x62; returns count in D0 and sets CCs
 * by comparing D0 with the original limit. */
#include "gl_auto.h"

int Gl_068F8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a3 = a4 + 0x80u;                            /* 0x068F8C lea.l $80(a4),a3 */
    uint16_t limit = rd16(m, a4 + 0x62u);                /* 0x068F90 move.w $62(a4),d7 */
    uint32_t d7 = limit;                                 /* zero-extended for dbra */
    d7 -= 1u;                                            /* 0x068F94 subq.w #$1,d7 */
    uint32_t d0 = 0u;                                    /* 0x068F96 moveq #$0,d0 */

    for (uint16_t i = 0; i < limit; i++) {              /* 0x068F98..0x068FA2 dbra loop */
        if (rd8(m, a3) == 0u) {                         /* 0x068F98 tst.b (a3) */
            d0 += 1u;                                    /* 0x068F9C addq.w #$1,d0 */
        }
        a3 += 0x20u;                                     /* 0x068F9E adda.w #$20,a3 */
    }
    d7 = 0xFFFFu;                                        /* 0x068FA2 dbra exit */

    /* 0x068FA6 cmp.w $62(a4),d0 */
    /* CCs set, no register change */

    r->a[3] = a3;
    r->d[0] = d0;
    r->d[7] = d7;
    r->a[7] = sp + 4u;                                   /* 0x068FAA rts */
    return 0;
}
