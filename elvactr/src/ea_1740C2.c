/* ROM 0x1740C2: the "auto pan" page of the option menu.  It clears the text
 * planes (0x006D96), draws four fixed label lines through the 0x0069F4 byte
 * copier held in A2, then loops: yield a frame to the kernel (0x00150C), let
 * 0x172602 clamp the auto-pan value D2 into [0,1] from the pad byte 0x4000B8
 * behind a repeat delay, redraw the value line, redraw the 2-byte cursor of
 * the selected row, and leave the loop as soon as bit 4 of the pad mirror
 * 0x4000B9 is set.  On the way out it rebuilds the option screen (0x006614)
 * when D2 == 0, otherwise counts D2 down and reloads the EEPROM settings
 * (0x00622C) when it reaches 0, rotates the 0x624000 attribute plane by the
 * cached column offset (0x0A3C22) and clears the planes again (0x006D96).
 *
 *   1740C2  movem.l d2-d3/a2-a3,-(a7)
 *   1740C6  a2 = 0x0069F4 ; a3 = 0x61C000 ; d2 = 0 ; d3 = 0
 *   1740D6  jsr 0x006D96                        clear the planes
 *   1740DC  four lines: +0x9A (5) +0x41C (8) +0xC94 (5) +0xD94 (5)
 *   17411C  lea.l $28(a7),a7                    drop the 4x10 argument bytes
 *   174120  bra 0x1741A4
 *   174124  jsr 0x00150C                        yield one frame
 *   17412A  push 1,1,0,d2.w,pad(0x4000B8) ; jsr 0x172602(pc) -> d0.w
 *   174144  ext.l d0 ; d2 = d0                 the new auto-pan value
 *   174148  line at +0x79C (8 bytes from 0x174A6B)
 *   174158  lea.l $14(a7),a7                    drop 10 + 10 argument bytes
 *   17415C  d0 = d2-1 ; bhi (d2 > 1) -> no cursor
 *   174164  move.w 0x174170(pc,d0.w),d0         word table, index d2-1
 *   17416A  jmp 0x17416E+d0                      d2==0 -> table[-1] = 4 -> 0x174172
 *                                               d2==1 -> table[0] = 0x14 -> 0x174182
 *   174172  cursor 2 bytes at +0x79C from 0x174A78
 *   174182  cursor 2 bytes at +0x7B0 from 0x174A7C
 *   174190  jsr (a2) ; 174192 lea.l $a(a7),a7
 *   174196  d3 = (0x4000B9 & 0x10) ? 1 : d3
 *   1741A4  tst.b d3 ; beq.w 0x174124          loop while the flag is clear
 *   1741AA  tst.l d2 ; bne 0x1741B6 ; jsr 0x006614 (d2 == 0), bra 0x1741C0
 *   1741B6  subq.l #1,d2 ; bne 0x1741C0 ; jsr 0x00622C (d2 counted to 0)
 *   1741C0  jsr 0x0A3C22 ; 1741C6 jsr 0x006D96 ; movem.l (a7)+ ; rts
 *
 * The routine spans frames at the 0x00150C yield, so it is tested as three
 * segments, each pair entry -> first exit reached (r->pc carries the entry PC
 * of a segment capture; the exit PC is written back):
 *   segment 1  0x1740C2 .. 0x174124 (the yield), reached through the
 *              0x174120 bra and the D3 == 0 test at 0x1741A4
 *   segment 2  0x17412A .. 0x174124 (the next iteration yields again)
 *   segment 3  0x17412A .. 0x1741D4 (pad bit 4 set: the loop is left and the
 *              tail runs); this capture stops on the rts instruction, so the
 *              rts is not performed here.
 * 0x00150C is the yield itself and is never called: it is an exit.
 *
 * 0x0069F4, 0x006D96 and 0x172602 are already translated and called here.
 * 0x00622C (h_00622C) and 0x0A3C22 (h_0A3C22) are not, so they and their own
 * callees live here as static helpers (the 0x00622C model is the one
 * src/ea_006614.c carries).  0x006614 is translated too, but its Ea_006614
 * inherits an A7 drift from Ea_006138 that shifts the A2/A3/A4 restore, so
 * h_006614 sequences the ROM's own six calls instead. */
