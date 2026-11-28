/* ROM 0x137010: per-frame blink of the "PRESS START"-style banner - every 5
 * frames flip the +0x04 tile index (0xF7FF = the blank sentinel skips the
 * tick) and mirror the new index at 0x626230 (A5-0x7EC2 clear) or 0x6262C0
 * (set), then queue the two 0x12C348 glyph banner strings via 0x137F66. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits, as MAME's 68000 core
 * does (captures show D0.w results landing in a non-zero upper half). */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* One character record from the 0x12C4EE-style table is 16 bytes; this picks
 * the per-glyph x advance helpers of 0x12C4EE/0x12CAEE/0x12D0EE. */
static uint16_t glyph_adv(const f3mem_t *m, uint32_t par, uint8_t ch, uint32_t field)
{
    int16_t off = (int16_t)((int16_t)(int8_t)ch - 0x20);
    off = (int16_t)(off << 4);
    return rd16(m, par + field + (uint32_t)(int32_t)off);
}

/* 0x12C40A: emit one sprite-queue record per character of the NUL-terminated
 * string at A1, using the glyph table A0 and the crate at A6. */
static void Sub_12C40A(const f3mem_t *m, uint32_t a1, uint32_t a0,
                       uint16_t arg_c, uint16_t arg_e, uint16_t arg_10,
                       uint16_t arg_12, uint16_t arg_14, uint16_t arg_16)
{
    uint32_t a5 = 0x408000u;                      /* A5 = F3_A5 for this object */
    uint32_t d0 = arg_c, d1 = arg_e;
    uint16_t d2 = (uint16_t)(~(arg_12) & 0xFFu);
    uint32_t d4, d6, a2, a3;

    d2 = (uint16_t)(d2 + 1u);                     /* 0x12C420 addq.w #1,d2 */

    for (;;) {
        uint8_t ch = rd8(m, a1);                  /* 0x12C422 move.b (a1)+,d4 */
        a1 += 1u;
        if (ch == 0u)                             /* 0x12C424 beq $12C48A */
            return;

        d4 = (uint32_t)(int32_t)(int16_t)(int8_t)ch; /* 0x12C428 ext.w d4 */
        d4 = (uint16_t)(d4 - 0x20u);              /* 0x12C42A subi.w #$20 */
        d4 = (uint16_t)(d4 << 4);                 /* 0x12C42E lsl.w #4 */
        a2 = a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4; /* 0x12C430 */

        d4 = rd16(m, a2 + 0x4u);                  /* 0x12C434 move.w $4(a2),d4 */
        d4 = (uint32_t)((int32_t)(int16_t)(uint16_t)d4
                        * (int32_t)(int16_t)d2);  /* 0x12C438 muls.w d2,d4 */
        d4 = (uint32_t)((int32_t)d4 >> 8);        /* 0x12C43A asr.l #8 */
        d4 = (uint16_t)(d4 + (uint16_t)d0);       /* 0x12C43C add.w d0,d4 */

        d6 = (uint32_t)(arg_16 & 7u);             /* 0x12C43E/0x12C442 */
        a3 = a5 + 0x1CF0u + (uint32_t)((int32_t)(int16_t)(uint16_t)d6 * 2);
        if (rd16(m, a3) != 0u) {                  /* 0x12C44E tst.w/beq */
            wr16(m, a3, (uint16_t)(rd16(m, a3) - 1u)); /* 0x12C452 subq.w */
            a3 = a5 + 0x1D00u + (uint32_t)((int32_t)(int16_t)(uint16_t)d6 * 4);
            d6 = a3;                              /* 0x12C45C move.l a3,d6 */
            a3 = rd32(m, a3);                     /* 0x12C45E movea.l (a3),a3 */
            a3 -= 2u; wr16(m, a3, 0u);            /* 0x12C460 clr.w -(a3) */
            a3 -= 2u; wr16(m, a3, 0u);            /* 0x12C462 */
            a3 -= 2u; wr16(m, a3, arg_10);        /* 0x12C464 */
            a3 -= 2u; wr16(m, a3, (uint16_t)d1);  /* 0x12C468 */
            a3 -= 2u; wr16(m, a3, (uint16_t)d4);  /* 0x12C46A */
            a3 -= 2u; wr16(m, a3, arg_12);        /* 0x12C46C */
            a3 -= 2u; wr16(m, a3, arg_14);        /* 0x12C470 */
            a3 -= 4u; wr32(m, a3, rd32(m, a2));   /* 0x12C474 move.l (a2),-(a3) */
            wr32(m, d6, a3);                      /* 0x12C476 move.l a3,(d6.l) */
        }

        d4 = rd16(m, a2 + 0x8u);                  /* 0x12C47A move.w $8(a2),d4 */
        d4 = (uint32_t)((int32_t)(int16_t)(uint16_t)d4
                        * (int32_t)(int16_t)d2);  /* 0x12C47E muls.w d2,d4 */
        d4 = d4 << 8;                             /* 0x12C480 asl.l #8 */

        /* 0x12C482..0x12C486: swap d0 ; add.l d4,d0 ; swap d0 -> the low word
         * advances and the high word takes the carry's low half. */
        {
            uint32_t t = (d0 << 16) | (d0 >> 16);
            t += d4;
            d0 = (t << 16) | (t >> 16);
        }
    }
}

