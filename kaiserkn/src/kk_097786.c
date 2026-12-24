/* ROM 0x097786: append a byte to a ring buffer at A5+0x302E, advancing the
 * write index at A5+0x30B0 (wrapping at 0x80); returns 1 if stored, 0 if full. */
#include "kk_auto.h"

int Kk_097786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint16_t idx;

    r->a[0] = a5 + 0x302Eu;                        /* 0x097786 lea.l $302e(a5),a0 */

    d0 = rd16(m, a5 + 0x30B0u);                    /* 0x09778A move.w $30b0(a5),d0 */
    r->d[0] = d0;

    wr8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0, rd8(m, sp + 4u)); /* 0x09778E move.b $4(a7),(a0,d0.w) */

    d0 = (d0 + 1u) & 0xFFFFu;                      /* 0x097794 addq.w #$1,d0 */
    r->d[0] = d0;

    if (d0 == 0x0080u)                             /* 0x097796 cmpi.w #$80,d0 ; 0x09779A bne.b $9779e */
        d0 = 0u;                                   /* 0x09779C moveq #$0,d0 */

    idx = rd16(m, a5 + 0x30B2u);                   /* 0x09779E cmp.w $30b2(a5),d0 */
    if ((uint16_t)d0 == idx) {                     /* 0x0977A2 bne.b */
        d0 = 0u;                                   /* 0x0977A4 moveq #$0,d0 ; 0x0977A6 bra.b $977ae */
    } else {
        wr16(m, a5 + 0x30B0u, (uint16_t)d0);       /* 0x0977A8 move.w d0,$30b0(a5) */
        d0 = 1u;                                   /* 0x0977AC moveq #$1,d0 */
    }

    r->d[0] = d0;
    r->a[7] = sp + 4u;                             /* 0x0977AE rts */
    return 0;
}
