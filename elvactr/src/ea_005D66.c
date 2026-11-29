/* ROM 0x005D66: verify the serial EEPROM image against a Work RAM block.
 * Enable writes (EWEN), then for EEPROM words 0x3F..0x00 read each word and
 * compare it with the block's words walking down from block+0x80, aborting at
 * the first mismatch; finally disable writes (EWDS).  Returns 0 when every
 * word matched, -1 (0xFFFFFFFF) on the first mismatch.
 *
 *   005D66  movem.l d2/a6,-(SP)
 *   005D6A  move.l #$130,D0 ; moveq #9,D1 ; lea $5d7c(pc),A6 ; jmp $5dc4(pc)
 *   005D7C  A0 = long (0xc,SP) ; lea 0x80(A0),A0 ; moveq #0x3f,D2
 *   005D86  D0 = D2 | $80000180 ; moveq #9,D1 ; lea $5d9a(pc),A6 ; jmp $5dc4(pc)
 *   005D9A  cmp.w -(A0),D0 ; beq -> dbra D2,0x5d86
 *   005D9E  moveq #-1,D0 ; bra 0x5da8      (first mismatch: stop comparing)
 *   005DA6  moveq #0,D0                    (all 64 words matched)
 *   005DA8  movea.l D0,A0 ; move.l #$100,D0 ; moveq #9,D1 ;
 *           lea $5dbc(pc),A6 ; jmp $5dc4(pc)
 *   005DBC  move.l A0,D0 ; movem.l (SP)+,d2/a6 ; rts
 *
 * 0x5DC4 is the shared bit-banged EEPROM transfer (implemented below): it is
 * jumped to with the continuation address in A6 and leaves through jmp (A6).
 * D2 and A6 are restored from the stack; D2 and A6 therefore come back
 * unchanged, D1 ends at 0xFFFF (dbra counter), A0/D0 carry the result. */
#include "ea_auto.h"

#define EE_PORT 0x4001ECu   /* EEPROM bit-bang latch: bit4 CS, bit3 CLK, bit2 DI */
#define EE_OUT  0x4A0013u   /* mirror the latch is written to                  */
#define EE_IN   0x4A0001u   /* bit0 = serial data out of the EEPROM            */

/* ROM 0x005DC4: shift a command out of D0 serially, D1 = bit number of the
 * top command bit (10 bits, MSB first).  bit31 of D0 set selects a 16-bit
 * read (result returned in D0, zero-extended word); otherwise bit30 asks for
 * the write-completion handshake on EE_IN.  CS is always dropped at the end
 * and D1's low word is left at 0xFFFF by the dbra. */
