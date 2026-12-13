/* ROM 0x0BE0E8: spawn the records of the ROM template list pointed at by the
 * cursor 0x41B91C. While that cursor's +0x0C word is not below A5+0x1C04 the
 * node is handed to 0x0CD666 (pool allocation) and the cursor steps 0x10; the
 * cursor is written back. When A5+0x1C04 is negative the routine continues in
 * its tail 0x0BE130: pick a template table by 0x0C5778 (word A5-0x6104),
 * copy every node of the 0x0BE1B6 entry into fresh 0xBE090 slots, and finally
 * flag the 0x0BE1D6 entry's nodes one by one in the bit array at A5-0x84E. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* cmp2.w: C set (=bcs taken) when the value is outside the bounds pair at
 * addr (reversed range when lo > hi; equal to a bound counts as inside). */
static int cmp2_out(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* 0x0BE090: claim the next free 0x20-byte slot of the 16-slot ring at
 * 0x41D964 (round robin from the index at 0x41D922), publish it in the count
 * 0x41D920 and the list at 0x41D924. Returns the slot, or 0 when all are busy. */
static uint32_t Sub_0BE090(const f3mem_t *m)
{
    uint32_t a0 = 0x0041D964u;                       /* 0x0BE094 lea.l $41d964.l,a0 */
    uint16_t d0 = rd16(m, 0x0041D922u);              /* 0x0BE09A move.w $41d922.l,d0 */
    uint16_t d1 = 0x000Fu;                           /* 0x0BE0A0 moveq #$f,d1 */
    uint16_t d2;

    for (;;) {
        d0 = (uint16_t)((d0 + 1u) & 0x000Fu);        /* 0x0BE0A2/0x0BE0A4 */
        d2 = (uint16_t)(d0 << 5);                    /* 0x0BE0A8 lsl.w #$5,d2 */
        if (rd8(m, a0 + (uint32_t)(int32_t)(int16_t)d2) == 0u) /* 0x0BE0AC */
            break;
        if (d1 == 0u)                                /* 0x0BE0B2 dbra d1 */
            return 0u;                               /* 0x0BE0B6 clr.l $18(a7) */
        d1--;
    }

    a0 += (uint32_t)(int32_t)(int16_t)d2;            /* 0x0BE0C0 adda.w d2,a0 */
    wr16(m, 0x0041D922u, d0);                        /* 0x0BE0C2 */
    wr16(m, 0x0041D920u, (uint16_t)(rd16(m, 0x0041D920u) + 1u)); /* 0x0BE0C8 */
    d0 = rd16(m, 0x0041D920u);                       /* 0x0BE0D4 */
    wr32(m, 0x0041D924u + (uint32_t)d0 * 4u, a0);    /* 0x0BE0DA move.l a0,(a1,d0.w*4) */
    return a0;                                       /* 0x0BE0DE move.l a0,$18(a7) */
}

/* 0x0C5778: clamp the word at A5-0x6104 into the signed bounds pair {0, 9} at
 * 0x0C5774/0x0C5776 (the cmp2's d16(pc) is based on its displacement word
 * 0x0C5780, not on its register word: $c5772 in a disassembly is 2 too low). */
static uint16_t Sub_0C5778(const f3mem_t *m, uint32_t a5)
{
    uint16_t d0 = rd16(m, a5 - 0x6104u);             /* 0x0C5778 move.w -$6104(a5),d0 */

    if (cmp2_out(m, 0x000C5774u, d0)) {              /* 0x0C577C cmp2.w $c5774(pc),d0 */
        if ((int16_t)d0 > (int16_t)rd16(m, 0x000C5774u)) /* 0x0C5784 cmp.w ; bgt */
            d0 = rd16(m, 0x000C5776u);               /* 0x0C5790 move.w $c5776(pc),d0 */
        else
            d0 = rd16(m, 0x000C5774u);               /* 0x0C578A move.w $c5774(pc),d0 */
    }
    return d0;
}

/* 0x0BE130: template spawn tail - see the file comment. */
static void Sub_0BE130(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint32_t d0;
    uint16_t d7;

    d0 = wset(r->d[0], Sub_0C5778(m, a5));           /* 0x0BE130 jsr $c5778.l ; move.w d0,d7 */
    d7 = (uint16_t)d0;
    r->d[7] = wset(r->d[7], d7);

    a0 = rd32(m, 0x000BE1B6u + (uint32_t)d7 * 4u);   /* 0x0BE138 movea.l $be1b6(pc,d0.w*4),a0 */
    goto test1;

    for (;;) {
        /* 0x0BE142 */
        a1 = Sub_0BE090(m);                          /* 0x0BE144 bsr.w $be090 */
        if (a1 == 0u)                                /* 0x0BE14A beq $be198 */
            break;
        wr16(m, a1, 0xFFFFu);                        /* 0x0BE14C move.w #$ffff,(a1) */
        wr32(m, a1 + 0x12u, rd32(m, a0));            /* 0x0BE150 */
        wr32(m, a1 + 0x04u, rd32(m, a0 + 0x04u));    /* 0x0BE154 */
        wr16(m, a1 + 0x0Au, rd16(m, a0 + 0x08u));    /* 0x0BE15A */
        wr16(m, a1 + 0x0Cu, rd16(m, a0 + 0x0Au));    /* 0x0BE160 */
        d0 = 0u;                                     /* 0x0BE166 moveq #$0,d0 */
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0 + 0x0Cu); /* 0x0BE168 move.b $c(a0),d0 */
        r->d[0] = d0;
        wr16(m, a1 + 0x02u, (uint16_t)d0);           /* 0x0BE16C */
        wr8(m, a1 + 0x1Eu, rd8(m, a0 + 0x0Du));      /* 0x0BE170 */
        d0 = 0u;                                     /* 0x0BE176 moveq #$0,d0 */
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0 + 0x0Eu); /* 0x0BE178 */
        r->d[0] = d0;
        wr16(m, a1 + 0x08u, (uint16_t)d0);           /* 0x0BE17C */
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0 + 0x0Fu); /* 0x0BE180 move.b $f(a0),d0 */
        r->d[0] = d0;
        wr16(m, a1 + 0x16u, (uint16_t)d0);           /* 0x0BE184 */
        wr16(m, a1 + 0x10u, 0u);                     /* 0x0BE188 clr.w $10(a1) */
        wr32(m, a1 + 0x18u, 0u);                     /* 0x0BE18C clr.l $18(a1) */
        r->a[1] = a1;
        a0 += 0x10u;                                 /* 0x0BE190 lea.l $10(a0),a0 */
