/* ROM 0x02820A: project 20 radial trail sprites from frame A6 polar state via trig helpers and Kk_003E3C. */
#include "kk_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t quo;
    int16_t rem;
    if (divisor == 0) { /* never: the caller stops below $80; the CPU would trap */
        return dividend;
    }
    quo = num / divisor;
    if (quo < -32768 || quo > 32767) {
        return dividend;
    }
    rem = (int16_t)(num % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)(int16_t)quo;
}

int Kk_02820A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    int16_t angle = (int16_t)rd16(m, a6 - 0x20u);
    int16_t radius = (int16_t)rd16(m, a6 - 0x1Cu);
    uint16_t d7w = 0x0013u;
    uint32_t d6 = 0x11000000u;
    int32_t vx, vy;

    r->d[0] = set_word(r->d[0], (uint16_t)angle);                  /* 0x02820A move.w -$20(a6),d0 */
    push_long(m, r, 0x00028214u);                                  /* 0x02820E jsr $2a1e0.l */
    if (Kk_02A1E0(m, r) < 0) {
        return -1;
    }
    vx = ((int32_t)(int16_t)(-(int16_t)(uint16_t)r->d[0]) * (int32_t)radius) >> 6; /* 0x028214..0x02821A */
    r->d[0] = (uint32_t)vx;
    wr32(m, a6 - 0x14u, (uint32_t)vx);                             /* 0x02821C move.l d0,-$14(a6) */

    r->d[0] = set_word(r->d[0], (uint16_t)angle);                  /* 0x028220 move.w -$20(a6),d0 */
    push_long(m, r, 0x0002822Au);                                  /* 0x028224 jsr $2a182.l */
    if (Kk_02A182(m, r) < 0) {
        return -1;
    }
    vy = ((int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)radius) >> 6; /* 0x02822A..0x02822E */
    r->d[0] = (uint32_t)vy;
    wr32(m, a6 - 0x10u, (uint32_t)vy);                             /* 0x028230 move.l d0,-$10(a6) */

    r->d[7] = 0x00000013u;                                         /* 0x028234 moveq #$13,d7 */
    r->d[6] = d6;                                                  /* 0x028236 move.l #$11000000,d6 */

    for (;;) {
        int16_t z;
        uint32_t d2, d3, d0, d4;
        uint8_t scale;

        d6 -= rd32(m, a6 - 0x18u);                                 /* 0x02823C sub.l -$18(a6),d6 */
        d6 = (d6 << 16) | (d6 >> 16);                              /* 0x028240 swap d6 */
        z = (int16_t)(uint16_t)d6;
        if (z < 0x0080) {                                          /* 0x028242..0x028246 cmpi.w #$80,d6 ; blt.b $2828e */
            r->d[6] = d6;
            break;
        }

        d2 = divs_w(rd32(m, a6 - 0x14u), z);                       /* 0x028248..0x02824C */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x00A0u));     /* 0x02824E addi.w #$a0,d2 */
        d3 = divs_w(rd32(m, a6 - 0x10u), z);                       /* 0x028252..0x028256 */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x0088u));     /* 0x028258 addi.w #$88,d3 */

        d0 = divs_w(0x00010000u, z);                               /* 0x02825C..0x028262 */
        {
            uint16_t d0w = (uint16_t)(-(int16_t)(uint16_t)d0 + 0x0100); /* 0x028264..0x028266 neg.w d0 ; addi.w #$100,d0 */
            if ((int16_t)d0w < 0) {                                /* 0x02826A bpl.b $2826e */
                d0 = 0u;                                           /* 0x02826C moveq #0,d0 */
            } else {
                d0 = set_word(d0, d0w);
            }
        }
        scale = (uint8_t)d0;
        d4 = (((uint32_t)scale << 8) | (uint32_t)scale) << 16;     /* 0x02826E..0x028274 */
        d4 |= (uint16_t)(-(int16_t)d7w);                           /* 0x028276..0x028278 move.w d7,d4 ; neg.w d4 */

        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->d[5] = set_word(r->d[5], rd16(m, a6 - 4u));             /* 0x02827A move.w -$4(a6),d5 */
        r->d[0] = set_word(d0, 0x14C2u);                           /* 0x02827E move.w #$14c2,d0 */
        r->d[6] = d6;
        push_long(m, r, 0x00028288u);                              /* 0x028282 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
        d6 = r->d[6];
        d6 = (d6 << 16) | (d6 >> 16);                              /* 0x028288 swap d6 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x02828A dbra d7,$2823c */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            r->d[6] = d6;
            break;
        }
    }

    r->a[7] += 4u;                                                 /* 0x02828E rts */
    return 0;
}
