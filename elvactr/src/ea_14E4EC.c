/* ROM 0x14E4EC: per-frame palette-fade / HUD queue step. It runs 33 passes of
 * (0x14EE18 gate, 0x14E402 fade kick, 0x14EA80 + 0x14EB32 + 0x14ECAE sprite
 * queue pushes, trap #5) and after every four passes writes the next word of
 * the 0x14E570 ramp into the 0x626230 / 0x6263D0 VRAM strip. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

static uint32_t s16(uint16_t w)
{
    return (uint32_t)(int32_t)(int16_t)w;
}

/* 0x14EE18: arm the "hold" flag A5+0x3732 when either player's buttons are
 * pressed; the caller leaves the loop when it is set. */
static int h_14EE18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1 = r->d[1];

    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {  /* 0x14EE18 btst.b #$0 ; beq */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F47u); /* 0x14EE22 move.b */
        d1 = (d1 & 0xFFFFFF00u) | ((d1 & 0xFFFFu) & 0x30u); /* 0x14EE26 andi.w #$30 */
        if ((d1 & 0xFFFFu) != 0u)                /* 0x14EE2A beq */
            wr16(m, a5 + 0x3732u, 1u);           /* 0x14EE2E */
    }
    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u) {  /* 0x14EE34 btst.b #$1 ; beq */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, a5 - 0x7F43u); /* 0x14EE3E move.b */
        d1 = (d1 & 0xFFFFFF00u) | ((d1 & 0xFFFFu) & 0x30u); /* 0x14EE42 andi.w #$30 */
        if ((d1 & 0xFFFFu) != 0u)                /* 0x14EE46 beq */
            wr16(m, a5 + 0x3732u, 1u);           /* 0x14EE4A */
    }
    r->d[1] = d1;
    r->d[0] = wset(r->d[0], rd16(m, a5 + 0x3732u)); /* 0x14EE50 tst.w $3732(a5) */
    r->a[7] += 4u;                               /* rts */
    return (int16_t)rd16(m, a5 + 0x3732u) != 0;
}

/* 0x000D9C: interpolate 0x18-byte colour records from (A0) to (A1) into the
 * 0x410000 buffer at A5-relative index D6, shifted right by D6 (the shift). */
static void h_000D9C(const f3mem_t *m, uint32_t *pa0, uint32_t *pa1, uint32_t shift,
                     uint32_t count, uint32_t d6)
{
    uint32_t a2 = 0x00410000u + d6;              /* 0x000D9C lea.l $410000.l,a2 */
    uint32_t d7 = (uint16_t)(count - 1u);
    uint32_t a0 = *pa0, a1 = *pa1;

    for (;;) {
        uint32_t d0 = rd32(m, a0), d1, d2, d3, d4, d5;

        a0 += 4u;                                /* 0x000DAA move.l (a0)+,d0 */
        d1 = d0;
        d2 = d0;
        d3 = rd32(m, a1);                        /* 0x000DB0 move.l (a1)+,d3 */
        a1 += 4u;
        d4 = d3;
        d5 = d3;
        d0 &= 0x00FF0000u;                       /* 0x000DB6 andi.l #$ff0000 */
        wr32(m, a2, d0);                         /* 0x000DBC */
        d3 &= 0x00FF0000u;                       /* 0x000DBE */
        d3 -= d0;                                /* 0x000DC4 */
        d3 = (uint32_t)((int32_t)d3 >> (shift & 0x3Fu)); /* 0x000DC6 asr.l */
        wr32(m, a2 + 0x0Cu, d3);                 /* 0x000DC8 */
        d1 &= 0x0000FF00u;                       /* 0x000DCC andi.l #$ff00 */
        d1 <<= 8;                                /* 0x000DD2 lsl.l #$8 */
        wr32(m, a2 + 0x04u, d1);                 /* 0x000DD4 */
        d4 &= 0x0000FF00u;                       /* 0x000DD8 */
        d4 <<= 8;                                /* 0x000DDE */
        d4 -= d1;                                /* 0x000DE0 */
        d4 = (uint32_t)((int32_t)d4 >> (shift & 0x3Fu)); /* 0x000DE2 asr.l */
        wr32(m, a2 + 0x10u, d4);                 /* 0x000DE4 */
        d2 &= 0x000000FFu;                       /* 0x000DE8 andi.l #$ff */
        d2 = (d2 << 16) | (d2 >> 16);            /* 0x000DEE swap d2 */
        wr32(m, a2 + 0x08u, d2);                 /* 0x000DF0 */
        d5 &= 0x000000FFu;                       /* 0x000DF4 */
        d5 = (d5 << 16) | (d5 >> 16);            /* 0x000DFA swap d5 */
        d5 -= d2;                                /* 0x000DFC */
        d5 = (uint32_t)((int32_t)d5 >> (shift & 0x3Fu)); /* 0x000DFE asr.l */
        wr32(m, a2 + 0x14u, d5);                 /* 0x000E00 */
        a2 += 0x18u;                             /* 0x000E04 */
        d7 = (uint16_t)(d7 - 1u);                /* 0x000E08 dbra */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }
    *pa0 = a0;
    *pa1 = a1;
}