/* 0x12C48C / 0x12C4BE: sum the string's +8 advance, scale it by the +0x12
 * blend word and subtract (half of) it from the +0x0C start column, then run
 * 0x12C40A. */
static void Sub_12C48C(const f3mem_t *m, uint32_t a1, uint32_t a0, int halve,
                       uint16_t arg_c, uint16_t arg_e, uint16_t arg_10,
                       uint16_t arg_12, uint16_t arg_14, uint16_t arg_16)
{
    uint32_t a2 = a1;
    uint16_t d0 = 0u;
    uint16_t d1;
    uint32_t t;

    for (;;) {
        uint8_t ch = rd8(m, a2);                  /* 0x12C490 move.b (a2)+,d1 */
        a2 += 1u;
        if (ch == 0u)                             /* 0x12C492 beq */
            break;
        d1 = (uint16_t)(int16_t)(int8_t)ch;       /* 0x12C496 ext.w */
        d1 = (uint16_t)(d1 - 0x20u);              /* 0x12C498 subi.w #$20 */
        d1 = (uint16_t)(d1 << 4);                 /* 0x12C49C lsl.w #4 */
        d0 = (uint16_t)(d0 + glyph_adv(m, a0, ch, 0x8u)); /* 0x12C49E add.w */
    }

    d1 = (uint16_t)(~(arg_12) & 0xFFu);           /* 0x12C4A4..0x12C4AE */
    d1 = (uint16_t)(d1 + 1u);
    t = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1); /* 0x12C4B0 */
    t = (uint32_t)((int32_t)t >> 8);              /* 0x12C4B2 asr.l #8 */
    if (halve)
        t = (uint32_t)((int32_t)t >> 1);          /* 0x12C4B4 asr.l #1 */
    arg_c = (uint16_t)(arg_c - (uint16_t)t);      /* 0x12C4B6 sub.w d0,$c(a6) */

    Sub_12C40A(m, a1, a0, arg_c, arg_e, arg_10, arg_12, arg_14, arg_16);
}

/* 0x12C348: glyph-string queue dispatcher. Mode & 0xF picks a {routine, table}
 * pair from the 8-byte records at 0x12C38A (indices 9-15 are null). All of
 * D0-D7/A0-A3 are saved and restored, so only memory changes. */