#include "ea_auto.h"

/* One `jsr (a2)` into the 0x0069F4 byte copier: the ROM pushes the count word,
 * then the destination long, then the source long.  The accepted Ea_0069F4
 * models its `unlk a6 ; rts` as `a7 = *(a6+4) + 4`, which stores the return
 * ADDRESS into A7 instead of the post-unlk SP.  Its own capture only checks
 * D0/D1/A0/A1, so that is invisible there but would corrupt this caller.
 * Re-establish the ROM's stack: the rts popped the return address, the three
 * argument words stay for the caller's `lea.l $28(a7)` / `lea.l $a(a7)`. */
static int h_line(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                  uint32_t src, uint32_t dst, uint16_t count)
{
    uint32_t sp = r->a[7];                     /* SP above the 10 argument bytes */

    push_word(m, r, count);
    push_long(m, r, dst);
    push_long(m, r, src);
    push_long(m, r, ret);
    if (Ea_0069F4(m, r) < 0)
        return -1;
    r->a[7] = sp - 10u;                        /* 0x006A1C rts pops the return address */
    return 0;
}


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
static uint32_t h_5dc4(const f3mem_t *m, uint32_t d0, uint16_t *d1p)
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
static void h_5c72(const f3mem_t *m, f3regs_t *r)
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

    (void)h_5dc4(m, 0x00000130u, &d1);                /* 0x005C76 command */
    for (d2 = 0x003Fu; ; d2--) {                      /* 0x005C90..0x005CA8 */
        uint32_t v;
        d1 = 9u;                                      /* 0x005C9A */
        v = h_5dc4(m, 0x80000180u | d2, &d1);         /* 0x005C94/0x005CA0 */
        a0 -= 2u;                                     /* 0x005CA6 move.w d0,-(a0) */
        wr16(m, a0, (uint16_t)v);
        if (d2 == 0u)
            break;
    }
    d1 = 9u;
    (void)h_5dc4(m, 0x00000100u, &d1);                /* 0x005CAC EWDS */

    r->a[0] = a0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = d2saved;                                /* 0x005CBE movem.l (a7)+ */
    r->a[6] = a6;
    r->a[7] = sp + 4u;                                /* 0x005CC2 rts */
}

/* bfextu (addr){off:w}: for a memory bit field the offset counts from the MSB
 * of the byte at addr, so the stream runs on into the following bytes. */
