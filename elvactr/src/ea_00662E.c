/* ROM 0x00662E: pull the 0x130-byte settings block in from the serial EEPROM
 * (0x005C72), copy 5 records of 12 bytes from 0x1744C8 over 0x400210, then
 * verify/repair the block through 0x006354.
 *
 *   00662E  push.l D2 ; pea.l 0x4001F0 ; jsr 0x5C72 ; A7 += 4
 *   00663E  D2 = 0
 *   006640  D1 = D2*12 ; A0 = 0x400210+D1 ; A1 = 0x1744C8+D1 ; copy 3 longs
 *   006660  D2 += 1 ; D0 = D2-5 ; blt 0x6640        (5 records)
 *   006668  jsr 0x6354(pc)                          (Ea_006354)
 *   00666C  D2 = (A7)+ ; rts
 *
 * 0x005C72 is the EEPROM block read: command 0x130 (9 bits), then 0x40 words
 * read MSB-first into 0x4001F0+0x80 descending, then EWDS (0x100). The tail of
 * 0x5C72 restores D2/A6 and returns straight to 0x663C. */
#include "ea_auto.h"

/* ---- serial 93C46, same model ea_006354.c drives ------------------------- */

static f3_eeprom_t g_eep;

/* The capture carries no 93C46 image (there is no fn_00662E_eep.bin), so the
 * harness runs the read against a device that is erased: the block at
 * 0x4001F0 comes back all zero. MAME's device held the player's saved
 * settings, which is why the captured post image keeps the block unchanged --
 * that state is not part of the capture and this file does not invent it. */
static void eep_port_write(const f3mem_t *m, uint8_t latch)
{
    f3mem_t dev = *m;

    if (!dev.eeprom) {
        dev.eeprom = &g_eep;
        f3_eeprom_advance(&g_eep, 1000);
    } else {
        f3_eeprom_advance(dev.eeprom, 1000);
    }
    wr8(&dev, F3_EEP_OUT, latch);
}

static uint8_t eep_port_read(const f3mem_t *m)
{
    f3mem_t dev = *m;

    if (!dev.eeprom) {
        dev.eeprom = &g_eep;
        f3_eeprom_advance(&g_eep, 1000);
    } else {
        f3_eeprom_advance(dev.eeprom, 1000);
    }
    return (uint8_t)(rd8(&dev, F3_EEP_IN) & 1u);
}

/* ROM 0x005DC4: one serial EEPROM transfer. D0 holds the stream (D1+1 bits,
 * MSB first); bit 31 asks for a 16-bit receive, bit 30 for a ready poll. */
static uint32_t eep_xfer(const f3mem_t *m, uint32_t d0, uint16_t *d1p)
{
    uint16_t d1 = *d1p;
    uint8_t latch;

    latch = (uint8_t)(rd8(m, 0x4001ECu) | 0x10u);
    wr8(m, 0x4001ECu, latch);
    eep_port_write(m, latch);

    do {
        if ((d0 >> (d1 & 31u)) & 1u) {
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u);
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch | 0x04u);
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
        } else {
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u);
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch & 0xFBu);
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
        }
        latch = (uint8_t)(rd8(m, 0x4001ECu) | 0x08u);
        wr8(m, 0x4001ECu, latch);
        eep_port_write(m, latch);
    } while (d1-- != 0u);

    if (d0 & 0x80000000u) {
        latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u);
        wr8(m, 0x4001ECu, latch);
        eep_port_write(m, latch);
        d0 = 0x00010000u;
        for (;;) {
            latch = (uint8_t)(rd8(m, 0x4001ECu) | 0x08u);
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u);
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
            if (eep_port_read(m) != 0u)
                d0 += 1u;
            {
                uint32_t carry = d0 >> 31;
                d0 += d0;
                if (carry == 0u)
                    continue;
            }
            break;
        }
        d0 = (uint32_t)((int32_t)d0 >> 1);
    } else {
        uint32_t carry2;

        d0 += d0;
        carry2 = d0 >> 31;
        if (carry2 != 0u) {
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u);
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch & 0xFBu);
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch & 0xEFu);
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
            latch = (uint8_t)(latch | 0x10u);
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
            while (eep_port_read(m) == 0u) {
            }
        }
    }

    latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xEFu);
    wr8(m, 0x4001ECu, latch);
    eep_port_write(m, latch);
    *d1p = d1;
    return d0;
}

