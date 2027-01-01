/* ROM 0x0044E4: read 93C46 EEPROM word 5 (0x80000185, 10 bits) via 0x00466A, then check bit 15 and send EWDS via Pb_0044F6. */
#include "pb_auto.h"

static void eep_write_pins(const f3mem_t *m, uint8_t pins)
{
    wr8(m, 0x004079E6u, pins);
    wr8(m, 0x004A0013u, pins);
    if (m->eeprom) {
        f3_eeprom_advance(m->eeprom, 1000u);
    }
}

static uint8_t eep_read_do(const f3mem_t *m)
{
    if (m->eeprom) {
        f3_eeprom_advance(m->eeprom, 1000u);
    }
    return rd8(m, 0x004A0001u);
}

/* partial 0x00466A: bit-bang D1+1 command/data bits of D0 to 93C46 EEPROM via 0x4079E6/0x4A0013, then read 16-bit word when bit 31 is set, jumping to (A6). */
static int sub_00466A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint8_t pins = rd8(m, 0x004079E6u);

    pins |= 0x10u;                                  /* 0x00466A..0x004672 bset #$4, $4079e6.l ; write $4a0013 */
    eep_write_pins(m, pins);

    do {                                            /* 0x00467C..0x0046C8 */
        if ((d0 & (1u << (d1w & 31u))) == 0u) {     /* 0x00467C btst.l d1, d0 */
            pins = (uint8_t)((pins & ~0x08u) & ~0x04u); /* 0x004680..0x004688 bclr #3 ; bclr #2 */
        } else {
            pins = (uint8_t)((pins & ~0x08u) | 0x04u);  /* 0x00469C..0x0046A4 bclr #3 ; bset #2 */
        }
        eep_write_pins(m, pins);                    /* 0x004690 / 0x0046AC */
        pins |= 0x08u;                              /* 0x0046B6 bset #3 */
        eep_write_pins(m, pins);                    /* 0x0046BE */
    } while (d1w-- != 0u);                          /* 0x0046C8 dbra d1, $467c */

    if ((d0 & 0x80000000u) == 0u) {                 /* 0x0046CC..0x0046CE add.l d0, d0 ; bcc.b $471e */
        /* 0x00471E..0x00475E (no capture reaches it yet, not counted) */
        return -1;
    }

    d0 <<= 1;
    pins &= (uint8_t)~0x08u;                        /* 0x0046D0 bclr #3 */
    eep_write_pins(m, pins);                        /* 0x0046D8 */
    d0 = 0x00010000u;                               /* 0x0046E2..0x0046E4 moveq #$1, d0 ; swap d0 */
    for (;;) {
        uint32_t carry;
        pins |= 0x08u;                              /* 0x0046E6 bset #3 */
        eep_write_pins(m, pins);                    /* 0x0046EE */
        pins &= (uint8_t)~0x08u;                    /* 0x0046F8 bclr #3 */
        eep_write_pins(m, pins);                    /* 0x004700 */
        if ((eep_read_do(m) & 0x01u) != 0u) {       /* 0x00470A btst #$0, $4a0001.l */
            d0 += 1u;                               /* 0x004714 addq.l #$1, d0 */
        }
        carry = (d0 >> 31) & 1u;
        d0 <<= 1;                                   /* 0x004716 add.l d0, d0 */
        if (carry != 0u) {                          /* 0x004718 bcc.b $46e6 */
            break;
        }
    }
    d0 = (uint32_t)((int32_t)d0 >> 1);              /* 0x00471A asr.l #$1, d0 */

    pins &= (uint8_t)~0x10u;                        /* 0x004760 bclr #4 */
    eep_write_pins(m, pins);                        /* 0x004768 */

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->pc = r->a[6];                                /* 0x004772 jmp (a6) */
    return 0;
}

int Pb_0044E4(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->d[0] = 0x80000185u;                          /* 0x0044E4 move.l #$80000185, d0 */
    r->d[1] = 0x00000009u;                          /* 0x0044EA moveq #$9, d1 */
    r->a[6] = 0x000044F6u;                          /* 0x0044EC lea.l $44f6(pc), a6 */
    rc = sub_00466A(m, r);                          /* 0x0044F0 jmp $466a.l */
    if (rc < 0) {
        return rc;
    }

    return Pb_0044F6(m, r);                         /* 0x0044F6..0x004516 */
}
