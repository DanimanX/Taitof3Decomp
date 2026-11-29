/* ROM 0x0C5D82: one frame of the stage-camera / scrolling layer update. It
 * publishes the four layer scroll words (0x0C6516), advances the scroll ramp
 * step and reaps the pending spawn list (0x0C60C8 -> 0x0BE0E8), applies the
 * vertical scroll velocity (0x0C60FA), integrates the tile strip deltas
 * (0x0C61D2), decodes the two 2-bit strip flags (0x0C6254), drives the four
 * 0x3C-byte layer blocks (0x0C6238 -> 0x0C6590 + 0x0C6548), refreshes the
 * camera window (0x0C668A) and clamps it (0x0C62AA). Finally the two status
 * words A5+0x34FA and A5+0x1C30 are OR-ed into A5+0x1BEE. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 68020 bit field read at a 32-bit bit offset from the MSB of (EA). The bit
 * offset's upper bits walk the address, its low three bits the byte. */
static uint32_t bf_get(const f3mem_t *m, uint32_t ea, int32_t off, unsigned width)
{
    uint32_t addr = ea + (uint32_t)(off >= 0 ? off / 8 : -((7 - off) / 8));
    unsigned o = (unsigned)((uint32_t)off % 8u);
    unsigned n = (o + width + 7u) / 8u, i;
    uint64_t acc = 0u;

    for (i = 0; i < n; i++)
        acc = (acc << 8) | rd8(m, addr + i);
    return (uint32_t)((acc >> (n * 8u - o - width)) & ((1u << width) - 1u));
}

static int32_t bf_gets(const f3mem_t *m, uint32_t ea, int32_t off, unsigned width)
{
    uint32_t v = bf_get(m, ea, off, width);

    return (int32_t)(v << (32u - width)) >> (32u - width);   /* bfexts sign extension */
}

/* 0x0C6516: copy the scroll word of each live layer block (in the
 * A5+0x9AC..0xA60 stride-0x3C array) into its hardware register. */
static void h_0c6516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int i;

    for (i = 0; i < 4; i++) {
        uint32_t blk = a5 + 0x9ACu + 0x3Cu * (uint32_t)i;   /* 0x9AC/0x9E8/0xA24/0xA60 */
        uint32_t hw = a5 - 0x7F12u + 8u * (uint32_t)i;      /* -0x7F12/-0x7F0A/-0x7F02/-0x7EFA */

        if (rd16(m, blk) != 0u)                  /* tst.w (a4) ; beq */
            wr16(m, hw, rd16(m, a5 + 0x1CA0u + 2u * (uint32_t)i));
    }
    r->a[7] += 4u;                               /* 0x0C6546 rts */
}

/* 0x0BE0E8: reap the spawn list at 0x41B91C -- every 0x10-byte entry whose
 * first word is negative and whose +0xC word is not below A5+0x1C04 is freed
 * with 0x0CD666; the list head is republished. */
static void h_0be0e8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, 0x0041B91Cu);          /* 0x0BE0E8 movea.l $41b91c.l,a0 */

    for (;;) {
        if ((int16_t)rd16(m, a0) >= 0)           /* 0x0BE104 tst.w (a0) ; bpl */
            break;
        if (rd16(m, a0 + 0x0Cu) < rd16(m, a5 + 0x1C04u))  /* 0x0BE0F4 cmp.w ; bcs */
            break;
        r->a[0] = a0;                            /* 0x0BE0FA jsr $cd666.l */
        push_long(m, r, 0x000BE100u);
        (void)Ea_0CD666(m, r);
        a0 = r->a[0] + 0x10u;                    /* 0x0BE100 lea.l $10(a0),a0 */
    }
    wr32(m, 0x0041B91Cu, a0);                    /* 0x0BE108 move.l a0,$41b91c.l */
    /* 0x0BE10E tst.w $1c04(a5) ; 0x0BE112 bmi.w $be130:
     * A5+0x1C04 is the half of a word, so its bit 15 is always clear here and
     * the spawn branch at 0x0BE130 is dead. */
    r->a[7] += 4u;                               /* 0x0BE116 rts */
}

/* 0x0C60C8: when A5+0x1BC2 asks for it, step the scroll ramp: count the step,
 * halve the reference speed, latch the next 0x1C06/0x1C08 window long and force
 * A5+0x1C14 to -1, then run the reaper. */
