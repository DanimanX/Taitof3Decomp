/* ROM 0x0ADCE8: countdown A4+0x26 while the fade byte A5+0x6D68 climbs by 8;
 * below 0xD0 keep stepping the palette (0x0ADE28) and the sparkles (0x0ADE60),
 * once it reaches 0xD0 stop the music (0x0B0402), tear down 0x0AFD2E, clear
 * the player flags and go to state 0x3E. */
#include "bb_auto.h"

/* ROM 0x0ADE28: step A5+0x6B9C by 0x10 and run 0x0431AE on A4 (its Line-A
 * 0xA037 palette call touches palette RAM only, see bb_0ADE28.c). */
static int s0ADE28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t v = (uint16_t)(rd16(m, a5 + 0x6B9Cu) + 0x10u); /* 0x0ADE28 */

    if ((int16_t)v > 0x5FF)                      /* 0x0ADE2E / 0x0ADE34 / 0x0ADE36 */
        v = (uint16_t)(v - 0x5FFu);
    wr16(m, a5 + 0x6B9Cu, v);
    push_long(m, r, a4);                         /* 0x0ADE52 pea.l (a4) */
    push_long(m, r, 0x000ADE5Au);                /* 0x0ADE54 jsr $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0ADE5A */
    r->a[7] += 4u;                               /* 0x0ADE5E rts */
    return 0;
}

int Bb_0ADCE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    wr16(m, a4 + 0x26u, (uint16_t)(rd16(m, a4 + 0x26u) - 1u)); /* 0x0ADCE8 subq.w #1,$26(a4) */
    {
        uint16_t w = (uint16_t)(rd16(m, a5 + 0x6D68u) + 0x808u); /* 0x0ADCEC addi.w #$808,$6d68(a5) */
        wr16(m, a5 + 0x6D68u, w);
        if ((uint8_t)(w >> 8) < 0xD0u) {                /* 0x0ADCF2 cmpi.b #$d0 ; 0x0ADCF8 bcc.b $add04 */
            push_long(m, r, 0x000ADCFAu);        /* 0x0ADCFA bsr.w $ade28 */
            if (s0ADE28(m, r) < 0)
                return -1;
            push_long(m, r, 0x000ADCFEu);        /* 0x0ADCFE bsr.w $ade60 */
            if (Bb_0ADE60(m, r) < 0)
                return -1;
            r->a[7] += 4u;                       /* 0x0ADD02 rts */
            return 0;
        }
    }
    push_word(m, r, 0x00B6u);                    /* 0x0ADD04 move.w #$b6,-(a7) */
    push_long(m, r, 0x000ADD0Eu);                /* 0x0ADD08 jsr $b0402 */
    if (Bb_0B0402(m, r) < 0)
        return -1;
    r->a[7] += 2u;                               /* 0x0ADD0E adda.w #$2,a7 */
    push_long(m, r, 0x000ADD18u);                /* 0x0ADD12 jsr $afd2e */
    if (Bb_0AFD2E(m, r) < 0)
        return -1;
    wr32(m, a5 + 0x6CB8u, 0u);                   /* 0x0ADD18 clr.l $6cb8(a5) */
    wr8(m, a4 + 0x24u, 0x3Eu);                   /* 0x0ADD1C move.b #$3e,$24(a4) */
    r->a[7] += 4u;                               /* 0x0ADD22 rts */
    return 0;
}
