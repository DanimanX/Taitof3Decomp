/* ROM 0x0324DC: sprite-strip tile: D1 = (x,y) from the two 0x35050 strip-size tables picked by D4,
   D6 = the strip descriptor at (A1,D6.w*4); then the 0x32748 dispatch blits it (index 0 = 0x32758). */
#include "gl_auto.h"

/* ROM 0x32758: strip blitter reached by the 0x32748 dispatch (tail jmp: its rts returns to our caller). */
static int a1_blit32758(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d6b;
    uint16_t d0w;
    uint16_t d5w;
    uint16_t d6w;
    uint16_t d7w;

    /* 0x032758 move.b (a4)+,d6 */
    d6b = rd8(m, r->a[4]++);
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6b;

    if ((int8_t)d6b < 0) {
        /* 0x032854..032876 */
        uint32_t d0 = rd8(m, r->a[4]);
        d0w = (uint16_t)(-(int16_t)(d0 << 3) + (int16_t)r->a[0] - (int16_t)rd16(m, r->a[5] + 0x6206u));
        r->d[0] = set_word(d0, d0w);
        if ((int16_t)d0w < 0) {
            r->a[7] += 4u;
            return 0;
        }
        r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] & 0xFFu));
        d6w = (uint16_t)(r->d[6] & 0x7Fu);
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w == 0u) {
            /* 0x0328E2..0x0328EE */
            r->a[0] -= 8u;
            wr16(m, r->a[0], (uint16_t)r->d[5]);
            r->a[0] -= 4u;
            wr32(m, r->a[0], r->d[1]);
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)r->d[4]);
            r->a[0] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4] + 1u));
            r->a[7] += 4u;
            return 0;
        }
        r->d[7] = rd8(m, r->a[4]++);
        r->a[4] += (uint32_t)(int32_t)(int16_t)r->d[7];
        /* 0x032876 jmp ([$3287e,pc,d6.w*4]) */
        if (d6w == 6u) {
            /* 0x0330CA..0x0330F6 */
            r->a[0] -= 8u;
            wr16(m, r->a[0], 0x7400u);
            r->a[0] -= 8u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            r->a[0] -= 8u;
            wr16(m, r->a[0], 0xCC00u);
            r->a[0] -= 8u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            r->a[0] -= 8u;
            wr16(m, r->a[0], 0x7C00u);
            r->a[0] -= 8u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            r->a[0] -= 8u;
            d5w = (uint16_t)(r->d[5] | 0x0800u);
            r->d[5] = set_word(r->d[5], d5w);
            wr16(m, r->a[0], d5w);
            r->a[0] -= 4u;
            wr32(m, r->a[0], r->d[1]);
            r->a[0] -= 2u;
            wr16(m, r->a[0], (uint16_t)r->d[4]);
            r->a[0] -= 2u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            r->a[7] += 4u;
            return 0;
        }
        return -1;
    }

    if (d6b == 0u) {
        /* 0x03280C..0x032852 */
        int16_t off;
        uint8_t d7b = rd8(m, r->a[4]++);
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7b;
        d0w = (uint16_t)(-(int16_t)(rd16(m, r->a[4]) << 3) + (int16_t)r->a[0] - (int16_t)rd16(m, r->a[5] + 0x6206u));
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {
            r->a[7] += 4u;
            return 0;
        }
        off = (int16_t)rd16(m, r->a[4]);
        r->a[4] += 2u;
        r->a[4] += (uint32_t)(int32_t)off;
        d5w = (uint16_t)(r->d[5] & 0xFFu);
        r->d[5] = set_word(r->d[5], d5w);
        r->a[0] -= 8u;
        wr16(m, r->a[0], 0x7400u);
        r->a[0] -= 8u;
        r->a[4] -= 2u;
        wr16(m, r->a[0], rd16(m, r->a[4]));
        d7w = (uint16_t)(d7b - 2u);
        r->d[7] = set_word(r->d[7], d7w);
        if ((int16_t)d7w >= 0) {
            do {
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0x7C00u);
                r->a[0] -= 8u;
                r->a[4] -= 2u;
                wr16(m, r->a[0], rd16(m, r->a[4]));
                d7w = (uint16_t)(d7w - 1u);
                r->d[7] = set_word(r->d[7], d7w);
            } while (d7w != 0xFFFFu);
        }
        r->a[0] -= 8u;
        d5w |= 0x0800u;
        r->d[5] = set_word(r->d[5], d5w);
        wr16(m, r->a[0], d5w);
        r->a[0] -= 4u;
        wr32(m, r->a[0], r->d[1]);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[4]);
        r->a[4] -= 2u;
        r->a[0] -= 2u;
        wr16(m, r->a[0], rd16(m, r->a[4]));
        r->a[7] += 4u;
        return 0;
    }

    /* 0x032762 move.b (a4)+,d7 ; beq.b $327c6 */
    {
        uint8_t d7b = rd8(m, r->a[4]++);
        int16_t off;

        r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7b;
        d0w = (uint16_t)(-(int16_t)(rd16(m, r->a[4]) << 3) + (int16_t)r->a[0] - (int16_t)rd16(m, r->a[5] + 0x6206u));
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < 0) {
            r->a[7] += 4u;
            return 0;
        }
        off = (int16_t)rd16(m, r->a[4]);
        r->a[4] += 2u;
        r->a[4] += (uint32_t)(int32_t)off;
        d5w = (uint16_t)(r->d[5] & 0xFFu);
        r->d[5] = set_word(r->d[5], d5w);

        if (d7b == 0u) {
            /* 0x0327DC..0x03280A */
            r->a[0] -= 8u;
            wr16(m, r->a[0], 0xC400u);
            r->a[0] -= 8u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            d6w = (uint16_t)(d6b - 2u);
            r->d[6] = set_word(r->d[6], d6w);
            if ((int16_t)d6w >= 0) {
                do {
                    r->a[0] -= 8u;
                    wr16(m, r->a[0], 0xCC00u);
                    r->a[0] -= 8u;
                    r->a[4] -= 2u;
                    wr16(m, r->a[0], rd16(m, r->a[4]));
                    d6w = (uint16_t)(d6w - 1u);
                    r->d[6] = set_word(r->d[6], d6w);
                } while (d6w != 0xFFFFu);
            }
        } else {
            /* 0x03277C..0x0327B4 */
            r->a[0] -= 8u;
            wr16(m, r->a[0], 0x7400u);
            r->a[0] -= 8u;
            r->a[4] -= 2u;
            wr16(m, r->a[0], rd16(m, r->a[4]));
            d6w = d6b;
            r->d[6] = set_word(r->d[6], d6w);
            d7w = (uint16_t)(d7b - 1u);
            r->d[7] = set_word(r->d[7], d7w);
            d0w = (uint16_t)(d7w - 1u);
            r->d[0] = set_word(r->d[0], d0w);
            if ((int16_t)d0w < 0) {
                goto outer_796;
            }
            for (;;) {
                do {
                    r->a[0] -= 8u;
                    wr16(m, r->a[0], 0x7C00u);
                    r->a[0] -= 8u;
                    r->a[4] -= 2u;
                    wr16(m, r->a[0], rd16(m, r->a[4]));
                    d0w = (uint16_t)(d0w - 1u);
                    r->d[0] = set_word(r->d[0], d0w);
                } while (d0w != 0xFFFFu);
                d6w = (uint16_t)(d6w - 1u);
                r->d[6] = set_word(r->d[6], d6w);
                if (d6w == 0xFFFFu) {
                    break;
                }
                d0w = d7w;
                r->d[0] = set_word(r->d[0], d0w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0xCC00u);
                r->a[0] -= 8u;
                r->a[4] -= 2u;
                wr16(m, r->a[0], rd16(m, r->a[4]));
                continue;
            outer_796:
                d6w = (uint16_t)(d6w - 1u);
                r->d[6] = set_word(r->d[6], d6w);
                d0w = d7w;
                r->d[0] = set_word(r->d[0], d0w);
                r->a[0] -= 8u;
                wr16(m, r->a[0], 0xCC00u);
                r->a[0] -= 8u;
                r->a[4] -= 2u;
                wr16(m, r->a[0], rd16(m, r->a[4]));
            }
        }
        r->a[0] -= 8u;
        d5w |= 0x0800u;
        r->d[5] = set_word(r->d[5], d5w);
        wr16(m, r->a[0], d5w);
        r->a[0] -= 4u;
        wr32(m, r->a[0], r->d[1]);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[4]);
        r->a[4] -= 2u;
        r->a[0] -= 2u;
        wr16(m, r->a[0], rd16(m, r->a[4]));
        r->a[7] += 4u;
        return 0;
    }
}

