/* ROM 0x0AD014: Emit up to 12 columns of 16 sprite entries backwards into sprite buffer A0 from A4+0x20..0xAB, stopping if A0 <= A5+0x6204 + 0x100. */
#include "gl_auto.h"

int Gl_0AD014(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d1 = r->d[1];
    uint16_t d7w = 0x000Bu;                             /* 0x0AD014 moveq #$b, d7 */
    uint16_t d5w = 0x0020u;                             /* 0x0AD016 moveq #$20, d5 */

    r->d[7] = (uint32_t)d7w;
    r->d[5] = (uint32_t)d5w;

    for (;;) {
        uint32_t rec;
        uint32_t a1;
        uint32_t d0, d2;
        uint16_t d3w, d4w, d6w;

        d1 = rd32(m, a5 + 0x6204u) + 0x0100u;            /* 0x0AD018..0x0AD01C */
        r->d[1] = d1;
        if (a0 <= d1) {                                 /* 0x0AD022..0x0AD024 bls.b $ad07e */
            r->a[0] = a0;
            r->a[7] = sp + 4u;
            return 0;
        }

        rec = a4 + (uint32_t)(int32_t)(int16_t)d5w;
        d0 = set_word(r->d[0], rd16(m, rec + 0x00u));   /* 0x0AD026 move.w (a4, d5.w), d0 */
        d1 = set_word(d1, rd16(m, rec + 0x04u));        /* 0x0AD02A move.w $4(a4, d5.w), d1 */
        a1 = 0x000AD080u;                               /* 0x0AD02E lea.l $ad080.l, a1 */
        d2 = (uint32_t)rd8(m, a1);                      /* 0x0AD034..0x0AD036 moveq #0,d2 ; move.b (a1)+,d2 */
        a1 += 1u;
        d3w = rd16(m, rec + 0x0Au);                     /* 0x0AD038 move.w $a(a4, d5.w), d3 */
        if ((int16_t)d3w < 0)                           /* 0x0AD03C bpl.b $ad042 */
            d2 |= (1u << 9);                            /* 0x0AD03E bset.b #9, d2 */
        d4w = rd16(m, rec + 0x08u);                     /* 0x0AD042 move.w $8(a4, d5.w), d4 */

        d6w = 0x000Fu;                                  /* 0x0AD046 moveq #$f, d6 */
        for (;;) {
            a0 -= 8u;                                   /* 0x0AD048 subq.l #8, a0 */
            wr16(m, a0, (uint16_t)d2);                  /* 0x0AD04A move.w d2, (a0) */
            d0 = set_word(d0, (uint16_t)d0 & 0x0FFFu);  /* 0x0AD04C andi.w #$fff, d0 */
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d0);                  /* 0x0AD050 move.w d0, -(a0) */
            d1 = set_word(d1, (uint16_t)d1 & 0x0FFFu);  /* 0x0AD052 andi.w #$fff, d1 */
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d1);                  /* 0x0AD056 move.w d1, -(a0) */
            a0 -= 2u;
            wr16(m, a0, 0u);                            /* 0x0AD058 clr.w -(a0) */
            a0 -= 2u;
            wr16(m, a0, d4w);                           /* 0x0AD05A move.w d4, -(a0) */
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + d3w));     /* 0x0AD05C add.w d3, d0 */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x000Eu)); /* 0x0AD05E addi.w #$e, d1 */
            d2 = (d2 & 0xFFFFFF00u) | rd8(m, a1);       /* 0x0AD062 move.b (a1)+, d2 */
            a1 += 1u;
            d6w = (uint16_t)(d6w - 1u);                 /* 0x0AD064 dbra d6, $ad048 */
            if (d6w == 0xFFFFu)
                break;
        }

        d0 = set_word(d0, rd16(m, rec + 0x0Au));        /* 0x0AD068 move.w $a(a4, d5.w), d0 */
        wr16(m, rec + 0x00u, (uint16_t)(rd16(m, rec + 0x00u) - (uint16_t)d0)); /* 0x0AD06C sub.w d0, (a4, d5.w) */
        wr16(m, rec + 0x04u, (uint16_t)(rd16(m, rec + 0x04u) - 0x000Eu));       /* 0x0AD070 subi.w #$e, $4(a4, d5.w) */

        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        r->d[6] = set_word(r->d[6], d6w);
        r->a[0] = a0;
        r->a[1] = a1;

        d5w = (uint16_t)(d5w + 0x000Cu);                /* 0x0AD076 addi.w #$c, d5 */
        r->d[5] = set_word(r->d[5], d5w);
        d7w = (uint16_t)(d7w - 1u);                     /* 0x0AD07A dbra d7, $ad018 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu)
            break;
    }

    r->a[7] = sp + 4u;                                  /* 0x0AD07E rts */
    return 0;
}
