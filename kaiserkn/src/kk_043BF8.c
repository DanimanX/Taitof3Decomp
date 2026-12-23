/* ROM 0x043BF8: unused reader of a list of (depth, height) pairs at A0 (D7+1 of them): skip the ones nearer than 0xFF00 or that D6 shifts to 0, and put the run that follows at A1: kind, first index D5, length, then (height << 8, depth, 0x100 - (depth >> D6)). D4.b says which way D5 counts. No instruction or table refers to this piece: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* DATA 0x0439F8-0x043BF7: 256 words in front of this routine; 0x043D40 lea $439f8(pc),a3 takes the table and 0x043DD4 / 0x043E00 move.w (a3,d2.w*2),$1c4(a0) read it */

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* lsr.w Dc,Dn: the count is Dc modulo 64 */
static uint16_t lsr16(uint32_t v, uint32_t c)
{
    c &= 63u;
    return c > 15u ? (uint16_t)0u : (uint16_t)((v & 0xFFFFu) >> c);
}

int Kk_043BF8(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = r->a[1] + 8u;                                             /* 0x043BF8 lea.l $8(a1), a2 */
    r->d[2] = set_word(r->d[2], 0x0100u);                               /* 0x043BFC move.w #$100, d2 */
    r->d[3] = set_word(r->d[3], 0xFF00u);                               /* 0x043C00 move.w #$ff00, d3 */
    if ((uint8_t)r->d[4] != 0u) goto L_043C5A;                          /* 0x043C04 tst.b d4 ; 0x043C06 bne.b $43c5a */
L_043C08:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                      /* 0x043C08 move.w (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - r->d[3]));         /* 0x043C0A sub.w d3, d1 */
    if ((r->d[1] & 0x8000u) != 0u) goto L_043C12;                       /* 0x043C0C bmi.b $43c12 */
    r->d[1] = set_word(r->d[1], lsr16(r->d[1], r->d[6]));               /* 0x043C0E lsr.w d6, d1 */
    if ((uint16_t)r->d[1] != 0u) goto L_043C20;                         /* 0x043C10 bne.b $43c20 */
L_043C12:
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 1u));              /* 0x043C12 addq.w #$1, d5 */
    r->a[0] += 4u;                                                      /* 0x043C14 addq.l #$4, a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043C16 dbra d7, $43c08 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043C08;
    wr16(m, r->a[1], 0xFFFFu);                                          /* 0x043C1A move.w #$ffff, (a1) */
    return rts(m, r);                                                   /* 0x043C1E rts */
L_043C20:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                      /* 0x043C20 move.w (a0)+, d1 */
    r->a[0] += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - r->d[3]));         /* 0x043C22 sub.w d3, d1 */
    if ((r->d[1] & 0x8000u) != 0u) goto L_043C3E;                       /* 0x043C24 bmi.b $43c3e */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]);             /* 0x043C26 move.w (a0)+, d0 ; 0x043C28 ext.l d0 */
    r->a[0] += 2u;
    r->d[0] <<= 8;                                                      /* 0x043C2A asl.l #$8, d0 */
    wr32(m, r->a[2], r->d[0]);                                          /* 0x043C2C move.l d0, (a2)+ */
    wr16(m, r->a[2] + 4u, (uint16_t)r->d[1]);                           /* 0x043C2E move.w d1, (a2)+ */
    r->a[2] += 6u;
    r->d[1] = set_word(r->d[1], lsr16(r->d[1], r->d[6]));               /* 0x043C30 lsr.w d6, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_043C3E;                         /* 0x043C32 beq.b $43c3e */
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - r->d[1]));              /* 0x043C34 neg.w d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + r->d[2]));         /* 0x043C36 add.w d2, d1 */
    wr16(m, r->a[2], (uint16_t)r->d[1]);                                /* 0x043C38 move.w d1, (a2)+ */
    r->a[2] += 2u;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043C3A dbra d7, $43c20 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043C20;
L_043C3E:
    if ((uint8_t)r->d[4] != 0u) goto L_043C46;                          /* 0x043C3E tst.b d4 ; 0x043C40 bne.b $43c46 */
    wr16(m, r->a[1], 0u);                                               /* 0x043C42 clr.w (a1)+ */
    goto L_043C4A;                                                      /* 0x043C44 bra.b $43c4a */
L_043C46:
    wr16(m, r->a[1], 1u);                                               /* 0x043C46 move.w #$1, (a1)+ */
L_043C4A:
    r->a[1] += 2u;
    wr16(m, r->a[1], (uint16_t)r->d[5]);                                /* 0x043C4A move.w d5, (a1)+ */
    r->a[1] += 2u;
    r->d[0] = r->a[2] - r->a[1];                                        /* 0x043C4C move.l a2, d0 ; 0x043C4E sub.l a1, d0 */
    r->d[0] -= 4u;                                                      /* 0x043C50 subq.l #$4, d0 */
    r->d[0] >>= 3;                                                      /* 0x043C52 lsr.l #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));              /* 0x043C54 subq.w #$1, d0 */
    wr16(m, r->a[1], (uint16_t)r->d[0]);                                /* 0x043C56 move.w d0, (a1)+ */
    r->a[1] += 2u;
    return rts(m, r);                                                   /* 0x043C58 rts */
L_043C5A:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                      /* 0x043C5A move.w (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - r->d[3]));         /* 0x043C5C sub.w d3, d1 */
    if ((r->d[1] & 0x8000u) != 0u) goto L_043C64;                       /* 0x043C5E bmi.b $43c64 */
    r->d[1] = set_word(r->d[1], lsr16(r->d[1], r->d[6]));               /* 0x043C60 lsr.w d6, d1 */
    if ((uint16_t)r->d[1] != 0u) goto L_043C20;                         /* 0x043C62 bne.b $43c20 */
L_043C64:
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));              /* 0x043C64 subq.w #$1, d5 */
    r->a[0] += 4u;                                                      /* 0x043C66 addq.l #$4, a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));              /* 0x043C68 dbra d7, $43c5a */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_043C5A;
    wr16(m, r->a[1], 0xFFFFu);                                          /* 0x043C6C move.w #$ffff, (a1) */
    return rts(m, r);                                                   /* 0x043C70 rts */
}
