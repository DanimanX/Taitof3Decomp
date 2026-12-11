/* ROM 0x06D764: perspective-divide (D0, D1) by layer-3 camera scale (A5-0x40FC / A5-0x4100) and branch to Gl_06D786. */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t q, rem;

    if (divisor == 0 || (num == (-0x7FFFFFFF - 1) && divisor == -1)) {
        return dividend;
    }
    q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)divisor;
    return ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x02A12C: divide (D0, D1 - A5[-0x4100]) by A5[-0x40FC] and read shade byte from 0x02EE74 into D4. */
static void s02A12C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w = rd16(m, a5 - 0x40FCu);              /* 0x02A12C move.w -$40fc(a5), d2 */
    uint8_t b;

    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = divs_w(r->d[0], (int16_t)d2w);            /* 0x02A130 divs.w d2, d0 */
    r->d[1] -= rd32(m, a5 - 0x4100u);                   /* 0x02A132 sub.l -$4100(a5), d1 */
    r->d[1] = divs_w(r->d[1], (int16_t)d2w);            /* 0x02A136 divs.w d2, d1 */
    /* 0x02A138 move.b $4d3a(pc, d2.w), d4 (base 0x02A13A + 0x4D3A = 0x02EE74) */
    b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d2w);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
    r->a[7] += 4u;                                      /* 0x02A13E rts */
}

int Gl_06D764(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x06D76Au);                         /* 0x06D764 jsr $2a12c.l */
    s02A12C(m, r);
    return Gl_06D786(m, r);                             /* 0x06D76A bra.b $6d786 */
}
