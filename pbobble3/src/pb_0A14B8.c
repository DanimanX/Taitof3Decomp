/* ROM 0x0A14B8: run one frame of main 1P/2P puzzle gameplay update, physics, score, HUD and rendering. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance RNG seed at A5-0x250A (seed = seed * 7 + 5) and return swapped seed in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a5 - 0x250Au) * 7u + 5u;             /* 0x000F1E..0x000F2A */
    wr32(m, a5 - 0x250Au, d0);                                 /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 >> 16) | (d0 << 16);                         /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                             /* 0x000F32 rts */
    return 0;
}

/* ROM 0x0AE092: look up sprite pointer A1 for entry D2.w, frame D3.w from table 0x0C80DC. */
static int sub_0AE092(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)(int16_t)d2 * 4u); /* 0x0AE092..0x0AE098 */
    uint16_t hdr = rd16(m, a1);                                /* 0x0AE09C move.w (a1), d2 */
    if (hdr == 0xFFFFu) {                                      /* 0x0AE09E..0x0AE0A2 */
        d2 = (uint16_t)((uint16_t)(rd8(m, r->a[0] + 2u) - 1u) + 0x0108u); /* 0x0AE0A4..0x0AE0DA */
    } else {
        d2 = hdr;
    }
    a1 += 4u;                                                  /* 0x0AE0B2 adda.l #$4, a1 */
    a1 = rd32(m, a1 + (uint32_t)(int16_t)d3 * 4u);             /* 0x0AE0B8 movea.l (a1, d3.w*4), a1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[1] = a1;
    r->a[7] += 4u;                                             /* 0x0AE0BC rts */
    return 0;
}

/* ROM 0x0AE0BE: look up sprite pointer A1 for entry D2.w, frame 0 from table 0x0C80DC. */
static int sub_0AE0BE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = (uint16_t)r->d[2];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)(int16_t)d2 * 4u); /* 0x0AE0BE..0x0AE0C4 */
    uint16_t hdr = rd16(m, a1);                                /* 0x0AE0C8 move.w (a1), d2 */
    if (hdr == 0xFFFFu) {                                      /* 0x0AE0CA..0x0AE0CE */
        d2 = (uint16_t)((uint16_t)(rd8(m, r->a[0] + 2u) - 1u) + 0x0108u); /* 0x0AE0D0..0x0AE0DA */
    } else {
        d2 = hdr;
    }
    a1 += 4u;                                                  /* 0x0AE0DE adda.l #$4, a1 */
    a1 = rd32(m, a1);                                          /* 0x0AE0E4 movea.l (a1), a1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[1] = a1;
    r->a[7] += 4u;                                             /* 0x0AE0E6 rts */
    return 0;
}

/* ROM 0x0AE0E8: advance animation on object A0 for sequence D2.w in table 0x0C80DC, returning sprite A1 and palette D2.w. */
static int sub_0AE0E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 8u;
    uint32_t a0 = r->a[0];
    uint16_t d2 = (uint16_t)r->d[2];
    uint32_t a1;
    uint16_t hdr;
    uint8_t nframes, delay;

    r->a[7] = save_sp;                                         /* 0x0AE0E8 movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    wr8(m, a0, (uint8_t)(rd8(m, a0) & 0xFBu));                 /* 0x0AE0EC bclr.b #$2, (a0) */
    a1 = rd32(m, 0x000C80DCu + (uint32_t)(int16_t)d2 * 4u);    /* 0x0AE0F0..0x0AE0F6 */
    hdr = rd16(m, a1);                                         /* 0x0AE0FA move.w (a1)+, d2 */
    a1 += 2u;
    if (hdr == 0xFFFFu) {
        d2 = (uint16_t)((uint16_t)(rd8(m, a0 + 2u) - 1u) + 0x0108u);
    } else {
        d2 = hdr;
    }
    nframes = rd8(m, a1);                                      /* 0x0AE110 move.b (a1)+, d0 */
    a1 += 1u;
    if (nframes == 0u) {
        d2 = 0xFFFFu;                                          /* 0x0AE152 move.w #$ffff, d2 */
    } else {
        delay = rd8(m, a1);                                    /* 0x0AE114 move.b (a1)+, d1 */
        a1 += 1u;
        if (delay == 0u || rd8(m, a0 + 7u) >= delay) {         /* 0x0AE116..0x0AE11E */
            wr8(m, a0 + 7u, 0u);                               /* 0x0AE128 clr.b $7(a0) */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));  /* 0x0AE12C addi.b #$1, $6(a0) */
        } else {
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));  /* 0x0AE120 addi.b #$1, $7(a0) */
        }
        if (rd8(m, a0 + 6u) >= nframes) {                      /* 0x0AE132..0x0AE138 */
            wr8(m, a0 + 7u, 0u);                               /* 0x0AE13A clr.b $7(a0) */
            wr8(m, a0 + 6u, 0u);                               /* 0x0AE13E clr.b $6(a0) */
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));         /* 0x0AE142 bset.b #$2, (a0) */
        }
        a1 = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u);     /* 0x0AE146..0x0AE14C */
    }

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[1] = a1;
    r->d[0] = rd32(m, save_sp + 0u);                           /* 0x0AE156 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[7] = save_sp + 12u;                                   /* 0x0AE15A rts */
    return 0;
}

/* ROM 0x0AE008: push sprite A1 at (D0.w + $41F784, D1.w + $41F786), attr D2.w, prio D3.w to Pb_002A70. */
static int sub_0AE008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 16u;
    uint16_t d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u)); /* 0x0AE00C */
    uint16_t d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u)); /* 0x0AE012 */
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = (uint16_t)r->d[3];

    r->a[7] = save_sp;                                         /* 0x0AE008 movem.l d0-d3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    push_word(m, r, d3);
    push_word(m, r, d2);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);                              /* 0x0AE026 jsr $2a70.l */
    Pb_002A70(m, r);
    r->a[7] += 14u;

    r->d[0] = rd32(m, save_sp + 0u);                           /* 0x0AE030 movem.l (a7)+, d0-d3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[7] = save_sp + 20u;                                   /* 0x0AE034 rts */
    return 0;
}

/* ROM 0x0ADFE2: draw sprite A1 with D3.b = 0 via 0AE008. */
static int sub_0ADFE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_d3 = r->a[7] - 4u;
    r->a[7] = save_d3;                                         /* 0x0ADFE2 movem.l d3, -(a7) */
    wr32(m, save_d3, r->d[3]);
    r->d[3] &= 0xFFFFFF00u;                                    /* 0x0ADFE6 clr.b d3 */
    push_long(m, r, 0x000ADFEAu);                              /* 0x0ADFE8 bsr.b $ae008 */
    sub_0AE008(m, r);
    r->d[3] = rd32(m, save_d3);                                /* 0x0ADFEA movem.l (a7)+, d3 */
    r->a[7] = save_d3 + 8u;                                    /* 0x0ADFEE rts */
    return 0;
}

/* 0x0ADFF4 (no capture reaches it yet, not counted): draw flipped sprite A1 with D3.b = 1 via 0AE008. */
static int sub_0ADFF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_d3 = r->a[7] - 4u;
    r->a[7] = save_d3;                                         /* 0x0ADFF4 movem.l d3, -(a7) */
    wr32(m, save_d3, r->d[3]);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | 1u;                    /* 0x0ADFF8 move.b #$1, d3 */
    push_long(m, r, 0x000ADFFEu);                              /* 0x0ADFFC bsr.b $ae008 */
    sub_0AE008(m, r);
    r->d[3] = rd32(m, save_d3);                                /* 0x0ADFFE movem.l (a7)+, d3 */
    r->a[7] = save_d3 + 8u;                                    /* 0x0AE002 rts */
    return 0;
}

/* ROM 0x0AE004: adjust sprite position (0ADF38) and draw flipped sprite A1 via 0AE008. */
static int sub_0AE004(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000AE008u);                              /* 0x0AE004 bsr.w $adf38 */
    if (rd16(m, 0x0041F76Eu) == 2u) {
        return -1;                                             /* 0x0ADF42 (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;
    /* 0x0AE008 fallthrough */
    return sub_0AE008(m, r);
}

/* ROM 0x0A81DC: load current player state (1P or 2P) from object A0 into global RAM. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    if (rd8(m, 0x0041F85Eu) == 1u) {                           /* 0x0A81DC..0x0A81E4 */
        a0 = 0x00413410u;                                      /* 0x0A81E8 */
        r->a[0] = a0;
        r->a[3] = 0x00415B90u;
        r->a[4] = 0x00413610u;
        wr8(m, 0x0041F831u, rd8(m, 0x00407954u));
        wr8(m, 0x0041F832u, rd8(m, 0x00407955u));
        if (rd8(m, 0x0040AFE4u) != 0u) {
            wr8(m, 0x0041F831u, rd8(m, 0x0040AFE1u));
            wr8(m, 0x0041F832u, rd8(m, 0x0040AFE2u));
        }
        wr8(m, 0x0041F838u, rd8(m, 0x0041F836u));
        wr8(m, 0x0041F83Bu, rd8(m, 0x0041F839u));
        wr8(m, 0x0041F83Eu, rd8(m, 0x0041F83Cu));
        wr8(m, 0x0041F841u, rd8(m, 0x0041F83Fu));
        wr8(m, 0x0041F844u, rd8(m, 0x0041F842u));
        wr8(m, 0x0041F847u, rd8(m, 0x0041F845u));
        wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & 0x7Fu));
        wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x01u));
    } else {                                                   /* 0x0A829E (no capture reaches it yet, not counted) */
        a0 = 0x00413510u;
        r->a[0] = a0;
        r->a[3] = 0x004193D0u;
        r->a[4] = 0x004148D0u;
        wr8(m, 0x0041F831u, rd8(m, 0x00407958u));
        wr8(m, 0x0041F832u, rd8(m, 0x00407959u));
        if (rd8(m, 0x0040AFE4u) != 0u) {
            wr8(m, 0x0041F831u, rd8(m, 0x0040AFE1u));
            wr8(m, 0x0041F832u, rd8(m, 0x0040AFE2u));
        }
        if (rd16(m, 0x0041F76Cu) == 3u && rd8(m, 0x0041F85Eu) == 2u) {
            wr8(m, 0x0041F831u, 0u);
            wr8(m, 0x0041F832u, 0u);
        }
        wr8(m, 0x0041F838u, rd8(m, 0x0041F837u));
        wr8(m, 0x0041F83Bu, rd8(m, 0x0041F83Au));
        wr8(m, 0x0041F83Eu, rd8(m, 0x0041F83Du));
        wr8(m, 0x0041F841u, rd8(m, 0x0041F840u));
        wr8(m, 0x0041F844u, rd8(m, 0x0041F843u));
        wr8(m, 0x0041F847u, rd8(m, 0x0041F846u));
        wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) | 0x80u));
        wr8(m, 0x0041F83Bu, (uint8_t)(rd8(m, 0x0041F83Bu) | 0x01u));
    }

    wr16(m, 0x0041F784u, rd16(m, a0 + 0x30u));                /* 0x0A8350..0x0A8420 */
    wr16(m, 0x0041F7B2u, rd16(m, a0 + 0x32u));
    wr16(m, 0x0041F7B8u, rd16(m, a0 + 0x34u));
    wr16(m, 0x0041F7BAu, rd16(m, a0 + 0x36u));
    wr16(m, 0x0041F7B6u, rd16(m, a0 + 0x38u));
    wr32(m, 0x0041F768u, rd32(m, a0 + 0xE0u));
    wr32(m, 0x0041F684u, rd32(m, a0 + 0x40u));
    wr32(m, 0x0041F68Cu, rd32(m, a0 + 0x44u));
    wr32(m, 0x0041F690u, rd32(m, a0 + 0x48u));
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x4Cu));
    wr8(m, 0x0041F82Fu, rd8(m, a0 + 0x4Du));
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x4Eu));
    wr8(m, 0x0041F84Au, rd8(m, a0 + 0x4Fu));
    wr32(m, 0x0041F680u, rd32(m, a0 + 0x60u));
    wr16(m, 0x0041F78Cu, rd16(m, a0 + 0x64u));
    wr8(m, 0x0041F824u, rd8(m, a0 + 0x66u));
    wr8(m, 0x0041F82Eu, rd8(m, a0 + 0x67u));
    wr16(m, 0x0041F7AEu, rd16(m, a0 + 0x68u));
    wr16(m, 0x0041F7B0u, rd16(m, a0 + 0x6Au));
    wr8(m, 0x0041F82Au, rd8(m, a0 + 0x6Cu));
    wr8(m, 0x0041F82Bu, rd8(m, a0 + 0x6Du));
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x6Eu));
    wr8(m, 0x0041F849u, rd8(m, a0 + 0x6Fu));
    wr32(m, 0x0041F694u, rd32(m, a0 + 0x70u));
    wr8(m, 0x0041F857u, rd8(m, a0 + 0x74u));
    wr8(m, 0x0041F855u, rd8(m, a0 + 0x75u));
    wr8(m, 0x0041F856u, rd8(m, a0 + 0x76u));
    r->a[7] += 4u;                                             /* 0x0A8428 rts */
    return 0;
}

