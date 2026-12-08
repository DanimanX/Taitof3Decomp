/* ROM 0x03CDE2: scan the 8 longs at A4+0x80 .. A4+0x160 (step 0x20) for a
 * non-zero one; D0 = -1 and A0 = the hit address if found, else D0 = 0 and
 * A0 = A4+0x160 (last address tested).
 *
 *   03CDE2  lea.l $80(a4),a0
 *   03CDE6  moveq #$7,d0
 *   03CDE8  tst.l (a0)          <- loop head
 *   03CDEA  bne.b $3CDF8        (non-zero -> found)
 *   03CDEC  lea.l $20(a0),a0
 *   03CDF0  dbra d0,$3CDE8      (d0 = 7..0, then -1 -> not found)
 *   03CDF4  moveq #$0,d0 ; rts
 *   03CDF8  moveq #$FF,d0 ; rts
 *
 * Only D0 and A0 change; the stack is untouched apart from the rts pop. */
#include "gl_auto.h"

int Gl_03CDE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[4] + 0x80u;   /* 0x03CDE2 lea.l $80(a4),a0 */
    int32_t d0 = 7;                  /* 0x03CDE6 moveq #$7,d0 */

    for (;;) {
        /* 0x03CDE8 tst.l (a0) / 0x03CDEA bne.b $3CDF8 */
        if (rd32(m, a0) != 0u) {
            r->d[0] = 0xFFFFFFFFu;   /* 0x03CDF8 moveq #$FF,d0 */
            r->a[0] = a0;
            r->a[7] = sp + 4u;       /* the rts pops the caller's PC */
            return 0;
        }
        a0 += 0x20u;                 /* 0x03CDEC lea.l $20(a0),a0 */
        d0--;                        /* 0x03CDF0 dbra d0,$3CDE8 */
        if (d0 < 0) break;
    }

    r->d[0] = 0u;                    /* 0x03CDF4 moveq #$0,d0 */
    r->a[0] = a0;
    r->a[7] = sp + 4u;               /* the rts pops the caller's PC */
    return 0;
}