static void h_0c60c8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    if (rd16(m, a5 + 0x1BC2u) == 0u) {           /* 0x0C60C8 tst.w ; beq.b */
        r->a[7] += 4u;                           /* 0x0C60F8 rts */
        return;
    }
    wr16(m, a5 + 0x1BC2u, 0u);                   /* 0x0C60CE clr.w */
    wr16(m, a5 + 0x1C02u, (uint16_t)(rd16(m, a5 + 0x1C02u) + 1u));  /* 0x0C60D2 */
    r->d[0] = wset(r->d[0], rd16(m, a5 + 0x1C04u));                 /* 0x0C60D6 */
    r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 1));    /* 0x0C60DA lsr.w */
    wr16(m, a5 + 0x1C04u, (uint16_t)r->d[0]);    /* 0x0C60DC */
    a0 = rd32(m, a5 + 0x1BB4u);                  /* 0x0C60E0 */
    wr32(m, a5 + 0x1C06u, rd32(m, a0));          /* 0x0C60E4 move.l (a0)+,$1c06(a5) */
    wr32(m, a5 + 0x1BB4u, a0 + 4u);              /* 0x0C60E8 */
    wr16(m, a5 + 0x1C14u, 0xFFFFu);              /* 0x0C60EC */
    r->a[0] = a0 + 4u;                           /* A0 survives into the callee */
    push_long(m, r, 0x000C60F8u);                /* 0x0C60F2 jsr $be0e8.l */
    h_0be0e8(m, r);
    r->a[7] += 4u;                               /* 0x0C60F8 rts */
}

/* 0x0C61D2: walk the 2-bit strip deltas between the old and the new scroll
 * position (forward: accumulate the field at D1, backward: subtract it) and add
 * the sums to the two origin words A5+0x1BF6/A5+0x1BF8. */
static void h_0c61d2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 + 0x1BB8u);
    uint16_t d0, d1, d2 = 0u, d3 = 0u;
    uint32_t off;

    r->d[2] = wset(r->d[2], 0u);                 /* 0x0C61D2 moveq #$0,d2 */
    r->d[3] = wset(r->d[3], 0u);                 /* 0x0C61D4 moveq #$0,d3 */
    d0 = rd16(m, a5 + 0x1BACu);                  /* 0x0C61DA move.w $1bac(a5),d0 */
    d1 = rd16(m, a5 + 0x1BFAu);                  /* 0x0C61DE move.w $1bfa(a5),d1 */
    if (d0 == d1) {                              /* 0x0C61E2 cmp.w ; 0x0C61E4 beq.b */
        r->d[0] = wset(r->d[0], d0);
        r->d[1] = wset(r->d[1], d1);
        goto add;
    }
    if (d1 > d0) {                               /* 0x0C61E6 bhi.w */
        uint16_t t = d0;

        d0 = d1;                                 /* 0x0C620C exg.l d0,d1 */
        d1 = t;
        d0 = (uint16_t)(d0 - d1);                /* 0x0C620E sub.w */
        off = (uint32_t)d1;                      /* 0x0C6210 andi.l #$ffff ; 0x0C6218 lsl.l #$2 */
        off <<= 2;
        d0 = (uint16_t)(d0 - 1u);                /* 0x0C6216 subq.w #$1 */
        do {
            d2 = (uint16_t)(d2 - (uint16_t)bf_gets(m, a0, (int32_t)off, 2)); /* 0x0C621A */
            off += 2u;                                                       /* 0x0C6220 */
            d3 = (uint16_t)(d3 - (uint16_t)bf_gets(m, a0, (int32_t)off, 2)); /* 0x0C6222 */
            off += 2u;                                                       /* 0x0C6228 */
            d0 = (uint16_t)(d0 - 1u);            /* 0x0C622A dbra d0 */
        } while (d0 != 0xFFFFu);
        goto add;
    }
    d0 = (uint16_t)(d0 - d1);                    /* 0x0C61EA sub.w */
    off = (uint32_t)d1;                          /* 0x0C61EC/0x0C61F4 */
    off <<= 2;
    d0 = (uint16_t)(d0 - 1u);                    /* 0x0C61F2 */
    do {
        d2 = (uint16_t)(d2 + (uint16_t)bf_gets(m, a0, (int32_t)off, 2));  /* 0x0C61F6 */
        off += 2u;
        d3 = (uint16_t)(d3 + (uint16_t)bf_gets(m, a0, (int32_t)off, 2));  /* 0x0C61FE */
        off += 2u;
        d0 = (uint16_t)(d0 - 1u);                /* 0x0C6206 dbra d0 */
    } while (d0 != 0xFFFFu);

