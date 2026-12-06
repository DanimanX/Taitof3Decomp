/* ROM 0x0ADE28: step the 12-bit scroll/palette counter A5+0x6B9C by 0x10
 * (wrapping past 0x5FF) and hand the palette block at 0x441B84 to the
 * Line-A 0xA037 palette call, then run 0x0431AE on A4.
 * Fixed (stack check): model Line-A 0xA037 -> 0x0EA2BC -> 0x0EDF96 -> 0x0EDFBE -> 0x0EE066 frame. */
#include "bb_auto.h"

/* ROM 0x0EDFBE: convert 32-bit HSV-like colour in d4 into palette word/long in d0. */
static uint32_t h_0EDFBE(const f3mem_t *m, f3regs_t *r, uint32_t d4)
{
    uint16_t d0 = 0u, d1 = 0u, d2 = 0u;
    uint16_t d7 = (uint16_t)((d4 >> 16) & 0x0FFFu);    /* 0x0EDFBE-0x0EDFC4 */
    uint16_t d5 = (uint16_t)((d4 >> 8) & 0x00FFu);     /* 0x0EDFEE */
    uint16_t d6 = (uint16_t)(0x0100u - d5);            /* 0x0EDFEA-0x0EDFF2 */
    uint16_t d3;
    uint32_t ret_pc, d7_l, d0_l, d2_l;

    if ((int16_t)d7 < 0x100) d0 = 0x100u;              /* 0x0EDFC8-0x0EDFDA */
    else if ((int16_t)d7 < 0x300) d1 = 0x100u;         /* 0x0EDFCE-0x0EDFE0 */
    else if ((int16_t)d7 < 0x500) d2 = 0x100u;         /* 0x0EDFD4-0x0EDFE6 */
    else d0 = 0x100u;

    if ((int16_t)d7 < 0x200) d2 = d6;                  /* 0x0EDFF4-0x0EE004 */
    else if ((int16_t)d7 < 0x400) d0 = d6;             /* 0x0EDFFA-0x0EE008 */
    else d1 = d6;                                      /* 0x0EE000 */

    if ((int16_t)d7 < 0x100) {                         /* 0x0EE00A */
        ret_pc = 0x000EE036u;
    } else if ((int16_t)d7 < 0x200) {                  /* 0x0EE010 */
        d7 = (uint16_t)(0x200u - d7);
        ret_pc = 0x000EE042u;
    } else if ((int16_t)d7 < 0x300) {                  /* 0x0EE016 */
        d7 = (uint16_t)(d7 - 0x200u);
        ret_pc = 0x000EE04Cu;
    } else if ((int16_t)d7 < 0x400) {                  /* 0x0EE01C */
        d7 = (uint16_t)(0x400u - d7);
        ret_pc = 0x000EE058u;
    } else if ((int16_t)d7 < 0x500) {                  /* 0x0EE022 */
        d7 = (uint16_t)(d7 - 0x400u);
        ret_pc = 0x000EE062u;
    } else {
        d7 = (uint16_t)(0x600u - d7);
        ret_pc = 0x000EE030u;
    }

    push_long(m, r, ret_pc);                           /* bsr.b 0x0EE066 */
    d3 = d5;                                           /* 0x0EE068 bfextu d4{16:8},d3 */
    d7_l = (uint32_t)((int32_t)(int16_t)d7 * (int32_t)(int16_t)d3); /* 0x0EE066-0x0EE06C */
    d7 = (uint16_t)((d7_l >> 8) + d6);                 /* 0x0EE06E-0x0EE070 */
    r->a[7] += 4u;                                     /* 0x0EE072 rts */

    switch (ret_pc) {
    case 0x000EE036u: case 0x000EE058u: d1 = d7; break;
    case 0x000EE042u: case 0x000EE062u: d0 = d7; break;
    default: d2 = d7; break;
    }

    d3 = (uint16_t)(d4 & 0xFFu);                       /* 0x0EE074-0x0EE078 */
    d0_l = (uint32_t)((int32_t)(int16_t)d3 * (int32_t)(int16_t)d0) << 8; /* 0x0EE07C-0x0EE07E */
    d1 = (uint16_t)(((uint32_t)((int32_t)(int16_t)d3 * (int32_t)(int16_t)d1)) & 0xFF00u); /* 0x0EE080, 0x0EE086 */
    d2_l = ((uint32_t)((int32_t)(int16_t)d3 * (int32_t)(int16_t)d2)) >> 8; /* 0x0EE082-0x0EE084 */
    d0_l = (d0_l & 0xFFFF0000u) | d1;                  /* 0x0EE08A */
    d0_l = (d0_l & 0xFFFFFF00u) | (d2_l & 0xFFu);      /* 0x0EE08C */
    return d0_l;
}

