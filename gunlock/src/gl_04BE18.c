/* ROM 0x04BE18: 10-bit fixed-point atan2 of (D0, D1) -> D0 = angle 0..0x3FFF.
 *
 *   04BE18 moveq #0,d2            quadrant bits: bit1 = D0 was negative,
 *   04BE1A tst.l d0 ; bpl         bit0 = D1 was negative, bit2 = the operands
 *   04BE1E neg.l d0 ; moveq #2,d2 were swapped
 *   04BE22 tst.l d1 ; bpl
 *   04BE26 neg.l d1 ; addq.w #1,d2
 *   04BE2A cmp.l d0,d1 ; bls
 *   04BE2E exg.l d0,d1 ; addq.w #4,d2
 *   04BE32 move.l d0,d3 ; bne      D0 == 0 -> angle 0
 *   04BE36 moveq #0,d0 ; moveq #0,d1 ; rts
 *   04BE3C lsl.l #8,d1 ; lsl.l #2,d1      D1 = ratio * 4
 *   04BE40 divu.l d0,d1           D1 = (D1<<10)/D0, D0 = remainder
 *   04BE44 move.w $4bebc(pc,d1.w*2),d0     reciprocal table (word index, *2)
 *   04BE4A move.w d0,d1 ; exg.l d1,d3     D1 = |D0|, D3 = table value
 *   04BE4E addi.w #$8,d0 ; lsr.w #4,d0 ; jsr 0xA454   cos of the table value
 *   04BE5A lsl.l #8,d1 ; lsr.w #6,d0 ; divu.l d0,d1    D1 = |D0|*256/cos
 *   04BE62 move.w d3,d0           D0 = table value again
 *   04BE64 jmp ([$4be6a,pc,d2.w*4])  per-quadrant sign/offset fixup
 *   04BEB6 andi.w #$3fff,d0 ; rts
 *
 * The first divu.l leaves the remainder in D0 (32/32 forms put the quotient in
 * D1 and the remainder in D0), and every later D0 op is a word op, so that
 * high word is carried to the end. */
#include "gl_auto.h"

int Gl_04BE18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = 0;
    uint32_t d3;
    uint16_t w;

    if ((int32_t)d0 < 0) {                          /* 0x04BE1A tst.l d0 ; bpl */
        d0 = (uint32_t)(-(int32_t)d0);              /* 0x04BE1E neg.l d0 */
        d2 = 2u;                                    /* 0x04BE20 moveq #2,d2 */
    }
    if ((int32_t)d1 < 0) {                          /* 0x04BE22 tst.l d1 ; bpl */
        d1 = (uint32_t)(-(int32_t)d1);              /* 0x04BE26 neg.l d1 */
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d2 + 1u); /* 0x04BE28 addq.w #1,d2 */
    }
    if (d1 > d0) {                                  /* 0x04BE2A cmp.l d0,d1 ; bls */
        uint32_t t = d0;                            /* 0x04BE2E exg.l d0,d1 */
        d0 = d1;
        d1 = t;
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d2 + 4u); /* 0x04BE30 addq.w #4,d2 */
    }
    d3 = d0;                                        /* 0x04BE32 move.l d0,d3 */
    if (d0 == 0) {                                  /* 0x04BE34 bne */
        r->d[0] = 0u;                               /* 0x04BE36 moveq #0,d0 */
        r->d[1] = 0u;                               /* 0x04BE38 moveq #0,d1 */
        r->d[2] = d2;
        r->a[7] += 4u;                              /* 0x04BE3A rts */
        return 0;
    }

    d1 = d1 << 10;                                  /* 0x04BE3C/0x04BE3E lsl.l #8 ; lsl.l #2 */
    if (d0 == 0u) {                                 /* divu.l never traps on the captured input */
        return -1;
    }
    {
        uint32_t q = d1 / d0;                       /* 0x04BE40 divu.l d0,d1 */
        uint32_t rem = d1 % d0;
        d1 = q;
        d0 = rem;
    }

    {
        int16_t idx = (int16_t)(d1 & 0xFFFFu);       /* 0x04BE44 move.w $4bebc(pc,d1.w*2),d0 */
        uint32_t addr = 0x04BEBCu + (uint32_t)((int32_t)idx * 2);
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, addr);
    }
    d1 = (d1 & 0xFFFF0000u) | (d0 & 0xFFFFu);       /* 0x04BE4A move.w d0,d1 */
    {                                               /* 0x04BE4C exg.l d1,d3 */
        uint32_t t = d1;
        d1 = d3;
        d3 = t;
    }
    w = (uint16_t)(d0 + 8u);                        /* 0x04BE4E addi.w #$8,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)w;
    w = (uint16_t)((uint16_t)d0 >> 4);              /* 0x04BE52 lsr.w #4,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)w;

    push_long(m, r, 0x04BE5Au);                     /* 0x04BE54 jsr $a454.l */
    r->d[0] = d0;
    r->d[1] = d1;
    if (Gl_00A454(m, r) < 0) {                      /* D0 = 10-bit cosine of D0.w */
        return -1;
    }
    d0 = r->d[0];

    d1 = d1 << 8;                                   /* 0x04BE5A lsl.l #8,d1 */
    w = (uint16_t)((uint16_t)d0 >> 6);              /* 0x04BE5C lsr.w #6,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)w;
    if (d0 == 0u) {                                 /* divu.l d0,d1 : never traps on the captured input */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        return -1;
    }
    {
        uint32_t q = d1 / d0;                       /* 0x04BE5E divu.l d0,d1 */
        uint32_t rem = d1 % d0;
        d1 = q;
        d0 = rem;
    }
    d0 = (d0 & 0xFFFF0000u) | (d3 & 0xFFFFu);       /* 0x04BE62 move.w d3,d0 */

    switch ((uint16_t)d2) {                         /* 0x04BE64 jmp ([$4be6a,pc,d2.w*4]) */
    case 0:                                         /* 0x04BEB6 (no fixup) */
        break;
    case 1:                                         /* 0x04BE8A neg.w d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)(0u - (uint16_t)d0);
        break;
    case 2:                                         /* 0x04BE8E neg.w d0 ; addi.w #$2000 */
        w = (uint16_t)(0u - (uint16_t)d0);
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)(w + 0x2000u);
        break;
    case 3:                                         /* 0x04BE96 addi.w #$2000 */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 + 0x2000u);
        break;
    case 4:                                         /* 0x04BE9C neg.w d0 ; addi.w #$1000 */
        w = (uint16_t)(0u - (uint16_t)d0);
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)(w + 0x1000u);
        break;
    case 5:                                         /* 0x04BEA4 subi.w #$1000 */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 - 0x1000u);
        break;
    case 6:                                         /* 0x04BEAA addi.w #$1000 */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((uint16_t)d0 + 0x1000u);
        break;
    case 7:                                         /* 0x04BEB0 neg.w d0 ; subi.w #$1000 */
        w = (uint16_t)(0u - (uint16_t)d0);
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)(w - 0x1000u);
        break;
    default:
        return -1;
    }
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)((uint16_t)d0 & 0x3FFFu); /* 0x04BEB6 andi.w #$3fff,d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] += 4u;                                  /* 0x04BEBA rts */
    return 0;
}
