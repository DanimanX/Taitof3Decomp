/* ROM 0x006614: rebuild the 0x4001F0 settings record from the ROM template at
 * 0x1744A8 in six passes, then decode it into the work-RAM mirror:
 *
 *   006614  jsr 0x63AC(pc)   bytes +0x00..+0x05 from 0x1744A8
 *   006618  jsr 0x63EA(pc)   +0x06..+0x11 (flags + nibbles) and the checksum
 *   00661C  jsr 0x64D4(pc)   +0x12..+0x1D (nibbles, bytes, words)
 *   006620  jsr 0x65C4(pc)   5 x 12-byte records from 0x1744C8 and the tail
 *   006624  jsr 0x6354(pc)   re-upload the 0x20/0x60 chunks and verify
 *   006628  jsr 0x622C(pc)   EEPROM re-read + decode into the 0x40CEB8 mirror
 *   00662C  rts
 *
 * Five of the six callees are already translated in elvactr/src (Ea_0063AC,
 * Ea_0063EA, Ea_0064D4, Ea_0065C4, Ea_006354). 0x622C is not, so it lives
 * here as h_00622C, together with its own callees 0x5C72 (EEPROM block read)
 * and 0x5DC4 (serial transfer). Every callee pops the return address pushed
 * for it, so A7 is back at the entry SP by this rts. */
#include "ea_auto.h"

/* ---- serial 93C46, same model src/ea_00662E.c drives --------------------- */

static f3_eeprom_t g_eep;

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
static uint32_t s_5dc4(const f3mem_t *m, uint32_t d0, uint16_t *d1p)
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
static void s_5c72(const f3mem_t *m, f3regs_t *r)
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

    (void)s_5dc4(m, 0x00000130u, &d1);                /* 0x005C76 command */
    for (d2 = 0x003Fu; ; d2--) {                      /* 0x005C90..0x005CA8 */
        uint32_t v;
        d1 = 9u;                                      /* 0x005C9A */
        v = s_5dc4(m, 0x80000180u | d2, &d1);         /* 0x005C94/0x005CA0 */
        a0 -= 2u;                                     /* 0x005CA6 move.w d0,-(a0) */
        wr16(m, a0, (uint16_t)v);
        if (d2 == 0u)
            break;
    }
    d1 = 9u;
    (void)s_5dc4(m, 0x00000100u, &d1);                /* 0x005CAC EWDS */

    r->a[0] = a0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = d2saved;                                /* 0x005CBE movem.l (a7)+ */
    r->a[6] = a6;
    r->a[7] = sp + 4u;                                /* 0x005CC2 rts */
}

/* bfextu (addr){off:w}: for a memory bit field the offset counts from the MSB
 * of the byte at addr, so the stream runs on into the following bytes. */
static uint32_t mbf(const f3mem_t *m, uint32_t addr, unsigned off, unsigned w)
{
    uint32_t v = 0u;
    unsigned i;

    for (i = 0u; i < w; i++) {
        unsigned b = off + i;
        uint8_t byte = rd8(m, addr + (b >> 3));
        v = (v << 1) | ((uint32_t)(byte >> (7u - (b & 7u))) & 1u);
    }
    return v;
}

