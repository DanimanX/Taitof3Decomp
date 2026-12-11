/* ROM 0x0ABF26: fade palette blocks from table 0x0ABF5A while yielding one frame per step via 0x0014F2. */
#include "gl_auto.h"

int Gl_0ABF26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x000ABF5Au;                  /* 0x0ABF26 lea.l $abf5a.l, a1 */
    uint16_t d7 = 0x000Bu;                      /* 0x0ABF2C move.l #$b, d7 */

    r->d[7] = d7;
    do {
        uint16_t d6 = rd16(m, a1);              /* 0x0ABF32 move.w (a1)+, d6 */
        uint16_t d2 = rd16(m, a1 + 2u);         /* 0x0ABF34 move.w (a1)+, d2 */
        uint32_t a0 = rd32(m, a1 + 4u);         /* 0x0ABF36 movea.l (a1)+, a0 */
        a1 += 8u;
        r->d[6] = set_word(r->d[6], d6);
        r->d[2] = set_word(r->d[2], d2);
        r->a[0] = a0;
        r->a[1] = a1;
        do {
            push_word(m, r, 1u);                /* 0x0ABF38 move.w #$1, -(a7) */
            push_long(m, r, 0x000ABF42u);       /* 0x0ABF3C jsr $14f2.l */
            if (Gl_0014F2(m, r) < 0)
                return -1;
            if (r->pc != 0x000ABF42u)
                return 0;
            /* 0x0ABF42..0x0ABF58 (no capture resumes past the first yield yet, not counted) */
            r->a[7] += 2u;
            r->d[0] = set_word(r->d[0], 0x2384u);
            r->d[1] = 0x0000001Eu;
            push_long(m, r, 0x000ABF50u);
            if (Gl_002CCA(m, r) < 0)
                return -1;
            d6 = (uint16_t)(d6 - 1u);
            r->d[6] = set_word(r->d[6], d6);
        } while (d6 != 0xFFFFu);
        d7 = (uint16_t)(d7 - 1u);
        r->d[7] = set_word(r->d[7], d7);
    } while (d7 != 0xFFFFu);

    r->a[7] += 4u;
    return 0;
}