/* 0x000D54: take a free slot of the 32-entry 0x416180 DMA table and start the
 * interpolate. Returns the slot pointer, or -1 when the table is full. */
static uint32_t h_000D54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7;
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t a2 = r->a[2], a3 = 0x00416180u;     /* 0x000D5C lea.l $416180.l,a3 */
    uint32_t ret;

    d7 = 0x1Fu;                                  /* 0x000D62 moveq #$1f,d7 */
    d6 = 0u;                                     /* 0x000D64 moveq #$0,d6 */
    for (;;) {
        if (rd16(m, a3) == 0u) {                 /* 0x000D66 tst.w (a3) ; bne $d82 */
            wr16(m, a3, (uint16_t)d2);           /* 0x000D6A move.w d2,(a3) */
            if ((uint16_t)d2 == 0u) {            /* 0x000D6C beq.b $d8e */
                ret = 0xFFFFFFFFu;
                break;
            }
            d5 = (uint16_t)(1u << (d1 & 0x3Fu)); /* 0x000D6E/0x000D70 lsl.w d1,d5 */
            wr16(m, a3 + 2u, (uint16_t)d5);      /* 0x000D72 */
            wr16(m, a3 + 4u, (uint16_t)d0);      /* 0x000D76 */
            h_000D9C(m, &a0, &a1, d1, d2, d6);   /* 0x000D7A jsr $d9c(pc) */
            ret = a3;                            /* 0x000D7E movea.l a3,a0 */
            break;
        }
        d6 = (uint16_t)(d6 + 0x300u);            /* 0x000D82 addi.w #$300,d6 */
        a3 += 6u;                                /* 0x000D86 lea.l $6(a3),a3 */
        d7 = (uint16_t)(d7 - 1u);                /* 0x000D8A dbra d7,$d66 */
        if ((uint16_t)d7 == 0xFFFFu) {
            ret = 0xFFFFFFFFu;                   /* 0x000D8E/0x000D90 */
            break;
        }
    }
    r->d[0] = d0;                                /* 0x000D92 movem.l (a7)+,d0-d7/a1-a3 */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    return ret;
}

/* 0x000E0E: five-long argument wrapper around 0x000D54. */
static void h_000E0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t a6;

    r->a[7] -= 4u;                               /* 0x000E0E link.w a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    a6 = r->a[7];
    r->a[7] -= 16u;                              /* 0x000E12 movem.l d1-d2/a0-a1 */
    wr32(m, r->a[7], a0);
    wr32(m, r->a[7] + 4u, a1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d1);
    r->a[0] = rd32(m, a6 + 0x08u);               /* 0x000E16 movea.l $8(a6),a0 */
    r->a[1] = rd32(m, a6 + 0x0Cu);               /* 0x000E1A movea.l $c(a6),a1 */
    r->d[0] = rd32(m, a6 + 0x10u);               /* 0x000E1E */
    r->d[1] = rd32(m, a6 + 0x14u);               /* 0x000E22 */
    r->d[2] = rd32(m, a6 + 0x18u);               /* 0x000E26 */
    r->a[0] = h_000D54(m, r);                    /* 0x000E2A jsr $d54.w */
    r->d[0] = r->a[0];                           /* 0x000E2E move.l a0,d0 */
    d1 = rd32(m, r->a[7] + 12u);                 /* 0x000E30 movem.l (a7)+,d1-d2/a0-a1 */
    d2 = rd32(m, r->a[7] + 8u);
    a0 = rd32(m, r->a[7] + 0u);
    a1 = rd32(m, r->a[7] + 4u);
    r->a[7] += 16u;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[6] = rd32(m, r->a[7]);                  /* 0x000E34 unlk a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                               /* 0x000E36 rts */
}

