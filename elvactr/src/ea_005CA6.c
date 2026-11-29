/* ROM 0x005CA6: loop tail of the 0x005C88 serial-EEPROM word reader -- it
 * stores the 16-bit word the shared bit-bang driver 0x005DC4 just assembled at
 * -(A0), steps the D2 word counter and re-arms the driver while the counter
 * does not underflow; on underflow it sends the $100 EWDS command through the
 * same driver and leaves through the epilogue at 0x005CBE.
 *
 *   005CA6  3100         move.w D0,-(A0)      store the driver result, A0 -= 2
 *   005CA8  51CA FFE8    dbra D2,0x5C92      loop while D2.w-- != 0xFFFF
 *   (0x5C92  2002        move.l D2,D0
 *    0x5C94  0080 80000180  ori.l #$80000180,D0  (32-bit: the whole D2, not .w)
 *    0x5C9A  7209        moveq #9,D1        10 bit clocks
 *    0x5C9C  4DFA 0008   lea 0x5CA6(PC),A6  come back to the store
 *    0x5CA0  4EFA 0122   jmp 0x5DC4(PC))    shared bit driver
 *   005CAC  203C 00000100  move.l #$100,D0  EWDS command word
 *   005CB2  7209        moveq #9,D1
 *   005CB4  4DFA 0008   lea 0x5CBE(PC),A6
 *   005CB8  4EFA 010A   jmp 0x5DC4(PC)      driver lands on 0x5CBE
 *   005CBE  4CDF 4004   movem.l (A7)+,{D2 A6}   mask $4004: pops D2, then A6
 *   005CC2  4E75        rts
 *
 * ONE SEGMENT.  Nothing in 0x005CA6..0x005CC4 yields -- no TRAP #4/#5 and no
 * callee that yields: 0x005DC4 always leaves through `jmp (A6)`, which is how
 * this routine re-enters its own store at 0x005CA6. So the routine is a single
 * segment from the entry 0x005CA6 to the rts at 0x005CC2, and this file stops
 * just BEFORE that rts, the way a segment capture is taken (the exit PC is
 * recorded, not executed): r->pc = 0x005CC2 and A7 is the SP after the 0x005CBE
 * movem popped two longs, i.e. entry SP + 8. The caller's own `rts` (A7 += 4,
 * PC = the popped address) is the caller's step, not this routine's.
 *
 * The real caller (0x005C88, and 0x005C72 via the same `jmp (A6)` hand-off)
 * left its frame on the stack, so the movem restores the caller's D2 from [A7]
 * and A6 from [A7+4]; the segment capture (injected call at the 0105B8 hook)
 * has a bare return address at [A7], but the instruction reads the same two
 * words either way.
 *
 * Driver 0x005DC4 (shared by every EEPROM access; it exits with `jmp (A6)` so
 * the caller picks where it lands): raises CS (bit 4) of the shadow latch at
 * 0x4001EC and mirrors the latch to the 93C46 port 0x4A0013, clocks D1+1 bits
 * of D0 out on CLK (bit 3) with DI (bit 2) -- one port copy per bit -- then
 * doubles D0 twice. A first doubling that overflows diverts to the bit-serial
 * data read (0x5E2A..0x5E76); a second one that overflows diverts to the
 * trailing busy poll (0x5E7C..0x5EB8); every path then drops CS. Only D0 and D1
 * come back changed.
 *
 * D0 = 0x80000180|addr sends a 0 start bit and then $80|addr, i.e. READ addr:
 * the first doubling carries out (bit 31 is set), so the 16 data bits are
 * clocked in from the DO line (bit 0 of 0x4A0001) by the sentinel-bit loop at
 * 0x5E40. The trailing D0 = $100 clock leaves EWDS selected and returns
 * D0 = 0x400; its doublings never carry, so the busy poll is not reached from
 * this routine. The 93C46 itself is the harness's emulated part (f3mem.c), so
 * the port writes and DO reads below drive it exactly as the ROM does. */
#include "ea_auto.h"

#define EA_EEP_LATCH 0x004001ECu   /* Work RAM shadow of the CS/CLK/DI pins */
#define EA_EEP_PORT  0x004A0013u   /* serial latch handed to the 93C46 */
#define EA_EEP_IN    0x004A0001u   /* bit 0 = DO from the 93C46 */

/* 0x5DC4 / 0x5DFE / 0x5E10 / ... bset.b #bit,0x4001EC */
static void ea_eep_pin_set(const f3mem_t *m, unsigned bit)
{
    uint8_t v = rd8(m, EA_EEP_LATCH);
    wr8(m, EA_EEP_LATCH, (uint8_t)(v | (uint8_t)(1u << bit)));
}

/* 0x5DDA / 0x5DF6 / 0x5E2A / ... bclr.b #bit,0x4001EC */
static void ea_eep_pin_clr(const f3mem_t *m, unsigned bit)
{
    uint8_t v = rd8(m, EA_EEP_LATCH);
    wr8(m, EA_EEP_LATCH, (uint8_t)(v & (uint8_t)~(uint8_t)(1u << bit)));
}

/* 0x5DCC / 0x5DEA / 0x5E06 / ... : move.b 0x4001EC.l,0x4A0013.l */
static void ea_eep_latch_out(const f3mem_t *m)
{
    wr8(m, EA_EEP_PORT, rd8(m, EA_EEP_LATCH));
}

/* ROM 0x005DC4: clock D1+1 bits of D0 out to the part, then close the frame.
 * Runs to its `jmp (A6)` at 0x5ECC; only D0 and D1 change. */