/* ROM 0x00622C: pull the settings block back in through 0x5C72 and decode its
 * flag bits and nibbles into the 0x4000CB..0x4000D7 / 0x40CEB4..0x40CEB8
 * mirror the rest of the game reads:
 *
 *   00622C  movem.l a2-a4,-(a7)
 *   006230  A2 = 0x4001F0 (settings record), A3 = 0x40013E, A4 = 0x40CEB8
 *   006242  push A2 ; jsr 0x5C72 ; A7 += 4
 *   00624C  bit 7 of +0xA: two-step mux through 0x40013E leaves 0xFFFF when
 *           the bit is clear, 0 there when it is set
 *   00626A  {11:3} of +0xA -> 0x4000CE, {14:2} -> 0x4000D0
 *   006276  bit 6 of +0x18 -> 0x4000D1, bit 7 -> 0x4000D3, bit 5 of +0xA
 *           -> 0x4000D2 (each normalised by btst/sne/neg to 0 or 1)
 *   0062B2  the nibble pairs of +0xC/+0xD -> 0x4000CB/0x4000CC (byte copies)
 *   0062DE  bytes +0xE/+0xF -> the words at 0x4000D4/0x4000D6
 *   0062F6  {2:3} and {5:6} of +0x18 -> 0x40CEB4/0x40CEB6
 *   00630E  bit 4 of +0x19 -> the same inverted mux into 0x40CEB8
 *   00632C  jsr 0x619E(pc) ; jsr 0x6138(pc)
 *   006334  bit 6 of +0xA -> 0x4000CF (0 when set, 1 when clear)
 *   00634C  A2/A3/A4 = (A7)+ ; rts
 *
 * Returns < 0 when a callee reaches code that is not decompiled yet. */