/* ROM 0x0A842A: save global RAM state back into player object A0. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    if (rd8(m, 0x0041F85Eu) == 1u) {                           /* 0x0A842A..0x0A8432 */
        wr8(m, 0x0041F836u, rd8(m, 0x0041F838u));
        wr8(m, 0x0041F839u, rd8(m, 0x0041F83Bu));
        wr8(m, 0x0041F83Cu, rd8(m, 0x0041F83Eu));
        wr8(m, 0x0041F83Fu, rd8(m, 0x0041F841u));
        wr8(m, 0x0041F842u, rd8(m, 0x0041F844u));
        wr8(m, 0x0041F845u, rd8(m, 0x0041F847u));
    } else {                                                   /* 0x0A8474 (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F837u, rd8(m, 0x0041F838u));
        wr8(m, 0x0041F83Au, rd8(m, 0x0041F83Bu));
        wr8(m, 0x0041F83Du, rd8(m, 0x0041F83Eu));
        wr8(m, 0x0041F840u, rd8(m, 0x0041F841u));
        wr8(m, 0x0041F843u, rd8(m, 0x0041F844u));
        wr8(m, 0x0041F846u, rd8(m, 0x0041F847u));
    }

    wr16(m, a0 + 0x32u, rd16(m, 0x0041F7B2u));                 /* 0x0A84B0..0x0A8578 */
    wr16(m, a0 + 0x34u, rd16(m, 0x0041F7B8u));
    wr16(m, a0 + 0x36u, rd16(m, 0x0041F7BAu));
    wr16(m, a0 + 0x38u, rd16(m, 0x0041F7B6u));
    wr32(m, a0 + 0xE0u, rd32(m, 0x0041F768u));
    wr32(m, a0 + 0x40u, rd32(m, 0x0041F684u));
    wr32(m, a0 + 0x44u, rd32(m, 0x0041F68Cu));
    wr32(m, a0 + 0x48u, rd32(m, 0x0041F690u));
    wr8(m, a0 + 0x4Cu, rd8(m, 0x0041F82Eu));
    wr8(m, a0 + 0x4Du, rd8(m, 0x0041F82Fu));
    wr8(m, a0 + 0x4Eu, rd8(m, 0x0041F849u));
    wr8(m, a0 + 0x4Fu, rd8(m, 0x0041F84Au));
    wr32(m, a0 + 0x60u, rd32(m, 0x0041F680u));
    wr16(m, a0 + 0x64u, rd16(m, 0x0041F78Cu));
    wr8(m, a0 + 0x66u, rd8(m, 0x0041F824u));
    wr8(m, a0 + 0x67u, rd8(m, 0x0041F82Eu));
    wr16(m, a0 + 0x68u, rd16(m, 0x0041F7AEu));
    wr16(m, a0 + 0x6Au, rd16(m, 0x0041F7B0u));
    wr8(m, a0 + 0x6Cu, rd8(m, 0x0041F82Au));
    wr8(m, a0 + 0x6Du, rd8(m, 0x0041F82Bu));
    wr8(m, a0 + 0x6Eu, rd8(m, 0x0041F855u));
    wr8(m, a0 + 0x6Fu, rd8(m, 0x0041F849u));
    wr32(m, a0 + 0x70u, rd32(m, 0x0041F694u));
    wr8(m, a0 + 0x74u, rd8(m, 0x0041F857u));
    wr8(m, a0 + 0x75u, rd8(m, 0x0041F855u));
    wr8(m, a0 + 0x76u, rd8(m, 0x0041F856u));
    r->a[7] += 4u;                                             /* 0x0A8580 rts */
    return 0;
}

/* partial 0x0AFEA6: compact active bubble/drop lists, run grid/shooter physics when active, and play queued SFX. */
static int sub_0AFEA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    uint32_t a0;

    wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & 0xFEu)); /* 0x0AFEA6 bclr.b #$0, $41f83e.l */

    /* 0x0AFEAE jsr $b22f0.l */
    push_long(m, r, 0x000AFEB4u);
    {
        uint32_t save2f0 = r->a[7] - 12u;
        uint32_t a3 = r->a[3];
        uint32_t a1 = a3;
        uint32_t a2 = a3;
        uint16_t d0 = rd16(m, 0x0041F7B2u);
        r->a[7] = save2f0;
        wr32(m, save2f0 + 0u, r->d[0]);
        wr32(m, save2f0 + 4u, r->a[1]);
        wr32(m, save2f0 + 8u, r->a[2]);
        if (d0 != 0u) {
            a2 += (uint32_t)(int32_t)(int16_t)(d0 << 4);
            d0 = 0u;
            for (;;) {
                if ((rd8(m, a1) & 0x80u) == 0u) {
                    for (;;) {
                        if ((rd8(m, a2) & 0x80u) != 0u) {
                            wr32(m, a1 + 0u, rd32(m, a2 + 0u));
                            wr32(m, a1 + 4u, rd32(m, a2 + 4u));
                            wr32(m, a1 + 8u, rd32(m, a2 + 8u));
                            wr32(m, a1 + 12u, rd32(m, a2 + 12u));
                            wr32(m, a2 + 0u, 0u);
                            wr32(m, a2 + 4u, 0u);
                            wr32(m, a2 + 8u, 0u);
                            wr32(m, a2 + 12u, 0u);
                            break;
                        }
                        a2 -= 0x10u;
                        if (a2 <= a1) {
                            goto done_2f0;
                        }
                    }
                }
                d0++;
                a1 += 0x10u;
                if (a1 >= a2) {
                    break;
                }
            }
        }
done_2f0:
        wr16(m, 0x0041F7B2u, d0);
        wr32(m, 0x0041F768u, a1);
        r->d[0] = rd32(m, save2f0 + 0u);
        r->a[1] = rd32(m, save2f0 + 4u);
        r->a[2] = rd32(m, save2f0 + 8u);
        r->a[7] = save2f0 + 16u;
    }

    push_long(m, r, 0x000AFEBAu);                              /* 0x0AFEB4 jsr $8cba6.l */
    Pb_08CBA6(m, r);
    push_long(m, r, 0x000AFEC0u);                              /* 0x0AFEBA jsr $8d01a.l */
    Pb_08D01A(m, r);
    wr8(m, 0x0041F867u, 0u);                                   /* 0x0AFEC0 clr.b $41f867.l */

    save_sp = r->a[7] - 20u;                                   /* 0x0AFEC6 movem.l a0-a4, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);
    a0 = r->a[0];

    /* 0x0AFECA bsr.w $b12cc */
    push_long(m, r, 0x000AFECEu);
    {
        uint32_t save2cc = r->a[7] - 8u;
        uint16_t d0 = rd16(m, 0x0041F788u);
        uint32_t a1 = r->a[4] + (uint32_t)(int32_t)(int16_t)(d0 << 4);
        r->a[7] = save2cc;
        wr32(m, save2cc + 0u, r->d[0]);
        wr32(m, save2cc + 4u, r->a[1]);
        wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) & 0xFDu));
        wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) & 0xDFu));
        wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) & 0xF7u));
        wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) & 0xFBu));
        for (;;) {
            if ((rd8(m, a1) & 0x80u) != 0u && rd8(m, a1 + 5u) >= 5u) {
                uint8_t row = rd8(m, a1 + 5u);
                wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x08u));
                if (row >= 7u) {
                    wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x20u));
                    if (row >= 9u) {
                        wr8(m, 0x0041F83Eu, (uint8_t)(rd8(m, 0x0041F83Eu) | 0x02u));
                        if (row >= 0x0Bu) {
                            wr8(m, 0x0041F844u, (uint8_t)(rd8(m, 0x0041F844u) | 0x04u));
                            break;
                        }
                    }
                }
            }
            a1 -= 0x10u;
            d0--;
            if (d0 == 0xFFFFu) {
                break;
            }
        }
        r->d[0] = rd32(m, save2cc + 0u);
        r->a[1] = rd32(m, save2cc + 4u);
        r->a[7] = save2cc + 12u;
    }

    if ((rd8(m, 0x0041F841u) & 0x08u) != 0u || (rd8(m, 0x0041F838u) & 0x40u) != 0u) {
        return -1;                                             /* 0x0AFED6..0x0AFEE2 (no capture reaches it yet, not counted) */
    }
    if ((rd8(m, a0) & 0x80u) != 0u) {
        if ((rd8(m, a0) & 0x40u) != 0u || (rd8(m, a0) & 0x08u) != 0u) {
            return -1;                                         /* 0x0AFEF0..0x0AFEF8 (no capture reaches it yet, not counted) */
        }
    }
    if ((rd8(m, 0x0041F838u) & 0x08u) != 0u) {
        return -1;                                             /* 0x0AFF04 (no capture reaches it yet, not counted) */
    }

    wr8(m, a0 + 0x1Eu, 0u);                                    /* 0x0AFF08 clr.b $1e(a0) */
    if (rd16(m, 0x0041F76Cu) != 1u) {
        return -1;                                             /* 0x0AFF18 (no capture reaches it yet, not counted) */
    }
    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {
        return -1;                                             /* 0x0AFF5E (no capture reaches it yet, not counted) */
    }

    if ((rd8(m, 0x0041F867u) & 0x01u) != 0u) {                 /* 0x0B0098 (no capture reaches it yet, not counted) */
        push_word(m, r, 0x000Cu);
        push_long(m, r, 0x000B00ACu);
        Pb_003C72(m, r);
        r->a[7] += 2u;
    }
    if ((rd8(m, 0x0041F867u) & 0x02u) != 0u) {
        push_word(m, r, 0x000Au);
        push_long(m, r, 0x000B00C4u);
        Pb_003C72(m, r);
        r->a[7] += 2u;
    }
    if ((rd8(m, 0x0041F867u) & 0x04u) != 0u) {
        push_word(m, r, 0x000Du);
        push_long(m, r, 0x000B00DCu);
        Pb_003C72(m, r);
        r->a[7] += 2u;
    }
    wr8(m, 0x0041F867u, 0u);                                   /* 0x0B00E0 clr.b $41f867.l */

    r->a[0] = rd32(m, save_sp + 0u);                           /* 0x0B00E6 movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 24u;                                   /* 0x0B00EA rts */
    return 0;
}

/* partial 0x0B5062: handle player aim input (left/right rotation) or demo/CPU mode. */
static int sub_0B5062(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t mode = rd16(m, 0x0041F76Cu);

    if (rd8(m, 0x0040AFE5u) == 1u) {
        return -1;                                             /* 0x0B50BE (no capture reaches it yet, not counted) */
    }
    /* 0x0B50B8 jmp $b04ca.l */
    if ((mode == 3u || mode == 2u) && rd16(m, 0x0041F772u) == 1u) {
        return -1;                                             /* 0x0B04DE (no capture reaches it yet, not counted) */
    }
    if (rd16(m, 0x0041F772u) == 2u && (rd8(m, 0x0041F838u) & 0x01u) == 0u &&
        (rd8(m, 0x0041F841u) & 0x02u) == 0u && (rd8(m, a0) & 0x08u) != 0u) {
        return -1;                                             /* 0x0B0536 (no capture reaches it yet, not counted) */
    }

    {
        uint8_t inp = rd8(m, 0x0041F831u);
        int dir = 0;                                           /* 1 = left/sub (0B0650), 2 = right/add (0B0666) */
        if ((inp & 0x04u) != 0u) {                             /* 0x0B0556 btst.b #$2, $41f831.l */
            dir = 1;
        } else if ((inp & 0x08u) != 0u) {                      /* 0x0B0562 btst.b #$3, $41f831.l */
            dir = 2;
        } else if ((inp & 0x01u) != 0u && rd8(m, a0 + 0x10u) != 0u) { /* 0x0B056E..0x0B057E */
            if ((int8_t)rd8(m, a0 + 0x10u) < 0) {              /* 0x0B0582..0x0B0588 btst #7 -> bmi (note: btst sets Z, so bmi checks N=0? Wait: check!) */
                dir = 1;
            } else {
                dir = 1;
            }
        }
        /* Wait: at 0B0582 btst.b #$7, $10(a0) ; bmi.w $b0666 ; bra.w $b0650.
         * btst does NOT change N flag! N flag stays from the preceding tst.b $10(a0) at 0B057A! */
        if ((inp & 0x04u) == 0u && (inp & 0x08u) == 0u && (inp & 0x01u) != 0u && rd8(m, a0 + 0x10u) != 0u) {
            dir = ((int8_t)rd8(m, a0 + 0x10u) < 0) ? 2 : 1;
        }
        if (dir != 0) {
            int8_t ang = (int8_t)rd8(m, a0 + 0x10u);
            if (dir == 1) {
                ang = (int8_t)(ang - 1);
                if (ang < -0x3C) {
                    ang = -0x3C;
                }
            } else {
                ang = (int8_t)(ang + 1);
                if (ang > 0x3C) {
                    ang = 0x3C;
                }
            }
            wr8(m, a0 + 0x10u, (uint8_t)ang);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)ang;
            if ((ang & 0x07) == 0) {                           /* 0x0B067E..0x0B0682 */
                uint16_t snd = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 2u : 5u;
                push_word(m, r, snd);
                push_long(m, r, (snd == 2u) ? 0x000B0698u : 0x000B06A8u);
                Pb_003C72(m, r);
                r->a[7] += 2u;
            }
        }
    }

    r->a[7] += 4u;                                             /* 0x0B06AC rts */
    return 0;
}

