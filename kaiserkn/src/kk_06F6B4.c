/* ROM 0x06F6B4: initialize default 10-entry high-score table at A5+0x6AAC from ROM 0x06F604 (region 1) or 0x06F65C (other regions). */
#include "kk_auto.h"

int Kk_06F6B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t a1 = a5 + 0x6AACu;                                    /* 0x06F6C2 / 0x06F6D6 lea.l $6aac(a5), a1 */
    uint16_t cnt = 9u;

    /* ROM word 0x1FFFFE is the region (3 in this set): the branch for 1 is verified by injecting at 0x06F6BE */
    if (r->pc == 0x06F6BEu || rd16(m, 0x001FFFFEu) == 1u) {        /* 0x06F6B4..0x06F6BC cmpi.w #$1,$1ffffe.l ; bne.b $6f6d2 */
        a0 = 0x0006F604u;                                          /* 0x06F6BE lea.l $6f604(pc),a0 */
    } else {
        a0 = 0x0006F65Cu;                                          /* 0x06F6D2 lea.l $6f65c(pc),a0 */
    }

    for (;;) {                                                     /* 0x06F6C6/0x06F6DA moveq #$9,d0 */
        wr32(m, a1, rd32(m, a0));                                  /* 0x06F6C8/0x06F6DC move.l (a0)+,(a1)+ */
        a0 += 4u;
        a1 += 4u;
        wr32(m, a1, rd32(m, a0));                                  /* 0x06F6CA/0x06F6DE move.l (a0)+,(a1)+ */
        a0 += 4u;
        a1 += 4u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x06F6CC/0x06F6E0 dbra d0,... */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = 0x0000FFFFu;
    r->a[0] = a0;
    r->a[1] = a1;
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x06F6D0/0x06F6E4 rts */
    return 0;
}
