/* ROM 0x031220: Build a short sprite segment from two projected points. */
#include "gl_auto.h"

int Gl_031220(const f3mem_t *m, f3regs_t *r)
{
    uint32_t *d = r->d, *a = r->a;
    int index = (int16_t)d[0] * 2;
    uint16_t dy = d[6] - d[5];                         /* 0x031220, 0x031222 */
    if (dy & 0x8000u) {
        dy = -dy;                                      /* 0x03122C */
        d[1] |= 0x200u;                                /* 0x031234 */
        d[2] = set_word(d[2], d[2] - rd16(m, 0x31746u + index)); /* 0x03122E */
    } else {
        d[2] = set_word(d[2], d[2] - rd16(m, 0x31726u + index)); /* 0x031224, 0x03122A */
    }
    d[2] &= 0xFFFF0FFFu;                               /* 0x031238 */
    wr16(m, a[0]+6, d[2]);                             /* 0x03123C */
    d[7] = set_word(d[7], dy + d[0]);                  /* 0x031240, 0x031242 */
    if ((int16_t)d[7] >= 15) return -1;                /* 0x031244, 0x031248: split segment */
    uint16_t x = rd16(m, a[2]+6);                      /* 0x03124A */
    uint16_t dx = rd16(m, a[1]+6) - x;                 /* 0x03124E, 0x031252 */
    if (dx & 0x8000u) {                                /* 0x031256 */
        dx = -dx;                                      /* 0x031260 */
        x -= rd16(m, 0x31746u + index);                /* 0x031262 */
        d[1] |= 0x100u;                                /* 0x031268 */
    } else {
        x -= rd16(m, 0x31726u + index);                /* 0x031258, 0x03125E */
    }
    d[3] = set_word(d[3], x & 0xFFFu);                 /* 0x03126C */
    wr16(m, a[0]+4, d[3]);                             /* 0x031270 */
    d[7] = set_word(d[7], dx + d[0]);                  /* 0x031274, 0x031276 */
    if ((int16_t)d[7] >= 15) return -1;                /* 0x031278, 0x03127C */
    d[0] = set_word(d[0], d[0] << 4);                  /* 0x03127E */
    a[6] = 0x31766u + 2*(int16_t)d[0];                 /* 0x031280 */
    wr16(m, a[0]+8, d[1]);                             /* 0x031286 */
    dx = rd16(m, a[6]+2*dx);                           /* 0x03128A */
    dy = rd16(m, a[6]+2*dy);                           /* 0x03128E */
    d[4] = set_word(d[4], (dx << 4) + dy);             /* 0x031292, 0x031294 */
    wr16(m, a[0], rd16(m, 0x31966u + 2*(int16_t)d[4])); /* 0x031296 */
    d[6] = set_word(d[6], d[5]);                       /* 0x03129C */
    wr16(m, a[4]+28, rd16(m, a[4]+28)+2);             /* 0x03129E */
    uint16_t left = rd16(m, a[7])-1;                   /* 0x0312A2 */
    wr16(m, a[7], left);
    if ((int16_t)left >= 0) return -1;                 /* 0x0312A4: next point */
    a[7] += 2;                                         /* 0x0312A8 */
    a[6] = rd32(m, a[7]);                              /* 0x0312AA */
    a[7] += 8;                                         /* 0x0312AC */
    return 0;
}