/* ROM 0x0A9216: randomly trigger wobble animation on one bubble slot in grid A4 (or shooter A0). */
static int sub_0A9216(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 20u;
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint16_t d0;

    r->a[7] = save_sp;                                         /* 0x0A9216 movem.l a0-a4, -(a7) */
    wr32(m, save_sp + 0u, a0);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, a4);

    push_long(m, r, 0x000A9220u);                              /* 0x0A921A jsr $f1e.l */
    sub_000F1E(m, r);
    d0 = (uint16_t)r->d[0];
    if (rd16(m, 0x0041F76Eu) == 1u) {                          /* 0x0A9220..0x0A9248 */
        d0 &= 0x01FFu;
        while (d0 >= 0x0180u) {
            d0 -= 0x0180u;
        }
    } else {
        d0 &= 0x00FFu;
        while (d0 >= 0x0090u) {
            d0 -= 0x0090u;
        }
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    if (d0 == 0u) {                                            /* 0x0A924A..0x0A924C */
        if ((rd8(m, a0) & 0x80u) != 0u && rd8(m, a0 + 2u) != 0u && rd8(m, a0 + 2u) < 9u &&
            (rd8(m, a0 + 1u) & 0x20u) == 0u && (rd8(m, a0 + 1u) & 0x10u) == 0u) {
            wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x18u));
            wr8(m, a0 + 6u, 0u);
            wr8(m, a0 + 7u, 0u);
        }
    } else if (d0 == 1u) {                                     /* 0x0A9250..0x0A9254 */
        if ((rd8(m, a0) & 0x80u) != 0u && rd8(m, a0 + 0x11u) != 0u && rd8(m, a0 + 0x11u) < 9u &&
            (rd8(m, a0 + 0xDFu) & 0x10u) == 0u) {
            wr8(m, a0 + 0xDFu, (uint8_t)(rd8(m, a0 + 0xDFu) | 0x18u));
            wr8(m, a0 + 0x12u, 0u);
            wr8(m, a0 + 0x13u, 0u);
        }
    } else {                                                   /* 0x0A9258..0x0A92B4 */
        uint16_t off = (uint16_t)(d0 << 4);
        uint32_t a1 = a4 + (uint32_t)(int32_t)(int16_t)off;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | off;
        r->a[1] = a1;
        if ((rd8(m, a1) & 0x80u) != 0u && rd8(m, a1 + 2u) != 0u && rd8(m, a1 + 2u) < 9u &&
            (rd8(m, a1 + 1u) & 0x20u) == 0u && (rd8(m, a1 + 1u) & 0x04u) == 0u &&
            (rd8(m, a1 + 1u) & 0x02u) == 0u && (rd8(m, a1 + 1u) & 0x10u) == 0u) {
            wr8(m, a1 + 1u, (uint8_t)(rd8(m, a1 + 1u) | 0x18u));
            wr8(m, a1 + 6u, 0u);
            wr8(m, a1 + 7u, 0u);
        }
    }

    r->a[0] = rd32(m, save_sp + 0u);                           /* 0x0A9320 movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 24u;                                   /* 0x0A9324 rts */
    return 0;
}

/* ROM 0x0ACFDA: draw launcher base, gear/pointer wheel, and player HUD frame. */
static int sub_0ACFDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 20u;
    uint32_t a0 = r->a[0];
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t idx = (mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u);

    r->a[7] = save_sp;                                         /* 0x0ACFDA movem.l a0-a4, -(a7) */
    wr32(m, save_sp + 0u, a0);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    /* 0x0ACFDE bsr.w $acff4 */
    push_long(m, r, 0x000ACFE2u);
    {
        uint16_t d0 = 8u;
        uint16_t d1 = 0x9Du;
        uint16_t d2 = (rd16(m, 0x0041F76Eu) == 1u) ? 0x2Bu : 0x1Bu;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        push_long(m, r, 0x000AD014u); sub_0AE0BE(m, r);
        push_long(m, r, 0x000AD01Au); sub_0ADFE2(m, r);
        r->a[7] += 4u;
    }

    /* 0x0ACFE2 bsr.w $ad01c */
    push_long(m, r, 0x000ACFE6u);
    {
        uint32_t a2 = 0x000AD0BAu + (uint32_t)(int16_t)(idx << 3);
        int8_t d3b = (int8_t)(rd8(m, a0 + 0x10u) + 0x40);
        uint16_t d0, d1, d2;
        while ((uint8_t)d3b >= 9u) {
            d3b = (int8_t)((uint8_t)d3b - 9u);
        }
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(int16_t)d3b;
        r->a[2] = a2;
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
            d2 = rd16(m, a2 + 6u);
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
            push_long(m, r, 0x000AD072u); sub_0AE092(m, r);
            d0 = rd16(m, a2);
            if (rd16(m, 0x0041F76Eu) == 1u) {
                d0 = (uint16_t)(d0 + 0x48u);
            }
            d1 = rd16(m, a2 + 4u);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            push_long(m, r, 0x000AD08Cu); sub_0ADFE2(m, r);
        } else {
            d2 = (uint16_t)(rd16(m, a2 + 6u) + 1u);
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
            push_long(m, r, 0x000AD09Cu); sub_0AE092(m, r);
            d0 = rd16(m, a2 + 2u);
            if (rd16(m, 0x0041F76Eu) == 1u) {
                d0 = (uint16_t)(d0 + 0x48u);
            }
            d1 = rd16(m, a2 + 4u);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            push_long(m, r, 0x000AD0B8u); sub_0ADFF4(m, r);
        }
        r->a[7] += 4u;
    }

    /* 0x0ACFE6 bsr.w $ad1ac */
    push_long(m, r, 0x000ACFEAu);
    {
        uint32_t a2 = 0x000AD232u + (uint32_t)(int16_t)(idx << 1);
        r->a[2] = a2;
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
            uint16_t d0 = 0x5Cu;
            if (rd16(m, 0x0041F76Eu) == 1u) {
                d0 += 0x48u;
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00AEu;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2);
            push_long(m, r, 0x000AD200u); sub_0AE0BE(m, r);
            push_long(m, r, 0x000AD206u); sub_0ADFE2(m, r);
        } else {
            uint16_t d0 = 0x14u;
            if (rd16(m, 0x0041F76Eu) == 1u) {
                d0 += 0x48u;
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00AEu;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a2) + 1u);
            push_long(m, r, 0x000AD22Au); sub_0AE0BE(m, r);
            push_long(m, r, 0x000AD230u); sub_0ADFF4(m, r);
        }
        r->a[7] += 4u;
    }

    /* 0x0ACFEA bsr.w $ad240 */
    push_long(m, r, 0x000ACFEEu);
    {
        uint32_t a2 = 0x000AD2C6u + (uint32_t)(int16_t)(idx << 1);
        r->a[2] = a2;
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
            uint16_t d0 = 0x58u;
            if (rd16(m, 0x0041F76Eu) == 1u) {
                d0 += 0x48u;
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00C6u;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a2);
            push_long(m, r, 0x000AD294u); sub_0AE0BE(m, r);
            push_long(m, r, 0x000AD29Au); sub_0ADFE2(m, r);
        } else {
            uint16_t d0 = 0x18u;
            if (rd16(m, 0x0041F76Eu) == 1u) {
                d0 += 0x48u;
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00C6u;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a2) + 1u);
            push_long(m, r, 0x000AD2BEu); sub_0AE0BE(m, r);
            push_long(m, r, 0x000AD2C4u); sub_0ADFF4(m, r);
        }
        r->a[7] += 4u;
    }

    r->a[0] = rd32(m, save_sp + 0u);                           /* 0x0ACFEE movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 24u;                                   /* 0x0ACFF2 rts */
    return 0;
}

/* ROM 0x0AD0EC: draw launcher aiming arrow and base ring. */
static int sub_0AD0EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 20u;
    uint32_t a0 = r->a[0];
    int8_t d3b = (int8_t)rd8(m, a0 + 0x10u);
    uint16_t d0 = 0x28u;

    r->a[7] = save_sp;                                         /* 0x0AD0EC movem.l a0-a4, -(a7) */
    wr32(m, save_sp + 0u, a0);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    if (d3b >= 0) {
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(int16_t)d3b;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x1Eu;
        push_long(m, r, 0x000AD102u); sub_0AE092(m, r);
        if (rd16(m, 0x0041F76Eu) == 1u) {
            d0 += 0x48u;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x96u;
        push_long(m, r, 0x000AD11Eu); sub_0ADFE2(m, r);
    } else {
        d3b = (int8_t)(-d3b);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(int16_t)d3b;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x1Eu;
        push_long(m, r, 0x000AD12Eu); sub_0AE092(m, r);
        if (rd16(m, 0x0041F76Eu) == 1u) {
            d0 += 0x48u;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x96u;
        push_long(m, r, 0x000AD14Au); sub_0ADFF4(m, r);
    }

    r->a[0] = rd32(m, save_sp + 0u);                           /* 0x0AD14A movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 24u;                                   /* 0x0AD14E rts */
    return 0;
}

/* ROM 0x0AC20C: update animation for grid bubble slot A0 and compute palette/attr in D1.w and sprite A1. */
static int sub_0AC20C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_d0 = r->a[7] - 4u;
    uint32_t a0 = r->a[0];
    uint16_t d2 = (uint16_t)r->d[2];
    uint8_t t;

    if (rd16(m, 0x0041F76Eu) == 2u) {
        return -1;                                             /* 0x0AC3D2 (no capture reaches it yet, not counted) */
    }
    r->a[7] = save_d0;                                         /* 0x0AC218 movem.l d0, -(a7) */
    wr32(m, save_d0, r->d[0]);

    if (rd16(m, 0x0041F76Cu) == 1u) {
        if ((rd8(m, a0 + 1u) & 0x20u) != 0u) {                 /* 0x0AC228 */
            d2 = rd8(m, a0 + 2u);
            if ((uint8_t)d2 < 9u) {
                d2 = (uint16_t)((d2 - 1u) + 0x98u);
                r->d[2] = d2;
                push_long(m, r, 0x000AC24Au); sub_0AE0E8(m, r);
                d2 = (uint16_t)r->d[2];
                if ((rd8(m, a0) & 0x04u) == 0u) {
                    goto after_anim;
                }
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & 0xDFu));
                wr8(m, a0 + 6u, 0u);
                wr8(m, a0 + 7u, 0u);
            } else {
                goto special_type;
            }
        }
        d2 = rd8(m, a0 + 2u);                                  /* 0x0AC260 */
        if ((uint8_t)d2 >= 9u) {
            goto special_type;
        }
        d2 = (uint16_t)(d2 + 0x8Fu);
        if ((rd8(m, a0 + 1u) & 0x10u) != 0u) {                 /* 0x0AC270 */
            r->d[2] = d2;
            push_long(m, r, 0x000AC27Eu); sub_0AE0E8(m, r);
            d2 = (uint16_t)r->d[2];
            if ((rd8(m, a0) & 0x04u) != 0u) {
                wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) & 0xEFu));
            }
        } else {                                               /* 0x0AC28C */
            r->d[2] = d2;
            push_long(m, r, 0x000AC292u); sub_0AE0BE(m, r);
            d2 = (uint16_t)r->d[2];
        }
        goto after_anim;
    }

special_type:
    d2 = rd8(m, a0 + 2u);                                      /* 0x0AC2A8 */
    if ((uint8_t)d2 < 9u) {
        d2 = (d2 & 0xFF00u) | (uint8_t)(d2 - 1u);
    } else if ((uint8_t)d2 < 0x25u) {
        d2 = (uint16_t)(d2 - 0x18u);
    } else {
        d2 = (d2 & 0xFF00u) | (uint8_t)((uint8_t)(d2 - 0x25u) + 0xD8u);
    }
    r->d[2] = d2;
    push_long(m, r, 0x000AC2D4u); sub_0AE0E8(m, r);
    d2 = (uint16_t)r->d[2];

after_anim:
    t = rd8(m, a0 + 2u);                                       /* 0x0AC2D4 */
    if (t < 9u || t >= 0x30u) {
        if ((rd8(m, a0 + 1u) & 0x01u) != 0u && (rd8(m, 0x0041F84Cu) & 0x02u) != 0u) {
            d2 = 0x014Fu;
        }
        if (rd16(m, 0x0041F772u) >= 6u && (uint8_t)rd16(m, 0x0041F7BAu) >= rd8(m, a0 + 3u)) {
            /* 0x0AC310 bsr.w $ac320 */
            if (t < 9u) {
                d2 = (rd16(m, 0x0041F76Cu) == 1u) ? ((rd16(m, 0x0041F76Eu) == 2u) ? 0x176u : 0x116u) : 0x115u;
            } else if (t == 0x21u) {
                d2 = 0x19Bu;
            } else if (t == 0x24u) {
                d2 = 0x19Au;
            } else if (t == 0x23u) {
                d2 = 0x19Cu;
            } else if (t == 0x22u) {
                d2 = 0x19Bu;
            } else {
                d2 = 0x190u;
            }
        }
    }

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (d2 & 0x00FFu);        /* 0x0AC314..0x0AC316 */
    r->d[0] = rd32(m, save_d0);                                /* 0x0AC31A movem.l (a7)+, d0 */
    r->a[7] = save_d0 + 8u;                                    /* 0x0AC31E rts */
    return 0;
}

