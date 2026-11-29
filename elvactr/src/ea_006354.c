/* ROM 0x006354: recompute the two checksums of the 0x130-byte settings block
 * at 0x4001F0 (a 0x20-byte header record, then 0x60 bytes over the whole
 * block), then verify that the board's serial EEPROM holds the same 0x80-byte
 * copy and rewrite every word that differs. A word that still does not read
 * back makes it wipe the video tables (0x006D96), log the tag through
 * 0x0069F4(0x174504, 0x61C81A, 2) and reset the board through 0x01014C.
 *
 *   006354  save A2 ; A2 = 0x4001F0
 *   00635C  0x0060F8(0x4001F0, 0x20)   sum the 16 header words, store -sum at +0x1E
 *   006366  0x0060F8(0x400210, 0x60)   sum the 48 words, store -sum at +0x5E
 *   006372  0x005CC4(0x4001F0)         EWEN, compare/repair EEPROM words 0..0x3F, EWDS
 *   00637A  lea $14(SP) ; tst.l D0 ; beq done
 *   006382  D0 != 0: 0x006D96 wipes the sprites and tile maps, 0x0069F4 queues
 *           the failure tag and 0x01014C resets the board
 *   0063A8  restore A2 ; rts
 *
 * The checksum helper sums words 0..(len/2-2), adds the last word and stores
 * the negated total back into that last word, so the block sums to zero.
 *
 * The 93C46 is not part of the RAM capture (no 4A0001/4A0013 image), so the
 * device is kept in a static instance of the shared f3mem EEPROM model, the
 * same model src/auto/eeprom_block.h drives for dariusg. The 68k side is the
 * ROM's own bit-bang: the latch byte at 0x4001EC is the pin image (bit 4 = CS,
 * bit 3 = CLK, bit 2 = DI), copied to the EEPROM port at 0x4A0013, and the
 * data-out line is bit 0 of 0x4A0001. */
#include "ea_auto.h"

/* .b write to a data register: only the low byte changes. */
static uint32_t set_byte(uint32_t reg, uint8_t v)
{
    return (reg & 0xFFFFFF00u) | (uint32_t)v;
}

/* The board's 93C46, in the state the game's own writes leave it. */
static f3_eeprom_t g_eep;

/* One write of the pin image to the EEPROM port 0x4A0013. The harness has no
 * device at that address, so the same write goes to the shared model. */
static void eep_port_write(const f3mem_t *m, uint8_t latch)
{
    f3mem_t dev = *m;

    dev.eeprom = &g_eep;
    f3_eeprom_advance(&g_eep, 1000);           /* one 68k bus cycle, as ee_drive */
    wr8(&dev, F3_EEP_OUT, latch);
}

/* One read of the data-out line, bit 0 of 0x4A0001. */
static uint8_t eep_port_read(const f3mem_t *m)
{
    f3mem_t dev = *m;

    dev.eeprom = &g_eep;
    f3_eeprom_advance(&g_eep, 1000);
    return (uint8_t)(rd8(&dev, F3_EEP_IN) & 1u);
}

/* 0x0060F8: checksum the block at arg1 (frame 4(SP) = block, 8(SP) = byte
 * count). Sums words 0..(n/2-2), adds the last word and negates the total into
 * the last word, so the block sums to zero; D0 = zero-extended checksum. */
