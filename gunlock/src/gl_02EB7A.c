/* ROM 0x02EB7A: append a pair (counter, D2) to the queue at 0x4056E8 and one
 * 20-byte sprite record (cleared word, D4=0, D3, X, Y, D5, A0, handler
 * 0x323F6) to the queue at 0x4056EC. Gives up (D0=D1=0x7ff, D2=0xffff) when
 * 0x4056E6 >= 0x7f or D2 <= 0. */
#include "gl_auto.h"

int Gl_02EB7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a1;
    uint16_t cnt;

    push_long(m, r, r->d[6]);                      /* 0x02EB7A move.l d6,-(a7) */
    r->d[6] = set_word(r->d[6], rd16(m, a5 - 0x291Au)); /* 0x02EB7C move.w -$291a(a5),d6 */

    if ((int16_t)(uint16_t)r->d[6] >= 0x7F            /* 0x02EB80 cmpi.w #$7f,d6 ; bge */
        || (uint16_t)r->d[2] == 0u                    /* 0x02EB86 tst.w d2 ; beq */
        || ((uint16_t)r->d[2] & 0x8000u) != 0u) {     /* 0x02EB8A bmi */
        r->d[6] = rd32(m, sp - 4u);                /* 0x02EBC0 move.l (a7)+,d6 */
        r->d[0] = set_word(r->d[0], 0x07FFu);      /* 0x02EBC2 move.w #$7ff,d0 */
        r->d[1] = set_word(r->d[1], 0x07FFu);      /* 0x02EBC6 move.w #$7ff,d1 */
        r->d[2] = set_word(r->d[2], 0xFFFFu);      /* 0x02EBCA move.w #$ffff,d2 */
        r->a[7] = sp + 4u;                         /* 0x02EBCE rts */
        return 0;
    }

    cnt = (uint16_t)((uint16_t)r->d[6] + 1u);       /* 0x02EB8C addq.w #1,d6 */
    r->d[6] = set_word(r->d[6], cnt);
    wr16(m, a5 - 0x291Au, cnt);                    /* 0x02EB8E move.w d6,-$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                    /* 0x02EB92 movea.l -$2918(a5),a1 */
    wr16(m, a1, cnt);                              /* 0x02EB96 move.w d6,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[2]);                /* 0x02EB98 move.w d2,(a1)+ */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                     /* 0x02EB9A move.l a1,-$2918(a5) */

    a1 = rd32(m, a5 - 0x2914u);                    /* 0x02EB9E movea.l -$2914(a5),a1 */
    wr16(m, a1, 0u);                               /* 0x02EBA2 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = 0u;                                  /* 0x02EBA4 moveq #0,d4 */
    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02EBA6 move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02EBA8 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02EBAA move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02EBAC move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02EBAE move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02EBB0 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x000323F6u);                      /* 0x02EBB2 move.l #$323f6,(a1)+ */
    a1 += 4u;
    wr32(m, a5 - 0x2914u, a1);                     /* 0x02EBB8 move.l a1,-$2914(a5) */

    r->a[1] = a1;
    r->d[6] = rd32(m, sp - 4u);                    /* 0x02EBBC move.l (a7)+,d6 */
    r->a[7] = sp + 4u;                             /* 0x02EBBE rts */
    return 0;
}