/* ROM 0x0AC052: draw special tile/marker overlays for active 0x20 bubbles in grid A4. */
static int sub_0AC052(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 20u;
    uint32_t a0 = r->a[4];
    uint16_t d0 = rd16(m, 0x0041F788u);

    r->a[7] = save_sp;                                         /* 0x0AC052 movem.l a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);
    wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au));            /* 0x0AC056 */

    for (;;) {                                                 /* 0x0AC066..0x0AC178 */
        uint32_t save_loop = r->a[7] - 8u;
        r->a[7] = save_loop;
        wr32(m, save_loop + 0u, (r->d[0] & 0xFFFF0000u) | d0);
        wr32(m, save_loop + 4u, a0);
        r->a[0] = a0;

        if ((rd8(m, a0) & 0x80u) != 0u && rd8(m, a0 + 2u) == 0x20u &&
            (rd16(m, 0x0041F76Eu) == 0u || rd16(m, 0x0041F76Eu) == 1u || rd8(m, a0 + 5u) != 0u)) {
            if (rd16(m, 0x0041F772u) >= 6u && (rd8(m, 0x0041F838u) & 0x01u) == 0u &&
                (uint8_t)rd16(m, 0x0041F7BAu) >= rd8(m, a0 + 3u)) {
                return -1;                                     /* 0x0AC0B8 (no capture reaches it yet, not counted) */
            }
            {
                uint32_t a1;
                uint16_t d2;
                uint16_t idx;
                uint32_t tbl;
                int16_t v;
                for (;;) {
                    wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0AC0E4 */
                    idx = (uint16_t)(rd8(m, a0 + 6u) >> 1);
                    tbl = (rd8(m, a0 + 5u) != 0u) ? 0x000AC1CAu : 0x000AC1ECu;
                    v = (int16_t)rd16(m, tbl + (uint32_t)idx * 2u);
                    if (v >= 0) {
                        d2 = (uint16_t)v;
                        break;
                    }
                    wr8(m, a0 + 6u, 0u);
                }
                {
                    uint16_t px = (uint16_t)(0u + rd16(m, a0 + 0x0Cu));
                    uint16_t py = (uint16_t)(0xFFF8u + rd16(m, a0 + 0x0Eu));
                    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {
                        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {
                            px -= rd16(m, 0x0041F7B4u);
                        } else {
                            px += rd16(m, 0x0041F7B4u);
                        }
                    }
                    r->d[0] = (r->d[0] & 0xFFFF0000u) | px;
                    r->d[1] = (r->d[1] & 0xFFFF0000u) | py;
                    r->d[2] = d2;
                    r->a[1] = 0x0001F6A6u;
                    r->a[2] = tbl;
                    push_long(m, r, 0x000AC120u); sub_0ADFE2(m, r);
                }

                idx = 0u;
                if (rd16(m, 0x0041F76Cu) == 1u && rd16(m, 0x0041F76Eu) != 2u) {
                    idx = (uint16_t)((rd16(m, 0x0041F782u) & 3u) + 1u);
                }
                a1 = rd32(m, 0x000AC182u + (uint32_t)idx * 4u);
                d2 = (rd8(m, a0 + 5u) != 0u) ? 0x017Fu : 0x01C0u;
                {
                    uint16_t px = (uint16_t)(0u + rd16(m, a0 + 0x0Cu));
                    uint16_t py = (uint16_t)(0xFFF8u + rd16(m, a0 + 0x0Eu));
                    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {
                        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {
                            px -= rd16(m, 0x0041F7B4u);
                        } else {
                            px += rd16(m, 0x0041F7B4u);
                        }
                    }
                    r->d[0] = (r->d[0] & 0xFFFF0000u) | px;
                    r->d[1] = (r->d[1] & 0xFFFF0000u) | py;
                    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
                    r->a[1] = a1;
                    push_long(m, r, 0x000AC16Eu); sub_0ADFE2(m, r);
                }
            }
        }

        d0 = (uint16_t)rd32(m, save_loop + 0u);
        a0 = rd32(m, save_loop + 4u);
        r->a[7] = save_loop + 8u;
        a0 += 0x10u;
        d0--;
        if (d0 == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = rd32(m, save_sp + 0u);
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 24u;                                   /* 0x0AC180 rts */
    return 0;
}

/* partial 0x0ABDAE: draw all active grid bubbles in A4 row-by-row via Pb_002C7E and Pb_002C9C. */
static int sub_0ABDAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 20u;
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint16_t d2;

    r->a[7] = save_sp;                                         /* 0x0ABDAE movem.l a0-a4, -(a7) */
    wr32(m, save_sp + 0u, a0);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, a4);

    push_long(m, r, 0x000ABDB6u);                              /* 0x0ABDB2 bsr.w $ac052 */
    if (sub_0AC052(m, r) < 0) {
        return -1;
    }

    wr16(m, 0x0041F7B4u, rd16(m, a0 + 0x1Au));                 /* 0x0ABDB6 */
    a0 = a4;                                                   /* 0x0ABDBE movea.l a4, a0 */
    d2 = 0x0Eu;                                                /* 0x0ABDC0 move.w #$e, d2 */

    for (;;) {                                                 /* 0x0ABDC4..0x0AC00A */
        uint32_t save_d2 = r->a[7] - 4u;
        uint32_t d3 = rd8(m, 0x0041F828u);
        uint16_t d0;
        r->a[7] = save_d2;
        wr32(m, save_d2, (r->d[2] & 0xFFFF0000u) | d2);
        if (d3 == 0u) {
            r->d[2] = rd32(m, save_d2);
            r->a[7] = save_d2 + 4u;
            break;
        }
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 - 1u);
        d0 = 0u;
        for (;;) {                                             /* 0x0ABDE2..0x0ABFFA */
            uint32_t save_d3a0 = r->a[7] - 8u;
            r->a[7] = save_d3a0;
            wr32(m, save_d3a0 + 0u, d3);
            wr32(m, save_d3a0 + 4u, a0);
            r->a[0] = a0;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[3] = d3;

            if ((rd8(m, a0) & 0x80u) != 0u && rd8(m, a0 + 2u) != 0u &&
                rd8(m, a0 + 2u) != 0xFFu && rd8(m, a0 + 2u) != 0x20u) {
                if (rd16(m, 0x0041F76Cu) != 1u) {
                    return -1;                                 /* 0x0ABDFA (no capture reaches it yet, not counted) */
                }
                if (rd16(m, 0x0041F772u) >= 6u && (rd8(m, 0x0041F838u) & 0x01u) == 0u &&
                    (uint8_t)rd16(m, 0x0041F7BAu) >= rd8(m, a0 + 3u)) {
                    return -1;                                 /* 0x0ABF2A (no capture reaches it yet, not counted) */
                }
                if (rd16(m, 0x0041F76Eu) == 0u || rd16(m, 0x0041F76Eu) == 1u || rd8(m, a0 + 5u) != 0u) {
                    uint32_t save_d12 = r->a[7] - 8u;
                    uint32_t save_a0_2, save_d0_2;
                    if (d0 == 0u) {
                        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a0 + 0x0Cu);
                        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a0 + 0x0Eu);
                    }
                    r->a[7] = save_d12;                        /* 0x0ABFC8 movem.l d1-d2, -(a7) */
                    wr32(m, save_d12 + 0u, r->d[1]);
                    wr32(m, save_d12 + 4u, r->d[2]);
                    push_long(m, r, 0x000ABFD0u);              /* 0x0ABFCC bsr.w $ac20c */
                    if (sub_0AC20C(m, r) < 0) {
                        return -1;
                    }
                    save_a0_2 = r->a[7] - 4u;                  /* 0x0ABFD0 movem.l a0, -(a7) */
                    r->a[7] = save_a0_2;
                    wr32(m, save_a0_2, r->a[0]);
                    r->a[0] = r->a[1];                         /* 0x0ABFD4 movea.l a1, a0 */
                    save_d0_2 = r->a[7] - 4u;                  /* 0x0ABFD6 movem.l d0, -(a7) */
                    r->a[7] = save_d0_2;
                    wr32(m, save_d0_2, r->d[0]);
                    push_long(m, r, 0x000ABFE0u);              /* 0x0ABFDA jsr $2c7e.l */
                    Pb_002C7E(m, r);
                    r->d[0] = rd32(m, save_d0_2);              /* 0x0ABFE0 movem.l (a7)+, d0 */
                    r->a[7] = save_d0_2 + 4u;
                    d0 = (uint16_t)(r->d[0] + 1u);             /* 0x0ABFE4 addi.w #$1, d0 */
                    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
                    r->a[0] = rd32(m, save_a0_2);              /* 0x0ABFE8 movem.l (a7)+, a0 */
                    r->a[7] = save_a0_2 + 4u;
                    r->d[1] = rd32(m, save_d12 + 0u);          /* 0x0ABFEC movem.l (a7)+, d1-d2 */
                    r->d[2] = rd32(m, save_d12 + 4u);
                    r->a[7] = save_d12 + 8u;
                }
            } else {                                           /* 0x0ABF7A..0x0ABF9E */
                if ((rd16(m, 0x0041F76Eu) == 0u || rd16(m, 0x0041F76Eu) == 1u || rd8(m, a0 + 5u) != 0u) && d0 != 0u) {
                    uint32_t save_a0_3;
                    uint16_t d1 = (uint16_t)r->d[1];
                    uint16_t ld2 = (uint16_t)r->d[2];
                    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
                    push_long(m, r, 0x000ABF9Cu);              /* 0x0ABF98 bsr.w $ac014 */
                    save_a0_3 = r->a[7] - 4u;
                    r->a[7] = save_a0_3;
                    wr32(m, save_a0_3, a0);
                    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {
                        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {
                            d1 -= rd16(m, 0x0041F7B4u);
                        } else {
                            d1 += rd16(m, 0x0041F7B4u);
                        }
                    }
                    d1 += rd16(m, 0x0041F784u);
                    ld2 += rd16(m, 0x0041F786u);
                    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                    r->d[2] = (r->d[2] & 0xFFFF0000u) | ld2;
                    push_long(m, r, 0x000AC04Cu);              /* 0x0AC046 jsr $2c9c.l */
                    Pb_002C9C(m, r);
                    a0 = rd32(m, save_a0_3);
                    r->a[0] = a0;
                    r->a[7] = save_a0_3 + 8u;                  /* 0x0AC050 rts */
                    d0 = 0u;
                    r->d[0] &= 0xFFFF0000u;
                }
            }

            d3 = rd32(m, save_d3a0 + 0u);
            a0 = rd32(m, save_d3a0 + 4u);
            r->a[7] = save_d3a0 + 8u;
            a0 += 0x10u;
            d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 - 1u);
            if ((uint16_t)d3 == 0xFFFFu) {
                break;
            }
        }
        r->d[3] = d3;

        if (d0 != 0u) {                                        /* 0x0ABFFE..0x0AC002 */
            uint32_t save_a0_3;
            uint16_t d1 = (uint16_t)r->d[1];
            uint16_t ld2 = (uint16_t)r->d[2];
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            push_long(m, r, 0x000AC006u);                      /* 0x0AC002 bsr.w $ac014 */
            save_a0_3 = r->a[7] - 4u;
            r->a[7] = save_a0_3;
            wr32(m, save_a0_3, a0);
            if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {
                if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {
                    d1 -= rd16(m, 0x0041F7B4u);
                } else {
                    d1 += rd16(m, 0x0041F7B4u);
                }
            }
            d1 += rd16(m, 0x0041F784u);
            ld2 += rd16(m, 0x0041F786u);
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | ld2;
            push_long(m, r, 0x000AC04Cu);                      /* 0x0AC046 jsr $2c9c.l */
            Pb_002C9C(m, r);
            a0 = rd32(m, save_a0_3);
            r->a[0] = a0;
            r->a[7] = save_a0_3 + 8u;                          /* 0x0AC050 rts */
        }

        d2 = (uint16_t)rd32(m, save_d2);
        r->a[7] = save_d2 + 4u;
        d2--;
        if (d2 == 0xFFFFu) {
            break;
        }
    }

    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[0] = rd32(m, save_sp + 0u);                           /* 0x0AC00E movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 24u;                                   /* 0x0AC012 rts */
    return 0;
}

