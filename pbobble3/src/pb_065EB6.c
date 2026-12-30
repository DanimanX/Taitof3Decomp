/* ROM 0x065EB6: verify 64 EEPROM words against buffer [SP+4] via 0x065F14, returning 0 on match or -1 on mismatch. */
#include "pb_auto.h"

static void eep_write_pins_ec(const f3mem_t *m, uint8_t pins)
{
    wr8(m, 0x004001ECu, pins);
    wr8(m, 0x004A0013u, pins);
    if (m->eeprom) {
        f3_eeprom_advance(m->eeprom, 1000u);
    }
}

static uint8_t eep_read_do_ec(const f3mem_t *m)
{
    if (m->eeprom) {
        f3_eeprom_advance(m->eeprom, 1000u);
    }
    return rd8(m, 0x004A0001u);
}

/* ROM 0x065F14: bit-bang D1+1 command/data bits of D0 to 93C46 EEPROM via 0x4001EC/0x4A0013, then read word (bit 31) or wait ready (bit 30), returning via (A6). */
static void sub_065F14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint8_t pins = rd8(m, 0x004001ECu);

    pins |= 0x10u;                                  /* 0x065F14..0x065F1C bset #$4, $4001ec.l ; write $4a0013 */
    eep_write_pins_ec(m, pins);

    do {                                            /* 0x065F26..0x065F72 */
        if ((d0 & (1u << (d1w & 31u))) == 0u) {     /* 0x065F26 btst.l d1, d0 */
            pins = (uint8_t)((pins & ~0x08u) & ~0x04u); /* 0x065F2A..0x065F32 bclr #3 ; bclr #2 */
        } else {
            pins = (uint8_t)((pins & ~0x08u) | 0x04u);  /* 0x065F46..0x065F4E bclr #3 ; bset #2 */
        }
        eep_write_pins_ec(m, pins);                 /* 0x065F3A / 0x065F56 */
        pins |= 0x08u;                              /* 0x065F60 bset #3 */
        eep_write_pins_ec(m, pins);                 /* 0x065F68 */
    } while (d1w-- != 0u);                          /* 0x065F72 dbra d1, $65f26 */

    if ((d0 & 0x80000000u) != 0u) {                 /* 0x065F76..0x065F78 add.l d0, d0 ; bcc.b $65fc8 */
        d0 <<= 1;
        pins &= (uint8_t)~0x08u;                    /* 0x065F7A bclr #3 */
        eep_write_pins_ec(m, pins);                 /* 0x065F82 */
        d0 = 0x00010000u;                           /* 0x065F8C..0x065F8E moveq #$1, d0 ; swap d0 */
        for (;;) {
            uint32_t carry;
            pins |= 0x08u;                          /* 0x065F90 bset #3 */
            eep_write_pins_ec(m, pins);             /* 0x065F98 */
            pins &= (uint8_t)~0x08u;                /* 0x065FA2 bclr #3 */
            eep_write_pins_ec(m, pins);             /* 0x065FAA */
            if ((eep_read_do_ec(m) & 0x01u) != 0u) { /* 0x065FB4 btst #$0, $4a0001.l */
                d0 += 1u;                           /* 0x065FBE addq.l #$1, d0 */
            }
            carry = (d0 >> 31) & 1u;
            d0 <<= 1;                               /* 0x065FC0 add.l d0, d0 */
            if (carry != 0u) {                      /* 0x065FC2 bcc.b $65f90 */
                break;
            }
        }
        d0 = (uint32_t)((int32_t)d0 >> 1);          /* 0x065FC4 asr.l #$1, d0 */
    } else {
        uint32_t bit30 = (d0 << 1) & 0x80000000u;
        d0 <<= 2;                                   /* 0x065F76 add.l d0, d0 ; 0x065FC8 add.l d0, d0 */
        if (bit30 != 0u) {                          /* 0x065FCA bcc.b $6600a (no capture reaches it yet, not counted) */
            pins &= (uint8_t)~(0x08u | 0x04u | 0x10u);
            eep_write_pins_ec(m, pins);
            pins |= 0x10u;
            eep_write_pins_ec(m, pins);
            while ((eep_read_do_ec(m) & 0x01u) == 0u) {
            }
        }
    }

    pins &= (uint8_t)~0x10u;                        /* 0x065F0A->0x06600A bclr #$4, $4001ec.l */
    eep_write_pins_ec(m, pins);                     /* 0x066012 */

    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->pc = r->a[6];                                /* 0x06601C jmp (a6) */
}

int Pb_065EB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t a0;
    uint32_t d2;
    uint32_t res;

    r->a[7] = save_sp;                              /* 0x065EB6 movem.l d2/a6, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->a[6]);

    r->d[0] = 0x00000130u;                          /* 0x065EBA move.l #$130, d0 */
    r->d[1] = 9u;                                   /* 0x065EC0 moveq #$9, d1 */
    r->a[6] = 0x00065ECCu;                          /* 0x065EC2 lea.l $65ecc(pc), a6 */
    sub_065F14(m, r);                               /* 0x065EC6 jmp $65f14(pc) */

    a0 = rd32(m, save_sp + 0x0Cu) + 0x80u;          /* 0x065ECC..0x065ED0 movea.l $c(a7), a0 ; lea.l $80(a0), a0 */
    d2 = 0x0000003Fu;                               /* 0x065ED4 moveq #$3f, d2 */
    for (;;) {
        r->d[0] = d2 | 0x80000180u;                 /* 0x065ED6..0x065ED8 move.l d2, d0 ; ori.l #$80000180, d0 */
        r->d[1] = 9u;                               /* 0x065EDE moveq #$9, d1 */
        r->a[6] = 0x00065EEAu;                      /* 0x065EE0 lea.l $65eea(pc), a6 */
        sub_065F14(m, r);                           /* 0x065EE4 jmp $65f14(pc) */

        a0 -= 2u;                                   /* 0x065EEA cmp.w -(a0), d0 */
        if ((uint16_t)r->d[0] != rd16(m, a0)) {     /* 0x065EEC beq.b $65ef2 */
            res = 0xFFFFFFFFu;                      /* 0x065EEE moveq #$ff, d0 */
            break;                                  /* 0x065EF0 bra.b $65ef8 */
        }
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x065EF2 dbra d2, $65ed6 */
        if ((uint16_t)d2 == 0xFFFFu) {
            res = 0u;                               /* 0x065EF6 moveq #$0, d0 */
            break;
        }
    }

    r->a[0] = res;                                  /* 0x065EF8 movea.l d0, a0 */
    r->d[0] = 0x00000100u;                          /* 0x065EFA move.l #$100, d0 */
    r->d[1] = 9u;                                   /* 0x065F00 moveq #$9, d1 */
    r->a[6] = 0x00065F0Cu;                          /* 0x065F02 lea.l $65f0c(pc), a6 */
    sub_065F14(m, r);                               /* 0x065F06 jmp $65f14(pc) */

    r->d[0] = r->a[0];                              /* 0x065F0C move.l a0, d0 */
    r->d[2] = rd32(m, save_sp + 0u);                /* 0x065F0E movem.l (a7)+, d2/a6 */
    r->a[6] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x065F12 rts */
    return 0;
}