static void sub_60f8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0, a1;

    r->a[7] = sp0 - 8u;                                  /* 0x0060F8 movem.l d3 */
    wr32(m, r->a[7], d2);                                /* 0x0060FA movem.l d2 */
    wr32(m, r->a[7] + 4u, d3);

    a1 = rd32(m, sp0 + 4u);                              /* 0x0060FC movea.l $c(a7),a1 */
    d3 = 0u;                                             /* 0x006100 moveq #0,d3 */
    d2 = 0u;                                             /* 0x006102 moveq #0,d2 */
    d0 = rd32(m, sp0 + 8u);                              /* 0x00610C move.l $10(a7),d0 */
    if ((int32_t)d0 < 0)                                 /* 0x006110 bpl */
        d0 += 1u;
    d0 = (uint32_t)((int32_t)d0 >> 1);                   /* 0x006114 asr.l #1 */
    d0 -= 1u;                                            /* 0x006116 subq.l #1 */
    while ((int32_t)d2 < (int32_t)d0) {                  /* 0x006118/0x00611A blt */
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a1 + d2 * 2u))); /* 0x006106 */
        d2 += 1u;                                        /* 0x00610A */
    }
    a0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d3;       /* 0x00611C movea.w d3,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a1 + d2 * 2u); /* 0x00611E adda.w */
    d1 = a0;                                             /* 0x006122 */
    d0 = set_word(0u, (uint16_t)d1);                     /* 0x006124/0x006126 */
    d1 = set_word(d1, (uint16_t)d3);                     /* 0x006128 move.w d3,d1 */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;       /* 0x00612A ext.l */
    d1 = (uint32_t)(-(int32_t)d1);                       /* 0x00612C neg.l */
    wr16(m, a1 + d2 * 2u, (uint16_t)d1);                 /* 0x00612E */

    d2 = rd32(m, r->a[7]);                               /* 0x006132 movem.l (a7)+ */
    d3 = rd32(m, r->a[7] + 4u);
    r->a[7] = sp0 + 4u;                                  /* 0x006136 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
}

/* 0x005DC4: one serial EEPROM transfer. D0 holds the stream (D1+1 bits, MSB
 * first); bit 31 of D0 asks for a 16-bit receive after the command and bit 30
 * for a ready poll. *d1p gets the counter the ROM leaves (0xFFFF). */
static uint32_t eep_xfer(const f3mem_t *m, uint32_t d0, uint16_t *d1p)
{
    uint16_t d1 = *d1p;
    uint8_t latch;

    latch = (uint8_t)(rd8(m, 0x4001ECu) | 0x10u);        /* 0x005DC4 bset #4 (CS) */
    wr8(m, 0x4001ECu, latch);
    eep_port_write(m, latch);                            /* 0x005DCC */

    do {
        if ((d0 >> (d1 & 31u)) & 1u) {                   /* 0x005DD6 btst.l d1,d0 */
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u); /* 0x005DF6 bclr #3 */
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch | 0x04u);             /* 0x005DFE bset #2 (DI) */
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);                     /* 0x005E06 */
        } else {
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u); /* 0x005DDA bclr #3 */
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch & 0xFBu);             /* 0x005DE2 bclr #2 */
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);                     /* 0x005DF4 */
        }
        latch = (uint8_t)(rd8(m, 0x4001ECu) | 0x08u);     /* 0x005E10 bset #3 (CLK) */
        wr8(m, 0x4001ECu, latch);
        eep_port_write(m, latch);                         /* 0x005E18 */
    } while (d1-- != 0u);                                 /* 0x005E22 dbra d1 */

    if (d0 & 0x80000000u) {                               /* 0x005E26 add.l ; bcc */
        /* 0x005E2A: 16-bit receive, MSB first */
        latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u);     /* 0x005E2A bclr #3 */
        wr8(m, 0x4001ECu, latch);
        eep_port_write(m, latch);                         /* 0x005E32 */
        d0 = 0x00010000u;                                 /* 0x005E3C moveq #1 ; swap */
        for (;;) {
            latch = (uint8_t)(rd8(m, 0x4001ECu) | 0x08u); /* 0x005E40 bset #3 */
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);                     /* 0x005E48 */
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u); /* 0x005E52 bclr #3 */
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);                     /* 0x005E5A */
            if (eep_port_read(m) != 0u)                   /* 0x005E64 btst #0 */
                d0 += 1u;                                 /* 0x005E6E addq.l #1 */
            {
                uint32_t carry = d0 >> 31;                /* 0x005E70 add.l d0,d0 */
                d0 += d0;
                if (carry == 0u)
                    continue;                             /* 0x005E72 bcc */
            }
            break;
        }
        d0 = (uint32_t)((int32_t)d0 >> 1);                /* 0x005E74 asr.l #1 */
    } else {
        uint32_t carry2;

        d0 += d0;                                        /* 0x005E78 add.l d0,d0 */
        carry2 = d0 >> 31;
        if (carry2 != 0u) {
            /* 0x005E7C: drop CS/CLK/DI, raise CS again, wait for ready */
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u); /* 0x005E7C bclr #3 */
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch & 0xFBu);              /* 0x005E84 bclr #2 */
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch & 0xEFu);              /* 0x005E8C bclr #4 */
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);                      /* 0x005E94 */
            latch = (uint8_t)(latch | 0x10u);              /* 0x005E9E bset #4 */
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);                      /* 0x005EA6 */
            while (eep_port_read(m) == 0u) {               /* 0x005EB0/0x005EB8 */
            }
        }
    }

    latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xEFu);         /* 0x005EBA bclr #4 */
    wr8(m, 0x4001ECu, latch);
    eep_port_write(m, latch);                            /* 0x005EC2 */
    *d1p = d1;
    return d0;
}