/* 0x14E402: every 4th frame start one palette fade with the 0x14E44E pair. */
static void h_14E402(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;

    wr16(m, a5 + 0x3734u, (uint16_t)(rd16(m, a5 + 0x3734u) - 1u)); /* 0x14E402 */
    if ((int16_t)rd16(m, a5 + 0x3734u) > 0) {    /* 0x14E406 bgt.w $14e44c */
        r->a[7] += 4u;
        return;
    }
    d0 = rd16(m, a5 + 0x3736u) & 1u;             /* 0x14E40A/0x14E40E andi.w #$1 */
    wr16(m, a5 + 0x3734u, 4u);                   /* 0x14E412 */
    wr16(m, a5 + 0x3736u, (uint16_t)(rd16(m, a5 + 0x3736u) + 1u)); /* 0x14E418 */
    d1 = rd32(m, 0x0014E44Eu + d0 * 4u);         /* 0x14E41C */
    d2 = rd32(m, 0x0014E452u + d0 * 4u);         /* 0x14E424 */
    push_long(m, r, 0x00000010u);                /* 0x14E42C move.l #$10,-(a7) */
    push_long(m, r, 0x00000002u);                /* 0x14E432 move.l #$2,-(a7) */
    push_long(m, r, 0x00000800u);                /* 0x14E438 move.l #$800,-(a7) */
    push_long(m, r, d2);                         /* 0x14E43E */
    push_long(m, r, d1);                         /* 0x14E440 */
    push_long(m, r, 0x0014E448u);                /* 0x14E442 jsr $e0e.l */
    h_000E0E(m, r);
    r->a[7] += 20u;                              /* 0x14E448 lea.l $14(a7),a7 */
    r->a[7] += 4u;                               /* 0x14E44C rts */
}

/* 0x14EA80: push the three 0x1D04-pool sprite records of this HUD column. */
static void h_14EA80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, d0;
    int i;

    /* the three pushes differ only in the A5 index of the first word, the Y
     * origin and the sprite pointer */
    static const uint16_t ytab[3] = { 0x0010u, 0x0070u, 0x00D0u };
    static const uint32_t ptr[3] = { 0x00050A32u, 0x0004C89Au, 0x00048FD2u };

    for (i = 0; i < 3; i++) {
        uint32_t idxofs = (i == 0) ? 0x3750u : (i == 1) ? 0x3756u : 0x375Cu;

        d0 = rd16(m, a5 + idxofs);
        if (rd16(m, a5 + 0x1CF2u) == 0u)          /* tst.w $1cf2(a5) ; beq */
            continue;
        a0 = rd32(m, a5 + 0x1D04u);              /* movea.l $1d04(a5),a0 */
        wr16(m, a0 - 2u, 0u);
        wr16(m, a0 - 4u, 0u);
        if (i == 0)
            wr16(m, a0 - 6u, rd16(m, 0x0014EA96u + s16((uint16_t)d0) * 2u)); /* $8e(a16,d0.w*2) */
        else if (i == 1)
            wr16(m, a0 - 6u, rd16(m, 0x0014EB2Au + s16((uint16_t)d0) * 2u)); /* $14eb2a(pc,d0.w) */
        else
            wr16(m, a0 - 6u, rd16(m, 0x0014EB2Eu + s16((uint16_t)d0) * 2u)); /* $14eb2e(pc,d0.w) */
        wr16(m, a0 - 8u, 0x0034u);
        wr16(m, a0 - 10u, ytab[i]);
        wr16(m, a0 - 12u, 0u);
        wr16(m, a0 - 14u, 0u);
        wr32(m, a0 - 18u, ptr[i]);
        a0 -= 18u;
        wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a0);
        r->a[0] = a0;
    }
    r->a[7] += 4u;
}

