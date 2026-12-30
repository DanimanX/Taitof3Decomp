/* ROM 0x0B4C5A: advance secondary RNG state at 0x41F74C using 0x000F1E, frame counter, and 0x41F84C. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG RNG at A5-0x250A and return swapped high word in D0.w. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;                  /* 0x000F1E */
    uint32_t d0 = (uint32_t)((int32_t)rd32(m, addr) * 7) + 5u; /* 0x000F22..0x000F2A */
    wr32(m, addr, d0);                                  /* 0x000F2C */
    r->d[0] = (d0 >> 16) | (d0 << 16);                  /* 0x000F30 */
    r->a[7] += 4u;                                      /* 0x000F32 */
    return 0;
}

int Pb_0B4C5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    push_long(m, r, 0x000B4C60u);                       /* 0x0B4C5A jsr $f1e.l */
    sub_000F1E(m, r);
    d0 = r->d[0];
    d0 = (d0 >> 16) | (d0 << 16);                       /* 0x0B4C60 swap d0 */
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, 0x0041F84Cu))); /* 0x0B4C62 add.w $41f84c.l,d0 */
    d0 = (d0 >> 5) | (d0 << 27);                        /* 0x0B4C68 ror.l #5,d0 */
    d0 = set_word(d0, (uint16_t)(d0 + rd16(m, 0x004079DEu))); /* 0x0B4C6A add.w $4079de.l,d0 */
    d0 += rd32(m, 0x0041F74Cu);                         /* 0x0B4C70 add.l $41f74c.l,d0 */
    d0 = (uint32_t)((int32_t)d0 * 7) + 5u;              /* 0x0B4C76..0x0B4C7E muls.l #7,d0; addq.l #5,d0 */
    d0 = (uint32_t)(-(int32_t)d0);                      /* 0x0B4C80 neg.l d0 */
    wr32(m, 0x0041F74Cu, d0);                           /* 0x0B4C82 move.l d0,$41f74c.l */
    r->d[0] = d0;
    r->a[7] += 4u;                                      /* 0x0B4C88 rts */
    return 0;
}
