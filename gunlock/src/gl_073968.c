/* ROM 0x073968: walk the 8 32-byte slots at A4+0x1A0; a slot whose first word
 * is non-zero is dispatched through its function pointer at +4. Returns D0=0
 * when every slot was empty, 0xFF (-1) when the scan reached the end with at
 * least one occupied slot. */
#include "gl_auto.h"

int Gl_073968(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[4] + 0x01A0u;           /* 0x073968 lea.l $1a0(a4),a3 */
    uint16_t d7 = 7u;                          /* 0x07396C moveq #$7,d7 */

    for (;;) {
        if (rd16(m, a3) != 0u) {               /* 0x07396E / 0x07397E tst.w */
            /* 0x073982 jsr ([$4,a3]) - indirect call, target not captured */
            r->a[3] = a3;
            r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
            return -1;
        }
        /* 0x073972 / 0x073988 lea.l $20(a3),a3 ; 0x073976 / 0x07398C dbra */
        a3 += 0x20u;
        d7 = (uint16_t)(d7 - 1u);
        if (d7 == 0xFFFFu)
            break;
    }
    r->a[3] = a3;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->d[0] = 0u;                              /* 0x07397A moveq #$0,d0 */
    r->a[7] = sp + 4u;                         /* 0x07397C rts */
    return 0;
}
