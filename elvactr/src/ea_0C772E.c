/* ROM 0x0C772E: claim the next free 16-byte slot of the ring of four records
 * at A5+0x1B6C, starting one slot past the last one used (A5+0x1CB0):
 *
 *   0C772E  movem.l d0-d1/a1,-(a7)
 *   0C7732  D0 = 3 (dbra count) ; A0 = A5+0x1B6C ; D1 = (A5+0x1CB0+0x10)&0x30
 *   0C7744  tst.w (A0,D1.w) ; beq found ; dbra D0 -> 0C773C
 *   0C774A  no free slot: restore ; D0 = 0 ; rts
 *   0C7756  found: A5+0x1CB0 = D1 ; A0 = A0+D1 ; A5+0x1CB2 += 1 ;
 *           A5+0x1B5C[A5+0x1CB2] = A0 ; restore ; rts */
#include "ea_auto.h"

int Ea_0C772E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], a1 = r->a[1];
    uint16_t cnt;

    /* 0x0C772E movem.l d0-d1/a1,-(a7): d0 at sp-12, d1 at sp-8, a1 at sp-4 */
    r->a[7] = sp - 12u;
    wr32(m, sp - 4u, a1);
    wr32(m, sp - 8u, d1);
    wr32(m, sp - 12u, d0);

    d0 = 3u;                                       /* 0x0C7732 moveq #$3,d0 */
    r->a[0] = a5 + 0x1B6Cu;                        /* 0x0C7734 */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a5 + 0x1CB0u); /* 0x0C7738 */

    for (;;) {
        d1 = (d1 & 0xFFFF0000u) |                  /* 0x0C773C/0x0C7740 */
             (uint16_t)(((uint16_t)d1 + 0x10u) & 0x30u);
        if (rd16(m, r->a[0] + (int16_t)(uint16_t)d1) == 0u) /* 0x0C7744 */
            break;
        /* 0x0C774A dbra d0,$c773c: -1 ends the search with "no free slot" */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);
        if ((uint16_t)d0 == 0xFFFFu) {
            r->d[0] = rd32(m, sp - 12u);           /* 0x0C774E movem.l (a7)+ */
            r->d[1] = rd32(m, sp - 8u);
            r->a[1] = rd32(m, sp - 4u);
            r->d[0] = 0u;                          /* 0x0C7752 moveq #$0,d0 */
            r->a[7] = sp + 4u;                     /* 0x0C7754 rts */
            return 0;
        }
    }

    wr16(m, a5 + 0x1CB0u, (uint16_t)d1);           /* 0x0C7756 */
    r->a[0] = r->a[0] + (int16_t)(uint16_t)d1;     /* 0x0C775A lea (a0,d1.w),a0 */
    cnt = (uint16_t)(rd16(m, a5 + 0x1CB2u) + 1u);  /* 0x0C775E addq.w #1 */
    wr16(m, a5 + 0x1CB2u, cnt);
    a1 = a5 + 0x1B5Cu;                             /* 0x0C7766 */
    wr32(m, a1 + (uint32_t)((int32_t)(int16_t)cnt * 4), r->a[0]); /* 0x0C776A */

    r->d[0] = rd32(m, sp - 12u);                   /* 0x0C776E movem.l (a7)+ */
    r->d[1] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                             /* 0x0C7772 rts */
    return 0;
}