test1:
        if ((int16_t)rd16(m, a0) < 0)                /* 0x0BE194 tst.w (a0) ; bpl */
            break;
    }

    /* 0x0BE198: flag the nodes of the 0x0BE1D6 entry in A5-0x84E. */
    a0 = rd32(m, 0x000BE1D6u + (uint32_t)d7 * 4u);   /* 0x0BE198 lea ; 0x0BE19C movea.l */
    d0 = 0u;                                         /* 0x0BE1A0 moveq #$0,d0 */
    for (;;) {
        if ((int16_t)rd16(m, a0) < 0)                /* 0x0BE1B0 tst.w (a0) ; bpl */
            break;
        /* 0x0BE1A4 bfset -$84e(a5){d0:1} - bit D0 counted from the MSB */
        {
            uint32_t byte = a5 - 0x084Eu + (d0 >> 3);
            wr8(m, byte, (uint8_t)(rd8(m, byte) | (uint8_t)(0x80u >> (d0 & 7u))));
        }
        a0 += 0x10u;                                 /* 0x0BE1AA lea.l $10(a0),a0 */
        d0 += 1u;                                    /* 0x0BE1AE addq.l #$1,d0 */
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                   /* 0x0BE1B4 rts */
}

int Ea_0BE0E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, 0x0041B91Cu);              /* 0x0BE0E8 movea.l $41b91c.l,a0 */
    uint32_t d0 = r->d[0];

    r->a[0] = a0;
    for (;;) {
        if ((int16_t)rd16(m, a0) < 0)                /* 0x0BE104 tst.w (a0) ; bpl */
            break;
        d0 = wset(d0, rd16(m, a0 + 0x0Cu));          /* 0x0BE0F0 move.w $c(a0),d0 */
        r->d[0] = d0;
        if ((uint16_t)d0 < rd16(m, a5 + 0x1C04u))    /* 0x0BE0F4 cmp.w $1c04(a5),d0 ; bcs */
            goto store;
        push_long(m, r, 0x000BE100u);                /* 0x0BE0FA jsr $cd666.l */
        r->a[0] = a0;
        (void)Ea_0CD666(m, r);
        a0 += 0x10u;                                 /* 0x0BE100 lea.l $10(a0),a0 */
        r->a[0] = a0;
    }

store:
    wr32(m, 0x0041B91Cu, a0);                        /* 0x0BE108 move.l a0,$41b91c.l */
    r->a[0] = a0;

    if ((int16_t)rd16(m, a5 + 0x1C04u) < 0) {        /* 0x0BE10E tst.w $1c04(a5) ; bmi */
        Sub_0BE130(m, r);                            /* 0x0BE130 */
        return 0;
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                               /* 0x0BE116 rts */
    return 0;
}
