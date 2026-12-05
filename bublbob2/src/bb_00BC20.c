/* ROM 0x00BC20: stage-flow task step. When the stage counter A5-0x7E48 is
 * below 0x100, the "already entered this stage" byte A5-0x3264 is clear and
 * the pointer A5-0x7FFA is >= 0x0020F580, it marks the stage entered, ages the
 * counter and clocks the EEPROM command sequence (0ECBF4 sums the 16-word
 * table, 0ECD10 sends 11 bits, 0ECD52 sends 1) with two 0ECDE6 note writes.
 * Then, unless the game is in demo mode (A5+0x21C == 0 or A5-0x326B == 2),
 * posts the "stage over" message 0x20C8 = 0xFFFF via 0x045B5C. The routine
 * yields to the scheduler with Line-A $A012 (0x0E9812): PREFIX ONLY, the task
 * resumes at 0x00BC8E on a later frame, so the capture stops at 0x00BC8A. */
#include "bb_auto.h"

/* ROM 0x0ECD10: raise the EEPROM CS bit A5-0x7E64 bit 4, send 11 bits of
 * 0x4C00 MSB-first through 0x0ECEB8, drop CS and send a final zero bit.
 * D0/D1/D7 are preserved. */
static int h_0ECD10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d7 = r->d[7];
    uint32_t sh = r->a[5] - 0x7E64u;
    uint32_t sp0 = r->a[7];
    uint16_t w, c;

    push_long(m, r, sv_d0);                    /* 0x0ECD10 movem.l d0-d1/d7,-(a7) */
    push_long(m, r, sv_d1);
    push_long(m, r, sv_d7);
    r->a[7] = sp0 - 12u;
    wr8(m, sh, (uint8_t)(rd8(m, sh) | 0x10u)); /* 0x0ECD14 bset.b #$4 */
    wr8(m, 0x004A0013u, rd8(m, sh));           /* 0x0ECD1A */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x4C00u; /* 0x0ECD22 move.w #$4c00,d7 */
    r->d[1] = 0x0000000Au;                     /* 0x0ECD26 moveq #$a,d1 */
    for (;;) {
        w = (uint16_t)((r->d[7] << 1) | (r->d[7] >> 15)); /* 0x0ECD28 rol.w #$1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (w & 1u);     /* 0x0ECD2A move.w d7,d0 ; andi.w */
        push_long(m, r, 0x000ECD34u);          /* 0x0ECD30 jsr $eceb8 */
        if (Bb_0ECEB8(m, r) < 0)
            return -1;
        c = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);         /* 0x0ECD34 dbra d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | c;
        if (c == 0xFFFFu)
            break;
    }
    wr8(m, sh, (uint8_t)(rd8(m, sh) & ~0x10u)); /* 0x0ECD38 bclr.b #$4 */
    wr8(m, 0x004A0013u, rd8(m, sh));           /* 0x0ECD3E */
    r->d[0] = 0u;                              /* 0x0ECD46 moveq #$0,d0 */
    push_long(m, r, 0x000ECD4Cu);              /* 0x0ECD48 jsr $eceb8 */
    if (Bb_0ECEB8(m, r) < 0)
        return -1;
    r->d[0] = sv_d0;                           /* 0x0ECD4C movem.l (a7)+,d0-d1/d7 */
    r->d[1] = sv_d1;
    r->d[7] = sv_d7;
    r->a[7] = sp0 + 4u;                        /* 0x0ECD50 rts */
    return 0;
}