add:
    r->d[0] = wset(r->d[0], d0);
    r->d[1] = wset(r->d[1], d1);
    r->d[2] = wset(r->d[2], d2);
    r->d[3] = wset(r->d[3], d3);
    wr16(m, a5 + 0x1BF6u, (uint16_t)(rd16(m, a5 + 0x1BF6u) + d2)); /* 0x0C622E */
    wr16(m, a5 + 0x1BF8u, (uint16_t)(rd16(m, a5 + 0x1BF8u) + d3)); /* 0x0C6232 */
    r->a[0] = a0;
    r->a[7] += 4u;                               /* 0x0C6236 rts */
}

/* 0x0C6254: decode the two 2-bit strip flags at the current scroll bit offset
 * into A5+0x1BD4 (a 1/2/4/8 bit mask) and A5+0x1BD6 (direction 1 or -1). */
static void h_0c6254(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 + 0x1BB8u);
    uint32_t d0;
    int set;

    wr16(m, a5 + 0x1BD4u, 0u);                   /* 0x0C6254 clr.w */
    wr16(m, a5 + 0x1BD6u, 0u);                   /* 0x0C6258 clr.w */
    d0 = wset(r->d[0], 0u);                      /* 0x0C6260 moveq #$0,d0 */
    d0 = wset(d0, rd16(m, a5 + 0x1BACu));        /* 0x0C6262 move.w $1bac(a5),d0 */
    d0 <<= 2;                                    /* 0x0C6266 lsl.l #$2 */

    set = bf_get(m, a0, (int32_t)d0, 2) != 0u;   /* 0x0C6268 bftst (a0){D0:2} ; beq */
    if (!set) {
        uint32_t d1;

        d0 += 2u;                                /* 0x0C6288 addq.l #$2,d0 */
        if (bf_get(m, a0, (int32_t)d0, 2) == 0u) {   /* 0x0C628A bftst ; beq */
            r->d[0] = wset(r->d[0], (uint16_t)d0);
            r->a[7] += 4u;                       /* 0x0C62A8 rts */
            return;
        }
        /* 0x0C6290 smi.b d0: Scc writes 0xFF or 0x00 from the field's MSB (N) */
        d0 = wset(d0, (bf_get(m, a0, (int32_t)d0, 2) & 2u) != 0u ? 0x00FFu : 0x0000u);
        wr16(m, a5 + 0x1BD6u, 0xFFFFu);          /* 0x0C6292 */
        d1 = 1u;                                 /* 0x0C6298 moveq #$1,d1 */
        d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((d1 & 0xFFu) + (d0 & 0xFFu));  /* 0x0C629A add.b */
        d0 = 0u;                                 /* 0x0C629C moveq #$0,d0 */
        d0 |= 1u << (d1 & 0x1Fu);                /* 0x0C629E bset.b d1,d0 */
        d0 &= 0x0003u;                           /* 0x0C62A0 andi.w #$3 */
        wr16(m, a5 + 0x1BD4u, (uint16_t)d0);     /* 0x0C62A4 */
        r->d[0] = wset(r->d[0], (uint16_t)d0);
        r->d[1] = wset(r->d[1], (uint16_t)d1);
        r->a[7] += 4u;                           /* 0x0C62A8 rts */
        return;
    }
    /* 0x0C626E smi.b d0: Scc writes 0xFF or 0x00 */
    d0 = wset(d0, (bf_get(m, a0, (int32_t)d0, 2) & 2u) != 0u ? 0x00FFu : 0x0000u);
    wr16(m, a5 + 0x1BD6u, 1u);                   /* 0x0C6270 */
    {
        uint32_t d1 = 3u;                        /* 0x0C6276 moveq #$3,d1 */

        d1 = (d1 & 0xFFFFFF00u) | (uint8_t)((d1 & 0xFFu) + (d0 & 0xFFu));  /* 0x0C6278 */
        d0 = 0u;                                 /* 0x0C627A moveq #$0,d0 */
        d0 |= 1u << (d1 & 0x1Fu);                /* 0x0C627C bset.b d1,d0 */
        d0 &= 0x000Cu;                           /* 0x0C627E andi.w #$c */
        wr16(m, a5 + 0x1BD4u, (uint16_t)d0);     /* 0x0C6282 */
        r->d[0] = wset(r->d[0], (uint16_t)d0);
        r->d[1] = wset(r->d[1], (uint16_t)d1);
    }
    r->a[7] += 4u;                               /* 0x0C6286 rts */
}