/* 0x14EB32: same for the 0x1D08 pool, with two-word sprite ids. */
static void h_14EB32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, d0, d1;
    int i;

    static const uint32_t longtab[3] = { 0x0014EBEEu, 0x0014EC2Eu, 0x0014EC6Eu };
    static const uint16_t ytab[3] = { 0x0010u, 0x0070u, 0x00D0u };

    for (i = 0; i < 3; i++) {
        uint32_t dofs = (i == 0) ? 0x3752u : (i == 1) ? 0x3758u : 0x375Eu;
        uint32_t iofs = (i == 0) ? 0x3750u : (i == 1) ? 0x3756u : 0x375Cu;

        d0 = rd16(m, a5 + dofs);
        d1 = rd16(m, a5 + iofs);
        if (rd16(m, a5 + 0x1CF4u) == 0u)          /* tst.w $1cf4(a5) ; beq */
            continue;
        a0 = rd32(m, a5 + 0x1D08u);              /* movea.l $1d08(a5),a0 */
        wr16(m, a0 - 2u, 0u);
        wr16(m, a0 - 4u, 0u);
        wr16(m, a0 - 6u, rd16(m, 0x0014EBEAu + s16((uint16_t)d1) * 2u)); /* 14ebea(pc,d1.w) */
        wr16(m, a0 - 8u, 0x0020u);
        wr16(m, a0 - 10u, ytab[i]);
        wr16(m, a0 - 12u, 0u);
        wr16(m, a0 - 14u, 0u);
        wr32(m, a0 - 18u, rd32(m, longtab[i] + s16((uint16_t)d0) * 4u));
        a0 -= 18u;
        wr16(m, a5 + 0x1CF4u, (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
        wr32(m, a5 + 0x1D08u, a0);
        r->a[0] = a0;
    }
    r->a[7] += 4u;
}

/* 0x14ECAE: rotate the 0x16 sprite id every 4th frame into the 0x1D00 pool. */
static void h_14ECAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, d0;

    wr16(m, a5 + 0x3762u, (uint16_t)(rd16(m, a5 + 0x3762u) - 1u)); /* 0x14ECAE */
    if ((int16_t)rd16(m, a5 + 0x3762u) <= 0) {   /* 0x14ECB2 bgt.w */
        wr16(m, a5 + 0x3762u, 4u);               /* 0x14ECB6 */
        wr16(m, a5 + 0x3764u, (uint16_t)(rd16(m, a5 + 0x3764u) + 1u)); /* 0x14ECBC */
        if ((uint16_t)rd16(m, a5 + 0x3764u) > 0x000Du)  /* 0x14ECC0 cmpi.w #$d ; bls */
            wr16(m, a5 + 0x3764u, 0u);           /* 0x14ECCA */
    }
    d0 = rd16(m, a5 + 0x3764u);                  /* 0x14ECD0 */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {           /* 0x14ECD4 tst.w $1cf0 ; beq */
        a0 = rd32(m, a5 + 0x1D00u);              /* 0x14ECDA */
        wr16(m, a0 - 2u, 0u);
        wr16(m, a0 - 4u, 0u);
        wr16(m, a0 - 6u, 0x0016u);
        wr16(m, a0 - 8u, 0u);
        wr16(m, a0 - 10u, 0x0008u);
        wr16(m, a0 - 12u, 0u);
        wr16(m, a0 - 14u, 0u);
        wr32(m, a0 - 18u, rd32(m, 0x0014ED04u + s16((uint16_t)d0) * 4u)); /* 14ed04(pc,d0.w) */
        a0 -= 18u;
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);
        r->a[0] = a0;
    }
    r->a[7] += 4u;
}