/* ROM 0x0ECD52: same EEPROM send with the pattern 0x4000. */
static int h_0ECD52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d7 = r->d[7];
    uint32_t sh = r->a[5] - 0x7E64u;
    uint32_t sp0 = r->a[7];
    uint16_t w, c;

    push_long(m, r, sv_d0);                    /* 0x0ECD52 movem.l d0-d1/d7,-(a7) */
    push_long(m, r, sv_d1);
    push_long(m, r, sv_d7);
    r->a[7] = sp0 - 12u;
    wr8(m, sh, (uint8_t)(rd8(m, sh) | 0x10u)); /* 0x0ECD56 bset.b #$4 */
    wr8(m, 0x004A0013u, rd8(m, sh));           /* 0x0ECD5C */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x4000u; /* 0x0ECD64 move.w #$4000,d7 */
    r->d[1] = 0x0000000Au;                     /* 0x0ECD26 moveq #$a,d1 */
    for (;;) {                                 /* 0x0ECD68 bra $ecd26 */
        w = (uint16_t)((r->d[7] << 1) | (r->d[7] >> 15));
        r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (w & 1u);
        push_long(m, r, 0x000ECD34u);
        if (Bb_0ECEB8(m, r) < 0)
            return -1;
        c = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | c;
        if (c == 0xFFFFu)
            break;
    }
    wr8(m, sh, (uint8_t)(rd8(m, sh) & ~0x10u));
    wr8(m, 0x004A0013u, rd8(m, sh));
    r->d[0] = 0u;
    push_long(m, r, 0x000ECD4Cu);
    if (Bb_0ECEB8(m, r) < 0)
        return -1;
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[7] = sv_d7;
    r->a[7] = sp0 + 4u;
    return 0;
}

/* ROM 0x0ECDE6 (local copy with the 93C46 busy time advanced like
 * bb_0ECC70.c does): erase the addressed word and write D1 into it. The
 * harness has no instruction clock, so without these advances the erase's
 * 1 ms busy time blocks the following write and the busy flag stays set. */
/* ROM 0x0ECF14: drive the 0x4A0000 latch with D0.w and burn ~14 cycles. */
static void e_0ECF14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    push_long(m, r, d0);                          /* 0x0ECF14 move.l D0,-(A7) */
    wr16(m, 0x4A0000u, (uint16_t)r->d[0]);        /* 0x0ECF16 move.w D0,$4A0000 */
    f3_eeprom_advance(m->eeprom, 8750u);          /* 14 x 10 cycles at 16 MHz */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0Du;    /* 0x0ECF1C moveq #$D,D0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;  /* 0x0ECF1E dbra D0,$0ECF1E */
    r->d[0] = rd32(m, r->a[7]);                   /* 0x0ECF22 move.l (A7)+,D0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x0ECF24 rts */
}

/* ROM 0x0ECEB8: one EEPROM bit-bang cycle: drive DI (bit 2 of the pin latch
 * at A5-0x7E64), pulse CLK (bit 3) with a short settle, sample the DO line
 * (bit 0 of 0x4A0001) into D0, pulse CLK again. */
static void e_0ECEB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;

    push_long(m, r, r->d[1]);                     /* 0x0ECEB8 movem.l D1,-(A7) */
    if ((r->d[0] & 0xFFFFu) != 0u) {              /* 0x0ECEBC tst.w D0 ; bne */
        pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x04u); /* 0x0ECED0 bset.b #2 */
        wr8(m, a5 - 0x7E64u, pins);
        wr8(m, 0x4A0013u, pins);                  /* 0x0ECED6 move.b -$7e64(a5),$4A0013 */
    } else {
        pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x04u); /* 0x0ECEC0 bclr.b #2 */
        wr8(m, a5 - 0x7E64u, pins);
        wr8(m, 0x4A0013u, pins);                  /* 0x0ECEC6 */
    }
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x08u); /* 0x0ECEE0 bset.b #3 */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECEE6 */
    f3_eeprom_advance(m->eeprom, 1000u);          /* CLK settle */
    push_long(m, r, 0x0ECEF0u);                   /* 0x0ECEEE bsr.b $0ECF14 */
    e_0ECF14(m, r);
    r->d[0] = 0u;                                 /* 0x0ECEF0 moveq #0,D0 */
    if (rd8(m, 0x4A0001u) & 0x01u)                /* 0x0ECEF2 btst.b #0,$4A0001 */
        r->d[0] = 1u;                             /* 0x0ECEFC moveq #1,D0 */
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x08u); /* 0x0ECEFE bclr.b #3 */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECF04 */
    push_long(m, r, 0x0ECF0Eu);                   /* 0x0ECF0C bsr.b $0ECF14 */
    e_0ECF14(m, r);
    r->d[1] = rd32(m, r->a[7]);                   /* 0x0ECF0E movem.l (A7)+,D1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                /* 0x0ECF12 rts */
}

