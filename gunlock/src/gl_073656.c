/* ROM 0x073656: clamp the pair of 16-bit velocities at A4+0x18 into A4+0x90
 * (+/-0x400, negative side doubled) and rebuild the 10 trailing "quad"
 * records at A4+0xA0..0x190 by adding the object position at A4+0x8..0xC to
 * each record's stored offset; the last three records also fold in half of
 * the clamped velocity (A4+0x90/0x94). */
#include "gl_auto.h"

int Gl_073656(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0, d1, d2, d3, d4, d5;

    /* 0x073656 movem.w $18(a4),d0-d1 (movem.w sign-extends) */
    d0 = (int32_t)(int16_t)rd16(m, a4 + 0x0018u);
    d1 = (int32_t)(int16_t)rd16(m, a4 + 0x001Au);

    /* 0x07365C..0x073676: clamp d0 */
    if (d0 < 0x80) {                    /* 0x073662 blt */
        if (d0 > -0x80) {               /* 0x07367E bgt */
            d0 = 0;                     /* 0x073692 clr.l d0 */
        } else {
            d0 = -d0;                   /* 0x073680 neg.l d0 */
            if (d0 >= 0x400)            /* 0x073688 blt */
                d0 = 0x400;             /* 0x07368A */
        }
    } else {
        d0 = -d0;                       /* 0x073664 neg.l d0 */
        d0 = d0 + d0;                   /* 0x073666 add.l d0,d0 */
        if (d0 <= -0x400)               /* 0x07366E bgt */
            d0 = -0x400;                /* 0x073670 move.l #$fffffc00 */
    }

    /* 0x073694..0x0736CE: clamp d1 (both branches double) */
    if (d1 < 0x80) {                    /* 0x07369A blt */
        if (d1 > -0x80) {               /* 0x0736B6 bgt */
            d1 = 0;                     /* 0x0736CC clr.l d1 */
        } else {
            d1 = -d1;                   /* 0x0736B8 neg.l d1 */
            d1 = d1 + d1;               /* 0x0736BA add.l d1,d1 */
            if (d1 >= 0x400)            /* 0x0736C2 blt */
                d1 = 0x400;             /* 0x0736C4 */
        }
    } else {
        d1 = -d1;                       /* 0x07369C neg.l d1 */
        d1 = d1 + d1;                   /* 0x07369E add.l d1,d1 */
        if (d1 <= -0x400)               /* 0x0736A6 bgt */
            d1 = -0x400;                /* 0x0736A8 move.l #$fffffc00 */
    }

    wr32(m, a4 + 0x0090u, (uint32_t)d0);   /* 0x0736CE movem.l d0-d1,$90(a4) */
    wr32(m, a4 + 0x0094u, (uint32_t)d1);

    d0 = (int32_t)rd32(m, a4 + 0x0008u);   /* 0x0736D4 movem.l $8(a4),d0-d1 */
    d1 = (int32_t)rd32(m, a4 + 0x000Cu);
    d4 = (int32_t)rd32(m, a4 + 0x0010u);   /* 0x0736DA move.l $10(a4),d4 */

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x00ACu); /* 0x0736DE movem.w $ac(a4),d2-d3 */
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x00AEu);
    d2 += d0;                              /* 0x0736E8 */
    d3 += d1;                              /* 0x0736EA */
    wr32(m, a4 + 0x00A0u, (uint32_t)d2);   /* 0x0736EC movem.l d2-d4,$a0(a4) */
    wr32(m, a4 + 0x00A4u, (uint32_t)d3);
    wr32(m, a4 + 0x00A8u, (uint32_t)d4);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x00CCu); /* 0x0736F2 */
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x00CEu);
    d2 += d0;
    d3 += d1;
    wr32(m, a4 + 0x00C0u, (uint32_t)d2);   /* 0x073700 movem.l d2-d4,$c0(a4) */
    wr32(m, a4 + 0x00C4u, (uint32_t)d3);
    wr32(m, a4 + 0x00C8u, (uint32_t)d4);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x00ECu); /* 0x073706 */
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x00EEu);
    d2 += d0;
    d3 += d1;
    wr32(m, a4 + 0x00E0u, (uint32_t)d2);   /* 0x073714 movem.l d2-d4,$e0(a4) */
    wr32(m, a4 + 0x00E4u, (uint32_t)d3);
    wr32(m, a4 + 0x00E8u, (uint32_t)d4);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x010Cu); /* 0x07371A */
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x010Eu);
    d2 += d0;
    d3 += d1;
    wr32(m, a4 + 0x0100u, (uint32_t)d2);   /* 0x073728 movem.l d2-d4,$100(a4) */
    wr32(m, a4 + 0x0104u, (uint32_t)d3);
    wr32(m, a4 + 0x0108u, (uint32_t)d4);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x012Cu); /* 0x07372E */
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x012Eu);
    d2 += d0;
    d3 += d1;
    wr32(m, a4 + 0x0120u, (uint32_t)d2);   /* 0x07373C movem.l d2-d4,$120(a4) */
    wr32(m, a4 + 0x0124u, (uint32_t)d3);
    wr32(m, a4 + 0x0128u, (uint32_t)d4);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0148u); /* 0x073742 */
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x014Au);
    d2 += d0;
    d3 += d1;
    wr32(m, a4 + 0x0140u, (uint32_t)d2);   /* 0x073750 movem.l d2-d3,$140(a4) */
    wr32(m, a4 + 0x0144u, (uint32_t)d3);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0158u); /* 0x073756 */
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x015Au);
    d2 += d0;
    d3 += d1;
    wr32(m, a4 + 0x0150u, (uint32_t)d2);   /* 0x073764 movem.l d2-d3,$150(a4) */
    wr32(m, a4 + 0x0154u, (uint32_t)d3);

    /* 0x07376A: record at 0x178 plus half of the clamped velocity */
    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0178u);
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x017Au);
    d2 += d0;
    d3 += d1;
    d4 = (int32_t)rd32(m, a4 + 0x0090u);   /* 0x073778 movem.l $90(a4),d4-d5 */
    d5 = (int32_t)rd32(m, a4 + 0x0094u);
    d4 = d4 >> 1;                          /* 0x07377E asr.l #1,d4 */
    d5 = d5 >> 1;                          /* 0x073780 asr.l #1,d5 */
    d2 += d4;                              /* 0x073782 */
    d3 += d5;                              /* 0x073784 */
    wr32(m, a4 + 0x0170u, (uint32_t)d2);   /* 0x073786 movem.l d2-d3,$170(a4) */
    wr32(m, a4 + 0x0174u, (uint32_t)d3);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0188u); /* 0x07378C */
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x018Au);
    d2 += (int32_t)rd32(m, a4 + 0x0090u);  /* 0x073796 */
    d3 += (int32_t)rd32(m, a4 + 0x0094u);  /* 0x07379A */
    d2 += d0;
    d3 += d1;
    wr32(m, a4 + 0x0180u, (uint32_t)d2);   /* 0x0737A2 movem.l d2-d3,$180(a4) */
    wr32(m, a4 + 0x0184u, (uint32_t)d3);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0198u); /* 0x0737A8 */
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x019Au);
    d2 += (int32_t)rd32(m, a4 + 0x0090u);  /* 0x0737B2 */
    d3 += (int32_t)rd32(m, a4 + 0x0094u);  /* 0x0737B6 */
    d2 += d0;
    d3 += d1;
    wr32(m, a4 + 0x0190u, (uint32_t)d2);   /* 0x0737BE movem.l d2-d3,$190(a4) */
    wr32(m, a4 + 0x0194u, (uint32_t)d3);

    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = (uint32_t)d2;
    r->d[3] = (uint32_t)d3;
    r->d[4] = (uint32_t)d4;
    r->d[5] = (uint32_t)d5;
    r->a[7] = r->a[7] + 4u;                /* 0x0737C4 rts */
    return 0;
}
