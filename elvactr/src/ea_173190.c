/* ROM 0x173190: the settings/options page task body of the attract sequence.
 * It clears the playfield (0x006D96), re-reads the serial-EEPROM settings
 * block at 0x4001F0 and publishes what it decodes (0x00622C), queues the two
 * page banners through 0x0069F4 (0x174ACF at 0x61C09A with count 5, 0x174A5D
 * at 0x61C41C with count 8), then pumps frames: yield (jsr 0x00150C), clamp the
 * menu cursor through 0x172602 (input byte 0x4000B8, cursor D2, range 0..1),
 * redraw the cursor line (0x174A6B at 0x61C79C), pick the banner the cursor
 * selects out of the word table at 0x173224, and repeat until bit 4 of the
 * byte at 0x4000B9 is set (D3 = done flag).  It then stores the settings
 * (0x00662E when D2 == 0, else one more 0x00622C after D2 -= 1) and resets the
 * playfield again.
 *
 * The routine spans frames (it yields at 0x1731D8), so it is translated as the
 * two segments the captures use; the entry PC picks one:
 *   0x173190 -> 0x1731D8  prologue, settings, the two banners, reach the yield
 *   0x1731DE -> 0x1731D8  one loop pass that branches back to the yield
 *   0x1731DE -> 0x173282  one loop pass whose D3 is set: the tail and the rts
 * The last one stops at the rts instruction itself, before it is executed
 * (that is the capture's exit PC, so a[7] is left after the four movem pops);
 * a resume segment cannot use capture_fn's F3_EXIT=ret, whose return address
 * would have to sit at the entry SP and here it is 16 bytes above it.  The
 * same convention is used by the accepted segment draft ea_0A398A.c.
 *
 * 0x00622C and its EEPROM block read 0x005C72 have no translation, so they are
 * static helpers here (0x005C72 drives the same 93C46 model ea_00662E.c
 * keeps, seeded from the settings block itself).  0x0069F4 is translated here
 * too, because Ea_0069F4 leaves A7 at the return address it reads instead of
 * the popped slot.  Everything else comes from ea_auto.h.
 *
 * Captures (injected at the per-frame hook 0x0105B8 of P_play3500, with
 * F3_FRAMEVAR=400142 F3_GFX=1 F3_SPR=1 F3_EXITPC=1 F3_NOIRQ=1 F3_REMASK=16A4
 * F3_MAXFRAMES=80; merged into elvactr/work/ram/fn_173190 by cap_concat.py):
 *   0x173190 -> 0x1731D8  F3_INJECT=173190 F3_INJECT_ABORT=1 F3_EXIT=1731D8
 *   0x1731DE -> 0x1731D8  F3_INJECT=1731DE F3_INJECT_ABORT=1
 *                         F3_EXIT=1731D8,173282 F3_INJECT_REGS="D2=1,D3=0,
 *                         A2=69F4,A3=61C000" F3_POKE8="4000B8=00,4000B9=00"
 *   0x1731DE -> 0x173282  the same with F3_POKE8="4000B8=00,4000B9=10" (bit 4
 *                         of 0x4000B9 sets D3, so the tail runs and reaches
 *                         the rts)
 * D2 = 1 is the only cursor value that survives 0x172602 and the bhi test: for
 * D2 = 0 the subq borrows, bhi is not taken and the ROM jumps through a garbage
 * table index (the 0x173236 handler and the D2 == 0 tail at 0x173262 are dead
 * for this call site). */
#include "ea_auto.h"

#define SEG_YIELD 0x001731D8u       /* jsr $150c.l: the task yield, not executed */
#define SEG_RTS   0x00173282u       /* the routine's rts, not executed */

/* ---- serial 93C46, the model ea_006354.c / ea_00662E.c drive ------------- */

static f3_eeprom_t g_eep;

/* The capture carries no 93C46 image (no fn_173190_eep.bin), so the block read
 * runs against this device.  Its content is seeded from the settings block the
 * game keeps at 0x4001F0, which is what the read writes back into the same
 * words, so the block comes out unchanged as in the captured post image. */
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

/* ROM 0x005DC4: one serial EEPROM transfer.  D0 holds the stream (D1+1 bits,
 * MSB first); bit 31 asks for a 16-bit receive, bit 30 for a ready poll.  The
 * caller enters it with a jmp, so it returns through a6 (no return address). */