/* ROM 0x0ECE4C: EEPROM command/busy-wait cycle: clears the busy byte at
 * A5-0x7E63, drops CS and clocks two zero bits, raises CS and clocks 3751
 * zero bits, samples DO into the busy byte, then clocks one more zero bit
 * and drops CS again. */
static void e_0ECE4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;
    uint16_t count;

    push_long(m, r, r->d[1]);                     /* 0x0ECE4C movem.l D0-D1,-(A7) */
    push_long(m, r, r->d[0]);
    wr8(m, a5 - 0x7E63u, 0x00u);                  /* 0x0ECE50 sf.b -$7e63(a5) */
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x10u); /* 0x0ECE54 bclr.b #4,-$7e64(a5) */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECE5A move.b -$7e64(a5),$4A0013 */
    r->d[0] = 0u;                                 /* 0x0ECE62 moveq #0,D0 */
    push_long(m, r, 0x0ECE68u);                   /* 0x0ECE64 jsr $0ECEB8(pc) */
    e_0ECEB8(m, r);
    r->d[0] = 0u;                                 /* 0x0ECE68 moveq #0,D0 */
    push_long(m, r, 0x0ECE6Eu);                   /* 0x0ECE6A jsr $0ECEB8(pc) */
    e_0ECEB8(m, r);
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u); /* 0x0ECE6E bset.b #4,-$7e64(a5) */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECE74 move.b -$7e64(a5),$4A0013 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0EA6u;  /* 0x0ECE7C move.w #$ea6,D1 */
    for (;;) {                                    /* 0x0ECE86 dbra D1,$0ECE80 */
        r->d[0] = 0u;                             /* 0x0ECE80 moveq #0,D0 */
        push_long(m, r, 0x0ECE86u);               /* 0x0ECE82 jsr $0ECEB8(pc) */
        e_0ECEB8(m, r);
        count = (uint16_t)(r->d[1] - 1u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | count;
        if (count == 0xFFFFu)
            break;
    }
    r->d[0] = 0u;                                 /* 0x0ECE8A moveq #0,D0 */
    push_long(m, r, 0x0ECE90u);                   /* 0x0ECE8C jsr $0ECEB8(pc) */
    e_0ECEB8(m, r);
    if ((r->d[0] & 0xFFFFu) == 0u)                /* 0x0ECE90 tst.w D0 ; 0x0ECE92 bne */
        wr8(m, a5 - 0x7E63u, 0xFFu);              /* 0x0ECE94 st.b -$7e63(a5) */
    r->d[0] = 0u;                                 /* 0x0ECE98 moveq #0,D0 */
    push_long(m, r, 0x0ECE9Eu);                   /* 0x0ECE9A jsr $0ECEB8(pc) */
    e_0ECEB8(m, r);
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x10u); /* 0x0ECE9E bclr.b #4,-$7e64(a5) */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECEA4 move.b -$7e64(a5),$4A0013 */
    r->d[0] = 0u;                                 /* 0x0ECEAC moveq #0,D0 */
    push_long(m, r, 0x0ECEB2u);                   /* 0x0ECEAE jsr $0ECEB8(pc) */
    e_0ECEB8(m, r);
    r->d[0] = rd32(m, r->a[7]);                   /* 0x0ECEB2 movem.l (A7)+,D0-D1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                /* 0x0ECEB6 rts */
}

/* ROM 0x0ECCD4: shared frame tail of 0x0ECCD4/0x0ECCE2 (reached from both
 * 0x0ECCB8's 0x0ECCD0 and 0x0ECCF0's 0x0ECD0E): shift D7.w out MSB first for
 * 11 bit-bang cycles, then run one 0x0ECE4C cycle. */
static void e_0ECCD4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t count;
    uint16_t w;

    r->d[1] = 0x0Au;                              /* 0x0ECCD4 moveq #$a,D1 */
    for (;;) {                                    /* 0x0ECCE2 dbra D1,$0ECCD6 */
        w = (uint16_t)r->d[7];                    /* 0x0ECCD6 rol.w #1,D7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((w << 1) | (w >> 15));
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[7]; /* 0x0ECCD8 move.w D7,D0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x0001u); /* 0x0ECCDA andi.w #1 */
        push_long(m, r, 0x0ECCE2u);               /* 0x0ECCDE jsr $0ECEB8(pc) */
        e_0ECEB8(m, r);
        count = (uint16_t)(r->d[1] - 1u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | count;
        if (count == 0xFFFFu)
            break;
    }
    push_long(m, r, 0x0ECCEAu);                   /* 0x0ECCE6 jsr $0ECE4C(pc) */
    e_0ECE4C(m, r);
}