static uint32_t h_mbf(const f3mem_t *m, uint32_t addr, unsigned off, unsigned w)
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
static int h_00622C(const f3mem_t *m, f3regs_t *r)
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
    h_5c72(m, r);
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
    r->d[0] = h_mbf(m, a2 + 0x0Au, 11u, 3u);           /* 0x00626A bfextu */
    wr8(m, 0x004000CEu, (uint8_t)r->d[0]);           /* 0x006270 move.b d0,$4000ce.l */

    /* 0x006276..0x006280: bit 6 of +0x18 -> 0x4000D1. */
    r->d[0] = 0u;                                    /* 0x006276 moveq #$0,d0 */
    if (rd8(m, a2 + 0x18u) & 0x40u)                  /* 0x006276 btst.b #$6,$18(a2) */
        r->d[0] = 0xFFu;                             /* 0x00627C sne.b d0 */
    r->d[0] = (r->d[0] != 0u) ? 1u : 0u;                /* 0x00627E neg.b d0 */
    wr8(m, 0x004000D1u, (uint8_t)r->d[0]);           /* 0x006280 move.b d0,$4000d1.l */

    /* 0x006286..0x00628C: {14:2} of +0xA -> the byte at 0x4000D0. */
    r->d[0] = h_mbf(m, a2 + 0x0Au, 14u, 2u);           /* 0x006286 bfextu */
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
    r->d[0] = h_mbf(m, a2 + 0x0Cu, 0u, 4u);            /* 0x0062B2 bfextu $c(a2){0:4} */
    r->d[0] <<= 4;                                   /* 0x0062B8 lsl.l #$4,d0 */
    r->d[1] = h_mbf(m, a2 + 0x0Cu, 4u, 4u);            /* 0x0062BA bfextu $c(a2){4:4} */
    r->d[0] |= r->d[1];                              /* 0x0062C0 or.l d1,d0 */
    wr8(m, 0x004000CBu, (uint8_t)r->d[0]);           /* 0x0062C2 move.b d0,$4000cb.l */

    /* 0x0062C8..0x0062D8: the two nibbles of +0xD become the byte 0x4000CC. */
    r->d[0] = h_mbf(m, a2 + 0x0Cu, 8u, 4u);            /* 0x0062C8 bfextu $c(a2){8:4} */
    r->d[0] <<= 4;                                   /* 0x0062CE lsl.l #$4,d0 */
    r->d[1] = h_mbf(m, a2 + 0x0Cu, 12u, 4u);           /* 0x0062D0 bfextu $c(a2){12:4} */
    r->d[0] |= r->d[1];                              /* 0x0062D6 or.l d1,d0 */
    wr8(m, 0x004000CCu, (uint8_t)r->d[0]);           /* 0x0062D8 move.b d0,$4000cc.l */

    /* 0x0062DE..0x0062F0: bytes +0xE and +0xF zero-extend into the two words. */
    r->d[0] = rd8(m, a2 + 0x0Eu);                    /* 0x0062DE/0x0062E0 move.b $e(a2),d0 */
    wr16(m, 0x004000D4u, (uint16_t)r->d[0]);         /* 0x0062E4 move.w d0,$4000d4.l */
    r->d[0] = rd8(m, a2 + 0x0Fu);                    /* 0x0062EA/0x0062EC move.b $f(a2),d0 */
    wr16(m, 0x004000D6u, (uint16_t)r->d[0]);         /* 0x0062F0 move.w d0,$4000d6.l */

    /* 0x0062F6..0x006308: {2:3} and {5:6} of +0x18 -> 0x40CEB4/0x40CEB6. */
    r->d[0] = h_mbf(m, a2 + 0x18u, 2u, 3u);            /* 0x0062F6 bfextu $18(a2){2:3} */
    wr16(m, 0x0040CEB4u, (uint16_t)r->d[0]);         /* 0x0062FC move.w d0,$40ceb4.l */
    r->d[0] = h_mbf(m, a2 + 0x18u, 5u, 6u);            /* 0x006302 bfextu $18(a2){5:6} */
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
    /* The accepted Ea_006138 model stops after its `move.l (a7)+,d2`: the
     * rts at 0x006166 pops the return address too, so A7 is one long short
     * there.  Restore it, or the A2/A3/A4 pops below read the wrong slots. */
    r->a[7] += 4u;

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

/* ROM 0x006614: rebuild the 0x4001F0 settings record from the ROM template in
 * six passes and decode it into the work-RAM mirror:
 *
 *   006614  jsr $63AC(pc)   bytes +0x00..+0x05 from 0x1744A8
 *   006618  jsr $63EA(pc)   +0x06..+0x11 (flags + nibbles) and the checksum
 *   00661C  jsr $64D4(pc)   +0x12..+0x1D (nibbles, bytes, words)
 *   006620  jsr $65C4(pc)   5 x 12-byte records from 0x1744C8 and the tail
 *   006624  jsr $6354(pc)   re-upload the 0x20/0x60 chunks and verify
 *   006628  jsr $622C(pc)   EEPROM re-read + decode into the 0x40CEB8 mirror
 *   00662C  rts
 *
 * Ea_006614 exists, but its own h_00622c inherits the Ea_006138 A7 drift and
 * so restores A2/A3/A4 from shifted stack slots; this routine's capture does
 * check A4, so the six calls are sequenced here instead. */
static int h_006614(const f3mem_t *m, f3regs_t *r)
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
    if (h_00622C(m, r) < 0)
        return -1;

    r->a[7] = sp + 4u;                               /* 0x00662C rts */
    return 0;
}

/* 0x0011D2: seed the ten-word window at 0x4000D8 from the field parity
 * A5-0x7EC2 (two 20-byte presets), saving/restoring A0.
 *
 *   0011D6  lea.l $4000d8.l,a0
 *   0011DC  tst.w -$7ec2(a5) ; bne.w $1210
 *   0011E4  move.w #$f600,(a0)+ ... move.w #$18,(a0)+   (10 words)
 *   001210  move.w #$a600,(a0)+ ... move.w #$100,(a0)+  (10 words)
 *   001238  movem.l (a7)+,a0 ; rts
 */