static uint32_t eep_xfer(const f3mem_t *m, uint32_t d0, uint16_t *d1p)
{
    uint16_t d1 = *d1p;
    uint8_t latch;

    latch = (uint8_t)(rd8(m, 0x4001ECu) | 0x10u);       /* 0x005DC4 bset.b #4 */
    wr8(m, 0x4001ECu, latch);
    eep_port_write(m, latch);                          /* 0x005DCC move.b */

    do {
        if ((d0 >> (d1 & 31u)) & 1u) {                 /* 0x005DD6 btst.l d1,d0 */
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u);
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch | 0x04u);          /* 0x005DFE bset.b #2 */
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
        } else {
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u);
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch & 0xFBu);          /* 0x005DE2 bclr.b #2 */
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
        }
        latch = (uint8_t)(rd8(m, 0x4001ECu) | 0x08u);  /* 0x005E10 bset.b #3 */
        wr8(m, 0x4001ECu, latch);
        eep_port_write(m, latch);                      /* the CLK pulse */
    } while (d1-- != 0u);                              /* dbra d1 */

    if (d0 & 0x80000000u) {                            /* 0x005E26 add.l d0,d0 */
        latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u);  /* 0x005E2A bclr.b #3 */
        wr8(m, 0x4001ECu, latch);
        eep_port_write(m, latch);
        d0 = 0x00010000u;                              /* 0x005E3C moveq #1 ; swap */
        for (;;) {                                     /* 16 bits of DO into D0 */
            latch = (uint8_t)(rd8(m, 0x4001ECu) | 0x08u);
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u);
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
            if (eep_port_read(m) != 0u)                /* 0x005E64 btst.b #0 */
                d0 += 1u;                              /* 0x005E6E addq.l #1,d0 */
            {
                uint32_t carry = d0 >> 31;             /* 0x005E70 add.l d0,d0 */
                d0 += d0;
                if (carry == 0u)
                    continue;
            }
            break;
        }
        d0 = (uint32_t)((int32_t)d0 >> 1);             /* 0x005E74 asr.l #1 */
    } else {
        uint32_t carry2;

        d0 += d0;                                      /* 0x005E78 add.l d0,d0 */
        carry2 = d0 >> 31;
        if (carry2 != 0u) {                            /* 0x005E7A bcc */
            latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xF7u);
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch & 0xFBu);          /* 0x005E84 bclr.b #2 */
            wr8(m, 0x4001ECu, latch);
            latch = (uint8_t)(latch & 0xEFu);          /* 0x005E8C bclr.b #4 */
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
            latch = (uint8_t)(latch | 0x10u);          /* 0x005E9E bset.b #4 */
            wr8(m, 0x4001ECu, latch);
            eep_port_write(m, latch);
            while (eep_port_read(m) == 0u) {           /* 0x005EB0 btst/beq */
            }
        }
    }

    latch = (uint8_t)(rd8(m, 0x4001ECu) & 0xEFu);      /* 0x005EBA bclr.b #4 */
    wr8(m, 0x4001ECu, latch);
    eep_port_write(m, latch);
    *d1p = d1;
    return d0;
}

/* ROM 0x005C72: read the 64 settings words from the EEPROM into the block at
 * the pushed argument (0x4001F0), 0x40 words descending from +0x80.  The
 * continuations 0x5C88 / 0x5CA6 / 0x5CBE are the jmp (a6) returns of
 * 0x005DC4; the entry pushes D2/A6 and the exit pops them and rts. */