static int e_0ECDE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t pins;
    uint16_t count;
    uint16_t w;

    push_long(m, r, 0x0ECDEAu);                   /* 0x0ECDE6 jsr $0ECCF0(pc) */
    /* ROM 0x0ECCF0 (inlined): raise CS, build D7 = ((D0 & 0x3F) rol 6) | 0x7000
     * and fall into the 0x0ECCD4 tail. */
    push_long(m, r, r->d[7]);                     /* 0x0ECCF0 movem.l D0-D1/D7,-(A7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u); /* 0x0ECCF4 bset.b #4,-$7e64(a5) */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECCFA move.b -$7e64(a5),$4A0013 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0]; /* 0x0ECD02 move.w D0,D7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | ((uint16_t)r->d[7] & 0x003Fu); /* 0x0ECD04 andi.w #$3f */
    w = (uint16_t)r->d[7];                        /* 0x0ECD08 rol.w #6,D7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((w << 6) | (w >> 10));
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (((uint16_t)r->d[7]) | 0x7000u); /* 0x0ECD0A ori.w #$7000 */
    e_0ECCD4(m, r);                               /* 0x0ECD0E bra.b $0ECCD4 */
    r->d[0] = rd32(m, r->a[7]);                   /* 0x0ECCEA movem.l (A7)+,D0-D1/D7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                /* 0x0ECCEE rts (returns to 0x0ECDEA) */

    push_long(m, r, r->d[7]);                     /* 0x0ECDEA movem.l D0-D1/D6-D7,-(A7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0]; /* 0x0ECDEE move.w D0,D7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | ((uint16_t)r->d[7] & 0x003Fu); /* 0x0ECDF0 andi.w #$3f */
    w = (uint16_t)r->d[7];                        /* 0x0ECDF4 ror.w #6,D7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((w >> 6) | (w << 10));
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)r->d[1]; /* 0x0ECDF6 move.w D1,D6 */
    pins = (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u); /* 0x0ECDF8 bset.b #4,-$7e64(a5) */
    wr8(m, a5 - 0x7E64u, pins);
    wr8(m, 0x4A0013u, pins);                      /* 0x0ECDFE move.b -$7e64(a5),$4A0013 */
    r->d[0] = 0u;                                 /* 0x0ECE06 moveq #0,D0 */
    push_long(m, r, 0x0ECE0Cu);                   /* 0x0ECE08 jsr $0ECEB8(pc) */
    e_0ECEB8(m, r);
    r->d[0] = 1u;                                 /* 0x0ECE0C moveq #1,D0 */
    push_long(m, r, 0x0ECE12u);                   /* 0x0ECE0E jsr $0ECEB8(pc) */
    e_0ECEB8(m, r);
    r->d[0] = 0u;                                 /* 0x0ECE12 moveq #0,D0 */
    push_long(m, r, 0x0ECE18u);                   /* 0x0ECE14 jsr $0ECEB8(pc) */
    e_0ECEB8(m, r);
    r->d[0] = 1u;                                 /* 0x0ECE18 moveq #1,D0 */
    push_long(m, r, 0x0ECE1Eu);                   /* 0x0ECE1A jsr $0ECEB8(pc) */
    e_0ECEB8(m, r);
    r->d[1] = 0x05u;                              /* 0x0ECE1E moveq #$5,D1 */
    for (;;) {                                    /* 0x0ECE2C dbra D1,$0ECE20 */
        w = (uint16_t)r->d[7];                    /* 0x0ECE20 rol.w #1,D7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((w << 1) | (w >> 15));
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[7]; /* 0x0ECE22 move.w D7,D0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x0001u); /* 0x0ECE24 andi.w #1 */
        push_long(m, r, 0x0ECE2Cu);               /* 0x0ECE28 jsr $0ECEB8(pc) */
        e_0ECEB8(m, r);
        count = (uint16_t)(r->d[1] - 1u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | count;
        if (count == 0xFFFFu)
            break;
    }
    r->d[1] = 0x0Fu;                              /* 0x0ECE30 moveq #$f,D1 */
    for (;;) {                                    /* 0x0ECE3E dbra D1,$0ECE32 */
        w = (uint16_t)r->d[6];                    /* 0x0ECE32 rol.w #1,D6 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((w << 1) | (w >> 15));
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[6]; /* 0x0ECE34 move.w D6,D0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x0001u); /* 0x0ECE36 andi.w #1 */
        push_long(m, r, 0x0ECE3Eu);               /* 0x0ECE3A jsr $0ECEB8(pc) */
        e_0ECEB8(m, r);
        count = (uint16_t)(r->d[1] - 1u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | count;
        if (count == 0xFFFFu)
            break;
    }
    push_long(m, r, 0x0ECE46u);                   /* 0x0ECE42 jsr $0ECE4C(pc) */
    e_0ECE4C(m, r);
    r->d[0] = rd32(m, r->a[7]);                   /* 0x0ECE46 movem.l (A7)+,D0-D1,D6-D7 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                /* 0x0ECE4A rts */
    return 0;
}

int Bb_00BC20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t t;

    r->a[7] += 2u;                             /* 0x00BC20 addq.l #$2,a7 */

    t = rd16(m, a5 - 0x7E48u);                 /* 0x00BC22 cmpi.w #$100,-$7e48(a5) */
    if (!((uint16_t)(t - 0x0100u) & 0x8000u))  /* 0x00BC28 bpl (N clear) */
        goto tail;
    if (rd8(m, a5 - 0x3264u) != 0u)            /* 0x00BC2A tst.b -$3264(a5) */
        goto tail;                             /* 0x00BC2E bne */
    if ((rd32(m, a5 - 0x7FFAu) - 0x0020F580u) & 0x80000000u) /* 0x00BC30 cmpi.l ; 0x00BC38 bmi (N set) */
        goto tail;

    wr8(m, a5 - 0x3264u, 0xFFu);               /* 0x00BC3A st.b -$3264(a5) */
    wr16(m, a5 - 0x7E48u, (uint16_t)(rd16(m, a5 - 0x7E48u) + 1u)); /* 0x00BC3E addq.w #$1 */

    push_long(m, r, 0x0000BC48u);              /* 0x00BC42 jsr $ecbf4.l */
    if (Bb_0ECBF4(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000BC4Eu);              /* 0x00BC48 jsr $ecd10.l */
    if (h_0ECD10(m, r) < 0)
        return -1;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x7E48u); /* 0x00BC4E move.w -$7e48(a5),d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Cu;                /* 0x00BC52 move.w #$c,d0 */
    push_long(m, r, 0x0000BC5Cu);              /* 0x00BC56 jsr $ecde6.l */
    if (e_0ECDE6(m, r) < 0)
        return -1;
    
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x7E42u); /* 0x00BC5C move.w -$7e42(a5),d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Fu;                /* 0x00BC60 move.w #$f,d0 */
    push_long(m, r, 0x0000BC6Au);              /* 0x00BC64 jsr $ecde6.l */
    if (e_0ECDE6(m, r) < 0)
        return -1;
    
    push_long(m, r, 0x0000BC70u);              /* 0x00BC6A jsr $ecd52.l */
    if (h_0ECD52(m, r) < 0)
        return -1;

tail:
    if (rd8(m, a5 + 0x021Cu) != 0u) {          /* 0x00BC70 tst.b $21c(a5) */
        if (rd8(m, a5 - 0x326Bu) != 0x02u)     /* 0x00BC76 cmpi.b #$2,-$326b(a5) */
            goto out;                          /* 0x00BC7C bne $bc8a */
    }
    wr16(m, a5 + 0x20C8u, 0xFFFFu);            /* 0x00BC7E move.w #$ffff,$20c8(a5) */
    push_long(m, r, 0x0000BC8Au);              /* 0x00BC84 jsr $45b5c.l */
    if (Bb_045B5C(m, r) < 0)
        return -1;

out:
    /* 0x00BC8A dc.w $a012 -> 0x0E9812 task-create/yield: the caller's task is
     * switched out here, so the capture ends with SP = entry SP + 2. */
    return 0;
}
