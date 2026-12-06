/* ROM 0x0ECBA2: read the 64 words of the serial EEPROM into the table at
 * A5-0x7E60 (0x0ECD6A per word, address 0..0x3F in D0). */
/* Fixed stack: every bsr now pushes its return address at the ROM depth and
 * the helpers write their movem saves (d1 at 0x0ECEB8, d1/d7 at 0x0ECD6A, d0
 * at 0x0ECF14); moveq #$f/$5 sets the whole D1, so the saved D1 is 0xFFFF. */
#include "bb_auto.h"

/* ROM 0x0ECF14: drive D0.w onto the output port 0x4A0000, spin 14 cycles and
 * restore D0. */
static void sECF14(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                  /* 0x0ECF14 move.l d0,-(a7) */
    wr16(m, 0x4A0000u, (uint16_t)r->d[0]);     /* 0x0ECF16 move.w d0,$4a0000.l */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x000Du; /* 0x0ECF1C moveq #$d,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu; /* 0x0ECF1E dbra d0,$ecf1e */
    r->d[0] = rd32(m, r->a[7]);                /* 0x0ECF22 move.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                             /* 0x0ECF24 rts */
}

/* ROM 0x0ECEB8: send one bit: bit 2 of A5-0x7E64 follows D0, port 0x4A0013
 * gets the strobe (bit 3) around the data write, then the acknowledge bit
 * (port 0x4A0001 bit 0) is read back into D0 (0 or 1). */
static void sECEB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, r->d[1]);                  /* 0x0ECEB8 movem.l d1,-(a7) */
    if ((uint16_t)r->d[0] == 0u)               /* 0x0ECEBC tst.w d0 ; bne 0x0ECED0 */
        wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x04u)); /* 0x0ECEC0 bclr.b #2 */
    else
        wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x04u));  /* 0x0ECED0 bset.b #2 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECEC6 / 0x0ECED6 move.b */
    wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x08u)); /* 0x0ECEE0 bset.b #3 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECEE6 */
    push_long(m, r, 0x0ECEF0u);                /* 0x0ECEEE bsr.b $ecf14 */
    sECF14(m, r);                              /* rts pops the return */
    r->d[0] = 0u;                              /* 0x0ECEF0 moveq #$0,d0 */
    if ((rd8(m, 0x4A0001u) & 0x01u) != 0u)     /* 0x0ECEF2 btst.b #0 ; beq 0x0ECEFE */
        r->d[0] = 1u;                          /* 0x0ECEFC moveq #$1,d0 */
    wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x08u)); /* 0x0ECEFE bclr.b #3 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECF04 */
    push_long(m, r, 0x0ECF0Eu);                /* 0x0ECF0C bsr.b $ecf14 */
    sECF14(m, r);                              /* rts pops the return */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0ECF0E movem.l (a7)+,d1 */
    r->a[7] += 4u;
}

/* ROM 0x0ECD6A: read EEPROM word (D0 & 0x3F): start bit, the 0110 read opcode,
 * the 6 address bits MSB first, then 16 zero clocks whose acknowledge line is
 * collected into D7 = word. Returns the word in D0.w. */