static void s_5C72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                             /* slot of the return address */
    uint32_t arg = rd32(m, sp + 4u);                   /* $c(a7) after the movem */
    uint32_t a0 = arg + 0x80u;                         /* 0x005C8C lea $80(a0),a0 */
    uint16_t d1 = 9u;
    uint16_t d2;
    uint32_t d2saved = r->d[2], a6 = r->a[6];
    uint32_t last = 0;
    unsigned k;

    r->a[7] = sp - 8u;                                 /* 0x005C72 movem.l d2/a6,-(a7) */
    wr32(m, sp - 8u, d2saved);
    wr32(m, sp - 4u, a6);

    /* The harness carries no 93C46 image.  The block this read writes back is
     * the one the game already keeps at the argument address (its pre and post
     * images are identical in the capture), so the device is seeded from it. */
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

    /* 0x005C76 move.l #$130,d0 ; 0x005C7C moveq #$9,d1 ; jmp $5dc4(pc) */
    last = eep_xfer(m, 0x00000130u, &d1);

    /* 0x005C88 movea.l $c(a7),a0 ; lea $80(a0),a0 ; moveq #$3f,d2 */
    d2 = 0x003Fu;
    do {
        /* 0x005C92 move.l d2,d0 ; ori.l #$80000180,d0 ; 0x005C9A moveq #$9,d1 */
        d1 = 9u;
        last = eep_xfer(m, 0x80000180u | d2, &d1);
        a0 -= 2u;                                      /* 0x005CA6 move.w d0,-(a0) */
        wr16(m, a0, (uint16_t)last);
    } while (d2-- != 0u);                              /* 0x005CA8 dbra d2 */

    /* 0x005CAC move.l #$100,d0 ; moveq #$9,d1 ; jmp $5dc4 (EWDS) */
    last = eep_xfer(m, 0x00000100u, &d1);

    r->d[0] = last;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->d[2] = d2saved;                                 /* 0x005CBE movem.l (a7)+ */
    r->a[6] = a6;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                 /* 0x005CC2 rts */
}

/* ---- 0x00622C: reload the settings block and publish what it decodes ------
 *   00622C  movem.l a2-a4,-(a7) ; a2 = 0x4001F0 ; a3 = 0x40013E ; a4 = 0x40CEB8
 *   006242  move.l a2,-(a7) ; jsr 0x005C72 ; addq.l #4,a7
 *   00624C  bit 7 of a2+0xA  -> word 0x40013E = NOT(flag*0xFFFF) [0 / 0xFFFF]
 *   00626A  a2+0xA {11:3}    -> byte 0x4000CE
 *   006276  bit 6 of a2+0x18 -> byte 0x4000D1
 *   006286  a2+0xA {14:2}    -> byte 0x4000D0
 *   006292  bit 7 of a2+0x18 -> byte 0x4000D3
 *   0062A2  bit 5 of a2+0xA  -> byte 0x4000D2
 *   0062B2  a2+0xC {0:4}<<4 | a2+0xC {4:4}  -> byte 0x4000CB
 *   0062C8  a2+0xC {8:4}<<4 | a2+0xC {12:4} -> byte 0x4000CC
 *   0062DE  byte a2+0xE -> word 0x4000D4 ; 0062EA byte a2+0xF -> word 0x4000D6
 *   0062F6  a2+0x18 {2:3} -> word 0x40CEB4 ; 006302 a2+0x18 {5:6} -> word 0x40CEB6
 *   00630E  bit 4 of a2+0x19 -> word 0x40CEB8 (same NOT(flag*0xFFFF) idiom)
 *   00632C  jsr 0x00619E ; 006330 jsr 0x006138
 *   006334  bit 6 of a2+0xA clear -> byte 0x4000CF = 1, set -> 0
 *   00634C  movem.l (a7)+,a2-a4 ; rts
 *
 * The bit-test idiom is moveq #0 / btst / sne.b (0xFF when set) / neg.b (0x01),
 * so each published flag byte is 1 or 0.  bfextu on memory counts the bitfield
 * offset from the MSB of the byte at the effective address. */