/* 0x005CC4: compare the 64 words of the block at arg with EEPROM words 0..0x3F
 * (highest first), rewriting and re-reading every word that differs. Returns
 * 0 when the whole block verified, -1 when a rewrite did not take. D2/A6 are
 * saved; A0 is left at the returned D0. */
static int sub_5cc4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t d0, d2 = r->d[2], a0, a6 = r->a[6];
    uint32_t arg = rd32(m, sp0 + 4u);
    uint16_t d1w, d2w, want;

    wr32(m, sp0 - 8u, d2);                               /* 0x005CC4 movem.l d2/a6 */
    wr32(m, sp0 - 4u, a6);

    d1w = 9u;                                            /* 0x005CCE */
    (void)eep_xfer(m, 0x130u, &d1w);                     /* 0x005CC8 EWEN */

    a0 = arg + 0x80u;                                    /* 0x005CDA/0x005CDE */
    d2w = 0x3Fu;                                         /* 0x005CE2 */
    for (;;) {
        d1w = 9u;                                        /* 0x005CEC */
        d0 = eep_xfer(m, (uint32_t)d2w | 0x80000180u, &d1w); /* 0x005CE4 READ */
        a0 -= 2u;                                        /* 0x005CF8 cmp.w -(a0),d0 */
        want = rd16(m, a0);
        if ((uint16_t)d0 == want)
            goto next;                                   /* 0x005CFA beq */
        /* 0x005CFC: rewrite the word */
        d1w = 9u;
        (void)eep_xfer(m, (uint32_t)d2w | 0x400001C0u, &d1w); /* 0x005CFC WRITE */
        d0 = ((uint32_t)d2w << 16) | (uint32_t)want;     /* 0x005D10..0x005D14 */
        d0 |= 0x41400000u;                               /* 0x005D16 */
        d1w = 0x19u;                                     /* 0x005D1C */
        (void)eep_xfer(m, d0, &d1w);                     /* 0x005D1E data + poll */
        d1w = 9u;                                        /* 0x005D30 */
        d0 = eep_xfer(m, (uint32_t)d2w | 0x80000180u, &d1w); /* 0x005D28 read back */
        if ((uint16_t)d0 != want) {                      /* 0x005D3C/0x005D3E */
            d0 = 0xFFFFFFFFu;                            /* 0x005D40 moveq #-1 */
            goto done;
        }
    next:
        d2w = (uint16_t)(d2w - 1u);                      /* 0x005D44 dbra d2 */
        if (d2w != 0xFFFFu)
            continue;
        d0 = 0u;                                         /* 0x005D48 moveq #0 */
        break;
    }
done:
    a0 = d0;                                             /* 0x005D4A movea.l d0,a0 */
    d1w = 9u;                                            /* 0x005D52 */
    (void)eep_xfer(m, 0x100u, &d1w);                     /* 0x005D4C EWDS */
    d0 = a0;                                             /* 0x005D5E move.l a0,d0 */

    d2 = rd32(m, sp0 - 8u);                              /* 0x005D60 movem.l (a7)+ */
    a6 = rd32(m, sp0 - 4u);
    r->a[7] = sp0 + 4u;                                  /* 0x005D64 rts */
    r->d[0] = d0;
    r->d[1] = (uint32_t)d1w;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[6] = a6;
    return 0;
}

/* ---- failure path: not reached while the settings block verifies -------- */

/* 0x006C0E: clear the 0x61C000 tile table and its counters. */
static void sub_6c0e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x61C000u;
    uint16_t n;

    for (n = 0x0800u; n != 0u; n--) {                    /* 0x006C1E */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    wr16(m, a5 - 0x7EF2u, 0u);                           /* 0x006C24 */
    wr16(m, a5 - 0x7EEEu, 0u);                           /* 0x006C28 */
    wr32(m, a5 - 0x7ECAu, 0u);                           /* 0x006C2C */
    wr16(m, a5 - 0x7EC6u, 0u);                           /* 0x006C30 */
}