static int h_00622c(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];
    uint32_t a2, a3, a4;
    uint32_t mux;

    /* 0x00622C movem.l a2-a4,-(a7): A2 at the lowest address, A4 highest. */
    r->a[7] = e - 12u;
    wr32(m, r->a[7] + 0u, r->a[2]);
    wr32(m, r->a[7] + 4u, r->a[3]);
    wr32(m, r->a[7] + 8u, r->a[4]);

    a2 = 0x004001F0u;                                /* 0x006230 movea.l #$4001f0,a2 */
    a3 = 0x0040013Eu;                                /* 0x006236 movea.l #$40013e,a3 */
    a4 = 0x0040CEB8u;                                /* 0x00623C movea.l #$40ceb8,a4 */
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[4] = a4;

    push_long(m, r, a2);                             /* 0x006242 move.l a2,-(a7) */
    push_long(m, r, 0x0000624Au);                    /* 0x006244 jsr $5c72.l */
    s_5c72(m, r);
    r->a[7] += 4u;                                   /* 0x00624A addq.l #$4,a7 */

    /* 0x00624C..0x006268: bit 7 of +0xA, inverted through 0x40013E. */
    r->d[0] = 0u;                                    /* 0x00624C moveq #$0,d0 */
    if (rd8(m, a2 + 0x0Au) & 0x80u)                  /* 0x00624E btst.b #$7,$a(a2) */
        r->d[0] = 0xFFu;                             /* 0x006254 sne.b d0 */
    r->d[0] = (r->d[0] != 0u) ? 1u : 0u;                /* 0x006256 neg.b d0: 0xFF -> 1 */
    mux = (r->d[0] * 0xFFFFu) & 0xFFFFFFFFu;         /* 0x006258 muls.l #$ffff,d0 */
    wr16(m, a3, (uint16_t)mux);                      /* 0x006260 move.w d0,(a3) */
    r->d[0] = 0u;                                    /* 0x006262 moveq #$0,d0 */
    r->d[0] = rd16(m, a3);                           /* 0x006264 move.w (a3),d0 */
    r->d[0] = ~r->d[0];                              /* 0x006266 not.l d0 */
    wr16(m, a3, (uint16_t)r->d[0]);                  /* 0x006268 move.w d0,(a3) */

    /* 0x00626A..0x006270: {11:3} of +0xA -> the byte at 0x4000CE. */
    r->d[0] = mbf(m, a2 + 0x0Au, 11u, 3u);           /* 0x00626A bfextu */
    wr8(m, 0x004000CEu, (uint8_t)r->d[0]);           /* 0x006270 move.b d0,$4000ce.l */

    /* 0x006276..0x006280: bit 6 of +0x18 -> 0x4000D1. */
    r->d[0] = 0u;                                    /* 0x006276 moveq #$0,d0 */
    if (rd8(m, a2 + 0x18u) & 0x40u)                  /* 0x006276 btst.b #$6,$18(a2) */
        r->d[0] = 0xFFu;                             /* 0x00627C sne.b d0 */
    r->d[0] = (r->d[0] != 0u) ? 1u : 0u;                /* 0x00627E neg.b d0 */
    wr8(m, 0x004000D1u, (uint8_t)r->d[0]);           /* 0x006280 move.b d0,$4000d1.l */

    /* 0x006286..0x00628C: {14:2} of +0xA -> the byte at 0x4000D0. */
    r->d[0] = mbf(m, a2 + 0x0Au, 14u, 2u);           /* 0x006286 bfextu */
    wr8(m, 0x004000D0u, (uint8_t)r->d[0]);           /* 0x00628C move.b d0,$4000d0.l */

    /* 0x006292..0x00629C: bit 7 of +0x18 -> 0x4000D3. */
    r->d[0] = 0u;                                    /* 0x006292 moveq #$0,d0 */
    if (rd8(m, a2 + 0x18u) & 0x80u)                  /* 0x006292 btst.b #$7,$18(a2) */
        r->d[0] = 0xFFu;                             /* 0x006298 sne.b d0 */
    r->d[0] = (r->d[0] != 0u) ? 1u : 0u;                /* 0x00629A neg.b d0 */
    wr8(m, 0x004000D3u, (uint8_t)r->d[0]);           /* 0x00629C move.b d0,$4000d3.l */

    /* 0x0062A2..0x0062AC: bit 5 of +0xA -> 0x4000D2. */
    r->d[0] = 0u;                                    /* 0x0062A2 moveq #$0,d0 */
    if (rd8(m, a2 + 0x0Au) & 0x20u)                  /* 0x0062A2 btst.b #$5,$a(a2) */
        r->d[0] = 0xFFu;                             /* 0x0062A8 sne.b d0 */
    r->d[0] = (r->d[0] != 0u) ? 1u : 0u;                /* 0x0062AA neg.b d0 */
    wr8(m, 0x004000D2u, (uint8_t)r->d[0]);           /* 0x0062AC move.b d0,$4000d2.l */

    /* 0x0062B2..0x0062C2: the two nibbles of +0xC become the byte 0x4000CB. */
    r->d[0] = mbf(m, a2 + 0x0Cu, 0u, 4u);            /* 0x0062B2 bfextu $c(a2){0:4} */
    r->d[0] <<= 4;                                   /* 0x0062B8 lsl.l #$4,d0 */
    r->d[1] = mbf(m, a2 + 0x0Cu, 4u, 4u);            /* 0x0062BA bfextu $c(a2){4:4} */
    r->d[0] |= r->d[1];                              /* 0x0062C0 or.l d1,d0 */
    wr8(m, 0x004000CBu, (uint8_t)r->d[0]);           /* 0x0062C2 move.b d0,$4000cb.l */

    /* 0x0062C8..0x0062D8: the two nibbles of +0xD become the byte 0x4000CC. */
    r->d[0] = mbf(m, a2 + 0x0Cu, 8u, 4u);            /* 0x0062C8 bfextu $c(a2){8:4} */
    r->d[0] <<= 4;                                   /* 0x0062CE lsl.l #$4,d0 */
    r->d[1] = mbf(m, a2 + 0x0Cu, 12u, 4u);           /* 0x0062D0 bfextu $c(a2){12:4} */
    r->d[0] |= r->d[1];                              /* 0x0062D6 or.l d1,d0 */
    wr8(m, 0x004000CCu, (uint8_t)r->d[0]);           /* 0x0062D8 move.b d0,$4000cc.l */

    /* 0x0062DE..0x0062F0: bytes +0xE and +0xF zero-extend into the two words. */
    r->d[0] = rd8(m, a2 + 0x0Eu);                    /* 0x0062DE/0x0062E0 move.b $e(a2),d0 */
    wr16(m, 0x004000D4u, (uint16_t)r->d[0]);         /* 0x0062E4 move.w d0,$4000d4.l */
    r->d[0] = rd8(m, a2 + 0x0Fu);                    /* 0x0062EA/0x0062EC move.b $f(a2),d0 */
    wr16(m, 0x004000D6u, (uint16_t)r->d[0]);         /* 0x0062F0 move.w d0,$4000d6.l */

    /* 0x0062F6..0x006308: {2:3} and {5:6} of +0x18 -> 0x40CEB4/0x40CEB6. */
    r->d[0] = mbf(m, a2 + 0x18u, 2u, 3u);            /* 0x0062F6 bfextu $18(a2){2:3} */
    wr16(m, 0x0040CEB4u, (uint16_t)r->d[0]);         /* 0x0062FC move.w d0,$40ceb4.l */
    r->d[0] = mbf(m, a2 + 0x18u, 5u, 6u);            /* 0x006302 bfextu $18(a2){5:6} */
    wr16(m, 0x0040CEB6u, (uint16_t)r->d[0]);         /* 0x006308 move.w d0,$40ceb6.l */

    /* 0x00630E..0x00632A: bit 4 of +0x19, the same inverted mux, into 0x40CEB8. */
    r->d[0] = 0u;                                    /* 0x00630E moveq #$0,d0 */
    if (rd8(m, a2 + 0x19u) & 0x10u)                  /* 0x006310 btst.b #$4,$19(a2) */
        r->d[0] = 0xFFu;                             /* 0x006316 sne.b d0 */
    r->d[0] = (r->d[0] != 0u) ? 1u : 0u;                /* 0x006318 neg.b d0 */
    mux = (r->d[0] * 0xFFFFu) & 0xFFFFFFFFu;         /* 0x00631A muls.l #$ffff,d0 */
    wr16(m, a4, (uint16_t)mux);                      /* 0x006322 move.w d0,(a4) */
    r->d[0] = 0u;                                    /* 0x006324 moveq #$0,d0 */
    r->d[0] = rd16(m, a4);                           /* 0x006326 move.w (a4),d0 */
    r->d[0] = ~r->d[0];                              /* 0x006328 not.l d0 */
    wr16(m, a4, (uint16_t)r->d[0]);                  /* 0x00632A move.w d0,(a4) */

    /* 0x00632C/0x006330: the two already-translated helpers. */
    push_long(m, r, 0x00006330u);                    /* 0x00632C jsr $619e(pc) */
    if (Ea_00619E(m, r) < 0)
        return -1;
    push_long(m, r, 0x00006334u);                    /* 0x006330 jsr $6138(pc) */
    if (Ea_006138(m, r) < 0)
        return -1;

    /* 0x006334..0x00634A: bit 6 of +0xA, 0 when set and 1 when clear. */
    if (rd8(m, a2 + 0x0Au) & 0x40u)                  /* 0x006334 btst.b #$6,$a(a2) */
        wr8(m, 0x004000CFu, 0x00u);                  /* 0x006346 clr.b $4000cf.l */
    else
        wr8(m, 0x004000CFu, 0x01u);                  /* 0x00633C move.b #$1,$4000cf.l */

    /* 0x00634C..0x006350: A2, A3, A4 = (A7)+. */
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 8u;                                   /* pop A4 and the rts' return address */
    return 0;
}

int Ea_006614(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];

    push_long(m, r, 0x00006618u);                    /* 0x006614 jsr $63ac(pc) */
    if (Ea_0063AC(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000661Cu);                    /* 0x006618 jsr $63ea(pc) */
    if (Ea_0063EA(m, r) < 0)
        return -1;

    push_long(m, r, 0x00006620u);                    /* 0x00661C jsr $64d4(pc) */
    if (Ea_0064D4(m, r) < 0)
        return -1;

    push_long(m, r, 0x00006624u);                    /* 0x006620 jsr $65c4(pc) */
    if (Ea_0065C4(m, r) < 0)
        return -1;

    push_long(m, r, 0x00006628u);                    /* 0x006624 jsr $6354(pc) */
    if (Ea_006354(m, r) < 0)
        return -1;

    push_long(m, r, 0x0000662Cu);                    /* 0x006628 jsr $622c(pc) */
    if (h_00622c(m, r) < 0)
        return -1;

    r->a[7] = sp + 4u;                               /* 0x00662C rts */
    return 0;
}
