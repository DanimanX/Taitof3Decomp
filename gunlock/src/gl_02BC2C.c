/* ROM 0x02BC2C: queue a layer-2 sprite entry (handler 0x3247C) for an already
 * projected object; D3 carries the attribute word, D4 the pattern word.
 *
 *   02BC2C  D2 = D2 - long(A5-0x4314) ; bpl rts
 *   02BC32  D2 = D2 + 0xC000 ; bmi rts
 *   02BC3A  if word(A5-0x7F62) != 0 rts
 *   02BC40  A1 = long(A5+0x27A6) ; if A1 >= 0x40ACAC rts
 *   02BC4C  D2.w = word(A5-0x42FC) ; D0 = (D0-long(A5-0x2968))/D2 ;
 *           D1 /= D2 ; ++word(A5+0x27AA) ; D4.b = byte 0x2EE74+D2 ;
 *           write the 20-byte entry ; long(A5+0x27A6) = A1 */
#include "gl_auto.h"

static uint32_t divs_w(int32_t dividend, int16_t divisor)
{
    int16_t quot = (int16_t)(dividend / divisor);
    int16_t rem = (int16_t)(dividend % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
}

int Gl_02BC2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2w;

    r->d[2] -= rd32(m, a5 - 0x4314u);                       /* 0x02BC2C sub.l */
    if ((int32_t)r->d[2] >= 0) {                            /* 0x02BC30 bpl */
        r->a[7] += 4u;                                      /* 0x02BC80 rts */
        return 0;
    }

    r->d[2] += 0x0000C000u;                                 /* 0x02BC32 addi.l */
    if ((int32_t)r->d[2] < 0) {                             /* 0x02BC38 bmi */
        r->a[7] += 4u;                                      /* 0x02BC80 rts */
        return 0;
    }

    if (rd16(m, a5 - 0x7F62u) != 0u) {                      /* 0x02BC3A tst.w */
        r->a[7] += 4u;                                      /* 0x02BC80 rts */
        return 0;
    }

    a1 = rd32(m, a5 + 0x27A6u);                             /* 0x02BC40 movea.l */
    r->a[1] = a1;
    if (a1 >= 0x0040ACACu) {                                /* 0x02BC44 cmpa.l */
        r->a[7] += 4u;                                      /* 0x02BC80 rts */
        return 0;
    }

    d2w = rd16(m, a5 - 0x42FCu);                            /* 0x02BC4C move.w */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[0] -= rd32(m, a5 - 0x2968u);                       /* 0x02BC50 sub.l */
    r->d[0] = divs_w((int32_t)r->d[0], (int16_t)d2w);       /* 0x02BC54 divs.w */
    r->d[1] = divs_w((int32_t)r->d[1], (int16_t)d2w);       /* 0x02BC56 divs.w */

    wr16(m, a5 + 0x27AAu, (uint16_t)(rd16(m, a5 + 0x27AAu) + 1u)); /* 0x02BC58 */
    wr16(m, a1, 0u);                                        /* 0x02BC5C clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x02BC5E */
    wr16(m, a1, (uint16_t)r->d[4]);                         /* 0x02BC64 */
    a1 += 2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) |                  /* 0x02BC66 andi.w #$c0 */
              (uint16_t)((uint16_t)r->d[3] & 0x00C0u);
    wr16(m, a1, (uint16_t)r->d[3]);                         /* 0x02BC6A */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                         /* 0x02BC6C */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                         /* 0x02BC6E */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                         /* 0x02BC70 */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                   /* 0x02BC72 */
    a1 += 4u;
    wr32(m, a1, 0x0003247Cu);                               /* 0x02BC74 */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x27A6u, a1);                              /* 0x02BC7A */
    r->a[7] += 4u;                                          /* 0x02BC7E rts */
    return 0;
}
