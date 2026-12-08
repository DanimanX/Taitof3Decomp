/* ROM 0x02D804: append one 20-byte record at the write cursor held in A5-0xA8A
 * (word 0, D4, D3, (D0-mem)>>8, D1>>8, D5, A0, 0x324DC), advance the cursor
 * (and A1, since every store uses (A1)+), and store the new cursor back; if the
 * cursor has reached the 0x407F7C end mark, instead return the "no more" filler
 * values D0=D1=0x7FF, D2=0xFFFF leaving A1 untouched. */
#include "gl_auto.h"

int Gl_02D804(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1, a0, d0, d1, v;

    /* 0x02D804  movea.l -$a8a(a5),a1   (0x407576 = write cursor) */
    a1 = rd32(m, a5 - 0x0A8Au);
    r->a[1] = a1;

    /* 0x02D808  cmpa.l #$407f7c,a1 ; 0x02D80E bcc.b $2d836 */
    if (a1 >= 0x00407F7Cu) {
        /* 0x02D836 move.w #$7ff,d0 ; 0x02D83A move.w #$7ff,d1 ; 0x02D83E move.w #$ffff,d2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x07FFu;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x07FFu;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;
        r->a[7] = sp + 4u;                       /* 0x02D842 rts */
        return 0;
    }

    /* 0x02D810  addq.w #1,-$a86(a5)  (0x40757A: record counter) */
    v = rd16(m, a5 - 0x0A86u);
    wr16(m, a5 - 0x0A86u, (uint16_t)(v + 1u));

    /* 0x02D814  sub.l -$2968(a5),d0 ; 0x02D818 asr.l #8,d0 */
    d0 = r->d[0] - rd32(m, a5 - 0x2968u);
    d0 = (uint32_t)((int32_t)d0 >> 8);
    r->d[0] = d0;

    /* 0x02D81A  asr.l #8,d1 */
    d1 = (uint32_t)((int32_t)r->d[1]) >> 8;
    r->d[1] = d1;

    /* 0x02D81C..0x02D82E: the 20-byte record; every store is (A1)+ so A1 ends
     * 20 bytes past the record start. */
    wr16(m, a1 + 0u, 0u);                        /* 0x02D81C clr.w (a1)+ */
    wr16(m, a1 + 2u, (uint16_t)r->d[4]);         /* 0x02D81E move.w d4,(a1)+ */
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);         /* 0x02D820 move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)d0);              /* 0x02D822 move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)d1);              /* 0x02D824 move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);        /* 0x02D826 move.w d5,(a1)+ */
    a0 = r->a[0];
    wr32(m, a1 + 12u, a0);                       /* 0x02D828 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x000324DCu);              /* 0x02D82A move.l #$324dc,(a1)+ */
    a1 += 20u;
    r->a[1] = a1;                                /* the (A1)+ stores left A1 here */

    /* 0x02D830  move.l a1,-$a8a(a5) */
    wr32(m, a5 - 0x0A8Au, a1);

    r->a[7] = sp + 4u;                           /* 0x02D834 rts */
    return 0;
}