/* ROM 0x0AC320: map bubble type at A0+2 to sprite/palette index in D2.w. */
static int sub_0AC320(const f3mem_t *m, f3regs_t *r)
{
    uint8_t t = rd8(m, r->a[0] + 2u);
    uint16_t d2;
    if (t < 9u) {
        d2 = (rd16(m, 0x0041F76Cu) == 1u) ? ((rd16(m, 0x0041F76Eu) == 2u) ? 0x176u : 0x116u) : 0x115u;
    } else if (t == 0x21u) {
        d2 = 0x19Bu;
    } else if (t == 0x24u) {
        d2 = 0x19Au;
    } else if (t == 0x23u) {
        d2 = 0x19Cu;
    } else if (t == 0x22u) {
        d2 = 0x19Bu;
    } else {
        d2 = 0x190u;
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[7] += 4u;                                             /* 0x0AC38E rts */
    return 0;
}

/* ROM 0x0ACFB6: draw active shooter bubble and next-bubble preview for player A0. */
static int sub_0ACFB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 20u;
    uint32_t a0 = r->a[0];

    r->a[7] = save_sp;                                         /* 0x0ACFB6 movem.l a0-a4, -(a7) */
    wr32(m, save_sp + 0u, a0);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    if ((rd8(m, a0) & 0x80u) != 0u && ((rd8(m, a0) & 0x08u) != 0u || (rd8(m, a0) & 0x40u) != 0u)) {
        return -1;                                             /* 0x0ACFCC (no capture reaches it yet, not counted) */
    }

    /* 0x0ACFD0 bsr.w $acba2 */
    push_long(m, r, 0x000ACFD4u);
    if (rd16(m, 0x0041F76Eu) == 2u) {
        return -1;                                             /* 0x0ACCB2 (no capture reaches it yet, not counted) */
    }
    {
        uint8_t next_t = rd8(m, a0 + 0x11u);
        if (next_t != 0u && next_t != 0xFFu) {                 /* 0x0ACBAE..0x0ACBBE */
            uint32_t save_d01 = r->a[7] - 8u;
            uint32_t d2 = next_t;
            uint8_t d0_save = rd8(m, a0 + 6u);
            uint8_t d1_save = rd8(m, a0 + 7u);
            uint16_t px, py;

            if (next_t < 9u) {
                if (rd16(m, 0x0041F76Cu) == 1u) {
                    d2 += 0x8Fu;
                    r->a[7] = save_d01;                        /* 0x0ACBF2 movem.l d0-d1, -(a7) */
                    wr32(m, save_d01 + 0u, r->d[0]);
                    wr32(m, save_d01 + 4u, r->d[1]);
                    wr8(m, a0 + 6u, rd8(m, a0 + 0x12u));
                    wr8(m, a0 + 7u, rd8(m, a0 + 0x13u));
                    r->d[2] = d2;
                    push_long(m, r, 0x000ACC10u); sub_0AE0E8(m, r);
                    wr8(m, a0 + 0x12u, rd8(m, a0 + 6u));
                    wr8(m, a0 + 0x13u, rd8(m, a0 + 7u));
                    wr8(m, a0 + 6u, d0_save);
                    wr8(m, a0 + 7u, d1_save);
                    r->d[0] = rd32(m, save_d01 + 0u);
                    r->d[1] = rd32(m, save_d01 + 4u);
                    r->a[7] = save_d01 + 8u;
                    goto draw_preview;
                }
                d2 = (d2 & 0xFFFFFF00u) | (uint8_t)(d2 - 1u);
            } else if (next_t < 0x25u) {
                d2 -= 0x18u;
            } else {
                d2 = (d2 & 0xFFFFFF00u) | (uint8_t)((uint8_t)(d2 - 0x25u) + 0xD8u);
            }
            r->a[7] = save_d01;                                /* 0x0ACC2E movem.l d0-d1, -(a7) */
            wr32(m, save_d01 + 0u, r->d[0]);
            wr32(m, save_d01 + 4u, r->d[1]);
            wr8(m, a0 + 6u, rd8(m, a0 + 0x12u));
            wr8(m, a0 + 7u, rd8(m, a0 + 0x13u));
            r->d[2] = d2;
            push_long(m, r, 0x000ACC4Cu); sub_0AE0E8(m, r);
            wr8(m, a0 + 0x12u, rd8(m, a0 + 6u));
            wr8(m, a0 + 0x13u, rd8(m, a0 + 7u));
            wr8(m, a0 + 6u, d0_save);
            wr8(m, a0 + 7u, d1_save);
            r->d[0] = rd32(m, save_d01 + 0u);
            r->d[1] = rd32(m, save_d01 + 4u);
            r->a[7] = save_d01 + 8u;

draw_preview:
            if ((rd8(m, 0x0041F838u) & 0x01u) != 0u) {         /* 0x0ACC64 */
                uint8_t cur_t = rd8(m, a0 + 2u);
                uint32_t save_d0_p = r->a[7] - 4u;
                r->a[7] = save_d0_p;
                wr32(m, save_d0_p, (r->d[0] & 0xFFFFFF00u) | cur_t);
                wr8(m, a0 + 2u, rd8(m, a0 + 0x11u));
                push_long(m, r, 0x000ACC80u); sub_0AC320(m, r);
                wr8(m, a0 + 2u, cur_t);
                r->d[0] = rd32(m, save_d0_p);
                r->a[7] = save_d0_p + 4u;
            }
            px = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 0x60u : 0x20u;
            if (rd16(m, 0x0041F76Eu) == 1u) {
                px += 0x48u;
            }
            py = 0x00BEu;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | px;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | py;
            push_long(m, r, 0x000AC9C6u);                      /* 0x0ACCAE..0x0AC9C0 jsr $adfe2.l */
            sub_0ADFE2(m, r);
        }
    }
    r->a[7] += 4u;

    r->a[0] = rd32(m, save_sp + 0u);                           /* 0x0ACFD4 movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = save_sp + 24u;                                   /* 0x0ACFD8 rts */
    return 0;
}

/* ROM 0x0AE15C: update character voice/SFX cue on state change at A0+0x3F / A0+0x56. */
static int sub_0AE15C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_a1 = r->a[7] - 4u;
    uint32_t a0 = r->a[0];
    uint16_t mode_w = rd16(m, 0x0041F772u);

    r->a[7] = save_a1;                                         /* 0x0AE15C movem.l a1, -(a7) */
    wr32(m, save_a1, r->a[1]);

    if (mode_w != 0x1Au && mode_w != 0x10u && mode_w != 0x11u) {
        uint16_t d1 = 0u;
        uint16_t d0 = rd8(m, a0 + 0x3Fu);
        uint32_t a1;
        uint16_t snd;
        if (d0 != 0u) {
            d0--;
            for (;;) {
                d1 += 0x14u;
                d0--;
                if (d0 == 0xFFFFu) {
                    break;
                }
            }
        }
        d0 = rd8(m, a0 + 0x56u);
        if ((uint8_t)d0 == 5u && rd16(m, a0 + 0xCCu) < 7u) {
            goto done_ae15c;
        }
        d0 = (uint16_t)((d0 << 1) + d1);
        if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {
            if (rd16(m, 0x0041F76Cu) == 3u) {
                if ((mode_w == 0x1Au || mode_w == 0x0Au) ? (rd8(m, 0x0041F87Cu) == 1u) : (rd8(m, 0x0041F85Eu) == 1u)) {
                    a1 = 0x000AE3CAu;
                } else {
                    a1 = 0x000AE302u;
                }
            } else {
                a1 = 0x000AE302u;
            }
        } else {
            a1 = 0x000AE23Au;
        }
        snd = rd16(m, a1 + (uint32_t)(int16_t)d0);
        wr16(m, a0 + 0x8Au, snd);
        if (snd != 0xFFFFu) {
            if (snd == rd16(m, a0 + 0x8Cu)) {
                goto done_ae15c;
            }
            push_word(m, r, snd);
            push_long(m, r, 0x000AE228u);
            Pb_003C72(m, r);
            r->a[7] += 2u;
        }
        wr16(m, a0 + 0x8Cu, rd16(m, a0 + 0x8Au));
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0 + 0x8Au);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->a[1] = a1;
    }

done_ae15c:
    r->a[1] = rd32(m, save_a1);                                /* 0x0AE234 movem.l (a7)+, a1 */
    r->a[7] = save_a1 + 8u;                                    /* 0x0AE238 rts */
    return 0;
}

/* partial 0x0AE492: animate and draw character mascot sprite for player A0. */
static int sub_0AE492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t save_d02a0 = r->a[7] - 16u;
    uint32_t save_d01;
    uint32_t d2 = r->d[2];
    uint32_t a1 = r->a[1];
    uint32_t a2;
    uint8_t chr, seq;

    r->a[7] = save_d02a0;                                      /* 0x0AE492 movem.l d0-d2/a0, -(a7) */
    wr32(m, save_d02a0 + 0u, r->d[0]);
    wr32(m, save_d02a0 + 4u, r->d[1]);
    wr32(m, save_d02a0 + 8u, d2);
    wr32(m, save_d02a0 + 12u, a0);
    push_long(m, r, 0x000AE49Au);                              /* 0x0AE496 bsr.w $ae15c */
    sub_0AE15C(m, r);
    r->d[0] = rd32(m, save_d02a0 + 0u);                        /* 0x0AE49A movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_d02a0 + 4u);
    d2 = rd32(m, save_d02a0 + 8u);
    a0 = rd32(m, save_d02a0 + 12u);
    r->a[7] = save_d02a0 + 16u;

    save_d01 = r->a[7] - 8u;                                   /* 0x0AE49E movem.l d0-d1, -(a7) */
    r->a[7] = save_d01;
    wr32(m, save_d01 + 0u, r->d[0]);
    wr32(m, save_d01 + 4u, r->d[1]);

    for (;;) {
        wr8(m, a0, (uint8_t)(rd8(m, a0) & 0xFBu));             /* 0x0AE4A2 bclr.b #$2, (a0) */
        chr = rd8(m, a0 + 0x3Fu);
        a2 = rd32(m, rd32(m, 0x000AF594u + (uint32_t)chr * 4u));
        seq = rd8(m, a2 + (uint32_t)(int16_t)(uint16_t)d2);
        r->d[3] = seq;                                         /* 0x0AE4B6..0x0AE4B8 moveq #$0, d3 ; move.b (a2, d2.w), d3 */
        if (seq != 0xFFu) {
            break;
        }
        wr8(m, a0 + 0x56u, 0u);                                /* 0x0AE4C2 clr.b $56(a0) */
        d2 &= 0xFFFF0000u;                                     /* 0x0AE4C6 clr.w d2 */
        wr8(m, a0 + 7u, 0u);
        wr8(m, a0 + 6u, 0u);
    }

    a1 = rd32(m, 0x000C80DCu + (uint32_t)seq * 4u);
    {
        uint16_t hdr = rd16(m, a1);
        uint8_t nframes, delay;
        a1 += 2u;
        d2 = (d2 & 0xFFFF0000u) | ((hdr == 0xFFFFu) ? (uint16_t)(rd8(m, a0 + 2u) - 1u) : hdr);
        nframes = rd8(m, a1);
        a1 += 1u;
        if (nframes == 0u) {
            d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;                 /* 0x0AE582 */
        } else {
            delay = rd8(m, a1);
            a1 += 1u;
            if (delay == 0xB0u) {                              /* 0x0AE510..0x0AE514 */
                uint32_t a2_sub = rd32(m, a1);                 /* 0x0AE94E movea.l (a1)+, a2 */
                uint32_t save_a1_sub = r->a[7] - 4u;
                uint32_t entry_ptr;
                a1 += 4u;
                r->a[7] = save_a1_sub;                         /* 0x0AE950 movem.l a1, -(a7) */
                wr32(m, save_a1_sub, a1);
                for (;;) {
                    uint32_t cur = a1 + (uint32_t)rd8(m, a0 + 6u) * 4u;
                    uint8_t op = rd8(m, cur);
                    if (op == 0xFFu) {
                        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                        wr8(m, a0 + 7u, 0u);
                        wr8(m, a0 + 6u, 0u);
                        a1 = rd32(m, save_a1_sub);
                        r->a[7] = save_a1_sub + 4u;
                        entry_ptr = a1 + (uint32_t)rd8(m, a0 + 6u) * 4u;
                        break;
                    } else if (op == 0xFEu) {
                        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                        d2 = (d2 & 0xFFFF0000u) | 0xFFFFu;
                        goto after_b0_draw;
                    } else if (op == 0xFDu) {
                        a1 = rd32(m, save_a1_sub);
                        r->a[7] = save_a1_sub + 4u;
                        entry_ptr = a1 + (uint32_t)(uint16_t)(rd8(m, a0 + 6u) - 1u) * 4u;
                        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                        break;
                    } else if (op >= 0x80u) {
                        wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                        wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) - (op & 0x0Fu)));
                        a1 = rd32(m, save_a1_sub);
                    } else {
                        uint8_t lim = rd8(m, cur + 1u);
                        if (rd8(m, a0 + 7u) >= lim) {
                            wr8(m, a0 + 7u, 0u);
                            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
                            a1 = rd32(m, save_a1_sub);
                        } else {
                            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
                            a1 = rd32(m, save_a1_sub);
                            r->a[7] = save_a1_sub + 4u;
                            entry_ptr = a1 + (uint32_t)rd8(m, a0 + 6u) * 4u;
                            break;
                        }
                    }
                }
                {
                    int16_t ox = (int16_t)(int8_t)rd8(m, entry_ptr + 2u);
                    int16_t oy = (int16_t)(int8_t)rd8(m, entry_ptr + 3u);
                    uint32_t part = rd32(m, a2_sub + (uint32_t)rd8(m, entry_ptr) * 4u);
                    uint16_t d4 = rd16(m, part);
                    uint16_t pal_ov = rd16(m, part + 2u);
                    uint32_t spr = rd32(m, part + 4u);
                    uint32_t save_a2_p = r->a[7] - 4u;
                    uint16_t px, py, pal;
                    uint8_t flip_base;
                    uint16_t d5 = 0u;
                    part += 8u;
                    wr16(m, 0x0041F7CAu, (uint16_t)ox);
                    wr16(m, 0x0041F7CCu, (uint16_t)oy);
                    wr16(m, 0x0041F7D4u, pal_ov);
                    r->a[1] = spr;
                    r->a[7] = save_a2_p;
                    wr32(m, save_a2_p, part);
                    push_long(m, r, 0x000AEA28u);
                    {
                        uint32_t tbl_a2 = rd32(m, 0x000AF594u + (uint32_t)rd8(m, a0 + 0x3Fu) * 4u);
                        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
                            flip_base = 1u;
                            pal = rd16(m, tbl_a2 + 4u);
                            py = rd16(m, tbl_a2 + 8u);
                            px = rd16(m, tbl_a2 + 10u);
                            if (rd16(m, 0x0041F76Eu) == 1u) {
                                px += 0x48u;
                            }
                        } else {
                            flip_base = 0u;
                            pal = rd16(m, tbl_a2 + 6u);
                            if (rd8(m, 0x0040AFE5u) == 2u && rd8(m, 0x0040796Au) == 0u) {
                                pal = rd16(m, tbl_a2 + 4u);
                            } else if (rd16(m, 0x0041F76Cu) == 3u) {
                                uint16_t m2 = rd16(m, 0x0041F772u);
                                if ((m2 == 0x1Au || m2 == 0x0Au) ? (rd8(m, 0x0041F87Cu) == 1u) : (rd8(m, 0x0041F85Eu) == 1u)) {
                                    pal = rd16(m, tbl_a2 + 4u);
                                }
                            }
                            py = rd16(m, tbl_a2 + 8u);
                            px = rd16(m, tbl_a2 + 12u);
                            if (rd16(m, 0x0041F76Eu) == 1u) {
                                px += 0x48u;
                            }
                        }
                        if (rd8(m, a0 + 0x3Fu) == 8u && rd8(m, a0 + 0x56u) == 0x0Au && rd8(m, a0 + 6u) >= 0x15u) {
                            px += 0x20u;
                        }
                    }
                    r->d[0] = 0u;                              /* 0x0AEA0E moveq #$0, d0 */
                    r->a[7] = save_a2_p + 4u;
                    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
                        px = (uint16_t)(px - (uint16_t)ox);
                    } else {
                        px = (uint16_t)(px + (uint16_t)ox);
                    }
                    py = (uint16_t)(py + (uint16_t)oy);
                    wr16(m, a0 + 0xC0u, px);
                    wr16(m, a0 + 0xC2u, py);
                    for (;;) {
                        uint32_t save_d04a2 = r->a[7] - 24u;
                        uint8_t cur_flip;
                        r->a[7] = save_d04a2;
                        wr32(m, save_d04a2 + 0u, (r->d[0] & 0xFFFF0000u) | px);
                        wr32(m, save_d04a2 + 4u, (r->d[1] & 0xFFFF0000u) | py);
                        wr32(m, save_d04a2 + 8u, (r->d[2] & 0xFFFF0000u) | pal);
                        wr32(m, save_d04a2 + 12u, (r->d[3] & 0xFFFFFF00u) | flip_base);
                        wr32(m, save_d04a2 + 16u, (r->d[4] & 0xFFFF0000u) | d4);
                        wr32(m, save_d04a2 + 20u, part);
                        cur_flip = ((uint8_t)d5 >= 2u) ? 0u : (uint8_t)((flip_base + (uint8_t)d5) & 1u);
                        r->d[0] = (r->d[0] & 0xFFFF0000u) | px;
                        r->d[1] = (r->d[1] & 0xFFFF0000u) | py;
                        r->d[2] = (r->d[2] & 0xFFFF0000u) | pal;
                        r->d[3] = (r->d[3] & 0xFFFFFF00u) | cur_flip;
                        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
                        r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
                        r->a[1] = spr;
                        r->a[2] = part;
                        push_long(m, r, 0x000AEA6Cu);
                        if (sub_0AE004(m, r) < 0) {
                            return -1;
                        }
                        px = (uint16_t)rd32(m, save_d04a2 + 0u);
                        py = (uint16_t)rd32(m, save_d04a2 + 4u);
                        pal = (uint16_t)rd32(m, save_d04a2 + 8u);
                        flip_base = (uint8_t)rd32(m, save_d04a2 + 12u);
                        d4 = (uint16_t)rd32(m, save_d04a2 + 16u);
                        part = rd32(m, save_d04a2 + 20u);
                        r->a[7] = save_d04a2 + 24u;
                        if (d4 == 0u) {
                            break;
                        }
                        d4--;
                        if (flip_base != 0u) {
                            px = (uint16_t)(px + rd16(m, part + 2u));
                        } else {
                            px = (uint16_t)(px + rd16(m, part + 0u));
                        }
                        part += 4u;
                        if (pal_ov != 0u) {
                            pal = pal_ov;
                        }
                        py = (uint16_t)(py + rd16(m, part));
                        part += 2u;
                        d5 = rd16(m, part);
                        part += 2u;
                        spr = rd32(m, part);
                        part += 4u;
                    }
                    d2 = (d2 & 0xFFFF0000u) | pal;
                    r->d[2] = d2;
                    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
                    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
                    r->a[1] = spr;
                    r->a[2] = part;
                }
                goto after_b0_draw;
            }
            if (delay >= 0x80u && (delay & 0x0Fu) == 0u) {
                return -1;                                     /* 0x0AE4F8..0x0AE534 (no capture reaches it yet, not counted) */
            }
            if (delay == 0u || rd8(m, a0 + 7u) >= delay) {
                wr8(m, a0 + 7u, 0u);
                wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u));
            } else {
                wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
            }
            if (rd8(m, a0 + 6u) >= nframes) {
                wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
                wr8(m, a0 + 7u, 0u);
                wr8(m, a0 + 6u, 0u);
            }
            a1 = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u);
            r->a[1] = a1;
            r->d[2] = d2;
            /* 0x0AE570 bsr.w $af15e */
            push_long(m, r, 0x000AE574u);
            {
                uint32_t tbl_a2 = rd32(m, 0x000AF594u + (uint32_t)rd8(m, a0 + 0x3Fu) * 4u);
                uint16_t px, py, pal;
                uint8_t flip;
                if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
                    flip = 1u;
                    pal = rd16(m, tbl_a2 + 4u);
                    py = rd16(m, tbl_a2 + 8u);
                    px = rd16(m, tbl_a2 + 10u);
                    if (rd16(m, 0x0041F76Eu) == 1u) {
                        px += 0x48u;
                    }
                } else {
                    flip = 0u;
                    pal = rd16(m, tbl_a2 + 6u);
                    if (rd8(m, 0x0040AFE5u) == 2u && rd8(m, 0x0040796Au) == 0u) {
                        pal = rd16(m, tbl_a2 + 4u);
                    } else if (rd16(m, 0x0041F76Cu) == 3u) {
                        uint16_t m2 = rd16(m, 0x0041F772u);
                        if ((m2 == 0x1Au || m2 == 0x0Au) ? (rd8(m, 0x0041F87Cu) == 1u) : (rd8(m, 0x0041F85Eu) == 1u)) {
                            pal = rd16(m, tbl_a2 + 4u);
                        }
                    }
                    py = rd16(m, tbl_a2 + 8u);
                    px = rd16(m, tbl_a2 + 12u);
                    if (rd16(m, 0x0041F76Eu) == 1u) {
                        px += 0x48u;
                    }
                }
                if (rd8(m, a0 + 0x3Fu) == 8u && rd8(m, a0 + 0x56u) == 0x0Au && rd8(m, a0 + 6u) >= 0x15u) {
                    px += 0x20u;
                }
                r->d[0] = (r->d[0] & 0xFFFF0000u) | px;
                r->d[1] = (r->d[1] & 0xFFFF0000u) | py;
                r->d[2] = (r->d[2] & 0xFFFF0000u) | pal;
                r->d[3] = (r->d[3] & 0xFFFFFF00u) | flip;
                r->a[2] = tbl_a2;
            }
            r->a[7] += 4u;

            {
                uint32_t save_d03 = r->a[7] - 16u;
                r->a[7] = save_d03;
                wr32(m, save_d03 + 0u, r->d[0]);
                wr32(m, save_d03 + 4u, r->d[1]);
                wr32(m, save_d03 + 8u, r->d[2]);
                wr32(m, save_d03 + 12u, r->d[3]);
                push_long(m, r, 0x000AE57Cu);
                if (sub_0AE004(m, r) < 0) {
                    return -1;
                }
                r->d[0] = rd32(m, save_d03 + 0u);
                r->d[1] = rd32(m, save_d03 + 4u);
                r->d[2] = rd32(m, save_d03 + 8u);
                r->d[3] = rd32(m, save_d03 + 12u);
                r->a[7] = save_d03 + 16u;
            }
        }
    }

