/* ROM 0x0C61D2: walk the nibble table pointed at by A5+0x1BB8 over the entry
 * range [A5+0x1BFA, A5+0x1BAC) and add its two signed 2-bit deltas per nibble
 * into the 16-bit accumulators at A5+0x1BF6 (first field) and A5+0x1BF8
 * (second field).  Going forward the deltas are added, going backward they are
 * subtracted; equal indices change nothing.
 *
 *   0C61D2  moveq #0,D2 ; moveq #0,D3
 *   0C61D6  A0 = long at A5+0x1BB8 (table of nibbles, 2 fields each)
 *   0C61DA  D0.w = word at A5+0x1BAC (upper index) ; D1.w = word at A5+0x1BFA
 *   0C61E2  cmp.w D0,D1 ; beq end ; bhi.w backward
 *   0C61EA  D0.w = upper-lower-1 (dbra count), D1 = lower*4 (start bit offset)
 *   0C61F6  D4 = bfexts (A0){D1:2} ; D2.w += D4.w ; D1 += 2
 *   0C61FE  D4 = bfexts (A0){D1:2} ; D3.w += D4.w ; D1 += 2 ; dbra D0
 *   0C620C  backward: same with exg D0,D1 and sub.w D4,D2/D3
 *   0C622E  A5+0x1BF6 += D2.w ; A5+0x1BF8 += D3.w ; rts
 *
 * The bit-field extracts are the register-offset form (ext word 0x4842:
 * dest D4, bit 11 set, offset register number D1, width 2).  Capstone/Ghidra
 * print it as "{1:2}" because they render the offset-register number as if it
 * were an immediate offset; the loop's D1 bit-offset arithmetic (index*4, +2
 * per field) is what identifies it as a register offset.  Memory bit fields
 * are numbered from the MSB of the byte at A0, so each nibble yields the
 * high 2 bits into D2 and the low 2 bits into D3, sign-extended. */
#include "ea_auto.h"

/* BFEXTS (base){bit:2},Dn for a memory operand: two bits starting at bit
 * `bit` counted from the MSB of the byte at `base`, sign-extended to 32 bits
 * (0..3 -> 0,1,-2,-1).  Same semantics as the 68020 signed bit-field
 * extract, offset register form, with width 2. */
static int32_t ea_bfexts2(const f3mem_t *m, uint32_t base, uint32_t bit)
{
    uint8_t  b = rd8(m, base + (bit >> 3));
    uint32_t v = (uint32_t)(b >> (6u - (bit & 7u))) & 3u;  /* b7..b0 from MSB */

    if (v & 2u)
        v |= ~3u;                                          /* sign bit = bit 1 */
    return (int32_t)v;
}

int Ea_0C61D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2, d3, d4 = r->d[4];

    d2 = 0u;                                             /* 0x0C61D2 moveq */
    d3 = 0u;                                             /* 0x0C61D4 moveq */
    a0 = rd32(m, a5 + 0x1BB8u);                          /* 0x0C61D6 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 + 0x1BACu);     /* 0x0C61DA move.w */
    d1 = (d1 & 0xFFFF0000u) | rd16(m, a5 + 0x1BFAu);     /* 0x0C61DE move.w */

    if ((uint16_t)d1 == (uint16_t)d0)                    /* 0x0C61E2 cmp.w */
        goto done;                                       /* 0x0C61E4 beq */
    if ((uint16_t)d1 > (uint16_t)d0)                     /* 0x0C61E6 bhi.w */
        goto backward;                                   /* -> 0x0C620C */

    /* 0x0C61EA: upper index ahead of the current one: add the deltas. */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - (uint16_t)d1);
    d1 &= 0xFFFFu;                                       /* 0x0C61EC andi.l */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* 0x0C61F2 */
    d1 <<= 2;                                            /* 0x0C61F4 lsl.l */

    for (;;) {                                           /* 0x0C61F6 */
        d4 = (uint32_t)ea_bfexts2(m, a0, d1);            /* bfexts (A0){D1:2} */
        d2 = (d2 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d2 + (uint16_t)d4);    /* 0x0C61FA add.w */
        d1 += 2u;                                        /* 0x0C61FC addq.l */
        d4 = (uint32_t)ea_bfexts2(m, a0, d1);            /* 0x0C61FE bfexts */
        d3 = (d3 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d3 + (uint16_t)d4);    /* 0x0C6202 add.w */
        d1 += 2u;                                        /* 0x0C6204 addq.l */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d0 - 1u);              /* 0x0C6206 dbra */
        if ((uint16_t)d0 != 0xFFFFu)
            continue;
        break;
    }
    goto done;                                           /* 0x0C620A bra */

backward:
    /* 0x0C620C: the current index is ahead of the target: subtract. */
    {
        uint32_t t = d0;                                 /* 0x0C620C exg.l */
        d0 = d1;
        d1 = t;
    }
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - (uint16_t)d1);
    d1 &= 0xFFFFu;                                       /* 0x0C6210 andi.l */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* 0x0C6216 */
    d1 <<= 2;                                            /* 0x0C6218 lsl.l */

    for (;;) {                                           /* 0x0C621A */
        d4 = (uint32_t)ea_bfexts2(m, a0, d1);            /* bfexts (A0){D1:2} */
        d2 = (d2 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d2 - (uint16_t)d4);    /* 0x0C621E sub.w */
        d1 += 2u;                                        /* 0x0C6220 addq.l */
        d4 = (uint32_t)ea_bfexts2(m, a0, d1);            /* 0x0C6222 bfexts */
        d3 = (d3 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d3 - (uint16_t)d4);    /* 0x0C6226 sub.w */
        d1 += 2u;                                        /* 0x0C6228 addq.l */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((uint16_t)d0 - 1u);              /* 0x0C622A dbra */
        if ((uint16_t)d0 != 0xFFFFu)
            continue;
        break;
    }

done:
    /* 0x0C622E: fold the two accumulators into Work RAM, in ROM order. */
    wr16(m, a5 + 0x1BF6u,
         (uint16_t)(rd16(m, a5 + 0x1BF6u) + (uint16_t)d2));
    wr16(m, a5 + 0x1BF8u,
         (uint16_t)(rd16(m, a5 + 0x1BF8u) + (uint16_t)d3));

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[7] += 4u;                                       /* rts pops the PC */
    return 0;
}
