/* ROM 0x031E80: advance and emit F3 sprites for up to 4 active beam-trail slots at A4+0x80..0xC8 */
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

int Gl_031E80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t saved_a6 = r->a[6];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;
    uint32_t d6;
    uint16_t d5w;
    uint16_t d7w;

    /* 0x031E80 move.l a6,-(a7) */
    push_long(m, r, saved_a6);

    a1 = rd32(m, a5 + 0x6204u) + 0x20u;                  /* 0x031E82..031E86 movea.l $6204(a5),a1 ; lea $20(a1),a1 */
    a2 = 0x00035050u;                                   /* 0x031E8A lea $35050.l,a2 */
    d6 = rd32(m, a5 - 0x2968u);                         /* 0x031E90 move.l -$2968(a5),d6 */
    a3 = a4 + 0x80u;                                    /* 0x031E94 lea $80(a4),a3 */
    d5w = rd16(m, 0x000C7384u);                         /* 0x031E98 move.w $c7384.l,d5 */
    if (rd32(m, a4 + 0x54u) != 0x00404B14u) {           /* 0x031E9E cmpi.l #$404b14,$54(a4) ; beq.b $31eac */
        d5w = (uint16_t)(d5w + 0x1Eu);                  /* 0x031EA8 addi.w #$1e,d5 */
    }
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[6] = d6;
    r->d[5] = set_word(r->d[5], d5w);

    d7w = 3u;                                           /* 0x031EAC moveq #3,d7 */
    do {
        uint32_t d0 = rd32(m, a3);                      /* 0x031EAE move.l (a3),d0 */
        r->d[0] = d0;
        if (d0 != 0u && a0 > a1) {                      /* 0x031EB0 beq.w $31f48 ; 0x031EB6 cmpa.l a1,a0 ; bls.w $31f48 */
            static const uint16_t k_flags[4] = { 0x0010u, 0x0210u, 0x0110u, 0x0310u };
            uint32_t a6 = d0;                           /* 0x031EB4 movea.l d0,a6 */
            uint32_t d1 = rd8(m, a3 + 0x0Fu);           /* 0x031EBC..031EBE */
            uint16_t d1w;
            uint8_t mode;
            uint16_t div_w;
            int32_t sx;
            int32_t sy;

            d1 = (uint32_t)(uint16_t)(d1 << 6);         /* 0x031EC2 lsl.w #6,d1 */
            d1w = rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d1 + 2u); /* 0x031EC4 move.w 2(a2,d1.w),d1 */
            r->d[1] = set_word(d1, d1w);

            mode = rd8(m, a3 + 0x0Eu);                  /* 0x031EC8..031ECA */
            if (mode >= 4u) {
                return -1;                              /* 0x031ECE out-of-range table index */
            }
            /* 0x031ECE jmp ([$31ed4,pc,d0.w*4]) */
            a0 -= 8u;                                   /* 0x031EE4/031F54/031FC8/03203C subq.l #8,a0 */
            wr16(m, a0, (uint16_t)(k_flags[mode] | rd8(m, a4 + 0x51u))); /* 0x031EE6..031EEC etc. */

            div_w = rd16(m, a3 + 0x0Cu);
            sx = (int32_t)(int16_t)rd16(m, a6 + 2u) << 8;
            if ((mode & 1u) != 0u) {
                sx = -sx;
            }
            sx = (int32_t)((uint32_t)sx + rd32(m, a3 + 4u) + rd32(m, a3 + 0x10u));
            wr32(m, a3 + 4u, (uint32_t)sx);
            d0 = divs16((uint32_t)sx - d6, div_w);
            a0 -= 2u;
            wr16(m, a0, (uint16_t)(((uint16_t)d0 - d1w) & 0x0FFFu));

            sy = (int32_t)(int16_t)rd16(m, a6 + 4u) << 8;
            if ((mode & 2u) != 0u) {
                sy = -sy;
            }
            sy = (int32_t)((uint32_t)sy + rd32(m, a3 + 8u) + rd32(m, a3 + 0x14u));
            wr32(m, a3 + 8u, (uint32_t)sy);
            d0 = divs16((uint32_t)sy, div_w);
            a0 -= 2u;
            wr16(m, a0, (uint16_t)(((uint16_t)d0 - d1w) & 0x0FFFu));

            a0 -= 2u;
            wr16(m, a0, rd8(m, a3 + 0x0Fu));
            d0 = (uint16_t)(rd16(m, a6) + d5w);
            a0 -= 2u;
            wr16(m, a0, d0);
            r->d[0] = d0;

            a6 += 6u;
            wr32(m, a3, a6);
            if ((int16_t)rd16(m, a6) < 0) {
                wr32(m, a3, 0u);
            }
        }
        a3 += 0x18u;                                    /* 0x031F48.. lea $18(a3),a3 */
        d7w = (uint16_t)(d7w - 1u);                     /* 0x031F4C.. dbra d7,$31eae */
    } while (d7w != 0xFFFFu);

    r->a[0] = a0;
    r->a[3] = a3;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[6] = saved_a6;                                 /* 0x031F50/031FC4/032038/0320AE movea.l (a7)+,a6 */
    r->a[7] += 4u;                                      /* pop saved a6 */
    r->a[7] += 4u;                                      /* 0x031F52 rts */
    return 0;
}
