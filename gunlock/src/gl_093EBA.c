/* ROM 0x093EBA: if the mode byte at 0x404B12 (A5-0x34EE) has its low 2 bits clear,
 * return 1; otherwise rewrite the pointer at A4+0x8C (0x404B14 -> 0x404C14,
 * anything else -> 0x404B14) and return 0. */
#include "gl_auto.h"

int Gl_093EBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[5 - 1];                     /* A4 */
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint32_t mode;

    /* 0x093EBA move.b -$34ee(a5),d0 ; 0x093EBE andi.b #$3,d0 */
    mode = (uint32_t)rd8(m, a5 - 0x34EEu) & 0x3u;

    if (mode == 0u) {                              /* 0x093EC2 beq.b $93EE6 */
        r->d[0] = 1u;                              /* 0x093EE6 moveq #$1,d0 */
        r->a[7] = sp + 4u;                         /* 0x093EE8 rts */
        return 0;
    }

    d0 = rd32(m, a4 + 0x8Cu);                      /* 0x093EC4 move.l $8c(a4),d0 */
    if (d0 == 0x00404B14u) {                       /* 0x093EC8 cmpi.l #$404b14,d0 */
        d0 = 0x00404C14u;                          /* 0x093ED0 move.l #$404c14,d0 */
    } else {                                       /* 0x093ECE bne.b $93ED8 */
        d0 = 0x00404B14u;                          /* 0x093ED8 move.l #$404b14,d0 */
    }
    wr32(m, a4 + 0x8Cu, d0);                       /* 0x093EDE move.l d0,$8c(a4) */

    r->d[0] = 0u;                                  /* 0x093EE2 moveq #$0,d0 */
    r->a[7] = sp + 4u;                             /* 0x093EE4 rts */
    return 0;
}
