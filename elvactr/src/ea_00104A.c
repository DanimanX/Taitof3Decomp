/* ROM 0x00104A: the per-frame input latch. It kicks the 0x4A0000 I/O window,
 * copies the two output-shadow bytes at A5-0x7F38/-0x7F37 into ports
 * 0x4A0004/0x4A0014, then packs seven JAMMA port bytes into the six 4-byte
 * player input slots at A5-0x7F50 + 4*i (previous, pressed, current,
 * released):
 *
 *   00104A  D0 = 0 ; byte 0x4A0000 = 0                    (watchdog kick)
 *   001052  byte 0x4A0004 = byte[A5-0x7F38]
 *   00105A  byte 0x4A0014 = byte[A5-0x7F37]
 *   001062  for i = 0..5: byte[slot+2] = byte[slot+0]     (old current -> prev)
 *   001086  slot 2 (A5-0x7F48) = (p3<<4)&0x70 | p7&0x0F | (p2&0x10)<<3
 *   0010B0  slot 3 (A5-0x7F44) = p3&0x70      | p7>>4    | (p2&0x20)<<2
 *   0010D6  slot 4 (A5-0x7F40) = (p12<<4)&0x70| p17&0x0F | (p2&0x40)<<1
 *   001100  slot 5 (A5-0x7F3C) = p12&0x70     | p17>>4   | p2&0x80
 *   001124  slot 1 (A5-0x7F4C) = p1&0xF0      | p2&0x0F
 *   00113E  slot 0 (A5-0x7F50) = p0&0x0F      | (p1&0x02)<<3
 *   00115A  jsr 0x001160 (edge-detect slots 0..3: pressed at +1, released +3)
 *   00115E  rts
 *
 * The port bytes are the byte lanes of MAME's IN.0/IN.1/IN.4/IN.5 words
 * (work/vendor/taito_f3.cpp f3_control_r): 0x4A0000..0x4A0003 are the four
 * bytes of IN.0 (its top lane is the EEPROM data byte), 0x4A0007 is IN.1's
 * low byte (P1/P2 joysticks), 0x4A0012 is IN.4 byte 2 (P3/P4 buttons) and
 * 0x4A0017 is IN.5's low byte (P3/P4 joysticks). Each is read by the ROM's own
 * `move.b $4a00xx.l,Dn` at the instruction listed above, with one modelling
 * note: the 0x4A0000 store at 0x00104C is the watchdog kick (f3_control_w
 * offset 0), it does not touch IN.0, but our harness maps the whole 0x4A0000
 * window as a RAM copy of the sampled port image, so the store would shadow
 * the input byte the ROM reads back at 0x00113E. The byte is therefore
 * sampled once, before the kick, and used at 0x00113E.
 *
 * The routine never yields (no TRAP, and 0x001160 returns), so entry to rts is
 * one segment: the capture stays inside frame 0xD18 and its post PC is the
 * return address the rts pops. D2 is left as 0x001160 returns it; no other
 * register changes. */
#include "ea_auto.h"

/* .b store into a data register: only the low byte changes. */
static uint32_t setb(uint32_t reg, uint32_t v)
{
    return (reg & 0xFFFFFF00u) | (v & 0xFFu);
}