static void s_622C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];                        /* slot of the return address */
    const uint32_t a2saved = r->a[2], a3saved = r->a[3], a4saved = r->a[4];
    uint32_t v;

    /* 0x00622C movem.l a2-a4,-(a7): a2 at e-12, a3 at e-8, a4 at e-4 */
    r->a[7] = e - 12u;
    wr32(m, e - 12u, a2saved);
    wr32(m, e - 8u, a3saved);
    wr32(m, e - 4u, a4saved);
    r->a[2] = 0x004001F0u;                             /* 0x006230 */
    r->a[3] = 0x0040013Eu;                             /* 0x006236 */
    r->a[4] = 0x0040CEB8u;                             /* 0x00623C */

    push_long(m, r, 0x004001F0u);                      /* 0x006242 move.l a2,-(a7) */
    push_long(m, r, 0x0000624Au);                      /* 0x006244 jsr $5c72.l */
    s_5C72(m, r);
    r->a[7] += 4u;                                     /* 0x00624A addq.l #4,a7 */

    /* 0x00624C moveq #$0,d0 ; 0x00624E btst.b #$7,$a(a2) ; 0x006254 sne.b d0
     * (0xFF when set) ; 0x006256 neg.b d0 (0x01) ; 0x006258 muls.l #$ffff,d0 */
    r->d[0] = 0u;
    if ((rd8(m, r->a[2] + 0x0Au) & 0x80u) != 0u)
        r->d[0] = 0xFFu;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)(uint8_t)(0u - (r->d[0] & 0xFFu));
    r->d[0] = (uint32_t)((int32_t)r->d[0] * (int32_t)0x0000FFFF);
    wr16(m, r->a[3], (uint16_t)r->d[0]);               /* 0x006260 move.w d0,(a3) */
    r->d[0] = 0u;                                      /* 0x006262 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[3]);
    r->d[0] = ~r->d[0];                                /* 0x006266 not.l d0 */
    wr16(m, r->a[3], (uint16_t)r->d[0]);               /* 0x006268 move.w d0,(a3) */

    v = rd16(m, r->a[2] + 0x0Au);                      /* 0x00626A bfextu $a(a2){11:3} */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((v >> 2) & 7u);
    wr8(m, 0x004000CEu, (uint8_t)r->d[0]);             /* 0x006270 */

    /* 0x006276 btst.b #$6,$18(a2) ; 0x00627C sne.b d0 ; 0x00627E neg.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              ((rd8(m, r->a[2] + 0x18u) & 0x40u) ? 0x01u : 0x00u);
    wr8(m, 0x004000D1u, (uint8_t)r->d[0]);             /* 0x006280 */

    v = rd16(m, r->a[2] + 0x0Au);                      /* 0x006286 bfextu $a(a2){14:2} */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (v & 3u);
    wr8(m, 0x004000D0u, (uint8_t)r->d[0]);             /* 0x00628C */

    /* 0x006292 btst.b #$7,$18(a2) ; 0x006298 sne.b d0 ; 0x00629A neg.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              ((rd8(m, r->a[2] + 0x18u) & 0x80u) ? 0x01u : 0x00u);
    wr8(m, 0x004000D3u, (uint8_t)r->d[0]);             /* 0x00629C */

    /* 0x0062A2 btst.b #$5,$a(a2) ; 0x0062A8 sne.b d0 ; 0x0062AA neg.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              ((rd8(m, r->a[2] + 0x0Au) & 0x20u) ? 0x01u : 0x00u);
    wr8(m, 0x004000D2u, (uint8_t)r->d[0]);             /* 0x0062AC */

    v = rd16(m, r->a[2] + 0x0Cu);                      /* 0x0062B2 bfextu $c(a2){0:4} */
    r->d[0] = ((v >> 12) & 0xFu) << 4;                 /* 0x0062B8 lsl.l #4,d0 */
    r->d[1] = (v >> 8) & 0xFu;                         /* 0x0062BA bfextu $c(a2){4:4},d1 */
    r->d[0] |= r->d[1];                                /* 0x0062C0 or.l d1,d0 */
    wr8(m, 0x004000CBu, (uint8_t)r->d[0]);             /* 0x0062C2 move.b d0,$4000cb */

    v = rd16(m, r->a[2] + 0x0Cu);                      /* 0x0062C8 bfextu $c(a2){8:4} */
    r->d[0] = ((v >> 4) & 0xFu) << 4;                  /* 0x0062CE lsl.l #4,d0 */
    r->d[1] = v & 0xFu;                                /* 0x0062D0 bfextu $c(a2){12:4},d1 */
    r->d[0] |= r->d[1];                                /* 0x0062D6 or.l d1,d0 */
    wr8(m, 0x004000CCu, (uint8_t)r->d[0]);             /* 0x0062D8 move.b d0,$4000cc */

    r->d[0] = rd8(m, r->a[2] + 0x0Eu);                 /* 0x0062DE/0x0062E0 */
    wr16(m, 0x004000D4u, (uint16_t)r->d[0]);           /* 0x0062E4 move.w d0,$4000d4 */

    r->d[0] = rd8(m, r->a[2] + 0x0Fu);                 /* 0x0062EA/0x0062EC */
    wr16(m, 0x004000D6u, (uint16_t)r->d[0]);           /* 0x0062F0 move.w d0,$4000d6 */

    v = rd16(m, r->a[2] + 0x18u);                      /* 0x0062F6 bfextu $18(a2){2:3} */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((v >> 11) & 7u);
    wr16(m, 0x0040CEB4u, (uint16_t)r->d[0]);           /* 0x0062FC move.w d0,$40ceb4 */

    v = rd16(m, r->a[2] + 0x18u);                      /* 0x006302 bfextu $18(a2){5:6} */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((v >> 5) & 0x3Fu);
    wr16(m, 0x0040CEB6u, (uint16_t)r->d[0]);           /* 0x006308 move.w d0,$40ceb6 */

    /* 0x00630E..0x00632A: the same polarity idiom on bit 4 of a2+0x19 */
    r->d[0] = 0u;
    if ((rd8(m, r->a[2] + 0x19u) & 0x10u) != 0u)
        r->d[0] = 0xFFu;                               /* 0x006316 sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)(uint8_t)(0u - (r->d[0] & 0xFFu));
    r->d[0] = (uint32_t)((int32_t)r->d[0] * (int32_t)0x0000FFFF); /* 0x00631A */
    wr16(m, r->a[4], (uint16_t)r->d[0]);               /* 0x006322 move.w d0,(a4) */
    r->d[0] = 0u;                                      /* 0x006324 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[4]);
    r->d[0] = ~r->d[0];                                /* 0x006328 not.l d0 */
    wr16(m, r->a[4], (uint16_t)r->d[0]);               /* 0x00632A move.w d0,(a4) */

    push_long(m, r, 0x00006330u);                      /* 0x00632C jsr $619e(pc) */
    Ea_00619E(m, r);
    push_long(m, r, 0x00006334u);                      /* 0x006330 jsr $6138(pc) */
    Ea_006138(m, r);

    /* 0x006334 btst.b #$6,$a(a2) ; 0x00633A bne $6346 ; 0x00633C move.b #$1
     * ; 0x006346 clr.b -- both target the byte 0x4000CF */
    wr8(m, 0x004000CFu,
        (rd8(m, r->a[2] + 0x0Au) & 0x40u) ? 0x00u : 0x01u);

    r->a[2] = rd32(m, e - 12u);                        /* 0x00634C movem.l (a7)+ */
    r->a[3] = rd32(m, e - 8u);
    r->a[4] = rd32(m, e - 4u);
    r->a[7] = e + 4u;                                  /* 0x006352 rts */
}