static void Sub_12C348(const f3mem_t *m, uint32_t src, uint16_t arg_c,
                       uint16_t arg_e, uint16_t arg_10, uint16_t arg_12,
                       uint16_t arg_14, uint16_t arg_16, uint16_t mode)
{
    static const uint32_t code[16] = {
        0x12C40Au, 0x12C48Cu, 0x12C4BEu, 0x12C40Au, 0x12C48Cu, 0x12C4BEu,
        0x12C40Au, 0x12C48Cu, 0x12C4BEu, 0u, 0u, 0u, 0u, 0u, 0u, 0u
    };
    unsigned idx = (unsigned)(mode & 0xFu);
    uint32_t par = 0x12C4EEu + 0x600u * (uint32_t)(idx / 3u);

    if (src == 0u)                                /* 0x12C350 tst.l/beq */
        return;
    if (code[idx] == 0u)                          /* 0x12C364 tst.l/beq */
        return;

    if (code[idx] == 0x12C40Au)
        Sub_12C40A(m, src, par, arg_c, arg_e, arg_10, arg_12, arg_14, arg_16);
    else
        Sub_12C48C(m, src, par, code[idx] == 0x12C48Cu, arg_c, arg_e,
                   arg_10, arg_12, arg_14, arg_16);
}

/* 0x137F66: queue the two banner strings through the 0x12C348 dispatcher.
 * Bails out when the sprite queue lock A5+0x34FE is set. */
static void Sub_137F66(const f3mem_t *m)
{
    if (rd16(m, 0x408000u + 0x34FEu) != 0u)       /* 0x137F66 tst.w/beq */
        return;
    Sub_12C348(m, 0x00138890u, 0x00A0u, 0x0040u, 0x001Cu, 0x0000u,
               0x0080u, 0x0000u, 0x0001u);        /* 0x137F70..0x137F92 */
    Sub_12C348(m, 0x0013889Au, 0x00A0u, 0x0060u, 0x001Cu, 0x0000u,
               0x0000u, 0x0000u, 0x0001u);        /* 0x137F9C..0x137FBE */
}


int Ea_137010(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], a0 = r->a[0];
    uint16_t cnt;

    if (rd16(m, a4 + 0x04u) == 0xF7FFu)             /* 0x137010 cmpi.w #$f7ff */
        goto tail;                                  /* 0x137016 beq.w $13705e */

    cnt = (uint16_t)(rd16(m, a4) - 1u);             /* 0x13701A subq.w #1,(a4) */
    wr16(m, a4, cnt);
    if ((int16_t)cnt > 0)                           /* 0x13701C bgt.w $13705e */
        goto tail;

    wr16(m, a4, 4u);                                /* 0x137020 move.w #$4,(a4) */
    wr16(m, a4 + 0x04u,                             /* 0x137024 subi.w #$ff */
         (uint16_t)(rd16(m, a4 + 0x04u) - 0x00FFu));
    d0 = wset(d0, rd16(m, a4 + 0x04u));             /* 0x13702A move.w $4(a4),d0 */

    if (rd16(m, a5 - 0x7EC2u) != 0u) {              /* 0x13702E bne.w $13704c */
        a0 = 0x006262C0u;                           /* 0x13704C lea.l $6262c0.l,a0 */
        d1 = wset(d1, 0u);                     /* 0x137052 move.w #$0,d1 */
        d2 = wset(d2, (uint16_t)d0);           /* 0x137056 move.w d0,d2 */
        cnt = (uint16_t)d1;
        for (;;) {
            a0 -= 2u;                               /* 0x137058 move.w d2,-(a0) */
            wr16(m, a0, (uint16_t)d2);
            cnt = (uint16_t)(cnt - 1u);             /* 0x13705A dbra d1 */
            if (cnt == 0xFFFFu)
                break;
        }
        d1 = wset(d1, cnt);
    } else {
        a0 = 0x00626230u;                           /* 0x137036 lea.l $626230.l,a0 */
        d1 = wset(d1, 0u);                     /* 0x13703C move.w #$0,d1 */
        d2 = wset(d2, (uint16_t)d0);           /* 0x137040 move.w d0,d2 */
        cnt = (uint16_t)d1;
        for (;;) {
            wr16(m, a0, (uint16_t)d2);              /* 0x137042 move.w d2,(a0)+ */
            a0 += 2u;
            cnt = (uint16_t)(cnt - 1u);             /* 0x137044 dbra d1 */
            if (cnt == 0xFFFFu)
                break;
        }
        d1 = wset(d1, cnt);
    }

tail:
    Sub_137F66(m);                                  /* 0x13705E bsr.w $137f66 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                              /* 0x137062 rts */
    return 0;
}