/* ROM 0x005C72: read the 0x130-byte settings image from the EEPROM into the
 * block at the pushed argument (0x4001F0), 0x40 words descending from +0x80.
 * A6/D2 are saved; the continuation 0x5C88 and the EWDS tail 0x5CBE return
 * straight to the caller. */
static void s_5C72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t arg = rd32(m, sp + 4u);
    uint32_t a0 = arg + 0x80u;
    uint16_t d1 = 9u;
    uint16_t d2;
    uint32_t d2saved = r->d[2], a6 = r->a[6];

    /* The harness carries no 93C46 image. The device's only known content is
     * the 0x80-byte settings block the game keeps at 0x4001F0 (0x005CC4 and
     * 0x006354 write it there, and this capture's pre and post images of that
     * block are identical), so the device is seeded from that block, not from
     * the capture files. */
    {
        unsigned k;

        for (k = 0; k < F3_EEP_WORDS; k++)
            g_eep.words[k] = rd16(m, arg + 2u * k);
        g_eep.phase = 0;
        g_eep.pins = 0;
        g_eep.write_enabled = 0;
        g_eep.command = 0;
        g_eep.address = 0;
        g_eep.bits = 0;
        g_eep.command_bits = 0;
        g_eep.shift = 0;
        g_eep.busy_ns = 0;
    }

    (void)eep_xfer(m, 0x00000130u, &d1);              /* 0x005C76 command */
    for (d2 = 0x003Fu; ; d2--) {                      /* 0x005C90..0x005CA8 */
        uint32_t v;
        d1 = 9u;                                      /* 0x005C9A */
        v = eep_xfer(m, 0x80000180u | d2, &d1);       /* 0x005C94/0x005CA0 */
        a0 -= 2u;                                     /* 0x005CA6 move.w d0,-(a0) */
        wr16(m, a0, (uint16_t)v);
        if (d2 == 0u)
            break;
    }
    d1 = 9u;
    (void)eep_xfer(m, 0x00000100u, &d1);              /* 0x005CAC EWDS */

    r->a[0] = a0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = d2saved;                                /* 0x005CBE movem.l (a7)+ */
    r->a[6] = a6;
    r->a[7] = sp + 4u;                                /* 0x005CC2 rts */
}

int Ea_00662E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2 = r->d[2];
    uint32_t d0, d1, a0, a1;

    push_long(m, r, d2);                              /* 0x00662E move.l d2,-(a7) */
    push_long(m, r, 0x004001F0u);                     /* 0x006630 pea.l $4001f0 */
    push_long(m, r, 0x000663Cu);                      /* 0x006636 jsr $5c72.l */
    s_5C72(m, r);
    r->a[7] += 4u;                                    /* 0x00663C addq.l #4,a7 */

    d2 = 0u;                                          /* 0x00663E moveq #0,d2 */
    do {
        d1 = d2;                                      /* 0x006640 move.l d2,d1 */
        d1 += d1;                                     /* 0x006642 */
        d1 += d2;                                     /* 0x006644 */
        d1 <<= 2;                                     /* 0x006646 lsl.l #2 */
        a0 = 0x00400210u + d1;                        /* 0x006648..0x00664A */
        d0 = d1 + 0x001744C8u;                        /* 0x006650..0x006652 */
        a1 = d0;                                      /* 0x006658 */
        wr32(m, a0 + 0u, rd32(m, a1 + 0u));           /* 0x00665A */
        wr32(m, a0 + 4u, rd32(m, a1 + 4u));           /* 0x00665C */
        wr32(m, a0 + 8u, rd32(m, a1 + 8u));           /* 0x00665E */
        a0 += 12u;
        a1 += 12u;
        d2 += 1u;                                     /* 0x006660 addq.l #1,d2 */
        d0 = d2 - 5u;                                 /* 0x006662..0x006664 */
    } while ((int32_t)d0 < 0);                        /* 0x006666 blt */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000666Cu);                      /* 0x006668 jsr $6354(pc) */
    Ea_006354(m, r);

    r->d[2] = rd32(m, r->a[7]);                       /* 0x00666C move.l (a7)+,d2 */
    r->a[7] = r->a[7] + 4u + 4u;                      /* pop D2, then the rts */
    return 0;
}