/* 0x006C66: clear the 0x610000 tile map, the 0x62A000 row and counters. */
static void sub_6c66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x610000u;
    uint16_t n;

    for (n = 0x0800u; n != 0u; n--) {                    /* 0x006C76 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x62A000u;
    for (n = 0x0100u; n != 0u; n--) {                    /* 0x006C86 */
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    wr16(m, a5 - 0x7F12u, 0u);                           /* 0x006C8C */
    wr16(m, a5 - 0x7F0Eu, 0u);                           /* 0x006C90 */
    wr16(m, a5 - 0x7EEAu, 0u);                           /* 0x006C94 */
    wr16(m, a5 - 0x7EE6u, 0u);                           /* 0x006C98 */
}

/* 0x006CA2: same for the 0x612000 tile map. */
static void sub_6ca2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x612000u;
    uint16_t n;

    for (n = 0x0800u; n != 0u; n--) {                    /* 0x006CB2 */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x62A200u;
    for (n = 0x0100u; n != 0u; n--) {                    /* 0x006CC2 */
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    wr16(m, a5 - 0x7F0Au, 0u);                           /* 0x006CC8 */
    wr16(m, a5 - 0x7F06u, 0u);                           /* 0x006CCC */
    wr16(m, a5 - 0x7EE2u, 0u);                           /* 0x006CD0 */
    wr16(m, a5 - 0x7EDEu, 0u);                           /* 0x006CD4 */
}

/* 0x006CDE: clear the 0x614000 tile map and its 0x628400/0x624400 column
 * pairs (0x80 in the row map, 0 in the attribute map). */
static void sub_6cde(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x614000u;
    uint32_t a1;
    uint16_t n;

    for (n = 0x0800u; n != 0u; n--) {                    /* 0x006CEE */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x62A400u;
    for (n = 0x0100u; n != 0u; n--) {                    /* 0x006CFE */
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    a0 = 0x628400u;                                      /* 0x006D04 */
    a1 = 0x624400u;                                      /* 0x006D0A */
    for (n = 0x0100u; n != 0u; n--) {                    /* 0x006D1C */
        wr16(m, a0, 0x0080u);
        a0 += 2u;
        wr16(m, a1, 0u);
        a1 += 2u;
    }
    wr16(m, a5 - 0x7F02u, 0u);                           /* 0x006D24 */
    wr16(m, a5 - 0x7EFEu, 0u);                           /* 0x006D28 */
    wr16(m, a5 - 0x7EDAu, 0u);                           /* 0x006D2C */
    wr16(m, a5 - 0x7ED6u, 0u);                           /* 0x006D30 */
}

/* 0x006D3A: same for the 0x616000 tile map. */
static void sub_6d3a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x616000u;
    uint32_t a1;
    uint16_t n;

    for (n = 0x0800u; n != 0u; n--) {                    /* 0x006D4A */
        wr32(m, a0, 0u);
        a0 += 4u;
    }
    a0 = 0x62A600u;
    for (n = 0x0100u; n != 0u; n--) {                    /* 0x006D5A */
        wr16(m, a0, 0u);
        a0 += 2u;
    }
    a0 = 0x628600u;                                      /* 0x006D60 */
    a1 = 0x624600u;                                      /* 0x006D66 */
    for (n = 0x0100u; n != 0u; n--) {                    /* 0x006D78 */
        wr16(m, a0, 0x0080u);
        a0 += 2u;
        wr16(m, a1, 0u);
        a1 += 2u;
    }
    wr16(m, a5 - 0x7EFAu, 0u);                           /* 0x006D80 */
    wr16(m, a5 - 0x7EF6u, 0u);                           /* 0x006D84 */
    wr16(m, a5 - 0x7ED2u, 0u);                           /* 0x006D88 */
    wr16(m, a5 - 0x7ECEu, 0u);                           /* 0x006D8C */
}

/* 0x006F3A: fill 0xE8 words of D0 at (A1)+, then skip 0x30 bytes. */
static void sub_6f3a(const f3mem_t *m, uint32_t *a1p, uint16_t d0)
{
    uint16_t n;

    for (n = 0x00E8u; n != 0u; n--) {                    /* 0x006F3E */
        wr16(m, *a1p, d0);
        *a1p += 2u;
    }
    *a1p += 0x30u;                                       /* 0x006F44 */
}

/* 0x006EAE: seed the 0x624000 tile map from the 8x4 word table at 0x006F4A
 * and fill the 0x620000 map with 8 rows of 0x100 fixed attribute words. */
static void sub_6eae(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x6F4Au, a1 = 0x624000u;
    uint32_t d0;
    uint32_t d2 = r->d[2];
    uint16_t d3, d1;

    for (d3 = 7u;; d3--) {                               /* 0x006EB2..0x006EE2 */
        d0 = (rd8(m, a5 - 0x7EC2u) != 0u) ? 0u : 0x30u; /* 0x006EC0..0x006EC6 */
        a1 += d0;                                        /* 0x006EC8 */
        wr16(m, a5 - 0x7EC0u, (uint16_t)d0);             /* 0x006ECA */
        sub_6f3a(m, &a1, rd16(m, a0)); a0 += 2u;         /* 0x006ECE */
        sub_6f3a(m, &a1, rd16(m, a0)); a0 += 2u;         /* 0x006ED2 */
        sub_6f3a(m, &a1, rd16(m, a0)); a0 += 2u;         /* 0x006ED6 */
        sub_6f3a(m, &a1, rd16(m, a0)); a0 += 2u;         /* 0x006EDA */
        a1 += 0x800u;                                    /* 0x006EDE */
        if (d3 == 0u)
            break;
    }
    a1 = 0x620000u;                                      /* 0x006EE6 */
    d0 = 0x624000u;                                      /* 0x006EEE */
    d0 >>= 8;                                            /* 0x006EF4 */
    d0 >>= 4;                                            /* 0x006EF6 */
    d0 <<= 8;                                            /* 0x006EF8 */
    d0 <<= 2;                                            /* 0x006EFA */
    d0 = (uint16_t)(d0 + 0x000Fu) & 0x7FFFu;             /* 0x006EFC/0x006F00 */
    for (d3 = 7u;; d3--) {                               /* 0x006F04..0x006F14 */
        for (d1 = 0x00FFu;; d1--) {                      /* 0x006F08 */
            wr16(m, a1, (uint16_t)d0);
            a1 += 2u;
            if (d1 == 0u)
                break;
        }
        d2 = (d2 >> 4) | (d2 << 28);                     /* 0x006F0E ror.l #4 */
        d0 = (uint16_t)(d0 + 0x0400u);                   /* 0x006F10 addi.w */
        if (d3 == 0u)
            break;
    }
    if (rd16(m, a5 - 0x7EC2u) != 0u)                     /* 0x006F18/0x006F1C */
        wr16(m, 0x6261FEu, 0x0800u);                     /* 0x006F2C */
    else
        wr16(m, 0x626000u, 0x0800u);                     /* 0x006F20 */
    r->d[2] = d2;
}

/* 0x006D96: wipe the sprite and playfield tables for a board reset. */
static void sub_6d96(const f3mem_t *m, f3regs_t *r)
{
    sub_6c0e(m, r);                                      /* 0x006D96 jsr $6C0E */
    sub_6c66(m, r);                                      /* 0x006D9A */
    sub_6ca2(m, r);                                      /* 0x006D9E */
    sub_6cde(m, r);                                      /* 0x006DA2 */
    sub_6d3a(m, r);                                      /* 0x006DA6 */
    sub_6eae(m, r);                                      /* 0x006DAA */
}

/* 0x004F82: fill the 0x600000 sprite table and its 0x608000 mirror with the
 * (0, 0xFFFF, 0x0FF0, 0x0FF0, 0, 0, 0, 0) cell pattern. */
static void sub_4f82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x600000u, a1 = 0x608000u;
    uint16_t n;

    for (n = 0x0800u;; n--) {                            /* 0x004F98..0x004FE0 */
        wr16(m, a0 + 0x0u, 0u);
        wr16(m, a1 + 0x0u, 0u);
        wr16(m, a0 + 0x2u, 0xFFFFu);
        wr16(m, a1 + 0x2u, 0xFFFFu);
        wr16(m, a0 + 0x4u, 0x0FF0u);
        wr16(m, a1 + 0x4u, 0x0FF0u);
        wr16(m, a0 + 0x6u, 0x0FF0u);
        wr16(m, a1 + 0x6u, 0x0FF0u);
        wr16(m, a0 + 0x8u, 0u);
        wr16(m, a1 + 0x8u, 0u);
        wr16(m, a0 + 0xAu, 0u);
        wr16(m, a1 + 0xAu, 0u);
        wr16(m, a0 + 0xCu, 0u);
        wr16(m, a1 + 0xCu, 0u);
        wr16(m, a0 + 0xEu, 0u);
        wr16(m, a1 + 0xEu, 0u);
        a0 += 0x10u;
        a1 += 0x10u;
        if (n == 0u)
            break;
    }
    wr32(m, a5 - 0x1CE2u, 0x00600310u);                  /* 0x004FE4 */
    wr32(m, a5 - 0x1CE6u, 0x00600310u);                  /* 0x004FEC */
}

/* 0x01014C: raise IPL, turn the cache off, clear the two latch ports, wipe the
 * sprite and playfield tables, then halt at 0x01016E. */
static void sub_1014c(const f3mem_t *m, f3regs_t *r)
{
    r->sr = (uint16_t)(r->sr | 0x0700u);                 /* 0x01014C ori.w #$700,sr */
    r->d[0] = 0u;                                        /* 0x010150 moveq #0,d0 */
    /* movec d0,cacr: the register file carries no cache state */
    wr8(m, 0x4A0004u, 0u);                               /* 0x010156 */
    wr8(m, 0x4A0014u, 0u);                               /* 0x01015E */
    sub_4f82(m, r);                                      /* 0x010166 jsr $4F82 */
    sub_6d96(m, r);                                      /* 0x01016A jsr $6D96 */
    for (;;) {                                           /* 0x01016E bra.s $1016E */
    }
}

int Ea_006354(const f3mem_t *m, f3regs_t *r)
{
    uint32_t e = r->a[7];
    uint32_t a2 = r->a[2];

    r->a[7] = e - 4u;                                    /* 0x006354 move.l a2,-(a7) */
    wr32(m, r->a[7], a2);
    a2 = 0x4001F0u;                                      /* 0x006356 movea.l #$4001f0,a2 */

    push_long(m, r, 0x20u);                              /* 0x00635C pea.l $20.w */
    push_long(m, r, a2);                                 /* 0x006360 move.l a2,-(a7) */
    push_long(m, r, 0x006366u);                          /* 0x006362 jsr $60f8(pc) */
    sub_60f8(m, r);

    push_long(m, r, 0x60u);                              /* 0x006366 pea.l $60.w */
    push_long(m, r, a2 + 0x20u);                         /* 0x00636A pea.l $20(a2) */
    push_long(m, r, 0x006372u);                          /* 0x00636E jsr $60f8(pc) */
    sub_60f8(m, r);

    push_long(m, r, a2);                                 /* 0x006372 move.l a2,-(a7) */
    push_long(m, r, 0x00637Au);                          /* 0x006374 jsr $5cc4.l */
    (void)sub_5cc4(m, r);

    r->a[7] += 0x14u;                                    /* 0x00637A lea $14(a7),a7 */
    if (r->d[0] == 0u)                                   /* 0x00637E tst.l d0 ; beq */
        goto done;

    /* 0x006382: the block did not verify. */
    push_long(m, r, 0x006388u);                          /* 0x006382 jsr $6d96.l */
    sub_6d96(m, r);
    push_word(m, r, 2u);                                 /* 0x006388 move.w #2,-(a7) */
    push_long(m, r, 0x61C81Au);                          /* 0x00638C pea.l $61c81a.l */
    push_long(m, r, 0x174504u);                          /* 0x006392 pea.l $174504.l */
    push_long(m, r, 0x00639Eu);                          /* 0x006398 jsr $69f4.l */
    Ea_0069F4(m, r);
    r->a[7] += 0x0Au;                                    /* 0x00639E lea $a(a7),a7 */
    push_long(m, r, 0x0063A2u);                          /* 0x0063A2 jsr $1014c.l */
    sub_1014c(m, r);

done:
    r->a[2] = rd32(m, r->a[7]);                          /* 0x0063A8 movea.l (a7)+,a2 */
    r->a[7] = e + 4u;                                    /* 0x0063AA rts */
    return 0;
}
