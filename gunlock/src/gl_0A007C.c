/* ROM 0x0A007C: Write sprite strips starting at the alternate entry in the $7400 immediate. */
#include "gl_auto.h"

int Gl_0A007C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *a = r->a, *d = r->d;
    d[2] = 0;                                          /* 0x0A007C */
    for (;;) {
        /* 0x0A007E..0x0A00D4: alternating tile numbers and control words */
        for (int i = 8; i > 0; --i) {
            a[0] -= 8;
            wr16(m, a[0], rd16(m, a[2]+2*i));
            if (i > 1) {
                a[0] -= 8;
                wr16(m, a[0], i == 7 || i == 4 ? 0xCC00 : 0x7C00);
            }
        }
        a[0] -= 8;                                     /* 0x0A00D8 */
        wr16(m, a[0], rd16(m, a[4]+46)+0x800);         /* 0x0A00DA..0x0A00E2 */
        for (int i = 2; i <= 4; i += 2) {             /* 0x0A00E4..0x0A00FE */
            uint32_t v = (int32_t)d[i] >> 8;
            d[0] = set_word(v, (v-24) & 0xFFF);
            a[0] -= 2;
            wr16(m, a[0], d[0]);
        }
        a[0] -= 2;
        wr16(m, a[0], 0);                              /* 0x0A0100 */
        a[0] -= 2;
        wr16(m, a[0], rd16(m, a[2]));                 /* 0x0A0102 */
        for (;;) {
            d[7] = set_word(d[7], d[7]-1);             /* 0x0A0104 */
            if ((uint16_t)d[7] == 0xFFFF || a[0] <= a[1]) /* 0x0A005C, 0x0A005E */
                goto done;
            d[2] -= d[1];                              /* 0x0A0062 */
            d[4] += d[1];                              /* 0x0A0064 */
            d[0] = d[4]+0xB800;                        /* 0x0A0066, 0x0A0068 */
            if (d[0] <= 0x17000) break;                /* 0x0A006E, 0x0A0074 */
        }
        a[0] -= 8;                                     /* 0x0A0078 */
        wr16(m, a[0], 0x7400);                         /* 0x0A007A */
    }
done:
    a[6] = rd32(m, a[7]);                              /* 0x0A0108, 0x09FF48 */
    a[7] += 8;                                         /* 0x0A010A, 0x09FF4A */
    return 0;
}
