/* ROM 0x042098: linearly interpolate positions (+0x08/+0x0C) of sub-slots
 * 1..+0x6A between slot 14 (A4+0x170) and slot 0 (A4+0x90) in +0x6A+1 steps,
 * clearing the low byte of each accumulated step before adding to slot 14. */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1))
        return dividend;
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767)
        return dividend;
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

int Gl_042098(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = a4 + 0x90u;                           /* 0x042098 lea.l $90(a4), a2 */
    uint32_t a3 = a2 + 0xE0u;                           /* 0x04209C..0x04209E */
    uint32_t d0 = rd32(m, a2 + 0x08u) - rd32(m, a3 + 0x08u); /* 0x0420A2..0x0420A6 */
    uint32_t d1 = rd32(m, a2 + 0x0Cu) - rd32(m, a3 + 0x0Cu); /* 0x0420AA..0x0420AE */
    uint16_t d2w = rd16(m, a4 + 0x6Au);                 /* 0x0420B2 move.w $6a(a4), d2 */
    uint16_t count = d2w;
    uint32_t d2, d3, d4, d5;
    uint16_t d6w;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->a[2] = a2;
    r->a[3] = a3;

    if (d2w == 0u) {                                    /* 0x0420B6 beq.b $4210a */
        r->a[7] += 4u;                                  /* 0x04210A rts */
        return 0;
    }

    d2w = (uint16_t)(d2w + 1u);                         /* 0x0420B8 addq.w #$1, d2 */
    d0 = divs_w(d0, (int16_t)d2w);                      /* 0x0420BA divs.w d2, d0 */
    d1 = divs_w(d1, (int16_t)d2w);                      /* 0x0420BC divs.w d2, d1 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;      /* 0x0420BE ext.l d0 */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;      /* 0x0420C0 ext.l d1 */

    a2 = a4 + 0x90u + 0x10u;                            /* 0x0420C2..0x0420C8 */
    a3 = a4 + 0x90u + 0xE0u;                            /* 0x0420CC */
    d2 = rd32(m, a3 + 0x08u);                           /* 0x0420D0 move.l $8(a3), d2 */
    d3 = rd32(m, a3 + 0x0Cu);                           /* 0x0420D4 move.l $c(a3), d3 */
    d4 = 0u;                                            /* 0x0420D8 moveq #$0, d4 */
    d5 = 0u;                                            /* 0x0420DA moveq #$0, d5 */
    d6w = 0u;                                           /* 0x0420DC moveq #$0, d6 */

    do {
        d4 += d0;                                       /* 0x0420DE add.l d0, d4 */
        d5 += d1;                                       /* 0x0420E0 add.l d1, d5 */
        push_long(m, r, d5);                            /* 0x0420E2 movem.l d4-d5, -(a7) */
        push_long(m, r, d4);
        d4 = (d4 & 0xFFFFFF00u) + d2;                   /* 0x0420E6..0x0420EE */
        d5 = (d5 & 0xFFFFFF00u) + d3;                   /* 0x0420EA..0x0420F0 */
        wr32(m, a2 + 0x08u, d4);                        /* 0x0420F2 move.l d4, $8(a2) */
        wr32(m, a2 + 0x0Cu, d5);                        /* 0x0420F6 move.l d5, $c(a2) */
        d4 = rd32(m, r->a[7]); r->a[7] += 4u;           /* 0x0420FA movem.l (a7)+, d4-d5 */
        d5 = rd32(m, r->a[7]); r->a[7] += 4u;
        a2 += 0x10u;                                    /* 0x0420FE adda.w #$10, a2 */
        d6w = (uint16_t)(d6w + 1u);                     /* 0x042102 addq.w #$1, d6 */
    } while (d6w != count);                             /* 0x042104 cmp.w $6a(a4), d6 ; 0x042108 bne.b $420de */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6w;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                      /* 0x04210A rts */
    return 0;
}