/* ROM 0x0069F4: copy the NUL-terminated string at arg1 into the tile plane at
 * arg2, two bytes per character (attribute d7<<1, then the character), and
 * return the end pointer in D0.  D7/A0/A1/A6 are saved and restored and the rts
 * pops the return address, so A7 ends at entry SP + 4.
 *   args (after the link): A6+8 = src long, A6+0xC = dst long, A6+0x10 = count.
 * Ea_0069F4 in ea_auto.h leaves A7 at the return address it reads instead of at
 * the popped slot, which the segment SP compare would see, so the copy is
 * translated here (as the accepted segment draft ea_0A398A.c does). */
static void s_69F4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];                       /* slot of the return address */
    const uint32_t a6 = sp - 4u;
    uint32_t a0, a1, d0;
    uint16_t d7;

    wr32(m, a6, r->a[6]);                              /* 0x0069F4 link.w a6,#0 */
    r->a[7] = a6 - 12u;                                /* 0x0069F8 movem.l d7/a0-a1 */
    wr32(m, r->a[7] + 0u, r->d[7]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);

    a0 = rd32(m, a6 + 8u);                             /* 0x0069FC movea.l $8(a6),a0 */
    a1 = rd32(m, a6 + 12u);                            /* 0x006A00 movea.l $c(a6),a1 */
    d7 = (uint16_t)(rd16(m, a6 + 16u) << 1);           /* 0x006A04 + 0x006A08 add.w */

    for (;;) {
        d0 = rd8(m, a0);                               /* 0x006A0A move.b (a0)+,d0 */
        a0 += 1u;
        if ((d0 & 0xFFu) == 0u)                        /* 0x006A0C beq */
            break;
        wr8(m, a1, (uint8_t)d7);                       /* 0x006A0E move.b d7,(a1)+ */
        a1 += 1u;
        wr8(m, a1, (uint8_t)d0);                       /* 0x006A10 move.b d0,(a1)+ */
        a1 += 1u;
    }

    r->d[0] = a1;                                      /* 0x006A14 move.l a1,d0 */
    r->d[7] = rd32(m, r->a[7] + 0u);                   /* 0x006A16 movem.l (a7)+ */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, a6);                             /* 0x006A1A unlk a6 */
    r->a[7] = sp + 4u;                                 /* 0x006A1C rts */
}

