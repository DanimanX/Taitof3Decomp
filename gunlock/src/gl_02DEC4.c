/* ROM 0x02DEC4: append one 20-byte record to the 64-entry buffer whose write
 * pointer lives at A5+0x982 (entry count at A5+0x986).  When the pointer has
 * reached 0x408E88 the buffer is full: nothing is stored and D0/D1/D2 are
 * clamped to 0x07FF/0x07FF/0xFFFF instead. */
#include "gl_auto.h"

int Gl_02DEC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1;

    a1 = rd32(m, a5 + 0x0982u);            /* 0x02DEC4 movea.l $982(a5),a1 */
    r->a[1] = a1;

    if (a1 >= 0x00408E88u) {               /* 0x02DEC8 cmpa.l #$408e88,a1 ; bcc.b $2def6 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x07FFu; /* 0x02DEF6 move.w #$7ff,d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x07FFu; /* 0x02DEFA move.w #$7ff,d1 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu; /* 0x02DEFE move.w #$ffff,d2 */
        r->a[7] = sp + 4u;                 /* 0x02DF02 rts */
        return 0;
    }

    wr16(m, a5 + 0x0986u, (uint16_t)(rd16(m, a5 + 0x0986u) + 1u)); /* 0x02DED0 addq.w #1,$986(a5) */

    r->d[0] = r->d[0] - rd32(m, a5 - 0x2968u);     /* 0x02DED4 sub.l -$2968(a5),d0 (0x405698) */
    r->d[0] = (uint32_t)(((int32_t)r->d[0]) >> 8); /* 0x02DED8 asr.l #8,d0 */
    r->d[1] = (uint32_t)(((int32_t)r->d[1]) >> 8); /* 0x02DEDA asr.l #8,d1 */

    wr16(m, a1 + 0u, 0u);                          /* 0x02DEDC clr.w (a1)+ */
    wr16(m, a1 + 2u, (uint16_t)r->d[4]);           /* 0x02DEDE move.w d4,(a1)+ */
    wr16(m, a1 + 4u, (uint16_t)r->d[3]);           /* 0x02DEE0 move.w d3,(a1)+ */
    wr16(m, a1 + 6u, (uint16_t)r->d[0]);           /* 0x02DEE2 move.w d0,(a1)+ */
    wr16(m, a1 + 8u, (uint16_t)r->d[1]);           /* 0x02DEE4 move.w d1,(a1)+ */
    wr16(m, a1 + 10u, (uint16_t)r->d[5]);          /* 0x02DEE6 move.w d5,(a1)+ */
    wr32(m, a1 + 12u, r->a[0]);                    /* 0x02DEE8 move.l a0,(a1)+ */
    wr32(m, a1 + 16u, 0x000325E4u);                /* 0x02DEEA move.l #$325e4,(a1)+ */

    a1 += 20u;                                     /* the eight (a1)+ stores above */
    r->a[1] = a1;
    wr32(m, a5 + 0x0982u, a1);                     /* 0x02DEF0 move.l a1,$982(a5) */

    r->a[7] = sp + 4u;                             /* 0x02DEF4 rts */
    return 0;
}
