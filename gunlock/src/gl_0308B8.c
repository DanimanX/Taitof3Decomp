/* ROM 0x0308B8: release the two lock-on halves at A4+0x3C (bit 0x4000 list at A5+0x4600) and A4+0x3E (bit 0x8000 list at A5+0x5400). */
#include "gl_auto.h"
int Gl_0308B8(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;                                     /* 0x0308B8 lea.l $3c(a4),a0 */
    if (rd8(m, r->a[0]) != 0u) {                                   /* 0x0308BC tst.b (a0) ; 0x0308BE beq.b $308ce */
        r->a[1] = r->a[5] + 0x4600u;                               /* 0x0308C0 lea.l $4600(a5),a1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x4000u;               /* 0x0308C4 move.w #$4000,d1 */
        push_long(m, r, 0x000308CCu);                              /* 0x0308C8 jsr $308e4(pc) */
        if (Gl_0308E4(m, r) < 0)
            return -1;
        wr16(m, r->a[0], 0);                                       /* 0x0308CC clr.w (a0) */
    }
    r->a[0] += 2u;                                                 /* 0x0308CE addq.l #$2,a0 */
    if (rd8(m, r->a[0]) != 0u) {                                   /* 0x0308D0 tst.b (a0) ; 0x0308D2 beq.b $308e2 */
        r->a[1] = r->a[5] + 0x5400u;                               /* 0x0308D4 lea.l $5400(a5),a1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x8000u;               /* 0x0308D8 move.w #$8000,d1 */
        push_long(m, r, 0x000308E0u);                              /* 0x0308DC jsr $308e4(pc) */
        if (Gl_0308E4(m, r) < 0)
            return -1;
        wr16(m, r->a[0], 0);                                       /* 0x0308E0 clr.w (a0) */
    }
    r->a[7] += 4u;                                                 /* 0x0308E2 rts */
    return 0;
}