after_b0_draw:
    /* 0x0AE586 bsr.w $af6d4 */
    push_long(m, r, 0x000AE58Au);
    if (rd8(m, a0 + 0x3Fu) == 5u) {
        return -1;                                             /* 0x0AF6E2 (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;

    r->d[0] = rd32(m, save_d01 + 0u);                          /* 0x0AE58A movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_d01 + 4u);
    r->a[7] = save_d01 + 12u;                                  /* 0x0AE58E rts */
    return 0;
}

/* ROM 0x0ABBF2: update player mascot animation state at A0+0x56..0x59 and render mascot. */
static int sub_0ABBF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d2 = rd8(m, a0 + 0x56u);                          /* 0x0ABBF2..0x0ABBF4 */
    uint8_t d0_save, d1_save;

    if ((uint8_t)d2 != rd8(m, a0 + 0x57u)) {                   /* 0x0ABBF8..0x0ABBFC */
        if (rd8(m, a0 + 0x3Fu) == 5u && (uint8_t)d2 >= 2u && (uint8_t)d2 < 5u) {
            wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & 0xFEu));
            wr8(m, a0 + 0xC8u, 0u);
            wr8(m, a0 + 0xC9u, 0u);
            wr8(m, a0 + 0xCAu, 0u);
        }
        wr8(m, a0 + 0x57u, (uint8_t)d2);
        wr8(m, a0 + 0x58u, 0u);
        wr8(m, a0 + 0x59u, 0u);
        wr8(m, a0 + 0x5Cu, 0u);
        wr8(m, a0 + 0x5Du, 0u);
        wr8(m, a0 + 0xC4u, 0u);
        wr8(m, a0 + 0xC5u, 0u);
        wr8(m, a0 + 0xC6u, 0u);
        wr8(m, a0 + 0xC7u, 0u);
    }

    d0_save = rd8(m, a0 + 6u);
    d1_save = rd8(m, a0 + 7u);
    wr8(m, a0 + 6u, rd8(m, a0 + 0x58u));
    wr8(m, a0 + 7u, rd8(m, a0 + 0x59u));
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0_save;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1_save;
    r->d[2] = d2;

    push_long(m, r, 0x000ABC68u);                              /* 0x0ABC62 jsr $ae492.l */
    if (sub_0AE492(m, r) < 0) {
        return -1;
    }

    wr8(m, a0 + 0x58u, rd8(m, a0 + 6u));
    wr8(m, a0 + 0x59u, rd8(m, a0 + 7u));
    wr8(m, a0 + 6u, d0_save);
    wr8(m, a0 + 7u, d1_save);
    r->a[7] += 4u;                                             /* 0x0ABC7A rts */
    return 0;
}

