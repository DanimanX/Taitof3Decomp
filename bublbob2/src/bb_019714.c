/* ROM 0x019714: count active enemies (A5-0x3EB8, 16 slots x 0x80) whose
 * mode (+0x3E) is nonzero or state (+0x58) != 1; if count != 1, clear bit 4 of
 * +1(slot) and zero +0x40(slot) on all active slots. d0-d1/a0 saved/restored. */
#include "bb_auto.h"

int Bb_019714(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0];
    uint32_t a5 = r->a[5], a0 = a5 - 0x3EB8u;
    uint32_t d1 = 0u;
    int i;

    r->a[7] -= 12u;                             /* 0x019714 movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7], sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_a0);

    for (i = 0; i < 16; i++) {                  /* 0x019718..0x01973E */
        if (rd8(m, a0) & 0x80u) {               /* 0x019722 btst #7,(a0) */
            if (rd16(m, a0 + 0x3Eu) != 0u || rd16(m, a0 + 0x58u) != 1u) /* 0x019728..0x019736 */
                d1++;                           /* 0x019738 addq.l #1,d1 */
        }
        a0 += 0x80u;                            /* 0x01973A lea $80(a0),a0 */
    }
    if ((uint16_t)d1 != 1u) {                   /* 0x019742 cmpi.w #1,d1; 0x019746 beq */
        a0 = a5 - 0x3EB8u;                      /* 0x019748 lea -$3eb8(a5),a0 */
        for (i = 0; i < 16; i++) {              /* 0x01974C..0x019768 */
            if (rd8(m, a0) & 0x80u) {           /* 0x019750 btst #7,(a0) */
                wr8(m, a0 + 1u, rd8(m, a0 + 1u) & ~0x10u); /* 0x019756 bclr #4,$1(a0) */
                wr32(m, a0 + 0x40u, 0u);        /* 0x01975C move.l #0,$40(a0) */
            }
            a0 += 0x80u;                        /* 0x019764 lea $80(a0),a0 */
        }
    }
    r->d[0] = sv_d0;                            /* 0x01976C movem.l (a7)+,d0-d1/a0 */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[7] += 16u;                             /* 0x019770 rts */
    return 0;
}
