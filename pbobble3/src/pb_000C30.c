/* ROM 0x000C30: compute both EEPROM block checksums at 0x4079E8 (0x1E bytes -> +0x1E, 0x5E bytes at +0x20 -> +0x7E), verify/write EEPROM via 0x00456A, and re-verify via 0x00460C. */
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

/* ROM 0x00466A: bit-bang D1+1 command/data bits of D0 to 93C46 EEPROM via 0x4079E6/0x4A0013, then read 16-bit word (bit 31) or wait ready (bit 30), jumping to (A6). */
static void sub_00466A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint8_t pins = rd8(m, 0x004079E6u);

    pins |= 0x10u;                                  /* 0x00466A..0x004672 bset #4 ; write $4a0013 */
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

    if ((d0 & 0x80000000u) != 0u) {                 /* 0x0046CC..0x0046CE add.l d0, d0 ; bcc.b $471e */
        d0 <<= 1;
        pins &= (uint8_t)~0x08u;                    /* 0x0046D0 bclr #3 */
        eep_write_pins(m, pins);                    /* 0x0046D8 */
        d0 = 0x00010000u;                           /* 0x0046E2..0x0046E4 moveq #1, d0 ; swap d0 */
        for (;;) {
            uint32_t carry;
            pins |= 0x08u;                          /* 0x0046E6 bset #3 */
            eep_write_pins(m, pins);                /* 0x0046EE */
            pins &= (uint8_t)~0x08u;                /* 0x0046F8 bclr #3 */
            eep_write_pins(m, pins);                /* 0x004700 */
            if ((eep_read_do(m) & 0x01u) != 0u) {   /* 0x00470A btst #0, $4a0001 */
                d0 += 1u;                           /* 0x004714 addq.l #1, d0 */
            }
            carry = (d0 >> 31) & 1u;
            d0 <<= 1;                               /* 0x004716 add.l d0, d0 */
            if (carry != 0u) {                      /* 0x004718 bcc.b $46e6 */
                break;
            }
        }
        d0 = (uint32_t)((int32_t)d0 >> 1);          /* 0x00471A asr.l #1, d0 */
    } else {
        uint32_t bit30 = (d0 << 1) & 0x80000000u;
        d0 <<= 2;                                   /* 0x0046CC add.l d0, d0 ; 0x00471E add.l d0, d0 */
        if (bit30 != 0u) {                          /* 0x004720 bcc.b $4760 */
            /* 0x004722..0x00475E (no capture reaches it yet, not counted) */
            pins &= (uint8_t)~(0x08u | 0x04u | 0x10u);
            eep_write_pins(m, pins);
            pins |= 0x10u;
            eep_write_pins(m, pins);
            while ((eep_read_do(m) & 0x01u) == 0u) {
            }
        }
    }

    pins &= (uint8_t)~0x10u;                        /* 0x004760 bclr #4 */
    eep_write_pins(m, pins);                        /* 0x004768 */

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->pc = r->a[6];                                /* 0x004772 jmp (a6) */
}

/* ROM 0x00456A: send EEPROM EWEN (0x130) via 0x00466A and continue into Pb_004580. */
static int sub_00456A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 8u;

    r->a[7] = save_sp;                              /* 0x00456A movem.l d2/a6, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->a[6]);

    r->d[0] = 0x00000130u;                          /* 0x00456E move.l #$130, d0 */
    r->d[1] = 9u;                                   /* 0x004574 moveq #$9, d1 */
    r->a[6] = 0x00004580u;                          /* 0x004576 lea.l $4580(pc), a6 */
    sub_00466A(m, r);                               /* 0x00457A jmp $466a.l */

    return Pb_004580(m, r);                         /* 0x004580 */
}

