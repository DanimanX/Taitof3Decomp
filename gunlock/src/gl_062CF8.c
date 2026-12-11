/* ROM 0x062CF8: cooperative task that cycles 8 palette words at 0x4C7C via 0x002C50, yielding 10 frames per step via 0x0014F2. */
#include "gl_auto.h"

int Gl_062CF8(const f3mem_t *m, f3regs_t *r)
{
    for (;;) {
        uint16_t d2 = 7u;                                /* 0x062CF8 moveq #$7, d2 */
        r->d[2] = 7u;
        r->a[0] = 0x00062D1Eu;                           /* 0x062CFA lea.l $62d1e(pc), a0 */
        for (;;) {
            r->d[0] = set_word(r->d[0], 0x4C7Cu);        /* 0x062CFE move.w #$4c7c, d0 */
            r->d[1] = 0u;                                /* 0x062D02 moveq #$0, d1 */
            push_long(m, r, 0x00062D0Au);                /* 0x062D04 jsr $2c50.l */
            if (Gl_002C50(m, r) < 0)
                return -1;
            push_word(m, r, 0x000Au);                    /* 0x062D0A move.w #$a, -(a7) */
            push_long(m, r, 0x00062D14u);                /* 0x062D0E jsr $14f2.l */
            if (Gl_0014F2(m, r) < 0)
                return -1;
            if (r->pc != 0x00062D14u)
                return 0;
            /* 0x062D14..0x062D1C (no capture resumes past the first yield yet, not counted) */
            r->a[7] += 2u;                               /* 0x062D14 addq.l #$2, a7 */
            r->a[0] += 2u;                               /* 0x062D16 addq.l #$2, a0 */
            d2 = (uint16_t)(d2 - 1u);                    /* 0x062D18 dbra d2, $62cfe */
            r->d[2] = set_word(r->d[2], d2);
            if (d2 == 0xFFFFu)
                break;
        }
    }
}
