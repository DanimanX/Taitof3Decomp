/* ROM 0x0A09AA: initialize ground-projected sprite state (0x98, handler 0xA09B8), transform A4+0xD/+0x11 via A5-0x2920/-0x2922 matrix, project via 0x029AB2, and despawn if off-screen. */
#include "gl_auto.h"

int Gl_0A09AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    wr16(m, a4 + 0x46u, 0x0098u);                           /* 0x0A09AA move.w #$98, $46(a4) */
    wr32(m, a4 + 4u, 0x000A09B8u);                          /* 0x0A09B0 move.l #$a09b8, $4(a4) */

    uint16_t d0w = (uint16_t)(rd16(m, a4 + 0xDu) - rd16(m, a5 - 0x2963u)); /* 0x0A09B8..0x0A09BC */
    uint16_t d1w = (uint16_t)(rd16(m, a4 + 0x11u) - rd16(m, a5 - 0x295Fu)); /* 0x0A09C0..0x0A09C4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;

    int32_t d2 = (int32_t)(int16_t)d1w * (int32_t)(int16_t)rd16(m, a5 - 0x2920u); /* 0x0A09C8..0x0A09CA */
    int32_t d3 = (int32_t)(int16_t)d0w * (int32_t)(int16_t)rd16(m, a5 - 0x2922u); /* 0x0A09CE..0x0A09D0 */
    r->d[3] = (uint32_t)d3;
    uint32_t u2 = (uint32_t)(d2 + d3);                      /* 0x0A09D4 add.l d3, d2 */
    u2 <<= 1;                                               /* 0x0A09D6 add.l d2, d2 */
    u2 = (u2 << 16) | (u2 >> 16);                           /* 0x0A09D8 swap d2 */
    int32_t s2 = -(int32_t)(int16_t)u2;                     /* 0x0A09DA..0x0A09DC ext.l/neg.l d2 */
    u2 = (uint32_t)s2 << 8;                                 /* 0x0A09DE asl.l #$8, d2 */
    r->d[2] = u2;

    if ((int32_t)u2 < 0) {
        /* 0x0A0A1C..0x0A0A26 (no capture reaches it yet, not counted) */
        return -1;
    }

    int32_t s1 = (int32_t)(int16_t)d1w * (int32_t)(int16_t)rd16(m, a5 - 0x2922u); /* 0x0A09E2 */
    int32_t s0 = (int32_t)(int16_t)d0w * (int32_t)(int16_t)rd16(m, a5 - 0x2920u); /* 0x0A09E6 */
    uint32_t u1 = (uint32_t)(s1 - s0);                      /* 0x0A09EA sub.l d0, d1 */
    u1 <<= 1;                                               /* 0x0A09EC add.l d1, d1 */
    u1 = (u1 << 16) | (u1 >> 16);                           /* 0x0A09EE swap d1 */
    u1 = (uint32_t)((int32_t)(int16_t)u1) << 8;             /* 0x0A09F0..0x0A09F2 ext.l/asl.l #$8, d1 */
    r->d[1] = u1;

    r->d[0] = rd32(m, a4 + 8u);                             /* 0x0A09F4 move.l $8(a4), d0 */
    r->a[0] = 0x000C4AE6u;                                  /* 0x0A09F8 lea.l $c4ae6.l, a0 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x0A09FE move.w $46(a4), d3 */
    push_long(m, r, 0x000A0A08u);                           /* 0x0A0A02 jsr $29ab2.l */
    if (Gl_029AB2(m, r) < 0)
        return -1;

    if ((int16_t)rd16(m, a5 - 0x295Fu) >= 0x100) {          /* 0x0A0A08..0x0A0A0E blt.b $a0a1a */
        /* 0x0A0A10..0x0A0A18 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                          /* 0x0A0A1A/0x0A0A26 rts */
    return 0;
}
