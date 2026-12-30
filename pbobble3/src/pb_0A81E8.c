/* ROM 0x0A81E8: set player/stage object pointers A0/A3/A4, latch input state, and copy P1 object fields into 0x41F680..0x41F857. */
#include "pb_auto.h"

int Pb_0A81E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00413410u;

    r->a[0] = a0;                                   /* 0x0A81E8 lea.l $413410.l,a0 */
    r->a[3] = 0x00415B90u;                          /* 0x0A81EE lea.l $415b90.l,a3 */
    r->a[4] = 0x00413610u;                          /* 0x0A81F4 lea.l $413610.l,a4 */

    wr8(m, 0x0041F831u, rd8(m, 0x00407954u));       /* 0x0A81FA move.b $407954.l,$41f831.l */
    wr8(m, 0x0041F832u, rd8(m, 0x00407955u));       /* 0x0A8204 move.b $407955.l,$41f832.l */
    if (rd8(m, 0x0040AFE4u) != 0u) {                /* 0x0A820E..0x0A8214 tst.b $40afe4.l ; beq.b $a822a */
        wr8(m, 0x0041F831u, rd8(m, 0x0040AFE1u));   /* 0x0A8216 move.b $40afe1.l,$41f831.l */
        wr8(m, 0x0041F832u, rd8(m, 0x0040AFE2u));   /* 0x0A8220 move.b $40afe2.l,$41f832.l */
    }
    if (rd16(m, 0x0041F76Cu) == 3u && rd8(m, 0x0041F85Eu) == 2u) { /* 0x0A822A..0x0A823C */
        wr8(m, 0x0041F831u, 0u);                    /* 0x0A823E move.b #$0,$41f831.l */
        wr8(m, 0x0041F832u, 0u);                    /* 0x0A8246 move.b #$0,$41f832.l */
    }

    wr8(m, 0x0041F838u, rd8(m, 0x0041F836u));       /* 0x0A824E move.b $41f836.l,$41f838.l */
    wr8(m, 0x0041F83Bu, rd8(m, 0x0041F839u));       /* 0x0A8258 move.b $41f839.l,$41f83b.l */
    wr8(m, 0x0041F83Eu, rd8(m, 0x0041F83Cu));       /* 0x0A8262 move.b $41f83c.l,$41f83e.l */
    wr8(m, 0x0041F841u, rd8(m, 0x0041F83Fu));       /* 0x0A826C move.b $41f83f.l,$41f841.l */
    wr8(m, 0x0041F844u, rd8(m, 0x0041F842u));       /* 0x0A8276 move.b $41f842.l,$41f844.l */
    wr8(m, 0x0041F847u, rd8(m, 0x0041F845u));       /* 0x0A8280 move.b $41f845.l,$41f847.l */
    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & ~0x80u)); /* 0x0A828A bclr.b #$7,$41f83e.l */
    wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x01u));  /* 0x0A8292 bset.b #$0,$41f83b.l */

    /* 0x0A829A bra.w $a8350 */
    wr16(m, 0x0041F784u, rd16(m, a0 + 0x30u));      /* 0x0A8350 move.w $30(a0),$41f784.l */
    wr16(m, 0x0041F7B2u, rd16(m, a0 + 0x32u));      /* 0x0A8358 move.w $32(a0),$41f7b2.l */
    wr16(m, 0x0041F7B8u, rd16(m, a0 + 0x34u));      /* 0x0A8360 move.w $34(a0),$41f7b8.l */
    wr16(m, 0x0041F7BAu, rd16(m, a0 + 0x36u));      /* 0x0A8368 move.w $36(a0),$41f7ba.l */
    wr16(m, 0x0041F7B6u, rd16(m, a0 + 0x38u));      /* 0x0A8370 move.w $38(a0),$41f7b6.l */
    wr32(m, 0x0041F768u, rd32(m, a0 + 0xE0u));      /* 0x0A8378 move.l $e0(a0),$41f768.l */
    wr32(m, 0x0041F684u, rd32(m, a0 + 0x40u));      /* 0x0A8380 move.l $40(a0),$41f684.l */
    wr32(m, 0x0041F68Cu, rd32(m, a0 + 0x44u));      /* 0x0A8388 move.l $44(a0),$41f68c.l */
    wr32(m, 0x0041F690u, rd32(m, a0 + 0x48u));      /* 0x0A8390 move.l $48(a0),$41f690.l */
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x4Cu));        /* 0x0A8398 move.b $4c(a0),$41f82e.l */
    wr8(m, 0x0041F82Fu, rd8(m, a0 + 0x4Du));        /* 0x0A83A0 move.b $4d(a0),$41f82f.l */
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x4Eu));        /* 0x0A83A8 move.b $4e(a0),$41f849.l */
    wr8(m, 0x0041F84Au, rd8(m, a0 + 0x4Fu));        /* 0x0A83B0 move.b $4f(a0),$41f84a.l */
    wr32(m, 0x0041F680u, rd32(m, a0 + 0x60u));      /* 0x0A83B8 move.l $60(a0),$41f680.l */
    wr16(m, 0x0041F78Cu, rd16(m, a0 + 0x64u));      /* 0x0A83C0 move.w $64(a0),$41f78c.l */
    wr8(m, 0x0041F824u, rd8(m, a0 + 0x66u));        /* 0x0A83C8 move.b $66(a0),$41f824.l */
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x67u));        /* 0x0A83D0 move.b $67(a0),$41f82e.l */
    wr16(m, 0x0041F7AEu, rd16(m, a0 + 0x68u));      /* 0x0A83D8 move.w $68(a0),$41f7ae.l */
    wr16(m, 0x0041F7B0u, rd16(m, a0 + 0x6Au));      /* 0x0A83E0 move.w $6a(a0),$41f7b0.l */
    wr8(m, 0x0041F82Au, rd8(m, a0 + 0x6Cu));        /* 0x0A83E8 move.b $6c(a0),$41f82a.l */
    wr8(m, 0x0041F82Bu, rd8(m, a0 + 0x6Du));        /* 0x0A83F0 move.b $6d(a0),$41f82b.l */
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x6Eu));        /* 0x0A83F8 move.b $6e(a0),$41f855.l */
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x6Fu));        /* 0x0A8400 move.b $6f(a0),$41f849.l */
    wr32(m, 0x0041F694u, rd32(m, a0 + 0x70u));      /* 0x0A8408 move.l $70(a0),$41f694.l */
    wr8(m, 0x0041F857u, rd8(m, a0 + 0x74u));        /* 0x0A8410 move.b $74(a0),$41f857.l */
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x75u));        /* 0x0A8418 move.b $75(a0),$41f855.l */
    wr8(m, 0x0041F856u, rd8(m, a0 + 0x76u));        /* 0x0A8420 move.b $76(a0),$41f856.l */
    r->a[7] += 4u;                                  /* 0x0A8428 rts */
    return 0;
}
