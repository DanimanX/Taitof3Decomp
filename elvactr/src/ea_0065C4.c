/* ROM 0x0065C4: reload one 0x60-byte block into 0x400210 -- five 12-byte
 * records copied from 0x1744C8, then 17 words of 0xFFFF at 0x40024C -- and
 * close it with the checksum fixer 0x0060F8 (which stores the negated word
 * sum in the last word so the whole 96-byte block sums to zero).
 *
 *   0065C4  move.l a2,-(a7) ; a2 = 0x4001F0
 *   0065CE  5 records: a0 = 0x400210 + n*12, a1 = 0x1744C8 + n*12,
 *           three long copies each
 *   0065F4  17 stores of 0xFFFF at 0x4001F0+0x5C+2n
 *   006602  push 0x60, push 0x400210, jsr 0x60F8, drop 8
 *   006610  a2 = (a7)+ ; rts */
#include "ea_auto.h"

/* ROM 0x0060F8: checksum fixer. Arguments on the stack: 4(SP) = block,
 * 8(SP) = byte count. Sums the first count/2-1 words of the block, then
 * stores the negated total in the last word. Clobbers D0, D1, A0, A1;
 * D2/D3 are saved. */
static void sum_fix(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                     /* -> return address */
    uint32_t d2 = 0u, d3 = 0u, d0, d1, a0, a1;

    /* 0x0060F8 move.l d3,-(a7) ; 0x0060FA move.l d2,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7], r->d[2]);

    a1 = rd32(m, sp + 4u);                     /* 0x0060FC movea.l $c(a7),a1 */

    /* 0x006104 bra $610c ; 0x006106..0x00611A sum loop */
    for (;;) {
        d0 = rd32(m, sp + 8u);                 /* 0x00610C move.l $10(a7),d0 */
        if ((int32_t)d0 < 0)                   /* 0x006110 bpl $6114 */
            d0 += 1u;                          /* 0x006112 addq.l #1,d0 */
        d0 = (uint32_t)((int32_t)d0 >> 1);     /* 0x006114 asr.l #1,d0 */
        d0 -= 1u;                              /* 0x006116 subq.l #1,d0 */
        if ((int32_t)d2 >= (int32_t)d0)        /* 0x006118 blt $6106 */
            break;
        d3 = (uint16_t)(d3 + rd16(m, a1 + d2 * 2u)); /* 0x006106 add.w */
        d2 += 1u;                              /* 0x00610A addq.l #1,d2 */
    }

    /* 0x00611C..0x00612E: the word count into A0, plus the last word, then
     * the negated sum stored in its place */
    a0 = (uint32_t)(int32_t)(int16_t)d3;       /* 0x00611C movea.w d3,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a1 + d2 * 2u); /* 0x00611E */
    d1 = a0;                                   /* 0x006122 move.l a0,d1 */
    d0 = 0u;                                   /* 0x006124 moveq #0,d0 */
    d0 = (uint16_t)d1;                         /* 0x006126 move.w d1,d0 */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d3; /* 0x006128/0x00612A */
    d1 = (uint32_t)(-(int32_t)d1);             /* 0x00612C neg.l d1 */
    wr16(m, a1 + d2 * 2u, (uint16_t)d1);       /* 0x00612E */

    /* 0x006132 move.l (a7)+,d2 ; 0x006134 move.l (a7)+,d3 */
    r->d[2] = rd32(m, r->a[7]);
    r->d[3] = rd32(m, r->a[7] + 4u);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                         /* 0x006136 rts */
}

int Ea_0065C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a2 = r->a[2];
    uint32_t d0, d1, a0, a1;

    push_long(m, r, a2);                       /* 0x0065C4 move.l a2,-(a7) */
    a2 = 0x004001F0u;                          /* 0x0065C6 movea.l #$4001f0,a2 */

    /* 0x0065CC..0x0065EE: five 12-byte records */
    d1 = 0u;
    do {
        d0 = d1;                               /* 0x0065CE move.l d1,d0 */
        d0 += d0;                              /* 0x0065D0 add.l d0,d0 */
        d0 += d1;                              /* 0x0065D2 add.l d1,d0 */
        d0 <<= 2;                              /* 0x0065D4 lsl.l #2,d0 */
        a0 = a2 + 0x20u + d0;                  /* 0x0065D6 lea $20(a2,d0.l) */
        d0 += 0x001744C8u;                     /* 0x0065DA addi.l #$1744c8,d0 */
        a1 = d0;                               /* 0x0065E0 movea.l d0,a1 */
        wr32(m, a0, rd32(m, a1));               /* 0x0065E2..0x0065E6 */
        wr32(m, a0 + 4u, rd32(m, a1 + 4u));
        wr32(m, a0 + 8u, rd32(m, a1 + 8u));
        a0 += 12u;
        a1 += 12u;
        d1 += 1u;                              /* 0x0065E8 addq.l #1,d1 */
        d0 = d1 - 5u;                          /* 0x0065EA/0x0065EC */
    } while ((int32_t)d0 < 0);                 /* 0x0065EE blt $65ce */

    /* 0x0065F0..0x006600: 17 words of 0xFFFF at a2+0x5C */
    d1 = 0u;                                   /* 0x0065F0 moveq #0,d1 */
    for (;;) {
        d0 = 0x11u;                            /* 0x0065FC moveq #$11,d0 */
        if (d1 >= d0)                          /* 0x0065FE bcs $65f4 (unsigned) */
            break;
        wr16(m, a2 + 0x5Cu + d1 * 2u, 0xFFFFu); /* 0x0065F4 */
        d1 += 1u;                              /* 0x0065FA addq.l #1,d1 */
    }

    /* 0x006602..0x00660A: sum_fix(0x400210, 0x60) */
    push_long(m, r, 0x00000060u);
    push_long(m, r, a2 + 0x20u);
    push_long(m, r, 0x0000660Eu);
    sum_fix(m, r);

    r->a[7] = sp - 4u;                         /* 0x00660E addq.l #8,a7 (stack) */
    r->a[2] = rd32(m, r->a[7]);                /* 0x006610 movea.l (a7)+,a2 */
    r->a[7] = sp + 4u;                         /* 0x006612 rts */
    return 0;
}