/* 0x0C6548: publish the camera offset pair of the block selected by D7 through
 * the 0x0C6552 jump table (14 bytes per entry). */
static void h_0c6548(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = (r->d[7] & 0xFFFFu) * 0x0Eu;   /* 0x0C6548 move.w d7,d0 ; mulu.w #$e */

    r->d[0] = wset(r->d[0], (uint16_t)d0);
    switch ((uint16_t)r->d[7]) {                 /* 0x0C654E jmp $c6552(pc,d0.w) */
    case 0u:                                     /* 0x0C6552 */
        wr16(m, a5 + 0x1CA0u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7F0Eu, rd16(m, a4 + 0x1Eu));
        break;
    case 1u:                                     /* 0x0C6560 */
        wr16(m, a5 + 0x1CA2u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7F06u, rd16(m, a4 + 0x1Eu));
        break;
    case 2u:                                     /* 0x0C656E */
        wr16(m, a5 + 0x1CA4u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7EFEu, rd16(m, a4 + 0x1Eu));
        break;
    default:                                     /* 0x0C657C */
        wr16(m, a5 + 0x1CA6u, rd16(m, a4 + 0x1Cu));
        wr16(m, a5 - 0x7EF6u, rd16(m, a4 + 0x1Eu));
        break;
    }
    r->a[7] += 4u;                               /* rts */
}

/* 0x0C6238: run the physics/draw step of every live layer block (first word
 * negative) and publish its camera offsets. */
static void h_0c6238(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[5] + 0x9ACu;              /* 0x0C623A lea.l $9ac(a5),a4 */
    uint16_t d7 = 3u;

    for (;;) {
        if ((int16_t)rd16(m, a4) < 0) {           /* 0x0C623E tst.w (a4) ; bpl */
            r->a[4] = a4;
            push_long(m, r, 0x000C6246u);        /* 0x0C6242 bsr.w $c6590 */
            (void)Ea_0C6590(m, r);
            r->a[4] = a4;
            push_long(m, r, 0x000C624Au);        /* 0x0C6246 bsr.w $c6548 */
            h_0c6548(m, r);
        }
        a4 += 0x3Cu;                             /* 0x0C624A lea.l $3c(a4),a4 */
        d7 = (uint16_t)(d7 - 1u);                /* 0x0C624E dbra d7 */
        if (d7 == 0xFFFFu)
            break;
    }
    r->d[7] = wset(r->d[7], d7);
    r->a[4] = a4;
    r->a[7] += 4u;                               /* 0x0C6252 rts */
}

int Ea_0C5D82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    push_long(m, r, 0x000C5D86u);                /* 0x0C5D82 bsr.w $c6516 */
    h_0c6516(m, r);
    push_long(m, r, 0x000C5D8Au);                /* 0x0C5D86 bsr.w $c60c8 */
    h_0c60c8(m, r);
    push_long(m, r, 0x000C5D8Eu);                /* 0x0C5D8A bsr.w $c60fa */
    (void)Ea_0C60FA(m, r);
    push_long(m, r, 0x000C5D92u);                /* 0x0C5D8E bsr.w $c61d2 */
    h_0c61d2(m, r);
    push_long(m, r, 0x000C5D96u);                /* 0x0C5D92 bsr.w $c6254 */
    h_0c6254(m, r);
    push_long(m, r, 0x000C5D9Au);                /* 0x0C5D96 bsr.w $c6238 */
    h_0c6238(m, r);
    push_long(m, r, 0x000C5D9Eu);                /* 0x0C5D9A bsr.w $c668a */
    (void)Ea_0C668A(m, r);
    push_long(m, r, 0x000C5DA2u);                /* 0x0C5D9E bsr.w $c62aa */
    (void)Ea_0C62AA(m, r);

    d0 = rd16(m, a5 + 0x34FAu);                  /* 0x0C5DA2 move.w $34fa(a5),d0 */
    d0 = (uint16_t)(d0 | rd16(m, a5 + 0x1C30u)); /* 0x0C5DA6 or.w $1c30(a5),d0 */
    r->d[0] = wset(r->d[0], d0);
    wr16(m, a5 + 0x1BEEu, d0);                   /* 0x0C5DAA move.w d0,$1bee(a5) */
    r->a[7] += 4u;                               /* 0x0C5DAE rts */
    return 0;
}