/* 0x0069F4 reached through A2: only the translated target is known.  The
 * return address is already on the stack and the callee pops it. */
static int s_a2_call(const f3mem_t *m, f3regs_t *r)
{
    if (r->a[2] == 0x000069F4u) {
        s_69F4(m, r);
        return 0;
    }
    return -1;
}

/* 0x17325E..0x173282: tst.l d2 selects the settings store (0x00662E for 0,
 * one 0x00622C after D2 -= 1 when it drops to 0, nothing above that), then the
 * playfield is reset, D2/D3/A2/A3 are popped and the routine reaches its rts. */
static uint32_t tail_17325E(const f3mem_t *m, f3regs_t *r)
{
    if (r->d[2] == 0u) {                               /* 0x17325E tst.l d2 */
        push_long(m, r, 0x00173268u);                  /* 0x173262 jsr $662e.l */
        Ea_00662E(m, r);
    } else {                                           /* 0x173260 bne 0x17326A */
        r->d[2] -= 1u;                                 /* 0x17326A subq.l #1,d2 */
        if (r->d[2] == 0u) {                           /* 0x17326C bne 0x173274 */
            push_long(m, r, 0x00173274u);              /* 0x17326E jsr $622c.l */
            s_622C(m, r);
        }
    }
    push_long(m, r, 0x0017327Au);                      /* 0x173274 jsr $6d96.l */
    Ea_006D96(m, r);

    r->d[2] = rd32(m, r->a[7]);                        /* 0x17327A movem.l (a7)+ */
    r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]);                        /* 0x17327C */
    r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]);                        /* 0x17327E */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[7]);                        /* 0x173280 */
    r->a[7] += 4u;
    return SEG_RTS;                                    /* 0x173282 rts */
}

