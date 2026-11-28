/* ROM 0x0BCA58: retire a slot object and split its counter at +0x5C into a
 * hundreds digit and a rest, then hand the task to the 0x3A4A dispatcher:
 *
 *   0BCA58  bfclr $5e(a4){1:1}       (clear bit 14 of the word, from the MSB)
 *   0BCA5E  long[A4+0x90] = -1 ; clr.w $d4 ; words at +0x56/+0x52/+0x54 = 0
 *   0BCA7C  clr.w +0x64 ; clr.w +0x68 ; jsr 0xa6954 (drop sub-record)
 *   0BCA8E  d7 = w[A4+0x5C] ; clr.l +0x64
 *   0BCA98  d7 /= 100 (divs.w) ; ext.l d7 ; d7 /= 10 (divs.w)
 *   0BCAA2  d0 = swap(d7)            (high = remainder, low = quotient)
 *   0BCAA6  if quotient != 0: w[+0x5C] = quotient ; w[+0x90] = remainder
 *           else             w[+0x5C] = remainder
 *   0BCABA  long[A4+0x1C] = 0xBCC4C ; jmp 0x3A4A
 */
#include "ea_auto.h"

/* divs.w #imm,Dn: 32-bit dividend / 16-bit divisor -> quotient in the low word
 * and remainder in the high word; on overflow Dn keeps its value. */
static uint32_t divs_w(uint32_t dn, int16_t divisor)
{
    int32_t dividend = (int32_t)dn;
    int32_t q = dividend / divisor;
    int32_t r = dividend % divisor;

    if (q < -32768 || q > 32767)
        return dn;
    return ((uint32_t)(r & 0xFFFF) << 16) | (uint32_t)(q & 0xFFFF);
}

/* ROM 0x000A6954: give the sub-record at A4+4 back to the free list at
 * A5-0xAE8 and clear its "in use" byte. */
static int s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    if (d0 != 0u) {
        uint32_t a0 = rd32(m, a5 - 0xAE8u) - 4u;

        r->a[1] = d0;                     /* 0x0A695A movea.l d0,a1 */
        wr32(m, a0, d0);                  /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, a5 - 0xAE8u, a0);         /* 0x0A6962 */
        wr8(m, d0 + 0x13u, 0u);           /* 0x0A6966 move.b #0,$13(a1) */
        wr32(m, a4 + 0x04u, 0u);          /* 0x0A696C move.l #0,$4(a4) */
    }
    r->d[0] = d0;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x003A4A: install the four fixed renderer slots on A4, point the step
 * vector at 0x3A7A and set A6 to it. rts. */
static int s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003A9Au);     /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);     /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);     /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);     /* 0x003A62 */
    r->a[0] = a4 + 0x34u;                 /* 0x003A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);         /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4, r->a[6]);                 /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;
    return 0;
}

int Ea_0BCA58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d7, d0;

    /* 0x0BCA58 bfclr $5e(a4){1:1}: bit 1 from the MSB of the word */
    wr16(m, a4 + 0x5Eu, (uint16_t)(rd16(m, a4 + 0x5Eu) & ~0x4000u));
    wr32(m, a4 + 0x90u, 0xFFFFFFFFu);     /* 0x0BCA5E */
    wr16(m, a4 + 0xD4u, 0u);              /* 0x0BCA66 clr.w $d4(a4) */
    wr16(m, a4 + 0x56u, 0u);              /* 0x0BCA6A */
    wr16(m, a4 + 0x52u, 0u);              /* 0x0BCA70 */
    wr16(m, a4 + 0x54u, 0u);              /* 0x0BCA76 */
    wr16(m, a4 + 0x64u, 0u);              /* 0x0BCA7C */
    wr16(m, a4 + 0x68u, 0u);              /* 0x0BCA82 */

    push_long(m, r, 0x0BCA8Eu);           /* 0x0BCA88 jsr $a6954 */
    s_a6954(m, r);

    /* 0x0BCA8E moveq #0,d7 ; 0x0BCA90 move.w $5c(a4),d7 ; 0x0BCA94 clr.l $64 */
    d7 = (uint32_t)rd16(m, a4 + 0x5Cu);
    wr32(m, a4 + 0x64u, 0u);

    /* 0x0BCA98 divs.w #$64,d7 ; 0x0BCA9C ext.l d7 ; 0x0BCA9E divs.w #$a,d7 */
    d7 = divs_w(d7, 100);
    d7 = (uint32_t)(int32_t)(int16_t)(uint16_t)d7;
    d7 = divs_w(d7, 10);

    /* 0x0BCAA2 move.l d7,d0 ; 0x0BCAA4 swap d0 ; 0x0BCAA6 tst.w d7 ;
     * 0x0BCAA8 beq.b $bcab6 */
    d0 = (d7 << 16) | (d7 >> 16);
    r->d[7] = d7;
    r->d[0] = d0;
    if ((d7 & 0xFFFFu) != 0u) {
        wr16(m, a4 + 0x5Cu, (uint16_t)d7);      /* 0x0BCAAA quotient */
        wr16(m, a4 + 0x90u, (uint16_t)d0);      /* 0x0BCAAE remainder */
    } else {
        wr16(m, a4 + 0x5Cu, (uint16_t)d0);      /* 0x0BCAB6 remainder */
    }

    /* 0x0BCABA move.l #$bcc4c,$1c(a4) ; 0x0BCAC2 jmp $3a4a */
    wr32(m, a4 + 0x1Cu, 0x000BCC4Cu);
    return s_3a4a(m, r);
}
