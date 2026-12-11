/* ROM 0x06D74C: perspective-divide (D0, D1) by layer-0 camera scale (A5-0x46FC / A5-0x4700) and branch to Gl_06D786. */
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

/* ROM 0x02A0F0: divide (D0, D1 - A5[-0x4700]) by A5[-0x46FC] and read shade byte from 0x02EE74 into D4. */
static void s02A0F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w = rd16(m, a5 - 0x46FCu);              /* 0x02A0F0 move.w -$46fc(a5), d2 */
    uint8_t b;

    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = divs_w(r->d[0], (int16_t)d2w);            /* 0x02A0F4 divs.w d2, d0 */
    r->d[1] -= rd32(m, a5 - 0x4700u);                   /* 0x02A0F6 sub.l -$4700(a5), d1 */
    r->d[1] = divs_w(r->d[1], (int16_t)d2w);            /* 0x02A0FA divs.w d2, d1 */
    /* 0x02A0FC move.b $4d76(pc, d2.w), d4 (base 0x02A0FE + 0x4D76 = 0x02EE74) */
    b = rd8(m, 0x0002EE74u + (uint32_t)(int32_t)(int16_t)d2w);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | b;
    r->a[7] += 4u;                                      /* 0x02A102 rts */
}

int Gl_06D74C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x06D752u);                         /* 0x06D74C jsr $2a0f0.l */
    s02A0F0(m, r);
    return Gl_06D786(m, r);                             /* 0x06D752 bra.b $6d786 */
}