static uint32_t ea_005DC4_xfer(const f3mem_t *m, uint32_t d0, uint32_t d1)
{
    uint32_t carry;

    /* 0x005DC4: chip select high, latch the port out */
    wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) | 0x10u));
    wr8(m, EE_OUT, rd8(m, EE_PORT));

    /* 0x005DD6: command bit loop, dbra D1 (10 bits: 9 down to 0) */
    for (;;) {
        if ((d0 >> (d1 & 31u)) & 1u) {
            wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) & ~0x08u)); /* 0x005DF6 */
            wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) | 0x02u));  /* 0x005DFE */
            wr8(m, EE_OUT, rd8(m, EE_PORT));
        } else {
            wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) & ~0x08u)); /* 0x005DDA */
            wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) & ~0x02u)); /* 0x005DE2 */
            wr8(m, EE_OUT, rd8(m, EE_PORT));
        }
        wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) | 0x08u));      /* 0x005E10 */
        wr8(m, EE_OUT, rd8(m, EE_PORT));
        if ((d1 & 0xFFFFu) == 0u)                                 /* 0x005E22 dbra */
            break;
        d1 = (d1 - 1u) & 0xFFFFu;
    }
    d1 = 0xFFFFu;

    carry = d0 >> 31;                                             /* 0x005E26 add.l */
    d0 <<= 1;
    if (carry) {
        /* read command: clock in 16 bits from EE_IN bit 0 */
        wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) & ~0x08u));     /* 0x005E2A */
        wr8(m, EE_OUT, rd8(m, EE_PORT));
        d0 = 0x00010000u;                                         /* 0x005E3C/005E3E */
        for (;;) {
            wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) | 0x08u));  /* 0x005E40 */
            wr8(m, EE_OUT, rd8(m, EE_PORT));
            wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) & ~0x08u)); /* 0x005E52 */
            wr8(m, EE_OUT, rd8(m, EE_PORT));
            if (rd8(m, EE_IN) & 0x01u)                            /* 0x005E64 */
                d0 += 1u;
            carry = d0 >> 31;                                     /* 0x005E70 add.l */
            d0 <<= 1;
            if (!carry)
                continue;
            break;
        }
        d0 >>= 1;                                                 /* 0x005E74 asr.l #1 */
    } else {
        carry = d0 >> 31;                                         /* 0x005E78 add.l */
        d0 <<= 1;
        if (carry) {
            /* write handshake: reset pulse, CS high, wait for ready */
            wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) & ~0x08u)); /* 0x005E7C */
            wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) & ~0x02u)); /* 0x005E84 */
            wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) & ~0x10u)); /* 0x005E8C */
            wr8(m, EE_OUT, rd8(m, EE_PORT));
            wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) | 0x10u));  /* 0x005E9E */
            wr8(m, EE_OUT, rd8(m, EE_PORT));
            while (!(rd8(m, EE_IN) & 0x01u))                      /* 0x005EB0 */
                ;
        }
    }

    /* 0x005EBA: chip select low, latch out, jmp (A6) */
    wr8(m, EE_PORT, (uint8_t)(rd8(m, EE_PORT) & ~0x10u));
    wr8(m, EE_OUT, rd8(m, EE_PORT));
    return d0;
}

int Ea_005D66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a6 = r->a[6];

    /* 0x005D66 movem.l d2/a6,-(SP) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, a6);

    /* 0x005D6A..0x005D76: EWEN, continuation 0x005D7C */
    d0 = 0x130u;
    d1 = 9u;
    a6 = 0x005D7Cu;
    d0 = ea_005DC4_xfer(m, d0, d1);
    d1 = 0xFFFFu;                                /* dbra left D1 at 0xffff */

    /* 0x005D7C: pointer to the comparison block */
    a0 = rd32(m, r->a[7] + 0x0Cu);               /* movea.l (0xc,SP),A0 = arg0 */
    a0 += 0x80u;                                 /* lea 0x80(A0),A0 */
    d2 = 0x3Fu;                                  /* moveq #0x3f,D2 */

    d0 = 0u;                                     /* 0x005DA6 (loop exhausted) */
    for (;;) {
        /* 0x005D86..0x005D94: read EEPROM word, continuation 0x005D9A */
        d0 = d2 | 0x80000180u;
        d1 = 9u;
        a6 = 0x005D9Au;
        d0 = ea_005DC4_xfer(m, d0, d1);
        d1 = 0xFFFFu;

        a0 -= 2u;                                /* 0x005D9A cmp.w -(A0),D0 */
        if (rd16(m, a0) != (uint16_t)d0) {
            d0 = 0xFFFFFFFFu;                    /* 0x005D9E moveq #-1,D0 */
            break;
        }
        if ((d2 & 0xFFFFu) == 0u)                /* 0x005DA2 dbra D2 */
            break;
        d2 = (d2 - 1u) & 0xFFFFu;
    }

    /* 0x005DA8..0x005DB6: EWDS, continuation 0x005DBC */
    a0 = d0;                                     /* movea.l D0,A0 */
    d0 = 0x100u;
    d1 = 9u;
    a6 = 0x005DBCu;
    d0 = ea_005DC4_xfer(m, d0, d1);
    d1 = 0xFFFFu;

    d0 = a0;                                     /* 0x005DBC move.l A0,D0 */

    /* 0x005DBE movem.l (SP)+,d2/a6 ; 0x005DC2 rts */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;
}
