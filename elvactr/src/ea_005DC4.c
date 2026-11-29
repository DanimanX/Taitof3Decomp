/* ROM 0x005DC4: one serial-EEPROM transaction through the bit-banged port.
 * D0 holds the data word and D1.w the index of its top bit; the bits go out
 * MSB first: DI (bit 2 of the shadow byte 0x4001EC) takes the bit being sent,
 * CLK (bit 3) is pulsed high, and the whole shadow byte is mirrored to the
 * EEPROM output port 0x4A0013 after CS (bit 4) is raised.
 *
 *   005DC4  sh |= 0x10 (CS) ; 0x4A0013 = sh
 *   005DD6  for bit = D1 down to 0: DI = bit(D0), CLK pulse, mirror
 *   005E26  D0 <<= 1 ; if the old bit 31 was set, shift 16 bits back in from
 *           the DO line (bit 0 of 0x4A0001), waiting while it reads 0, and
 *           store the result >> 1 in D0
 *   005E78  else D0 <<= 1 ; if the old bit 31 was set, pulse CS and wait for
 *           DO to come back high
 *   005EBA  CS low, mirror, jmp (a6)   <- a stackless tail call, not rts
 *
 * Only the shadow byte 0x4001EC is Work RAM; 0x4A0013/0x4A0001 are the
 * bit-banged port (the MMIO image tests/test_fn.c installs from the capture). */
#include "ea_auto.h"

#define EEP_SHADOW 0x004001ECu   /* bit-banged EEPROM shadow byte */
#define EEP_PORT   0x004A0013u   /* EEPROM output port */
#define EEP_IN     0x004A0001u   /* EEPROM input: bit 0 = DO */

int Ea_005DC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t c;
    uint8_t sh = (uint8_t)(rd8(m, EEP_SHADOW) | 0x10u);

    wr8(m, EEP_SHADOW, sh);                          /* 0x005DC4 bset.b #4 */
    wr8(m, EEP_PORT, sh);                            /* 0x005DCC move.b */

    for (;;) {
        /* 0x005DD6 btst.l d1,d0 ; 0x005DD8 bne : bit set -> DI high */
        if ((d0 >> (d1 & 31u)) & 1u) {
            sh = (uint8_t)(sh & ~0x08u);             /* 0x005DF6 bclr.b #3 */
            sh = (uint8_t)(sh | 0x04u);              /* 0x005DFE bset.b #2 */
        } else {
            sh = (uint8_t)(sh & ~0x08u);             /* 0x005DDA bclr.b #3 */
            sh = (uint8_t)(sh & ~0x04u);             /* 0x005DE2 bclr.b #2 */
        }
        wr8(m, EEP_SHADOW, sh);                      /* 0x005DEA / 0x005E06 */
        wr8(m, EEP_PORT, sh);
        sh = (uint8_t)(sh | 0x08u);                  /* 0x005E10 bset.b #3 */
        wr8(m, EEP_SHADOW, sh);
        wr8(m, EEP_PORT, sh);                        /* 0x005E18 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 - 1u); /* dbra d1 */
        if ((uint16_t)d1 == 0xFFFFu)
            break;
    }

    /* 0x005E26 add.l d0,d0 ; 0x005E28 bcc.b $5e78 */
    c = d0 & 0x80000000u;
    d0 <<= 1;
    if (c != 0u) {
        /* 0x005E2A..0x005E76: clock 16 bits of the DO line into D0 */
        uint32_t c;
        sh = (uint8_t)(sh & ~0x08u);                 /* 0x005E2A bclr.b #3 */
        wr8(m, EEP_SHADOW, sh);
        wr8(m, EEP_PORT, sh);
        d0 = 0x00010000u;                            /* 0x005E3C moveq #1 ; swap */
        for (;;) {
            sh = (uint8_t)(sh | 0x08u);              /* 0x005E40 bset.b #3 */
            wr8(m, EEP_SHADOW, sh);
            wr8(m, EEP_PORT, sh);
            sh = (uint8_t)(sh & ~0x08u);             /* 0x005E52 bclr.b #3 */
            wr8(m, EEP_SHADOW, sh);
            wr8(m, EEP_PORT, sh);                    /* 0x005E5A */
            if ((rd8(m, EEP_IN) & 1u) != 0u)         /* 0x005E64 btst.b #0 */
                d0 += 1u;                            /* 0x005E6E addq.l #1,d0 */
            c = d0 & 0x80000000u;                    /* 0x005E70 add.l d0,d0 */
            d0 <<= 1;
            if (c == 0u)                             /* 0x005E72 bcc.b */
                continue;
            break;
        }
        d0 >>= 1;                                    /* 0x005E74 asr.l #1,d0 */
    } else {
        /* 0x005E78 add.l d0,d0 ; 0x005E7A bcc.b $5eba (the second doubling of
         * the value 0x005E26 already shifted) */
        c = d0 & 0x80000000u;
        d0 <<= 1;
        if (c != 0u) {
            sh = (uint8_t)(sh & ~0x08u);             /* 0x005E7C bclr.b #3 */
            sh = (uint8_t)(sh & ~0x04u);             /* 0x005E84 bclr.b #2 */
            sh = (uint8_t)(sh & ~0x10u);             /* 0x005E8C bclr.b #4 */
            wr8(m, EEP_SHADOW, sh);
            wr8(m, EEP_PORT, sh);                    /* 0x005E94 */
            sh = (uint8_t)(sh | 0x10u);              /* 0x005E9E bset.b #4 */
            wr8(m, EEP_SHADOW, sh);
            wr8(m, EEP_PORT, sh);                    /* 0x005EA6 */
            while ((rd8(m, EEP_IN) & 1u) == 0u)      /* 0x005EB0 btst/beq */
                ;                                    /* wait for DO high */
        }
    }

    sh = (uint8_t)(sh & ~0x10u);                     /* 0x005EBA bclr.b #4 */
    wr8(m, EEP_SHADOW, sh);
    wr8(m, EEP_PORT, sh);                            /* 0x005EC2 */

    r->d[0] = d0;
    r->d[1] = d1;
    /* 0x005ECC jmp (a6): no return address to pop, SP and A6 unchanged */
    return 0;
}
