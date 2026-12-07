/* ROM 0x0BF16C: seed an object's fixed-point motion from a 6-byte table —
 * pick 0x0BF342 or (when A4+4 is set) 0x0BF366, index it with the clamped
 * A5-0x6104 value (0x0C5778, range 0..9), then store the first two words as
 * 16.16 values with a 0x8000 fraction into A4+0xA0 / A4+0xA4 and the third
 * word into A4+0x6A.
 *
 *   0BF16C  A0 = 0x0BF342 ; tst.w A4+4 ; beq 0xBF17A ; A0 = 0x0BF366
 *   0BF17A  jsr 0x0C5778                    (D0.w = clamped A5-0x6104)
 *   0BF180  D0.l = D0.w * 6 ; A0 += (int16)D0.w
 *   0BF186  D0 = ((A0)+ << 16) | 0x8000 ; A4+0xA0 = D0
 *   0BF192  D0 = ((A0)+ << 16) | 0x8000 ; A4+0xA4 = D0
 *   0BF19E  A4+0x6A = (A0)+ ; rts */
#include "ea_auto.h"

/* CMP2.W: the carry (bcs taken) is set when v is outside the signed inclusive
 * bounds pair {lo,hi} at addr. */
static int s_cmp2_out(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, addr) ||
           (int16_t)v > (int16_t)rd16(m, addr + 2u);
}

/* 0x0C5778: clamp A5-0x6104 into the bounds pair {0,9} at 0x0C5774 and leave
 * it in D0.w (D0's high word is kept).  D0 is the only register touched. */
static void s_C5778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x6104u);               /* 0x0C5778 */

    if (s_cmp2_out(m, 0x0C5774u, d0)) {                /* 0x0C577C bcc 0x0c5794 */
        if ((int16_t)d0 > (int16_t)rd16(m, 0x0C5774u)) /* 0x0C5784 bgt */
            d0 = rd16(m, 0x0C5776u);                   /* 0x0C5790 */
        else
            d0 = rd16(m, 0x0C5774u);                   /* 0x0C578A */
    }
    r->d[0] = set_word(r->d[0], d0);
}

static int ea_0bf16c_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = 0x000BF342u;                         /* 0x0BF16C lea $bf342(pc) */

    if ((int16_t)rd16(m, a4 + 0x04u) != 0)             /* 0x0BF170 tst.w ; beq */
        a0 = 0x000BF366u;                              /* 0x0BF176 lea $bf366(pc) */
    s_C5778(m, r);                                     /* 0x0BF17A jsr $c5778 */
    r->d[0] = (uint32_t)(uint16_t)r->d[0] * 6u;        /* 0x0BF180 mulu.w #$6,d0 */
    a0 = a0 + (uint32_t)(int32_t)                     /* 0x0BF184 adda.w d0,a0 */
                (int16_t)(uint16_t)r->d[0];
    /* 0x0BF186 move.w (a0)+,d0 ; 0x0BF188 swap d0 ; 0x0BF18A move.w #$8000,d0 */
    r->d[0] = ((uint32_t)rd16(m, a0) << 16) | 0x8000u;
    a0 += 2u;
    wr32(m, a4 + 0xA0u, r->d[0]);                      /* 0x0BF18E */
    /* 0x0BF192 move.w (a0)+,d0 ; 0x0BF194 swap d0 ; 0x0BF196 move.w #$8000,d0 */
    r->d[0] = ((uint32_t)rd16(m, a0) << 16) | 0x8000u;
    a0 += 2u;
    wr32(m, a4 + 0xA4u, r->d[0]);                      /* 0x0BF19A */
    wr16(m, a4 + 0x6Au, rd16(m, a0));                  /* 0x0BF19E move.w (a0)+,$6a(a4) */
    a0 += 2u;
    r->a[0] = a0;
    return 0;                                          /* 0x0BF1A2 rts */
}

/* 0x0BF16C leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0BF16C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0bf16c_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
