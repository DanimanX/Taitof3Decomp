/* ROM 0x02DBC4: append one 20-byte sprite record (type word, D4, D3, X, Y,
 * D5, object pointer, script 0x325E4) to the ring buffer whose write pointer
 * lives at 0x407F7C; X/Y are the camera-relative world position (D0/D1 minus
 * the scroll base 0x405698, then >>8). When the pointer would pass 0x408982
 * it returns an invalid record (D0=D1=0x7ff, D2=0xffff) instead. */
#include "gl_auto.h"

int Gl_02DBC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, 0x407F7Cu);             /* 0x02DBC4 movea.l -$84(a5),a1 */
    uint16_t cnt;

    if (a1 >= 0x408982u) {                          /* 0x02DBC8 cmpa.l #0x408982,a1 */
        /* 0x02DBF6 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[1] = set_word(r->d[1], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    cnt = (uint16_t)(rd16(m, 0x407F80u) + 1u);    /* 0x02DBD0 addq.w #1,-$80(a5) */
    wr16(m, 0x407F80u, cnt);

    r->d[0] = r->d[0] - rd32(m, 0x405698u);        /* 0x02DBD4 sub.l -$2968(a5),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);   /* 0x02DBD8 asr.l #8,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);   /* 0x02DBDA asr.l #8,d1 */

    wr16(m, a1, 0u);                               /* 0x02DBDC clr.w (a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[4]);                /* 0x02DBDE move.w d4,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[3]);                /* 0x02DBE0 move.w d3,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                /* 0x02DBE2 move.w d0,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                /* 0x02DBE4 move.w d1,(a1)+ */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                /* 0x02DBE6 move.w d5,(a1)+ */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                          /* 0x02DBE8 move.l a0,(a1)+ */
    a1 += 4u;
    wr32(m, a1, 0x000325E4u);                           /* 0x02DBEA move.l #$325e4,(a1)+ */
    a1 += 4u;

    wr32(m, 0x407F7Cu, a1);                       /* 0x02DBF0 move.l a1,-$84(a5) */
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x02DBF4 rts */
    return 0;
}