/* ROM 0x0EDF96: Line-A 0xA037 handler: convert count words at A6+0xC from (A6+0x12) into (A6+0xE). */
static void h_0EDF96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t count = rd16(m, a6 + 0x0Cu);              /* 0x0EDF9A */

    push_movem(m, r, 0x02FEu);                         /* 0x0EDF96 movem.l d1-d7/a1,-(a7) */
    if (count != 0u) {                                 /* 0x0EDF9E */
        uint16_t d7 = (uint16_t)(count - 1u);          /* 0x0EDFA0 */
        uint32_t a0 = rd32(m, a6 + 0x12u);             /* 0x0EDFA2 */
        uint32_t a1 = rd32(m, a6 + 0x0Eu);             /* 0x0EDFA6 */
        for (;;) {
            uint32_t d4;
            push_word(m, r, d7);                       /* 0x0EDFAA */
            d4 = rd32(m, a0);                          /* 0x0EDFAC */
            a0 += 4u;
            push_long(m, r, 0x000EDFB0u);              /* 0x0EDFAE bsr.b 0x0EDFBE */
            uint32_t col = h_0EDFBE(m, r, d4);
            r->a[7] += 4u;                             /* 0x0EE08E rts */
            wr32(m, a1, col);                          /* 0x0EDFB0 */
            a1 += 4u;
            d7 = rd16(m, r->a[7]);                     /* 0x0EDFB2 */
            r->a[7] += 2u;
            if (d7-- == 0u)                            /* 0x0EDFB4 dbra */
                break;
        }
    }
    r->a[7] += 32u;                                    /* 0x0EDFB8 movem.l (a7)+,d1-d7/a1 */
    r->a[7] += 4u;                                     /* 0x0EDFBC rts */
}

int Bb_0ADE28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t v = (uint16_t)(rd16(m, a5 + 0x6B9Cu) + 0x10u); /* 0x0ADE28 addi.w #$10,$6b9c(a5) */
    uint32_t y, frame;

    wr16(m, a5 + 0x6B9Cu, v);                    /* 0x0ADE28 */
    if ((int16_t)v > 0x5FF)                      /* 0x0ADE2E cmpi.w #$5ff ; 0x0ADE34 ble.b */
        v = (uint16_t)(v - 0x5FFu);              /* 0x0ADE36 subi.w #$5ff,$6b9c(a5) */
    wr16(m, a5 + 0x6B9Cu, v);

    /* 0x0ADE3C..0x0ADE50: Line-A 0xA037 -> 0x0EA2BC -> 0x0EDF96 */
    push_long(m, r, a5 + 0x6B9Cu);               /* 0x0ADE3C pea $6b9c(a5) */
    push_long(m, r, 0x00441B84u);                /* 0x0ADE40 move.l #$441b84,-(a7) */
    push_word(m, r, 1u);                         /* 0x0ADE46 move.w #$1,-(a7) */
    y = r->a[7];
    {
        uint16_t trap_sr = (uint16_t)(r->sr & ~0x000Fu); /* CCR from move.w #1,-(a7) */
        r->a[7] -= 8u;                           /* 0x0ADE4A dc.w $a037 */
        wr16(m, r->a[7] + 0u, trap_sr);
        wr32(m, r->a[7] + 2u, 0x000ADE4Eu);
        wr16(m, r->a[7] + 6u, 0x0028u);
    }
    push_long(m, r, r->a[6]);                    /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                               /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = 0x000ADE4Eu;                       /* 0x0EA2C4-0x0EA2CC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0037u; /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);               /* 0x0EA2D4 jsr 0x0EDF96 */
    h_0EDF96(m, r);
    r->d[0] = rd32(m, frame - 8u);               /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                    /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y + 10u;                           /* 0x0ADE4E adda.w #$a,a7 */

    push_long(m, r, a4);                         /* 0x0ADE52 pea.l (a4) */
    push_long(m, r, 0x000ADE5Au);                /* 0x0ADE54 jsr $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0ADE5A lea $4(a7),a7 */
    r->a[7] += 4u;                               /* 0x0ADE5E rts */
    return 0;
}
