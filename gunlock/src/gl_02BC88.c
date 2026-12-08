/* ROM 0x02BC88: queue a layer-2 sprite entry (handler 0x3257E) for an already
 * projected object; D3 carries the attribute word, D4 the pattern word.
 *
 *   02BC88  D2 = D2 - long(A5-0x4314) ; bpl rts
 *   02BC8E  D2 = D2 + 0xC000 ; bmi rts
 *   02BC96  if word(A5-0x7F62) != 0 rts
 *   02BC9C  A1 = long(A5+0x27A6) ; if A1 >= 0x40ACAC rts
 *   02BCA8  D2.w = word(A5-0x42FC) ; D0 = (D0-long(A5-0x2968))/D2 ;
 *           D1 /= D2 ; ++word(A5+0x27AA) ; D4.b = byte 0x2EE74+D2 ;
 *           write the 20-byte entry ; long(A5+0x27A6) = A1 */
#include "gl_auto.h"

static uint32_t divs_w(int32_t dividend, int16_t divisor)
{
    int16_t quot = (int16_t)(dividend / divisor);
    int16_t rem = (int16_t)(dividend % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
}

int Gl_02BC88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2w;

    r->d[2] -= rd32(m, a5 - 0x4314u);                       /* 0x02BC88 sub.l */
    if ((int32_t)r->d[2] >= 0) {                            /* 0x02BC8C bpl */
        r->a[7] += 4u;                                      /* 0x02BCDC rts */
        return 0;
    }

    r->d[2] += 0x0000C000u;                                 /* 0x02BC8E addi.l */
    if ((int32_t)r->d[2] < 0) {                             /* 0x02BC94 bmi */
        r->a[7] += 4u;                                      /* 0x02BCDC rts */
        return 0;
    }

    if (rd16(m, a5 - 0x7F62u) != 0u) {                      /* 0x02BC96 tst.w */
        r->a[7] += 4u;                                      /* 0x02BCDC rts */
        return 0;
    }

    a1 = rd32(m, a5 + 0x27A6u);                             /* 0x02BC9C movea.l */
    r->a[1] = a1;
    if (a1 >= 0x0040ACACu) {                                /* 0x02BCA0 cmpa.l */
        r->a[7] += 4u;                                      /* 0x02BCDC rts */
        return 0;
    }

    d2w = rd16(m, a5 - 0x42FCu);                            /* 0x02BCA8 move.w */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[0] -= rd32(m, a5 - 0x2968u);                       /* 0x02BCAC sub.l */
    r->d[0] = divs_w((int32_t)r->d[0], (int16_t)d2w);       /* 0x02BCB0 divs.w */
    r->d[1] = divs_w((int32_t)r->d[1], (int16_t)d2w);       /* 0x02BCB2 divs.w */

    wr16(m, a5 + 0x27AAu, (uint16_t)(rd16(m, a5 + 0x27AAu) + 1u)); /* 0x02BCB4 */
    wr16(m, a1, 0u);                                        /* 0x02BCB8 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x02BCBA */
    wr16(m, a1, (uint16_t)r->d[4]);                         /* 0x02BCC0 */
    a1 += 2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) |                  /* 0x02BCC2 andi.w #$c0 */
              (uint16_t)((uint16_t)r->d[3] & 0x00C0u);
    wr16(m, a1, (uint16_t)r->d[3]);                         /* 0x02BCC6 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                         /* 0x02BCC8 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                         /* 0x02BCCA */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                         /* 0x02BCCC */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                   /* 0x02BCCE */
    a1 += 4u;
    wr32(m, a1, 0x0003257Eu);                               /* 0x02BCD0 */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x27A6u, a1);                              /* 0x02BCD6 */
    r->a[7] += 4u;                                          /* 0x02BCDA rts */
    return 0;
}