/* ROM 0x0A8F18: draw playfield, launcher, grid bubbles, mascot, and HUD. */
static int sub_0A8F18(const f3mem_t *m, f3regs_t *r)
{
    uint16_t state = rd16(m, 0x0041F772u);

    if (state == 1u || state == 2u) {
        return -1;                                             /* 0x0A8F78 (no capture reaches it yet, not counted) */
    }

    push_long(m, r, 0x000A8F30u); sub_0A9216(m, r);
    push_long(m, r, 0x000A8F36u); sub_0ACFDA(m, r);
    push_long(m, r, 0x000A8F3Au); sub_0AD0EC(m, r);
    push_long(m, r, 0x000A8F40u);                              /* 0x0A8F3A jsr $abce6.l */
    if (state == 2u) {
        return -1;
    }
    r->a[7] += 4u;

    push_long(m, r, 0x000A8F46u);                              /* 0x0A8F40 jsr $b497a.l */
    if ((rd8(m, 0x0041F838u) & 0x80u) != 0u &&
        (rd8(m, 0x0040AFE4u) != 0u || state == 1u || state == 2u)) {
        return -1;
    }
    r->a[7] += 4u;

    push_long(m, r, 0x000A8F4Cu);                              /* 0x0A8F46 jsr $abdae.l */
    if (sub_0ABDAE(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000A8F52u);                              /* 0x0A8F4C jsr $acd18.l */
    if (rd16(m, 0x0041F7B2u) != 0u) {
        return -1;
    }
    r->a[7] += 4u;

    push_long(m, r, 0x000A8F58u);                              /* 0x0A8F52 jsr $acfb6.l */
    if (sub_0ACFB6(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000A8F5Eu);                              /* 0x0A8F58 jsr $ad2d4.l */
    if (rd16(m, 0x0041F76Eu) == 2u) {
        return -1;
    }
    r->a[7] += 4u;

    push_long(m, r, 0x000A8F64u);                              /* 0x0A8F5E jsr $abbf2.l */
    if (sub_0ABBF2(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000A8F6Au);                              /* 0x0A8F64 jsr $ad526.l */
    if (rd16(m, 0x0041F76Eu) == 2u) {
        return -1;
    }
    r->a[7] += 4u;

    push_long(m, r, 0x000A8F70u);                              /* 0x0A8F6A jsr $afa34.l */
    if (rd8(m, r->a[0] + 0x3Fu) == 5u && (rd8(m, 0x0041F841u) & 0x01u) != 0u) {
        return -1;
    }
    r->a[7] += 4u;

    push_long(m, r, 0x000A8F76u);                              /* 0x0A8F70 jsr $a9f80.l */
    {
        uint32_t save_a04 = r->a[7] - 20u;
        uint16_t mode = rd16(m, 0x0041F76Cu);
        r->a[7] = save_a04;
        wr32(m, save_a04 + 0u, r->a[0]);
        wr32(m, save_a04 + 4u, r->a[1]);
        wr32(m, save_a04 + 8u, r->a[2]);
        wr32(m, save_a04 + 12u, r->a[3]);
        wr32(m, save_a04 + 16u, r->a[4]);
        if (mode != 1u || state == 0x0Au || state == 0x1Au || state == 9u) {
            return -1;
        }
        r->a[0] = rd32(m, save_a04 + 0u);
        r->a[1] = rd32(m, save_a04 + 4u);
        r->a[2] = rd32(m, save_a04 + 8u);
        r->a[3] = rd32(m, save_a04 + 12u);
        r->a[4] = rd32(m, save_a04 + 16u);
        r->a[7] = save_a04 + 24u;
    }

    r->a[7] += 4u;                                             /* 0x0A8F76 rts */
    return 0;
}

/* 0x0B462E is inlined in Pb_0A14B8 below. */

/* ROM 0x0A9326: map ASCII character D0.b (with font bank D1.b) to sprite pointer A1. */
static int sub_0A9326(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0 = (uint8_t)r->d[0];
    uint8_t d1 = (uint8_t)r->d[1];
    uint32_t a1;

    if (d1 >= 5u) {
        r->a[1] = 0x00017E24u;
        r->a[7] += 4u;
        return 0;
    }
    a1 = rd32(m, 0x000A9414u + (uint32_t)(int16_t)(int8_t)d1 * 4u);
    if (d1 == 3u) {
        if (d0 < 0x30u || d0 >= 0x3Au) {
            r->a[1] = 0x00017E24u;
            r->a[7] += 4u;
            return 0;
        }
        d0 = (uint8_t)(d0 - 0x30u);
    } else if (d0 >= 0x30u && d0 < 0x3Au) {
        d0 = (uint8_t)(d0 - 0x30u);
    } else if (d0 >= 0x41u && d0 < 0x5Bu) {
        d0 = (uint8_t)(d0 - 0x41u + 0x0Au);
    } else if (d0 == 0x2Eu) {
        d0 = 0x25u;
    } else if (d0 == 0x2Cu) {
        d0 = 0x24u;
    } else if (d0 == 0x26u) {
        d0 = 0x26u;
    } else if (d0 == 0x3Cu) {
        if (d1 == 2u) {
            d0 = 0x27u;
        } else if (d1 != 0u) {
            d0 = 0x27u;
        }
    } else if (d0 == 0x27u) {
        if (d1 != 0u) {
            r->a[1] = 0x00017E24u;
            r->a[7] += 4u;
            return 0;
        }
        d0 = 0x27u;
    } else if (d0 == 0x22u) {
        d0 = 0x27u;
    } else if (d0 == 0x2Du) {
        d0 = 0x2Au;
    } else if (d0 == 0x28u) {
        d0 = 0x28u;
    } else if (d0 == 0x29u) {
        d0 = 0x29u;
    } else {
        r->a[1] = 0x00017E24u;
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)d0;
    r->a[1] = rd32(m, a1 + (uint32_t)(int16_t)(int8_t)d0 * 4u);
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0A9BF8 (and 0x0A9C68, no capture reaches 0x0A9C68 yet): draw NUL-terminated string A1 at (D1.w, D2.w) using font 0 and palette pal. */
static int sub_0A9BF8_pal(const f3mem_t *m, f3regs_t *r, uint16_t pal, uint32_t ret_2a70)
{
    uint16_t d0 = 0u;
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2];
    uint32_t a1 = r->a[1];

    for (;;) {
        uint32_t save_a1 = r->a[7] - 4u;
        uint32_t save_d02;
        uint8_t ch;
        r->a[7] = save_a1;
        wr32(m, save_a1, a1);
        save_d02 = r->a[7] - 12u;
        r->a[7] = save_d02;
        wr32(m, save_d02 + 0u, (r->d[0] & 0xFFFF0000u) | d0);
        wr32(m, save_d02 + 4u, (r->d[1] & 0xFFFF0000u) | d1);
        wr32(m, save_d02 + 8u, (r->d[2] & 0xFFFF0000u) | d2);

        ch = rd8(m, a1 + (uint32_t)(int16_t)d0);
        if (ch == 0u) {
            r->d[0] = rd32(m, save_d02 + 0u);
            r->d[1] = rd32(m, save_d02 + 4u);
            r->d[2] = rd32(m, save_d02 + 8u);
            a1 = rd32(m, save_a1);
            r->a[1] = a1;
            r->a[7] = save_a1 + 8u;                            /* 0x0A9C66 rts */
            return 0;
        }
        if (ch != 0x20u) {
            uint32_t save_ch = r->a[7] - 4u;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
            r->d[1] &= 0xFFFFFF00u;
            r->a[7] = save_ch;
            wr32(m, save_ch, r->d[0]);
            push_long(m, r, (pal == 0x0126u) ? 0x000A9C20u : 0x000A9C90u);
            sub_0A9326(m, r);
            r->d[0] = rd32(m, save_ch);
            r->a[7] = save_ch + 4u;
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)r->d[0];
            r->d[0] = rd32(m, save_d02 + 0u);
            d1 = (uint16_t)rd32(m, save_d02 + 4u);
            d2 = (uint16_t)rd32(m, save_d02 + 8u);
            r->a[7] = save_d02 + 12u;
            if (ch == 0x29u) {
                d1 -= 4u;
            }
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
            push_word(m, r, 0u);
            push_word(m, r, pal);
            push_word(m, r, d2);
            push_word(m, r, d1);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, ret_2a70);
            Pb_002A70(m, r);
            r->a[7] += 14u;
        } else {
            r->d[0] = rd32(m, save_d02 + 0u);
            d1 = (uint16_t)rd32(m, save_d02 + 4u);
            d2 = (uint16_t)rd32(m, save_d02 + 8u);
            r->a[7] = save_d02 + 12u;
        }
        d1 += 8u;
        d0++;
        a1 = rd32(m, save_a1);
        r->a[7] = save_a1 + 4u;
    }
}

static int sub_0A9BF8(const f3mem_t *m, f3regs_t *r)
{
    return sub_0A9BF8_pal(m, r, 0x0126u, 0x000A9C4Cu);
}

static int sub_0A9C68(const f3mem_t *m, f3regs_t *r)
{
    return sub_0A9BF8_pal(m, r, 0x0127u, 0x000A9CB6u);
}

/* ROM 0x0AB5DA: draw 3-digit round number D0.w at (D1.w, D2.w). */
static int sub_0AB5DA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2];
    uint16_t d3 = 0u;
    static const uint32_t dec_divs[2] = { 100u, 10u };
    int k;

    wr8(m, 0x0041F7CAu, 0u);
    if (d0 >= 0x03E7u) {
        return -1;                                             /* 0x0AB5E6 (no capture reaches it yet, not counted) */
    }
    for (k = 0; k < 2; k++) {
        uint16_t base = (uint16_t)dec_divs[k];
        d3 = 0u;
        while (d0 >= base) {
            d0 -= base;
            d3++;
            wr8(m, 0x0041F7CAu, 1u);
        }
        if (d3 != 0u || rd8(m, 0x0041F7CAu) != 0u) {
            uint32_t save_d02 = r->a[7] - 12u;
            r->a[7] = save_d02;
            wr32(m, save_d02 + 0u, (r->d[0] & 0xFFFF0000u) | d0);
            wr32(m, save_d02 + 4u, (r->d[1] & 0xFFFF0000u) | d1);
            wr32(m, save_d02 + 8u, (r->d[2] & 0xFFFF0000u) | d2);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int16_t)d3);
            r->d[1] &= 0xFFFFFF00u;
            push_long(m, r, (k == 0) ? 0x000AB634u : 0x000AB694u);
            sub_0A9326(m, r);
            d0 = (uint16_t)rd32(m, save_d02 + 0u);
            d1 = (uint16_t)rd32(m, save_d02 + 4u);
            d2 = (uint16_t)rd32(m, save_d02 + 8u);
            r->a[7] = save_d02 + 12u;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
            push_word(m, r, 0u);
            push_word(m, r, 0x0126u);
            push_word(m, r, d2);
            push_word(m, r, d1);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, (k == 0) ? 0x000AB650u : 0x000AB6B0u);
            Pb_002A70(m, r);
            r->a[7] += 14u;
        }
        d1 += 8u;
    }

    {
        uint32_t save_d02 = r->a[7] - 12u;
        d3 = d0;
        r->a[7] = save_d02;
        wr32(m, save_d02 + 0u, (r->d[0] & 0xFFFF0000u) | d0);
        wr32(m, save_d02 + 4u, (r->d[1] & 0xFFFF0000u) | d1);
        wr32(m, save_d02 + 8u, (r->d[2] & 0xFFFF0000u) | d2);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int16_t)d3);
        r->d[1] &= 0xFFFFFF00u;
        push_long(m, r, 0x000AB6CAu);
        sub_0A9326(m, r);
        d0 = (uint16_t)rd32(m, save_d02 + 0u);
        d1 = (uint16_t)rd32(m, save_d02 + 4u);
        d2 = (uint16_t)rd32(m, save_d02 + 8u);
        r->a[7] = save_d02 + 12u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
        push_word(m, r, 0u);
        push_word(m, r, 0x0126u);
        push_word(m, r, d2);
        push_word(m, r, d1);
        push_word(m, r, 0u);
        push_long(m, r, r->a[1]);
        push_long(m, r, 0x000AB6E6u);
        Pb_002A70(m, r);
        r->a[7] += 14u;
    }
    r->a[7] += 4u;                                             /* 0x0AB6EA rts */
    return 0;
}

/* ROM 0x0AB2CA: draw 8-digit BCD score at A2 starting at (D0.w, D1.w). */
static int sub_0AB2CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2];
    int i;

    push_long(m, r, 0x000AB2CEu);                              /* 0x0AB2CA bsr.w $ab2d2 */
    wr8(m, 0x0041F7CAu, 0u);
    for (i = 0; i < 8; i++) {
        uint8_t byte_v = rd8(m, a2 + (uint32_t)(i >> 1));
        uint8_t nib = ((i & 1) == 0) ? (uint8_t)(byte_v >> 4) : (uint8_t)(byte_v & 0x0Fu);
        if (nib != 0u || rd8(m, 0x0041F7CAu) != 0u) {
            uint32_t save_d01, save_d02a0;
            wr8(m, 0x0041F7CAu, 1u);
            save_d01 = r->a[7] - 8u;
            r->a[7] = save_d01;
            wr32(m, save_d01 + 0u, (r->d[0] & 0xFFFF0000u) | d0);
            wr32(m, save_d01 + 4u, (r->d[1] & 0xFFFF0000u) | d1);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + nib);
            r->d[1] &= 0xFFFFFF00u;
            r->d[3] = (r->d[3] & 0xFFFF0000u) | nib;
            push_long(m, r, 0x000AB2FAu);
            sub_0A9326(m, r);
            d0 = (uint16_t)rd32(m, save_d01 + 0u);
            d1 = (uint16_t)rd32(m, save_d01 + 4u);
            r->a[7] = save_d01 + 8u;

            save_d02a0 = r->a[7] - 16u;
            r->a[7] = save_d02a0;
            wr32(m, save_d02a0 + 0u, (r->d[0] & 0xFFFF0000u) | d0);
            wr32(m, save_d02a0 + 4u, (r->d[1] & 0xFFFF0000u) | d1);
            wr32(m, save_d02a0 + 8u, (r->d[2] & 0xFFFF0000u) | d2);
            wr32(m, save_d02a0 + 12u, r->a[0]);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            push_word(m, r, 0u);
            push_word(m, r, 0x0126u);
            push_word(m, r, d1);
            push_word(m, r, d0);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000AB31Au);
            Pb_002A70(m, r);
            r->a[7] += 14u;
            d0 = (uint16_t)rd32(m, save_d02a0 + 0u);
            d1 = (uint16_t)rd32(m, save_d02a0 + 4u);
            d2 = (uint16_t)rd32(m, save_d02a0 + 8u);
            r->a[0] = rd32(m, save_d02a0 + 12u);
            r->a[7] = save_d02a0 + 16u;
        }
        d0 += 8u;
    }
    r->a[7] += 4u;

    /* 0x0AB596: draw final digit (always 0) */
    {
        uint32_t save_d01 = r->a[7] - 8u;
        uint32_t save_d02a0;
        r->a[7] = save_d01;
        wr32(m, save_d01 + 0u, (r->d[0] & 0xFFFF0000u) | d0);
        wr32(m, save_d01 + 4u, (r->d[1] & 0xFFFF0000u) | d1);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u);
        r->d[1] &= 0xFFFFFF00u;
        r->d[3] &= 0xFFFF0000u;
        push_long(m, r, 0x000AB5ACu);
        sub_0A9326(m, r);
        d0 = (uint16_t)rd32(m, save_d01 + 0u);
        d1 = (uint16_t)rd32(m, save_d01 + 4u);
        r->a[7] = save_d01 + 8u;

        save_d02a0 = r->a[7] - 16u;
        r->a[7] = save_d02a0;
        wr32(m, save_d02a0 + 0u, (r->d[0] & 0xFFFF0000u) | d0);
        wr32(m, save_d02a0 + 4u, (r->d[1] & 0xFFFF0000u) | d1);
        wr32(m, save_d02a0 + 8u, (r->d[2] & 0xFFFF0000u) | d2);
        wr32(m, save_d02a0 + 12u, r->a[0]);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        push_word(m, r, 0u);
        push_word(m, r, 0x0126u);
        push_word(m, r, d1);
        push_word(m, r, d0);
        push_word(m, r, 0u);
        push_long(m, r, r->a[1]);
        push_long(m, r, 0x000AB5CCu);
        Pb_002A70(m, r);
        r->a[7] += 14u;
        d0 = (uint16_t)rd32(m, save_d02a0 + 0u);
        d1 = (uint16_t)rd32(m, save_d02a0 + 4u);
        d2 = (uint16_t)rd32(m, save_d02a0 + 8u);
        r->a[0] = rd32(m, save_d02a0 + 12u);
        r->a[7] = save_d02a0 + 16u;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(d0 + 8u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->a[7] += 4u;                                             /* 0x0AB5D8 rts */
    return 0;
}