int Ea_173190(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    switch (r->pc) {
    case 0x00173190u:
        /* 0x173190 movem.l d2-d3/a2-a3,-(a7) */
        r->a[7] -= 16u;
        wr32(m, r->a[7] + 0u, r->d[2]);
        wr32(m, r->a[7] + 4u, r->d[3]);
        wr32(m, r->a[7] + 8u, r->a[2]);
        wr32(m, r->a[7] + 12u, r->a[3]);
        r->a[2] = 0x000069F4u;                         /* 0x173194 movea.l #$69f4 */
        r->a[3] = 0x0061C000u;                         /* 0x17319A movea.l #$61c000 */
        r->d[2] = 0u;                                  /* 0x1731A0 moveq #$0,d2 */
        r->d[3] = 0u;                                  /* 0x1731A2 moveq #$0,d3 */

        push_long(m, r, 0x001731AAu);                  /* 0x1731A4 jsr $6d96.l */
        Ea_006D96(m, r);
        push_long(m, r, 0x001731B0u);                  /* 0x1731AA jsr $622c.l */
        s_622C(m, r);

        /* 0x1731B0 move.w #$5,-(a7) ; 0x1731B4 pea $9a(a3) ;
         * 0x1731B8 pea $174acf ; 0x1731BE jsr (a2) */
        push_word(m, r, 5u);
        push_long(m, r, r->a[3] + 0x009Au);
        push_long(m, r, 0x00174ACFu);
        push_long(m, r, 0x001731C0u);
        if (s_a2_call(m, r) < 0)
            return -1;

        /* 0x1731C0 move.w #$8,-(a7) ; 0x1731C4 pea $41c(a3) ;
         * 0x1731C8 pea $174a5d ; 0x1731CE jsr (a2) */
        push_word(m, r, 8u);
        push_long(m, r, r->a[3] + 0x041Cu);
        push_long(m, r, 0x00174A5Du);
        push_long(m, r, 0x001731D0u);
        if (s_a2_call(m, r) < 0)
            return -1;

        r->a[7] += 0x14u;                              /* 0x1731D0 lea $14(a7),a7 */
        /* 0x1731D4 bra.w $173258: D3 is 0 here, so tst.b d3 / beq takes the
         * yield. */
        if ((uint8_t)r->d[3] != 0u) {
            r->pc = tail_17325E(m, r);
            return 0;
        }
        r->pc = SEG_YIELD;                             /* 0x1731D8 jsr $150c.l */
        return 0;

    case 0x001731DEu:
        /* 0x1731DE move.w #$1,-(a7) ; 0x1731E2 move.w #$1,-(a7) ;
         * 0x1731E6 clr.w -(a7) ; 0x1731E8 move.w d2,-(a7) ;
         * 0x1731EA moveq #$0,d0 ; 0x1731EC move.b $4000b8.l,d0 ;
         * 0x1731F2 move.w d0,-(a7) -- the 0x172602 call: flags, value,
         * min 0, max 1, step 1. */
        push_word(m, r, 1u);
        push_word(m, r, 1u);
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[2]);
        r->d[0] = rd8(m, 0x004000B8u);
        push_word(m, r, (uint16_t)r->d[0]);
        push_long(m, r, 0x001731F8u);                  /* 0x1731F4 jsr $172602(pc) */
        Ea_172602(m, r);

        r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]; /* 0x1731F8 ext.l */
        r->d[2] = r->d[0];                             /* 0x1731FA move.l d0,d2 */

        /* 0x1731FC move.w #$8,-(a7) ; 0x173200 pea $79c(a3) ;
         * 0x173204 pea $174a6b ; 0x17320A jsr (a2) */
        push_word(m, r, 8u);
        push_long(m, r, r->a[3] + 0x079Cu);
        push_long(m, r, 0x00174A6Bu);
        push_long(m, r, 0x0017320Cu);
        if (s_a2_call(m, r) < 0)
            return -1;
        r->a[7] += 0x14u;                              /* 0x17320C lea $14(a7),a7 */

        r->d[0] = r->d[2];                             /* 0x173210 move.l d2,d0 */
        d0 = r->d[0] - 1u;                             /* 0x173212 subq.l #1,d0 */
        r->d[0] = d0;
        /* 0x173214 bhi.w $17324a: C = 0 and Z = 0, i.e. D2 was >= 2 (D2 == 0
         * borrows and falls through into the table read). */
        if (r->d[2] != 0u && d0 != 0u)
            goto L_17324A;

        /* 0x173218 move.w $173224(pc,d0.w),d0 -- the word table at 0x173224
         * holds 0x0004 / 0x0014. */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  rd16(m, 0x00173224u +
                          2u * (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]);
        /* 0x17321C nop ; 0x17321E jmp $173222(pc,d0.w) */
        d0 = 0x00173222u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
        if (d0 == 0x00173226u) {
            /* 0x173226 move.w #$2,-(a7) ; 0x17322A pea $79c(a3) ;
             * 0x17322E pea $174a78 ; 0x173234 bra $173244 */
            push_word(m, r, 2u);
            push_long(m, r, r->a[3] + 0x079Cu);
            push_long(m, r, 0x00174A78u);
        } else if (d0 == 0x00173236u) {
            /* 0x173236 move.w #$2,-(a7) ; 0x17323A pea $7b0(a3) ;
             * 0x17323E pea $174a7c */
            push_word(m, r, 2u);
            push_long(m, r, r->a[3] + 0x07B0u);
            push_long(m, r, 0x00174A7Cu);
        } else {
            return -1;                                 /* target not translated */
        }
        push_long(m, r, 0x00173246u);                  /* 0x173244 jsr (a2) */
        if (s_a2_call(m, r) < 0)
            return -1;
        r->a[7] += 0x0Au;                              /* 0x173246 lea $a(a7),a7 */

    L_17324A:
        /* 0x17324A move.b $4000b9.l,d0 -- a byte load, so D0 keeps its upper
         * 24 bits from the 0x0069F4 end pointer -- ; 0x173250 andi.b #$10,d0 ;
         * 0x173254 beq $173258 ; 0x173256 moveq #$1,d3 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (rd8(m, 0x004000B9u) & 0x10u);
        if (r->d[0] & 0x10u)
            r->d[3] = 1u;

        /* 0x173258 tst.b d3 ; 0x17325A beq.w $1731d8 */
        if ((uint8_t)r->d[3] == 0u) {
            r->pc = SEG_YIELD;
            return 0;
        }
        r->pc = tail_17325E(m, r);
        return 0;

    default:
        return -1;                                     /* not a resume PC here */
    }
}