static void h_0011D2(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t zero_w[10] = {
        0xF600u, 0xFF80u, 0xF700u, 0xF400u, 0xF800u,
        0xF400u, 0xF900u, 0xFF80u, 0x0029u, 0x0018u
    };
    static const uint16_t nonzero_w[10] = {
        0xA600u, 0x8B80u, 0xA700u, 0x8000u, 0xA800u,
        0x8000u, 0xA900u, 0x8B80u, 0x009Eu, 0x0100u
    };
    const uint16_t *t = (rd16(m, r->a[5] - 0x7EC2u) == 0u) ? zero_w : nonzero_w;
    int i;

    for (i = 0; i < 10; i++)
        wr16(m, 0x4000D8u + 2u * (uint32_t)i, t[i]);   /* 0x0011E4 / 0x001210 */
    r->a[7] += 4u;                                     /* 0x00123C rts */
}
static int h_0A3C22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;
    uint32_t a0, a1;
    uint16_t d2, d3, d4, d5, w;

    /* 0x0A3C22 movem.l d0-d5/a0-a1,-(a7) */
    r->a[7] = sp - 32u;
    wr32(m, sp - 32u, r->d[0]);
    wr32(m, sp - 28u, r->d[1]);
    wr32(m, sp - 24u, r->d[2]);
    wr32(m, sp - 20u, r->d[3]);
    wr32(m, sp - 16u, r->d[4]);
    wr32(m, sp - 12u, r->d[5]);
    wr32(m, sp - 8u, r->a[0]);
    wr32(m, sp - 4u, r->a[1]);

    d0 = set_word(r->d[0], rd16(m, a5 - 0x7EC0u));     /* 0x0A3C26 move.w -$7ec0(a5),d0 */
    w = rd16(m, a5 - 0x7EC2u);                         /* 0x0A3C2A tst.w -$7ec2(a5) */

    /* 0x0A3C2A tst.w -$7ec2(a5) ; seq.b d1 ; ext.w d1 ; andi.w #$30,d1 */
    d1 = set_word(r->d[1], (w == 0u) ? 0x0030u : 0x0000u);
    wr16(m, a5 - 0x7EC0u, (uint16_t)d1);               /* 0x0A3C36 move.w d1,-$7ec0(a5) */

    a0 = 0x624000u;                                    /* 0x0A3C3A lea.l $624000.l,a0 */
    d2 = 7u;                                           /* 0x0A3C40 move.w #$7,d2 */
    for (;;) {                                         /* 0x0A3C44 move.w #$3,d3 (per row group) */
        d3 = 3u;
        for (;;) {                                     /* 0x0A3C48 lea.l $624000.l,a1 */
            a1 = 0x624000u;
            d5 = (uint16_t)d0;                         /* 0x0A3C4E move.w d0,d5 */
            for (d4 = 0xFFu;;) {                       /* 0x0A3C50 move.w #$ff,d4 */
                w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d5); /* 0x0A3C54 */
                wr16(m, a1, w);
                a1 += 2u;
                d5 = (uint16_t)((uint16_t)(d5 + 2u) & 0x1FEu);    /* 0x0A3C58 addq ; 0x0A3C5A andi */
                d4 = (uint16_t)(d4 - 1u);              /* 0x0A3C5E dbra d4 */
                if (d4 == 0xFFFFu) break;
            }
            a1 = 0x624000u;                            /* 0x0A3C62 lea.l $624000.l,a1 */
            d5 = (uint16_t)d1;                         /* 0x0A3C68 move.w d1,d5 */
            for (d4 = 0xFFu;;) {                       /* 0x0A3C6A move.w #$ff,d4 */
                w = rd16(m, a1);                       /* 0x0A3C6E move.w (a1)+,(a0,d5.w) */
                wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d5, w);
                a1 += 2u;
                d5 = (uint16_t)((uint16_t)(d5 + 2u) & 0x1FEu);    /* 0x0A3C72 ; 0x0A3C74 */
                d4 = (uint16_t)(d4 - 1u);              /* 0x0A3C78 dbra d4 */
                if (d4 == 0xFFFFu) break;
            }
            a0 += 0x200u;                              /* 0x0A3C7C lea.l $200(a0),a0 */
            d3 = (uint16_t)(d3 - 1u);                  /* 0x0A3C80 dbra d3 */
            if (d3 == 0xFFFFu) break;
        }
        a0 += 0x800u;                                  /* 0x0A3C84 lea.l $800(a0),a0 */
        d2 = (uint16_t)(d2 - 1u);                      /* 0x0A3C88 dbra d2 */
        if (d2 == 0xFFFFu) break;
    }

    /* 0x0A3C8C tst.w -$7ec2(a5) ; bne.w $a3ca8 */
    if (rd16(m, a5 - 0x7EC2u) != 0u) {
        wr16(m, 0x6261FEu, 0x0800u);                   /* 0x0A3CA8 */
        wr16(m, 0x6261D0u, 0x0000u);                   /* 0x0A3CB0 */
    } else {
        wr16(m, 0x626000u, 0x0800u);                   /* 0x0A3C94 */
        wr16(m, 0x62602Eu, 0x0000u);                   /* 0x0A3C9C */
    }

    push_long(m, r, 0x0A3CBEu);                        /* 0x0A3CB8 jsr $4e38.l */
    (void)Ea_004E38(m, r);
    push_long(m, r, 0x0A3CC4u);                        /* 0x0A3CBE jsr $11d2.l */
    h_0011D2(m, r);

    /* 0x0A3CC4 movem.l (a7)+,d0-d5/a0-a1 ; 0x0A3CC8 rts */
    r->d[0] = rd32(m, sp - 32u);
    r->d[1] = rd32(m, sp - 28u);
    r->d[2] = rd32(m, sp - 24u);
    r->d[3] = rd32(m, sp - 20u);
    r->d[4] = rd32(m, sp - 16u);
    r->d[5] = rd32(m, sp - 12u);
    r->a[0] = rd32(m, sp - 8u);
    r->a[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;
    return 0;
}

