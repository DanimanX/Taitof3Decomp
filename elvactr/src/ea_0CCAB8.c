/* ROM 0x0CCAB8: queue one ROM-defined sprite-command record list at a screen
 * origin. The caller pushes x, y and a record-table index as three words
 * (SP+4/SP+6/SP+8); the routine walks the record list selected by the index
 * through the long table at 0x0CCB1C and, while the sprite queue at
 * A5+0x1CFE has room, pushes each 0x10-byte record onto the command queue
 * that ends at A5+0x1D1C (growing down), patching in x+dx, y+dy and slot 0x38.
 *
 *   0CCAB8  movem.l {D0-D4,A0,A4},-(SP)
 *   0CCABC  D3.w = x ; if x <= -0x10 -> restore
 *   0CCAC6  D4.w = y ; if y >= 0xE8 -> restore
 *   0CCAD0  A4 = 0x0CCB1C ; D0.w = index ; A4 = long [A4 + D0.w*4]
 *   0CCADE  D0.w = x + (A4)+ ; D1.w = y + (A4)+
 *   0CCAE6  if word A5+0x1CFE == 0 -> no room, skip the push
 *   0CCAEC  A0 = long A5+0x1D1C ; push 6(a4), 4(a4), 0x38, d1, d0, 0(a4),
 *           2(a4) as words and d2 as a long, all -(A0) ; A5+0x1CFE -= 1 ;
 *           A5+0x1D1C = A0
 *   0CCB10  A4 += 8
 *   0CCB12  D2 = long (A4)+ ; loop while D2 != 0
 *   0CCB16  movem.l (SP)+,{D0-D4,A0,A4} ; rts */
#include "ea_auto.h"

int Ea_0CCAB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a4, a0;
    uint32_t d0, d1, d2;
    uint16_t x, y, idx;

    r->a[7] = sp - 28u;                                 /* 0x0CCAB8 movem.l, 7 longs */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[4]);

    x = rd16(m, sp + 4u);                               /* 0x0CCABC move.w $20(a7),d3 */
    r->d[3] = set_word(r->d[3], x);
    if ((int16_t)x <= (int16_t)0xFFF0)                  /* 0x0CCAC0 cmpi.w #$fff0 ; ble */
        goto restore;
    y = rd16(m, sp + 6u);                               /* 0x0CCAC6 move.w $22(a7),d4 */
    r->d[4] = set_word(r->d[4], y);
    if ((int16_t)y >= (int16_t)0x00E8)                  /* 0x0CCACA cmpi.w #$e8 ; bge */
        goto restore;

    idx = rd16(m, sp + 8u);                             /* 0x0CCAD4 move.w $24(a7),d0 */
    r->d[0] = set_word(r->d[0], idx);
    a4 = rd32(m, 0x000CCB1Cu + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x0CCAD8 */
    r->a[4] = a4;

    for (;;) {                                          /* 0x0CCB12 */
        d2 = rd32(m, a4);                               /* move.l (A4)+,d2 */
        r->d[2] = d2;
        a4 += 4u;
        if (d2 == 0u)                                   /* 0x0CCB14 bne */
            break;
        d0 = set_word(r->d[0], (uint16_t)(x + rd16(m, a4)));  /* 0x0CCADE */
        a4 += 2u;
        d1 = set_word(r->d[1], (uint16_t)(y + rd16(m, a4)));  /* 0x0CCAE0 */
        a4 += 2u;
        r->d[0] = d0;
        r->d[1] = d1;
        if (rd16(m, a5 + 0x1CFEu) == 0u)                /* 0x0CCAE6 tst.w ; beq */
            goto next;
        a0 = rd32(m, a5 + 0x1D1Cu);                     /* 0x0CCAEC */
        a0 -= 2u; wr16(m, a0, rd16(m, a4 + 0x06u));     /* 0x0CCAF0 */
        a0 -= 2u; wr16(m, a0, rd16(m, a4 + 0x04u));     /* 0x0CCAF4 */
        a0 -= 2u; wr16(m, a0, 0x0038u);                 /* 0x0CCAF8 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);            /* 0x0CCAFC move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);            /* 0x0CCAFE move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, rd16(m, a4 + 0x00u));     /* 0x0CCB00 */
        a0 -= 2u; wr16(m, a0, rd16(m, a4 + 0x02u));     /* 0x0CCB02 */
        a0 -= 4u; wr32(m, a0, d2);                      /* 0x0CCB06 move.l d2,-(a0) */
        wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u)); /* 0x0CCB08 */
        wr32(m, a5 + 0x1D1Cu, a0);                      /* 0x0CCB0C */
        r->a[0] = a0;
next:
        a4 += 8u;                                       /* 0x0CCB10 */
    }
    r->a[4] = a4;

restore:                                                /* 0x0CCB16 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[4] = rd32(m, r->a[7] + 24u);
    r->a[7] = sp + 4u;                                  /* 0x0CCB1A rts */
    return 0;
}