int Ea_00104A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint8_t p0;

    /* IN.0 byte lane 31:24, read by 0x00113E after the watchdog kick; see the
     * note above for why it is sampled here. */
    p0 = rd8(m, 0x004A0000u);

    /* 0x00104A moveq #$0,d0 ; 0x00104C move.b d0,$4a0000.l */
    d0 = 0u;
    wr8(m, 0x004A0000u, 0x00u);

    /* 0x001052 / 0x00105A: the two output shadow bytes -> port writes */
    wr8(m, 0x004A0004u, rd8(m, a5 - 0x7F38u));
    wr8(m, 0x004A0014u, rd8(m, a5 - 0x7F37u));

    /* 0x001062..0x001080: slot byte +0 -> slot byte +2, six slots, ROM order */
    wr8(m, a5 - 0x7F4Eu, rd8(m, a5 - 0x7F50u));
    wr8(m, a5 - 0x7F4Au, rd8(m, a5 - 0x7F4Cu));
    wr8(m, a5 - 0x7F46u, rd8(m, a5 - 0x7F48u));
    wr8(m, a5 - 0x7F42u, rd8(m, a5 - 0x7F44u));
    wr8(m, a5 - 0x7F3Eu, rd8(m, a5 - 0x7F40u));
    wr8(m, a5 - 0x7F3Au, rd8(m, a5 - 0x7F3Cu));

    /* 0x001086..0x0010AC: slot 2 at A5-0x7F48 */
    d0 = setb(d0, rd8(m, 0x004A0003u));           /* move.b $4a0003.l,d0 */
    d0 = setb(d0, d0 << 4);                       /* lsl.b #$4,d0 */
    d0 = setb(d0, d0 & 0x70u);                    /* andi.b #$70,d0 */
    d1 = setb(d1, rd8(m, 0x004A0007u));           /* move.b $4a0007.l,d1 */
    d1 = setb(d1, d1 & 0x0Fu);                    /* andi.b #$f,d1 */
    d0 = setb(d0, d0 | d1);                       /* or.b d1,d0 */
    d1 = setb(d1, rd8(m, 0x004A0002u));           /* move.b $4a0002.l,d1 */
    d1 = setb(d1, d1 & 0x10u);                    /* andi.b #$10,d1 */
    d1 = setb(d1, d1 << 3);                       /* lsl.b #$3,d1 */
    d0 = setb(d0, d0 | d1);                       /* or.b d1,d0 */
    wr8(m, a5 - 0x7F48u, (uint8_t)d0);            /* move.b d0,-$7f48(a5) */

    /* 0x0010B0..0x0010D2: slot 3 at A5-0x7F44 */
    d0 = setb(d0, rd8(m, 0x004A0003u));           /* move.b $4a0003.l,d0 */
    d0 = setb(d0, d0 & 0x70u);                    /* andi.b #$70,d0 */
    d1 = setb(d1, rd8(m, 0x004A0007u));           /* move.b $4a0007.l,d1 */
    d1 = setb(d1, (d1 & 0xFFu) >> 4);             /* lsr.b #$4,d1 */
    d0 = setb(d0, d0 | d1);                       /* or.b d1,d0 */
    d1 = setb(d1, rd8(m, 0x004A0002u));           /* move.b $4a0002.l,d1 */
    d1 = setb(d1, d1 & 0x20u);                    /* andi.b #$20,d1 */
    d1 = setb(d1, d1 << 2);                       /* lsl.b #$2,d1 */
    d0 = setb(d0, d0 | d1);                       /* or.b d1,d0 */
    wr8(m, a5 - 0x7F44u, (uint8_t)d0);            /* move.b d0,-$7f44(a5) */

    /* 0x0010D6..0x0010FC: slot 4 at A5-0x7F40 */
    d0 = setb(d0, rd8(m, 0x004A0012u));           /* move.b $4a0012.l,d0 */
    d0 = setb(d0, d0 << 4);                       /* lsl.b #$4,d0 */
    d0 = setb(d0, d0 & 0x70u);                    /* andi.b #$70,d0 */
    d1 = setb(d1, rd8(m, 0x004A0017u));           /* move.b $4a0017.l,d1 */
    d1 = setb(d1, d1 & 0x0Fu);                    /* andi.b #$f,d1 */
    d0 = setb(d0, d0 | d1);                       /* or.b d1,d0 */
    d1 = setb(d1, rd8(m, 0x004A0002u));           /* move.b $4a0002.l,d1 */
    d1 = setb(d1, d1 & 0x40u);                    /* andi.b #$40,d1 */
    d1 = setb(d1, d1 << 1);                       /* lsl.b #$1,d1 */
    d0 = setb(d0, d0 | d1);                       /* or.b d1,d0 */
    wr8(m, a5 - 0x7F40u, (uint8_t)d0);            /* move.b d0,-$7f40(a5) */

    /* 0x001100..0x001120: slot 5 at A5-0x7F3C */
    d0 = setb(d0, rd8(m, 0x004A0012u));           /* move.b $4a0012.l,d0 */
    d0 = setb(d0, d0 & 0x70u);                    /* andi.b #$70,d0 */
    d1 = setb(d1, rd8(m, 0x004A0017u));           /* move.b $4a0017.l,d1 */
    d1 = setb(d1, (d1 & 0xFFu) >> 4);             /* lsr.b #$4,d1 */
    d0 = setb(d0, d0 | d1);                       /* or.b d1,d0 */
    d1 = setb(d1, rd8(m, 0x004A0002u));           /* move.b $4a0002.l,d1 */
    d1 = setb(d1, d1 & 0x80u);                    /* andi.b #$80,d1 */
    d0 = setb(d0, d0 | d1);                       /* or.b d1,d0 */
    wr8(m, a5 - 0x7F3Cu, (uint8_t)d0);            /* move.b d0,-$7f3c(a5) */

    /* 0x001124..0x00113A: slot 1 at A5-0x7F4C */
    d0 = setb(d0, rd8(m, 0x004A0001u));           /* move.b $4a0001.l,d0 */
    d0 = setb(d0, d0 & 0xF0u);                    /* andi.b #$f0,d0 */
    d1 = setb(d1, rd8(m, 0x004A0002u));           /* move.b $4a0002.l,d1 */
    d1 = setb(d1, d1 & 0x0Fu);                    /* andi.b #$f,d1 */
    d0 = setb(d0, d0 | d1);                       /* or.b d1,d0 */
    wr8(m, a5 - 0x7F4Cu, (uint8_t)d0);            /* move.b d0,-$7f4c(a5) */

    /* 0x00113E..0x001156: slot 0 at A5-0x7F50 */
    d0 = setb(d0, p0);                            /* move.b $4a0000.l,d0 */
    d0 = setb(d0, d0 & 0x0Fu);                    /* andi.b #$f,d0 */
    d1 = setb(d1, rd8(m, 0x004A0001u));           /* move.b $4a0001.l,d1 */
    d1 = setb(d1, d1 & 0x02u);                    /* andi.b #$2,d1 */
    d1 = setb(d1, d1 << 3);                       /* lsl.b #$3,d1 */
    d0 = setb(d0, d0 | d1);                       /* or.b d1,d0 */
    wr8(m, a5 - 0x7F50u, (uint8_t)d0);            /* move.b d0,-$7f50(a5) */

    r->d[0] = d0;                                 /* D0/D1 as the ROM leaves them */
    r->d[1] = d1;
    push_long(m, r, 0x00115Eu);                   /* 0x00115A jsr $1160.w */
    (void)Ea_001160(m, r);                        /* edge-detect slots 0..3 */
    r->pc = rd32(m, r->a[7]);                     /* 0x00115E rts pops the caller's PC */
    r->a[7] += 4u;
    return 0;
}