/* ROM 0x00460C: send EWEN (0x130), verify 64 EEPROM words against [SP+4], send EWDS (0x100), and return 0 or -1 via Pb_004662. */
static int sub_00460C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 8u;
    uint32_t a0;
    uint32_t d2;
    uint32_t res;

    r->a[7] = save_sp;                              /* 0x00460C movem.l d2/a6, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->a[6]);

    r->d[0] = 0x00000130u;                          /* 0x004610 move.l #$130, d0 */
    r->d[1] = 9u;                                   /* 0x004616 moveq #$9, d1 */
    r->a[6] = 0x00004622u;                          /* 0x004618 lea.l $4622(pc), a6 */
    sub_00466A(m, r);                               /* 0x00461C jmp $466a.l */

    a0 = rd32(m, save_sp + 0x0Cu) + 0x80u;          /* 0x004622..0x004626 movea.l $c(a7), a0 ; lea.l $80(a0), a0 */
    d2 = 0x0000003Fu;                               /* 0x00462A moveq #$3f, d2 */
    for (;;) {
        r->d[0] = d2 | 0x80000180u;                 /* 0x00462C..0x00462E move.l d2, d0 ; ori.l #$80000180, d0 */
        r->d[1] = 9u;                               /* 0x004634 moveq #$9, d1 */
        r->a[6] = 0x00004640u;                      /* 0x004636 lea.l $4640(pc), a6 */
        sub_00466A(m, r);                           /* 0x00463A jmp $466a.l */

        a0 -= 2u;                                   /* 0x004640 cmp.w -(a0), d0 */
        if ((uint16_t)r->d[0] != rd16(m, a0)) {     /* 0x004642 beq.b $4648 */
            /* 0x004644..0x004646 (no capture reaches it yet, not counted) */
            res = 0xFFFFFFFFu;                      /* 0x004644 moveq #$ff, d0 */
            break;                                  /* 0x004646 bra.b $464e */
        }

        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x004648 dbra d2, $462c */
        if ((uint16_t)d2 == 0xFFFFu) {
            res = 0u;                               /* 0x00464C moveq #$0, d0 */
            break;
        }
    }

    r->d[2] = d2;
    r->a[0] = res;                                  /* 0x00464E movea.l d0, a0 */
    r->d[0] = 0x00000100u;                          /* 0x004650 move.l #$100, d0 */
    r->d[1] = 9u;                                   /* 0x004656 moveq #$9, d1 */
    r->a[6] = 0x00004662u;                          /* 0x004658 lea.l $4662(pc), a6 */
    sub_00466A(m, r);                               /* 0x00465C jmp $466a.l */

    return Pb_004662(m, r);                         /* 0x004662 */
}

int Pb_000C30(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, r->a[2]);                       /* 0x000C30 move.l a2, -(a7) */
    r->a[2] = 0x004079E8u;                          /* 0x000C32 movea.l #$4079e8, a2 */

    push_long(m, r, 0x0000001Eu);                   /* 0x000C38 pea.l $1e.w */
    push_long(m, r, r->a[2]);                       /* 0x000C3C move.l a2, -(a7) */
    push_long(m, r, 0x00000C44u);                   /* 0x000C3E jsr $eda.l */
    if ((rc = Pb_000EDA(m, r)) < 0) return rc;
    wr16(m, r->a[2] + 0x1Eu, (uint16_t)r->d[0]);    /* 0x000C44 move.w d0, $1e(a2) */

    push_long(m, r, 0x0000005Eu);                   /* 0x000C48 pea.l $5e.w */
    push_long(m, r, r->a[2] + 0x20u);               /* 0x000C4C pea.l $20(a2) */
    push_long(m, r, 0x00000C56u);                   /* 0x000C50 jsr $eda.l */
    if ((rc = Pb_000EDA(m, r)) < 0) return rc;
    wr16(m, r->a[2] + 0x7Eu, (uint16_t)r->d[0]);    /* 0x000C56 move.w d0, $7e(a2) */

    push_long(m, r, r->a[2]);                       /* 0x000C5A move.l a2, -(a7) */
    push_long(m, r, 0x00000C62u);                   /* 0x000C5C jsr $456a.l */
    if ((rc = sub_00456A(m, r)) < 0) return rc;
    r->a[7] += 0x14u;                               /* 0x000C62 lea.l $14(a7), a7 */

    if (r->d[0] != 0u) {                            /* 0x000C66..0x000C68 tst.l d0 ; beq.b $c70 */
        /* 0x000C6A jsr $e46.l (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, r->a[2]);                       /* 0x000C70 move.l a2, -(a7) */
    push_long(m, r, 0x00000C78u);                   /* 0x000C72 jsr $460c.l */
    if ((rc = sub_00460C(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x000C78 addq.l #$4, a7 */

    if (r->d[0] != 0u) {                            /* 0x000C7A..0x000C7C tst.l d0 ; beq.b $c84 */
        /* 0x000C7E jsr $e46.l (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[2] = rd32(m, r->a[7]);                     /* 0x000C84 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x000C86 rts */
    return 0;
}