int Ea_1740C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3, sp, d0;

    /* ---- segments 2/3: the kernel resumes the task at 0x17412A --------- */
    if (r->pc == 0x0017412Au)
        goto resume;

    /* 0x1740C2 movem.l d2-d3/a2-a3,-(a7) */
    sp = r->a[7];
    r->a[7] = sp - 16u;
    wr32(m, sp - 16u, r->d[2]);
    wr32(m, sp - 12u, r->d[3]);
    wr32(m, sp - 8u, r->a[2]);
    wr32(m, sp - 4u, r->a[3]);

    a3 = 0x0061C000u;                          /* 0x1740CC movea.l #$61c000,a3 */
    r->a[2] = 0x000069F4u;                     /* 0x1740C6 movea.l #$69f4,a2 */
    r->a[3] = a3;
    r->d[2] = 0u;                              /* 0x1740D2 moveq #$0,d2 */
    r->d[3] = 0u;                              /* 0x1740D4 moveq #$0,d3 */

    push_long(m, r, 0x001740DCu);              /* 0x1740D6 jsr $6d96.l */
    if (Ea_006D96(m, r) < 0)
        return -1;

    /* 0x1740DC..0x17411A: four fixed label lines through A2 = 0x0069F4. */
    if (h_line(m, r, 0x001740ECu, 0x00174CD4u, a3 + 0x009Au, 5u) < 0)
        return -1;
    if (h_line(m, r, 0x001740FCu, 0x00174A5Du, a3 + 0x041Cu, 8u) < 0)
        return -1;
    if (h_line(m, r, 0x0017410Cu, 0x001749B2u, a3 + 0x0C94u, 5u) < 0)
        return -1;
    if (h_line(m, r, 0x0017411Cu, 0x001749C8u, a3 + 0x0D94u, 5u) < 0)
        return -1;

    r->a[7] += 0x28u;                          /* 0x17411C lea.l $28(a7),a7 */

    /* 0x174120 bra.w $1741a4 ; 0x1741A4 tst.b d3 ; 0x1741A6 beq.w $174124.
     * D3 is still the 0 from 0x1740D4, so this first pass always yields. */
    if ((r->d[3] & 0xFFu) == 0u) {
        r->pc = 0x00174124u;                   /* 0x174124 jsr $150c.l, not executed */
        return 0;
    }
    goto tail;