static uint32_t ea_eep_xfer(const f3mem_t *m, uint32_t d0, uint32_t *p_d1)
{
    uint32_t d1 = *p_d1;
    uint32_t carry;

    ea_eep_pin_set(m, 4);                          /* 0x5DC4 bset.b #4: CS high */
    ea_eep_latch_out(m);                           /* 0x5DCC */

    for (;;) {                                     /* 0x5DD6 btst.l D1,D0 */
        if ((d0 >> (d1 & 31u)) & 1u) {
            ea_eep_pin_clr(m, 3);                  /* 0x5DF6 CLK low, DI high */
            ea_eep_pin_set(m, 2);                  /* 0x5DFE */
            ea_eep_latch_out(m);                   /* 0x5E06 */
        } else {
            ea_eep_pin_clr(m, 3);                  /* 0x5DDA CLK low, DI low */
            ea_eep_pin_clr(m, 2);                  /* 0x5DE2 */
            ea_eep_latch_out(m);                   /* 0x5DEA */
        }
        ea_eep_pin_set(m, 3);                      /* 0x5E10 CLK high */
        ea_eep_latch_out(m);                       /* 0x5E18 */
        d1 = (d1 & 0xFFFF0000u) | ((d1 - 1u) & 0xFFFFu);
        if ((d1 & 0xFFFFu) == 0xFFFFu)             /* 0x5E22 dbra D1,0x5DD6 */
            break;
    }

    carry = d0 >> 31;                              /* 0x5E26 add.l D0,D0 */
    d0 = d0 + d0;
    if (carry != 0u) {                             /* 0x5E28 bcc 0x5E78 */
        /* 0x5E2A: shift a fresh sentinel word in, one DO bit per CLK pulse */
        ea_eep_pin_clr(m, 3);                      /* 0x5E2A CLK low */
        ea_eep_latch_out(m);                       /* 0x5E32 */
        d0 = 0x00010000u;                          /* 0x5E3C moveq #1 / 0x5E3E swap */
        for (;;) {                                 /* 0x5E40 */
            ea_eep_pin_set(m, 3);                  /* 0x5E40 CLK high */
            ea_eep_latch_out(m);                   /* 0x5E48 */
            ea_eep_pin_clr(m, 3);                  /* 0x5E52 CLK low */
            ea_eep_latch_out(m);                   /* 0x5E5A */
            if (rd8(m, EA_EEP_IN) & 1u)            /* 0x5E64 btst.b #0,0x4A0001 */
                d0 += 1u;                          /* 0x5E6E addq.l #1,D0 */
            carry = d0 >> 31;                      /* 0x5E70 add.l D0,D0 */
            d0 = d0 + d0;
            if (carry != 0u)                       /* 0x5E72 bcc 0x5E40 */
                break;
        }
        d0 = (uint32_t)((int32_t)d0 >> 1);         /* 0x5E74 asr.l #1,D0 */
    } else {
        carry = d0 >> 31;                          /* 0x5E78 add.l D0,D0 */
        d0 = d0 + d0;
        if (carry != 0u) {                         /* 0x5E7A bcc 0x5EBA */
            /* 0x5E7C: release CLK/DI/CS, re-assert CS, wait for DO high */
            ea_eep_pin_clr(m, 3);                  /* 0x5E7C */
            ea_eep_pin_clr(m, 2);                  /* 0x5E84 */
            ea_eep_pin_clr(m, 4);                  /* 0x5E8C */
            ea_eep_latch_out(m);                   /* 0x5E94 */
            ea_eep_pin_set(m, 4);                  /* 0x5E9E */
            ea_eep_latch_out(m);                   /* 0x5EA6 */
            while ((rd8(m, EA_EEP_IN) & 1u) == 0u) {   /* 0x5EB0 btst.b #0 */
            }
        }
    }

    ea_eep_pin_clr(m, 4);                          /* 0x5EBA CS low */
    ea_eep_latch_out(m);                           /* 0x5EC2 */
                                                   /* 0x5ECC jmp (A6) */
    *p_d1 = d1;
    return d0;
}

int Ea_005CA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t a0 = r->a[0];

    for (;;) {
        a0 -= 2u;                                  /* 0x005CA6 move.w D0,-(A0) */
        wr16(m, a0, (uint16_t)(d0 & 0xFFFFu));

        /* 0x005CA8 dbra D2,0x5C92: low word only, upper half preserved */
        d2 = (d2 & 0xFFFF0000u) | ((d2 - 1u) & 0xFFFFu);
        if ((d2 & 0xFFFFu) == 0xFFFFu)
            break;

        /* 0x005C92 move.l D2,D0 ; 0x005C94 ori.l #$80000180,D0 ;
         * 0x005C9A moveq #9,D1 ; 0x005C9C lea 0x5CA6(PC),A6 ;
         * 0x005CA0 jmp 0x5DC4(PC) -- the driver comes back with jmp (A6),
         * i.e. to 0x005CA6 again. */
        d0 = d2 | 0x80000180u;
        d1 = 9u;
        d0 = ea_eep_xfer(m, d0, &d1);
    }

    d0 = 0x00000100u;                              /* 0x005CAC move.l #$100,D0 */
    d1 = 9u;                                       /* 0x005CB2 moveq #9,D1 */
    /* 0x005CB4 lea 0x5CBE(PC),A6 ; 0x005CB8 jmp 0x5DC4(PC) */
    d0 = ea_eep_xfer(m, d0, &d1);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = rd32(m, sp + 0u);                    /* 0x005CBE movem.l (A7)+,{D2 A6} */
    r->a[6] = rd32(m, sp + 4u);                    /* same movem, second long */
    r->a[0] = a0;
    r->a[7] = sp + 8u;                             /* the two popped longs */
    r->pc = 0x00005CC2u;                           /* segment ends before the rts */
    return 0;
}