int Gl_0324DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;
    uint32_t d1;
    uint32_t d6;
    uint16_t sel;
    int16_t idx;

    /* 0x0324DC lea.l $2b72(pc),a2 ; 0x0324E0 lea.l (a2),a3  (both = 0x035050) */
    r->a[2] = 0x00035050u;
    r->a[3] = r->a[2];

    /* 0x0324E2 moveq #$0,d0 ; 0x0324E4 move.b d4,d0 ; 0x0324E6 lsl.w #$6,d0 ;
       0x0324E8 adda.w d0,a2 */
    d0 = (uint32_t)(uint8_t)r->d[4];
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 6));
    r->a[2] += (uint32_t)(int32_t)(int16_t)(uint16_t)d0;

    /* 0x0324EA move.w d4,d0 ; 0x0324EC clr.b d0 ; 0x0324EE lsr.w #$2,d0 ;
       0x0324F0 adda.w d0,a3 */
    d0 = set_word(d0, (uint16_t)r->d[4]);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0xFF00u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 2));
    r->a[3] += (uint32_t)(int32_t)(int16_t)(uint16_t)d0;

    /* 0x0324F2 move.b (a1)+,d1 ; 0x0324F4 ext.w d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[1]);
    r->a[1] += 1u;
    idx = (int16_t)(int8_t)(uint8_t)r->d[1];
    if (idx >= 0) {
        /* 0x0324F8 move.w (a2,d1.w*2),d1 */
        d1 = set_word(r->d[1], rd16(m, r->a[2] + (uint32_t)idx * 2u));
    } else {
        /* 0x0324FE neg.w d1 ; 0x032500 move.w (a2,d1.w*2),d1 ; 0x032504 neg.w d1 */
        idx = (int16_t)(-(int32_t)idx);
        d1 = set_word(r->d[1], (uint16_t)(-rd16(m, r->a[2] + (uint32_t)idx * 2u)));
    }
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)r->d[3]));  /* 0x032506 add.w d3,d1 */
    d1 = (d1 >> 16) | (d1 << 16);                                     /* 0x032508 swap d1 */

    /* 0x03250A move.b (a1)+,d1 ; 0x03250C ext.w d1 */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, r->a[1]);
    r->a[1] += 1u;
    idx = (int16_t)(int8_t)(uint8_t)d1;
    if (idx >= 0) {
        /* 0x032510 move.w (a3,d1.w*2),d1 */
        d1 = set_word(d1, rd16(m, r->a[3] + (uint32_t)idx * 2u));
    } else {
        /* 0x032516 neg.w d1 ; 0x032518 move.w (a3,d1.w*2),d1 ; 0x03251C neg.w d1 */
        idx = (int16_t)(-(int32_t)idx);
        d1 = set_word(d1, (uint16_t)(-rd16(m, r->a[3] + (uint32_t)idx * 2u)));
    }
    /* 0x03251E add.w d2,d1 ; 0x032520 andi.l #$fff0fff,d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)r->d[2]));
    r->d[1] = d1 & 0x0FFF0FFFu;

    /* 0x032526 move.l (a1,d6.w*4),d6 ; 0x03252A move.l d6,d0 ;
       0x03252C andi.l #$ffffff,d6 ; 0x032532 movea.l d6,a4 */
    d6 = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[6] * 4u);
    d0 = d6;
    r->d[6] = d6 & 0x00FFFFFFu;
    r->a[4] = r->d[6];

    /* 0x032534 rol.l #$4,d0 ; 0x032536 andi.w #$c,d0 */
    d0 = (d0 << 4) | (d0 >> 28);
    sel = (uint16_t)(d0 & 0x000Cu);
    r->d[0] = set_word(d0, sel);   /* keeps the rol result high word like the ROM */

    /* 0x03253A jmp ([$32748,pc,d0.w]) */
    if (sel == 0u) {
        return a1_blit32758(m, r);
    }
    return -1;   /* 0x33B54/0x330F8/0x345BA blitters: no capture reaches them */
}
