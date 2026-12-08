/* ROM 0x06866A: spawn one 0x29E7E sprite/effect entry from A4+0x68..0x70 with
 * the shape word A4+0x66 (table 0x686A2) and count A4+0x66 down.
 *
 * UNDECOMPILED: the callee 0x029E7E is not declared in gl_auto.h; only the
 * A4+0x66 < 0 early-out is translated (it is the routine's whole rts path). */
#include "gl_auto.h"

int Gl_06866A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t cnt = rd16(m, a4 + 0x66u);

    if ((int16_t)cnt < 0) {                            /* 0x06866A tst.w $66(a4) ; 0x06866E bmi.b */
        r->a[7] += 4u;                                 /* 0x0686A0 rts */
        return 0;
    }

    r->d[0] = rd32(m, a4 + 0x68u);                     /* 0x068670 move.l $68(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x6Cu);                     /* 0x068674 move.l $6c(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x70u) - 0x100u;            /* 0x068678..0x06867C subi.l #$100,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x000Cu;       /* 0x068682 move.w #$c,d3 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | cnt;           /* 0x068686 move.w $66(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)                 /* 0x06868A move.w $686a2(pc,d5.w),d5 */
             | rd16(m, 0x000686A2u + (uint32_t)((int32_t)(int16_t)cnt * 2));
    r->a[0] = 0x000C05AEu;                             /* 0x068690 lea.l $c05ae.l,a0 */
    return -1;                                         /* 0x068696 jsr $29e7e.l (not translated) */
}
