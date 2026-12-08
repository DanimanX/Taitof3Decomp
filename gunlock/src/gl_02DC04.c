/* ROM 0x02DC04: append one 20-byte sprite record (two cleared words, D3, X, Y,
 * D5, object pointer, script 0x32652) to the ring buffer whose write pointer
 * lives at 0x408982 (limit 0x408E88); the frame counter at 0x408986 counts
 * the records appended. X/Y = (D0/D1 - scroll base 0x405698) >> 8. On
 * overflow it returns an invalid record (D0=D1=0x7ff, D2=0xffff). */
#include "gl_auto.h"

int Gl_02DC04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, 0x408982u);              /* 0x02DC04 movea.l $982(a5),a1 */
    uint16_t cnt;

    if (a1 >= 0x408E88u) {                         /* 0x02DC08 cmpa.l #$408e88,a1 */
        /* 0x02DC36 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    cnt = (uint16_t)(rd16(m, 0x408986u) + 1u);     /* 0x02DC10 addq.w #1,$986(a5) */
    wr16(m, 0x408986u, cnt);

    r->d[0] = r->d[0] - rd32(m, 0x405698u);        /* 0x02DC14 sub.l -$2968(a5),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);   /* 0x02DC18 asr.l #8,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);   /* 0x02DC1A asr.l #8,d1 */

    wr16(m, a1, 0u);                               /* 0x02DC1C clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, 0u);                               /* 0x02DC1E clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02DC20 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02DC22 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02DC24 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02DC26 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02DC28 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x00032652u);                      /* 0x02DC2A move.l #$32652,(a1)+ */
    a1 += 4u;

    wr32(m, 0x408982u, a1);                        /* 0x02DC30 move.l a1,$982(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02DC34 rts */
    return 0;
}