int Ea_14E4EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp0 = r->a[7];
    uint32_t d0, d1, d2;
    uint16_t inner = 0u, outer = 0u;             /* the two word slots on the stack */

    /* 0x14E4EC movem.l d0-d2/a0,-(a7) + 2 words of locals */
    r->a[7] = sp0 - 20u;
    wr32(m, sp0 - 16u, r->d[0]);
    wr32(m, sp0 - 12u, r->d[1]);
    wr32(m, sp0 - 8u, r->d[2]);
    wr32(m, sp0 - 4u, r->a[0]);
    wr16(m, sp0 - 18u, 0u);                      /* 0x14E4F0 move.w #$0,-(a7) */
    wr16(m, sp0 - 20u, 0u);                      /* 0x14E4F4 move.w #$0,-(a7) */

    for (;;) {
        push_long(m, r, 0x0014E4FCu);            /* 0x14E4F8 bsr.w $14ee18 */
        if (h_14EE18(m, r) != 0)                 /* 0x14E4FC bne.w $14e568 */
            goto done;
        push_long(m, r, 0x0014E504u);            /* 0x14E500 bsr.w $14e402 */
        h_14E402(m, r);
        push_long(m, r, 0x0014E508u);            /* 0x14E504 bsr.w $14ea80 */
        h_14EA80(m, r);
        push_long(m, r, 0x0014E50Cu);            /* 0x14E508 bsr.w $14eb32 */
        h_14EB32(m, r);
        push_long(m, r, 0x0014E512u);            /* 0x14E50C bsr.w $14ecae */
        h_14ECAE(m, r);
        /* 0x14E510 trap #$5 - a task yield, no register or memory effect here */
        inner = (uint16_t)(inner - 1u);          /* 0x14E512 subq.w #$1,(a7) */
        if ((int16_t)inner > 0)                  /* 0x14E514 bgt.b $14e4f8 */
            continue;
        inner = 4u;                              /* 0x14E516 move.w #$4,(a7) */
        d0 = outer;                              /* 0x14E51A move.w $2(a7),d0 */
        if ((uint16_t)d0 == 8u)                  /* 0x14E51E cmpi.w #$8,d0 ; beq */
            break;
        if (rd16(m, a5 - 0x7EC2u) == 0u) {       /* 0x14E526 tst.w ; bne $14e54a */
            uint32_t a0 = 0x00626230u;           /* 0x14E52E lea.l $626230.l,a0 */
            uint32_t n = 0u;                     /* 0x14E534 move.w #$0,d1 */
            uint16_t d2v = rd16(m, 0x0014E570u + s16((uint16_t)d0) * 2u); /* 0x14E538 */

            do {                                 /* 0x14E540 move.w d2,(a0)+ ; dbra d1 */
                wr16(m, a0, d2v);
                a0 += 2u;
                n = (uint16_t)(n - 1u);
            } while ((uint16_t)n != 0xFFFFu);
        } else {
            uint32_t a0 = 0x006263D0u;           /* 0x14E54A lea.l $6263d0.l,a0 */
            uint32_t n = 0u;
            uint16_t d2v = rd16(m, 0x0014E570u + s16((uint16_t)d0) * 2u); /* 0x14E554 */

            do {                                 /* 0x14E55C move.w d2,-(a0) ; dbra d1 */
                a0 -= 2u;
                wr16(m, a0, d2v);
                n = (uint16_t)(n - 1u);
            } while ((uint16_t)n != 0xFFFFu);
        }
        outer = (uint16_t)(outer + 1u);          /* 0x14E562 addq.w #$1,$2(a7) */
    }

done:
    /* 0x14E568 addq.w #$4,a7 ; 0x14E56A movem.l (a7)+,d0-d2/a0 */
    d0 = rd32(m, sp0 - 16u);
    d1 = rd32(m, sp0 - 12u);
    d2 = rd32(m, sp0 - 8u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = rd32(m, sp0 - 4u);
    r->a[7] = sp0 + 4u;                          /* 0x14E56E rts */
    return 0;
}