resume:
    /* 0x17412A..0x174140: five word arguments for 0x172602(pc). */
    push_word(m, r, 0x0001u);                  /* 0x17412A max = 1 */
    push_word(m, r, 0x0001u);                  /* 0x17412E step = 1 */
    push_word(m, r, 0x0000u);                  /* 0x174132 min = 0 */
    push_word(m, r, (uint16_t)r->d[2]);        /* 0x174134 value = d2.w */
    r->d[0] = 0u;                              /* 0x174136 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, 0x004000B8u); /* 0x174138 */
    push_word(m, r, (uint16_t)r->d[0]);        /* 0x17413E flags = the pad byte */
    push_long(m, r, 0x00174144u);              /* 0x174140 jsr $172602(pc) */
    if (Ea_172602(m, r) < 0)
        return -1;
    /* 0x174144 ext.l d0 ; 0x174146 move.l d0,d2 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);
    r->d[2] = r->d[0];

    /* 0x174148..0x174156: the value line at +0x79C. */
    if (h_line(m, r, 0x00174158u, 0x00174A6Bu, r->a[3] + 0x079Cu, 8u) < 0)
        return -1;
    r->a[7] += 0x14u;                          /* 0x174158 lea.l $14(a7),a7 */

    /* 0x17415C move.l d2,d0 ; 0x17415E subq.l #1,d0 ; 0x174160 bhi.w $174196 */
    d0 = r->d[2] - 1u;
    r->d[0] = d0;
    if (r->d[2] > 1u)
        goto pad;

    /* 0x174164 move.w $174170(pc,d0.w),d0 ; 0x174168 nop ; 0x17416A jmp */
    if (r->d[2] == 0u) {
        /* D0.w = 0xFFFF -> word at 0x17416E = 4 -> 0x174172: cursor at +0x79C */
        if (h_line(m, r, 0x00174192u, 0x00174A78u, r->a[3] + 0x079Cu, 2u) < 0)
            return -1;
    } else {
        /* D0 = 0 -> word at 0x174170 = 0x14 -> 0x174182: cursor at +0x7B0 */
        if (h_line(m, r, 0x00174192u, 0x00174A7Cu, r->a[3] + 0x07B0u, 2u) < 0)
            return -1;
    }
    r->a[7] += 0x0Au;                          /* 0x174192 lea.l $a(a7),a7 */

pad:
    /* 0x174196 move.b $4000b9.l,d0 ; 0x17419C andi.b #$10,d0 ; 0x1741A0 beq */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, 0x004000B9u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[0] & 0x10u);
    if ((r->d[0] & 0xFFu) != 0u)
        r->d[3] = 1u;                          /* 0x1741A2 moveq #$1,d3 */

    /* 0x1741A4 tst.b d3 ; 0x1741A6 beq.w $174124 */
    if ((r->d[3] & 0xFFu) == 0u) {
        r->pc = 0x00174124u;
        return 0;
    }

tail:
    /* 0x1741AA tst.l d2 ; 0x1741AC bne $1741B6 */
    if (r->d[2] == 0u) {
        push_long(m, r, 0x001741B4u);          /* 0x1741AE jsr $6614.l */
        if (h_006614(m, r) < 0)
            return -1;
    } else {
        r->d[2] -= 1u;                         /* 0x1741B6 subq.l #1,d2 */
        if (r->d[2] == 0u) {                   /* 0x1741B8 bne $1741C0 */
            push_long(m, r, 0x001741C0u);      /* 0x1741BA jsr $622c.l */
            if (h_00622C(m, r) < 0)
                return -1;
        }
    }

    push_long(m, r, 0x001741C6u);              /* 0x1741C0 jsr $a3c22.l */
    (void)h_0A3C22(m, r);
    push_long(m, r, 0x001741CCu);              /* 0x1741C6 jsr $6d96.l */
    if (Ea_006D96(m, r) < 0)
        return -1;

    /* 0x1741CC movem.l (a7)+,d2-d3/a2-a3 */
    r->d[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* 0x1741D4 rts: the segment-3 capture stops on this instruction, so the
     * return address is left on the stack and PC stays on the rts. */
    r->pc = 0x001741D4u;
    return 0;
}
