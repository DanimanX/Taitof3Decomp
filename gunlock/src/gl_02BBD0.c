/* ROM 0x02BBD0: queue a layer-2 sprite entry (handler 0x32404) for an already
 * projected object; D3 carries the attribute word, D4 the pattern word.
 *
 *   02BBD0  D2 = D2 - long(A5-0x4314) ; bpl rts
 *   02BBD6  D2 = D2 + 0xC000 ; bmi rts
 *   02BBDE  if word(A5-0x7F62) != 0 rts
 *   02BBE4  A1 = long(A5+0x27A6) ; if A1 >= 0x40ACAC rts
 *   02BBF0  D2.w = word(A5-0x42FC) ; D0 = (D0-long(A5-0x2968))/D2 ;
 *           D1 /= D2 ; ++word(A5+0x27AA) ; D4.b = byte 0x2EE74+D2 ;
 *           write the 20-byte entry ; long(A5+0x27A6) = A1 */
#include "gl_auto.h"

static uint32_t divs_w(int32_t dividend, int16_t divisor)
{
    int16_t quot = (int16_t)(dividend / divisor);
    int16_t rem = (int16_t)(dividend % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)quot;
}

int Gl_02BBD0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2w;

    r->d[2] -= rd32(m, a5 - 0x4314u);                       /* 0x02BBD0 sub.l */
    if ((int32_t)r->d[2] >= 0) {                            /* 0x02BBD4 bpl */
        r->a[7] += 4u;                                      /* 0x02BC24 rts */
        return 0;
    }

    r->d[2] += 0x0000C000u;                                 /* 0x02BBD6 addi.l */
    if ((int32_t)r->d[2] < 0) {                             /* 0x02BBDC bmi */
        r->a[7] += 4u;                                      /* 0x02BC24 rts */
        return 0;
    }

    if (rd16(m, a5 - 0x7F62u) != 0u) {                      /* 0x02BBDE tst.w */
        r->a[7] += 4u;                                      /* 0x02BC24 rts */
        return 0;
    }

    a1 = rd32(m, a5 + 0x27A6u);                             /* 0x02BBE4 movea.l */
    r->a[1] = a1;
    if (a1 >= 0x0040ACACu) {                                /* 0x02BBE8 cmpa.l */
        r->a[7] += 4u;                                      /* 0x02BC24 rts */
        return 0;
    }

    d2w = rd16(m, a5 - 0x42FCu);                            /* 0x02BBF0 move.w */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[0] -= rd32(m, a5 - 0x2968u);                       /* 0x02BBF4 sub.l */
    r->d[0] = divs_w((int32_t)r->d[0], (int16_t)d2w);       /* 0x02BBF8 divs.w */
    r->d[1] = divs_w((int32_t)r->d[1], (int16_t)d2w);       /* 0x02BBFA divs.w */

    /* 0x02BBFC..0x02BC22 write path (no capture reaches it yet, not counted) */
    wr16(m, a5 + 0x27AAu, (uint16_t)(rd16(m, a5 + 0x27AAu) + 1u)); /* 0x02BBFC */
    wr16(m, a1, 0u);                                        /* 0x02BC00 clr.w (a1)+ */
    a1 += 2u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) |
              rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)r->d[2]); /* 0x02BC02 */
    wr16(m, a1, (uint16_t)r->d[4]);                         /* 0x02BC08 */
    a1 += 2u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) |                  /* 0x02BC0A andi.w #$c0 */
              (uint16_t)((uint16_t)r->d[3] & 0x00C0u);
    wr16(m, a1, (uint16_t)r->d[3]);                         /* 0x02BC0E */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                         /* 0x02BC10 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[1]);                         /* 0x02BC12 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                         /* 0x02BC14 */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                   /* 0x02BC16 */
    a1 += 4u;
    wr32(m, a1, 0x00032404u);                               /* 0x02BC18 */
    a1 += 4u;
    r->a[1] = a1;
    wr32(m, a5 + 0x27A6u, a1);                              /* 0x02BC1E */
    r->a[7] += 4u;                                          /* 0x02BC22 rts */
    return 0;
}