/* partial 0x0AADEC: draw HUD (ROUND, P1/P2 labels, scores, INSERT COIN/PRESS START prompts). */
static int sub_0AADEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 8u;
    uint32_t a0 = r->a[0];
    uint16_t mode = rd16(m, 0x0041F76Cu);

    r->a[7] = save_sp;                                         /* 0x0AADEC movem.l a0-a1, -(a7) */
    wr32(m, save_sp + 0u, a0);
    wr32(m, save_sp + 4u, r->a[1]);

    if (rd8(m, 0x0040AFE4u) == 0u) {                           /* 0x0AADF0 */
        if (mode == 2u) {
            return -1;                                         /* 0x0AAE08 (no capture reaches it yet, not counted) */
        }
        /* 0x0AAE02 bsr.w $ab1a0 */
        push_long(m, r, 0x000AAE18u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x80u;
        r->d[2] &= 0xFFFF0000u;
        r->a[1] = 0x000AB1FAu;
        push_long(m, r, 0x000AB1B2u); sub_0A9BF8(m, r);
        {
            uint16_t rnd = (uint16_t)(rd16(m, 0x0041F776u) + 1u);
            r->d[0] = (r->d[0] & 0xFFFF0000u) | rnd;
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xA8u;
            r->d[2] &= 0xFFFF0000u;
            if ((mode == 1u && rnd >= 0x1Fu) || (mode == 3u && rnd >= 0x0Bu)) {
                r->a[1] = 0x000AB200u;
                push_long(m, r, 0x000AB1F8u); sub_0A9BF8(m, r);
            } else {
                push_long(m, r, 0x000AB1F8u); sub_0AB5DA(m, r);
            }
        }
        r->a[7] += 4u;
    }

    if (rd8(m, 0x0040AFE5u) == 0u && rd8(m, 0x0040AFE4u) == 0u) {
        uint32_t save_a0_d;
        uint32_t ptr;
        r->d[0] &= 0xFFFF0000u;
        save_a0_d = r->a[7] - 4u;
        r->a[7] = save_a0_d;
        wr32(m, save_a0_d, r->a[0]);
        push_long(m, r, 0x000AAE36u);                          /* 0x0AAE30 jsr $8d1d2.l */
        Pb_08D1D2(m, r);
        ptr = r->a[0];
        r->a[1] = ptr;
        r->a[0] = rd32(m, save_a0_d);
        r->a[7] = save_a0_d + 4u;
        r->d[0] = ptr;
        if (ptr != 0u) {
            return -1;                                         /* 0x0AAE42 (no capture reaches it yet, not counted) */
        }
        if (rd8(m, 0x0041F85Eu) == 3u || rd8(m, 0x0041F85Eu) == 1u) {
            if (rd16(m, 0x0041F772u) == 0x0Au) {
                return -1;                                     /* 0x0AAEF8 (no capture reaches it yet, not counted) */
            }
            /* 0x0AAEF2 bsr.w $aaff0 */
            push_long(m, r, 0x000AAEFCu);
            if (rd16(m, 0x0041F772u) != 0x1Au) {
                r->d[1] = (r->d[1] & 0xFFFF0000u) | 8u;
                r->d[2] &= 0xFFFF0000u;
                r->a[1] = 0x000AB028u;
                push_long(m, r, 0x000AB00Eu); sub_0A9BF8(m, r);
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x20u;
                r->d[1] &= 0xFFFF0000u;
                r->a[2] = 0x00413488u;
                sub_0AB2CA(m, r);                              /* 0x0AB022 bra.w $ab2ca */
            } else {
                r->a[7] += 4u;
            }
        } else {
            return -1;                                         /* 0x0AAE62 (no capture reaches it yet, not counted) */
        }
    } else {
        return -1;                                             /* 0x0AAE96 (no capture reaches it yet, not counted) */
    }

    if (rd8(m, 0x0040796Au) != 0u) {                           /* 0x0AAEFC */
        if (rd8(m, 0x0040AFE5u) == 0u && rd8(m, 0x0040AFE4u) == 0u) {
            uint32_t save_a0_d;
            uint32_t ptr;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 1u;
            save_a0_d = r->a[7] - 4u;
            r->a[7] = save_a0_d;
            wr32(m, save_a0_d, r->a[0]);
            push_long(m, r, 0x000AAF24u);                      /* 0x0AAF1E jsr $8d1d2.l */
            Pb_08D1D2(m, r);
            ptr = r->a[0];
            r->a[1] = ptr;
            r->a[0] = rd32(m, save_a0_d);
            r->a[7] = save_a0_d + 4u;
            r->d[0] = ptr;
            if (ptr != 0u) {
                /* 0x0AAF30 bsr.w $ab078 */
                push_long(m, r, 0x000AAF34u);
                r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00D0u;
                if (rd8(m, 0x0040796Fu) == 0u && rd8(m, 0x0040AFE5u) == 0u &&
                    rd8(m, 0x0040AFE4u) == 0u && rd16(m, 0x0041F772u) != 0x0Au) {
                    r->a[7] += 4u;                             /* 0x0AB124 rts */
                } else {
                    uint16_t st2 = rd16(m, 0x0041F772u);
                    r->d[2] &= 0xFFFF0000u;                    /* 0x0AB0AA move.w #$0, d2 */
                    if (rd16(m, 0x0041F76Cu) != 8u && (st2 == 1u || st2 == 2u)) {
                        if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {
                            r->a[1] = 0x000AB126u;
                        }
                        sub_0A9C68(m, r);
                    } else if (rd16(m, 0x0041F76Cu) != 8u && st2 == 0x0Au) {
                        if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {
                            r->a[1] = 0x000AB130u;
                        }
                        sub_0A9C68(m, r);
                    } else if (rd16(m, 0x00405BE0u) == 0u) {   /* 0x0AB108 tst.w $405be0.l */
                        if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {
                            r->a[1] = 0x000AB126u;
                        }
                        sub_0A9C68(m, r);
                    } else if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                        r->a[1] = 0x000AB13Cu;
                        sub_0A9C68(m, r);
                    } else {
                        r->a[7] += 4u;                         /* 0x0AB124 rts */
                    }
                }
            } else {
                if (rd8(m, 0x0041F85Eu) == 3u || rd8(m, 0x0041F85Eu) == 2u) {
                    return -1;                                 /* 0x0AAFD4 (no capture reaches it yet, not counted) */
                }
                if (rd8(m, 0x0040796Fu) == 0u && rd16(m, 0x0041F772u) != 0x0Au) {
                    /* skips 0x0AAF74 */
                } else {
                    push_long(m, r, 0x000AAF7Eu);              /* 0x0AAF78 jsr $27e2.l */
                    Pb_0027E2(m, r);
                    if ((uint8_t)r->d[0] != 0u) {
                        if ((rd8(m, 0x0041F84Cu) & 0x20u) == 0u) {
                            goto p2_empty;
                        }
                        return -1;                             /* 0x0AAFC8 (no capture reaches it yet, not counted) */
                    }
p2_empty:
                    /* 0x0AAFCE bsr.w $ab142 */
                    push_long(m, r, 0x000AAFEAu);
                    if (rd16(m, 0x0041F772u) != 0x1Au) {
                        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xD0u;
                        r->d[2] &= 0xFFFF0000u;
                        r->a[1] = 0x000AB15Au;                 /* "GAME OVER" */
                        push_long(m, r, 0x000AB15Cu); sub_0A9BF8(m, r);
                    }
                    r->a[7] += 4u;
                }
            }
        } else {
            return -1;                                         /* 0x0AAF84 (no capture reaches it yet, not counted) */
        }
    }

    r->a[0] = rd32(m, save_sp + 0u);                           /* 0x0AAFEA movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[7] = save_sp + 12u;                                   /* 0x0AAFEE rts */
    return 0;
}

int Pb_0A14B8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t timer;

    push_long(m, r, 0x000A14BEu);                              /* 0x0A14B8 jsr $a81dc.l */
    sub_0A81DC(m, r);

    push_long(m, r, 0x000A14C4u);                              /* 0x0A14BE jsr $afea6.l */
    if (sub_0AFEA6(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000A14CAu);                              /* 0x0A14C4 jsr $b5062.l */
    if (sub_0B5062(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000A14D0u);                              /* 0x0A14CA jsr $b2362.l */
    {
        uint32_t save_2362 = r->a[7] - 20u;
        r->a[7] = save_2362;
        wr32(m, save_2362 + 0u, r->a[0]);
        wr32(m, save_2362 + 4u, r->a[1]);
        wr32(m, save_2362 + 8u, r->a[2]);
        wr32(m, save_2362 + 12u, r->a[3]);
        wr32(m, save_2362 + 16u, r->a[4]);
        wr16(m, 0x0041F7B4u, rd16(m, r->a[0] + 0x1Au));
        r->a[0] = r->a[3];
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x0041F7B2u);
        if ((uint16_t)r->d[0] != 0u) {
            return -1;                                         /* 0x0B237A (no capture reaches it yet, not counted) */
        }
        r->a[0] = rd32(m, save_2362 + 0u);
        r->a[1] = rd32(m, save_2362 + 4u);
        r->a[2] = rd32(m, save_2362 + 8u);
        r->a[3] = rd32(m, save_2362 + 12u);
        r->a[4] = rd32(m, save_2362 + 16u);
        r->a[7] = save_2362 + 24u;
    }

    push_long(m, r, 0x000A14D6u);                              /* 0x0A14D0 jsr $a8f18.l */
    if (sub_0A8F18(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000A14DCu);                              /* 0x0A14D6 jsr $b462e.l */
    {
        uint32_t save_462e = r->a[7] - 36u;
        r->a[7] = save_462e;
        wr32(m, save_462e + 0u, r->d[0]);
        wr32(m, save_462e + 4u, r->d[1]);
        wr32(m, save_462e + 8u, r->d[2]);
        wr32(m, save_462e + 12u, r->d[3]);
        wr32(m, save_462e + 16u, r->a[0]);
        wr32(m, save_462e + 20u, r->a[1]);
        wr32(m, save_462e + 24u, r->a[2]);
        wr32(m, save_462e + 28u, r->a[3]);
        wr32(m, save_462e + 32u, r->a[4]);
        wr32(m, r->a[0] + 0x7Cu, 0u);
        wr32(m, 0x0041F6A8u, 0u);
        if ((rd8(m, 0x0041F838u) & 0x08u) == 0u && rd16(m, r->a[0] + 0x3Cu) != 0u) {
            return -1;
        }
        r->d[0] = rd32(m, save_462e + 0u);
        r->d[1] = rd32(m, save_462e + 4u);
        r->d[2] = rd32(m, save_462e + 8u);
        r->d[3] = rd32(m, save_462e + 12u);
        r->a[0] = rd32(m, save_462e + 16u);
        r->a[1] = rd32(m, save_462e + 20u);
        r->a[2] = rd32(m, save_462e + 24u);
        r->a[3] = rd32(m, save_462e + 28u);
        r->a[4] = rd32(m, save_462e + 32u);
        r->a[7] = save_462e + 36u;

        /* 0x0B474A jsr $b1cb0.l */
        push_long(m, r, 0x000B4750u);
        {
            uint32_t save_1cb0 = r->a[7] - 20u;
            uint32_t a2 = ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) ? 0x0041F6CCu : 0x0041F70Cu;
            uint8_t idx = 0u;
            r->a[7] = save_1cb0;
            wr32(m, save_1cb0 + 0u, r->a[0]);
            wr32(m, save_1cb0 + 4u, r->a[1]);
            wr32(m, save_1cb0 + 8u, r->a[2]);
            wr32(m, save_1cb0 + 12u, r->a[3]);
            wr32(m, save_1cb0 + 16u, r->a[4]);
            while (idx < 8u) {
                if (rd32(m, a2) != 0u || rd32(m, a2 + 4u) != 0u) {
                    return -1;                                 /* 0x0B1CEC (no capture reaches it yet, not counted) */
                }
                a2 += 8u;
                idx++;
            }
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | idx;
            r->a[2] = a2;
            r->a[0] = rd32(m, save_1cb0 + 0u);
            r->a[1] = rd32(m, save_1cb0 + 4u);
            r->a[2] = rd32(m, save_1cb0 + 8u);
            r->a[3] = rd32(m, save_1cb0 + 12u);
            r->a[4] = rd32(m, save_1cb0 + 16u);
            r->a[7] = save_1cb0 + 24u;
        }
        r->a[7] += 4u;
    }

    timer = (uint16_t)(rd16(m, 0x0041F7BAu) + 1u);             /* 0x0A14DC..0x0A14EA */
    wr16(m, 0x0041F7BAu, timer);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | timer;
    if (timer >= rd16(m, 0x0041F7B8u)) {                       /* 0x0A14F0 bcs.b $a1500 */
        wr16(m, 0x0041F7DAu, 0u);                              /* 0x0A14F2 */
        wr16(m, 0x0041F772u, 7u);                              /* 0x0A14F8 */
    }

    push_long(m, r, 0x000A1506u);                              /* 0x0A1500 jsr $a842a.l */
    sub_0A842A(m, r);

    push_long(m, r, 0x000A150Cu);                              /* 0x0A1506 jsr $aa012.l */
    {
        uint32_t save_aa012 = r->a[7] - 20u;
        uint16_t st = rd16(m, 0x0041F772u);
        r->a[7] = save_aa012;
        wr32(m, save_aa012 + 0u, r->a[0]);
        wr32(m, save_aa012 + 4u, r->a[1]);
        wr32(m, save_aa012 + 8u, r->a[2]);
        wr32(m, save_aa012 + 12u, r->a[3]);
        wr32(m, save_aa012 + 16u, r->a[4]);
        if (rd16(m, 0x0041F76Cu) != 1u || st == 0x21u || st == 0x1Eu || st == 1u || st == 0x0Cu || st == 0x0Au || st == 5u || st == 4u || st == 9u) {
            return -1;
        }
        r->a[0] = rd32(m, save_aa012 + 0u);
        r->a[1] = rd32(m, save_aa012 + 4u);
        r->a[2] = rd32(m, save_aa012 + 8u);
        r->a[3] = rd32(m, save_aa012 + 12u);
        r->a[4] = rd32(m, save_aa012 + 16u);
        r->a[7] = save_aa012 + 24u;
    }

    push_long(m, r, 0x000A1512u);                              /* 0x0A150C jsr $aadec.l */
    if (sub_0AADEC(m, r) < 0) {
        return -1;
    }

    /* 0x0A1512 bsr.w $a2d66 */
    push_long(m, r, 0x000A1516u);
    if ((rd8(m, 0x0041F836u) & 0x08u) == 0u) {
        r->a[0] = 0x00413410u;
        wr16(m, 0x00413410u + 0x3Au, 0u);
        wr16(m, 0x00413410u + 0x3Cu, 0u);
    }
    if ((rd8(m, 0x0041F837u) & 0x08u) == 0u) {
        r->a[0] = 0x00413510u;
        wr16(m, 0x00413510u + 0x3Au, 0u);
        wr16(m, 0x00413510u + 0x3Cu, 0u);
    }
    r->a[7] += 4u;

    r->a[7] += 4u;                                             /* 0x0A1516 rts */
    return 0;
}