static void sECD6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t w;
    int i;

    push_long(m, r, r->d[7]);                  /* 0x0ECD6A movem.l d1/d7,-(a7) */
    push_long(m, r, r->d[1]);

    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];      /* 0x0ECD6E move.w d0,d7 */
    w = (uint16_t)(r->d[7] & 0x003Fu);                          /* 0x0ECD70 andi.w #$3f,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((w >> 6) | (w << 10)); /* 0x0ECD74 ror.w #6,d7 */
    wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) | 0x10u)); /* 0x0ECD76 bset.b #4 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECD7C move.b */
    r->d[0] = 0u;                              /* 0x0ECD84 moveq #$0,d0 */
    push_long(m, r, 0x0ECD8Au);                /* bsr.w $eceb8 */
    sECEB8(m, r);                              /* 0x0ECD86 jsr $eceb8(pc) */
    r->a[7] += 4u;                             /* its rts */
    r->d[0] = 1u;                              /* 0x0ECD8A moveq #$1,d0 */
    push_long(m, r, 0x0ECD90u);                /* bsr.w $eceb8 */
    sECEB8(m, r);                              /* 0x0ECD8C */
    r->a[7] += 4u;                             /* its rts */
    r->d[0] = 1u;                              /* 0x0ECD90 */
    push_long(m, r, 0x0ECD96u);                /* bsr.w $eceb8 */
    sECEB8(m, r);                              /* 0x0ECD92 */
    r->a[7] += 4u;                             /* its rts */
    r->d[0] = 0u;                              /* 0x0ECD96 */
    push_long(m, r, 0x0ECD9Cu);                /* bsr.w $eceb8 */
    sECEB8(m, r);                              /* 0x0ECD98 */
    r->a[7] += 4u;                             /* its rts */
    r->d[1] = 0x00000005u;                    /* 0x0ECD9C moveq #$5,d1 */
    do {
        w = (uint16_t)(((uint16_t)r->d[7] << 1) | ((uint16_t)r->d[7] >> 15)); /* 0x0ECD9E rol.w #1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(w & 1u);  /* 0x0ECDA0 / 0x0ECDA2 */
    push_long(m, r, 0x0ECDAAu);                /* bsr.w $eceb8 */
        sECEB8(m, r);                          /* 0x0ECDA6 jsr $eceb8(pc) */
    r->a[7] += 4u;                             /* its rts */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 1u); /* 0x0ECDAA dbra */
    } while ((uint16_t)r->d[1] != 0xFFFFu);

    r->d[1] = 0x0000000Fu;                    /* 0x0ECDAE moveq #$f,d1 */
    r->d[7] = 0u;                              /* 0x0ECDB0 moveq #$0,d7 */
    for (i = 0; i < 16; i++) {
        w = (uint16_t)(((uint16_t)r->d[7] << 1) | ((uint16_t)r->d[7] >> 15)); /* 0x0ECDB2 rol.w #1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
        r->d[0] = 0u;                          /* 0x0ECDB4 moveq #$0,d0 */
    push_long(m, r, 0x0ECDBAu);                /* bsr.w $eceb8 */
        sECEB8(m, r);                          /* 0x0ECDB6 jsr $eceb8(pc) */
    r->a[7] += 4u;                             /* its rts */
        w = (uint16_t)(r->d[0] & 1u);          /* 0x0ECDBA andi.w #$1,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] | w); /* 0x0ECDBE or.w d0,d7 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 1u); /* 0x0ECDC0 dbra */
    }
    r->d[1] = 0x0000FFFFu;                    /* dbra ends at $ffff */

    r->d[0] = 0u;                              /* 0x0ECDC4 moveq #$0,d0 */
    push_long(m, r, 0x0ECDCAu);                /* bsr.w $eceb8 */
    sECEB8(m, r);                              /* 0x0ECDC6 jsr $eceb8(pc) */
    r->a[7] += 4u;                             /* its rts */
    wr8(m, a5 - 0x7E64u, (uint8_t)(rd8(m, a5 - 0x7E64u) & ~0x10u)); /* 0x0ECDCA bclr.b #4 */
    wr8(m, 0x4A0013u, rd8(m, a5 - 0x7E64u));   /* 0x0ECDD0 move.b */
    r->d[0] = 0u;                              /* 0x0ECDD8 moveq #$0,d0 */
    push_long(m, r, 0x0ECDDEu);                /* bsr.w $eceb8 */
    sECEB8(m, r);                              /* 0x0ECDDA jsr $eceb8(pc) */
    r->a[7] += 4u;                             /* its rts */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)r->d[7]; /* 0x0ECDDE move.w d7,d0 */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0ECDE0 movem.l (a7)+,d1/d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
}

int Bb_0ECBA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = a5 - 0x7E60u;
    uint16_t d7 = 0u;

    r->d[7] = 0u;                              /* 0x0ECBA2 moveq #$0,d7 */
    do {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d7; /* 0x0ECBA8 move.w d7,d0 */
        push_long(m, r, 0x0ECBAEu);            /* 0x0ECBAA bsr.w $ecd6a */
        sECD6A(m, r);                          /* rts pops the return */
        r->a[7] += 4u;
        wr16(m, a0, (uint16_t)r->d[0]);        /* 0x0ECBAE move.w d0,(a0)+ */
        a0 += 2u;
        r->a[0] = a0;
        d7 = (uint16_t)(d7 + 1u);              /* 0x0ECBB0 addq.w #$1,d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    } while (d7 < 0x40u);                      /* 0x0ECBB2 cmpi.w #$40,d7 ; 0x0ECBB6 bcs */
    r->a[7] += 4u;                             /* 0x0ECBB8 rts */
    return 0;
}
