/* ROM 0x03203C: beam-trail sprite arm (mode 3: flags 0x0310, -X/-Y) inside 0x031E80, looping back to 0x031EAE via dbra D7. */
#include "gl_auto.h"

static uint32_t divs16(uint32_t dividend, uint16_t divisor)
{
    int16_t sdiv = (int16_t)divisor;
    int32_t num = (int32_t)dividend;
    int32_t q;
    int32_t rem;

    if (sdiv == 0) {
        return dividend;
    }
    q = num / (int32_t)sdiv;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    rem = num % (int32_t)sdiv;
    return (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
}

static int run_beam_arm(const f3mem_t *m, f3regs_t *r, uint8_t mode)
{
    static const uint16_t k_flags[4] = { 0x0010u, 0x0210u, 0x0110u, 0x0310u };
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a6 = r->a[6];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t d5w = (uint16_t)r->d[5];
    uint32_t d6 = r->d[6];
    uint16_t d7w = (uint16_t)r->d[7];

    for (;;) {
        uint16_t div_w = rd16(m, a3 + 0x0Cu);
        int32_t sx, sy;

        a0 -= 8u;                                       /* 0x03203C subq.l #$8, a0 */
        d0 = set_word(d0, (uint16_t)(k_flags[mode] | rd8(m, a4 + 0x51u))); /* 0x03203E..0x032042 */
        wr16(m, a0, (uint16_t)d0);                      /* 0x032046 move.w d0, (a0) */

        sx = (int32_t)(int16_t)rd16(m, a6 + 2u) << 8;   /* 0x032048..0x03204E */
        if ((mode & 1u) != 0u) {                        /* 0x032050 neg.l d0 */
            sx = -sx;
        }
        sx = (int32_t)((uint32_t)sx + rd32(m, a3 + 4u) + rd32(m, a3 + 0x10u)); /* 0x032052..0x032056 */
        wr32(m, a3 + 4u, (uint32_t)sx);                 /* 0x03205A move.l d0, $4(a3) */
        d0 = divs16((uint32_t)sx - d6, div_w);          /* 0x03205E..0x032060 */
        d0 = set_word(d0, (uint16_t)(((uint16_t)d0 - (uint16_t)d1) & 0x0FFFu)); /* 0x032064..0x032066 */
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);                      /* 0x03206A move.w d0, -(a0) */

        sy = (int32_t)(int16_t)rd16(m, a6 + 4u) << 8;   /* 0x03206C..0x032072 */
        if ((mode & 2u) != 0u) {                        /* 0x032074 neg.l d0 */
            sy = -sy;
        }
        sy = (int32_t)((uint32_t)sy + rd32(m, a3 + 8u) + rd32(m, a3 + 0x14u)); /* 0x032076..0x03207A */
        wr32(m, a3 + 8u, (uint32_t)sy);                 /* 0x03207E move.l d0, $8(a3) */
        d0 = divs16((uint32_t)sy, div_w);               /* 0x032082 */
        d0 = set_word(d0, (uint16_t)(((uint16_t)d0 - (uint16_t)d1) & 0x0FFFu)); /* 0x032086..0x032088 */
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);                      /* 0x03208C move.w d0, -(a0) */

        d0 = rd8(m, a3 + 0x0Fu);                        /* 0x03208E..0x032090 */
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);                      /* 0x032094 move.w d0, -(a0) */

        d0 = set_word(d0, (uint16_t)(rd16(m, a6) + d5w)); /* 0x032096..0x032098 */
        a0 -= 2u;
        wr16(m, a0, (uint16_t)d0);                      /* 0x03209A move.w d0, -(a0) */

        a6 += 6u;                                       /* 0x03209C addq.l #$6, a6 */
        wr32(m, a3, a6);                                /* 0x03209E move.l a6, (a3) */
        if ((int16_t)rd16(m, a6) < 0) {                 /* 0x0320A0..0x0320A2 */
            wr32(m, a3, 0u);                            /* 0x0320A4 clr.l (a3) */
        }

        for (;;) {
            a3 += 0x18u;                                /* 0x0320A6 lea.l $18(a3), a3 */
            d7w = (uint16_t)(d7w - 1u);                 /* 0x0320AA dbra d7, $31eae */
            if (d7w == 0xFFFFu) {
                r->a[0] = a0;
                r->a[3] = a3;
                r->d[0] = d0;
                r->d[1] = d1;
                r->d[7] = set_word(r->d[7], d7w);
                r->a[6] = rd32(m, r->a[7]);             /* 0x0320AE movea.l (a7)+, a6 */
                r->a[7] += 4u;
                r->a[7] += 4u;                          /* 0x0320B0 rts */
                return 0;
            }
            d0 = rd32(m, a3);                           /* 0x031EAE move.l (a3), d0 */
            if (d0 == 0u || a0 <= a1) {                 /* 0x031EB0..0x031EB8 */
                continue;
            }
            a6 = d0;                                    /* 0x031EB4 movea.l d0, a6 */
            d1 = (uint32_t)(uint16_t)((uint16_t)rd8(m, a3 + 0x0Fu) << 6); /* 0x031EBC..0x031EC2 */
            d1 = set_word(d1, rd16(m, a2 + (uint32_t)(int16_t)(uint16_t)d1 + 2u)); /* 0x031EC4 */
            d0 = rd8(m, a3 + 0x0Eu);                    /* 0x031EC8..0x031ECA */
            if (d0 >= 4u) {
                return -1;
            }
            mode = (uint8_t)d0;                         /* 0x031ECE jmp ([$31ed4, pc, d0.w * 4]) */
            break;
        }
    }
}

int Gl_03203C(const f3mem_t *m, f3regs_t *r)
{
    return run_beam_arm(m, r, 3u);
}
