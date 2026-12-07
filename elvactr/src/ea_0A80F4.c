/* ROM 0x0A80F4: switch a falling object (A4) into one of two states. It clears
 * +0x52, clears bit 13 of the flag word at +0x5E, then asks 0x0045B2 for the
 * "landed?" code:
 *
 *   0A80F4  clr.w $52(a4) ; bfclr $5e(a4){13:1}
 *   0A80FE  jsr $45b2.w
 *   0A8102  cmpi.w #1,d0 ; bne 0A811E
 *   0A8108  long 0xA8F62 -> +0x1C ; A0 = A4+0x34 ; +0x20 = A0 ; +0x44 = 0
 *   0A811E  bfclr $5e(a4){5:1} ; long 0xA8D9C -> +0x1C ; A0 = A4+0x34 ;
 *           +0x20 = A0 ; +0x44 = 0
 *
 * 0x0045B2 maps (A4+0x46, A4+0x4A+1) through 0x0BD546 to -1, 0, 1 or 2: -1
 * when the map bit test in 0x0BD516 hits, 0 when the object list at
 * 0x41B81C is empty/negative, 1 or 2 when the point lies inside a box of that
 * list. 0x0BD546's CMP2 tests are 68020 bounds checks. */
#include "ea_auto.h"

/* ROM 0x0045B2: ask 0x0BD546 about (x, y+1). -1 when its map bit hit,
 * 0/1/2 from the box scan otherwise. */
static void ea_0045B2(const f3mem_t *m, f3regs_t *r)
{
    /* The verified 0x0045B2 (map bit, both cmp2 bounds, sign-extending movem.w, A0 on the record). */
    (void)Ea_0045B2(m, r);
}

int Ea_0A80F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint8_t b;

    wr16(m, a4 + 0x52u, 0u);                           /* 0x0A80F4 clr.w $52(a4) */
    b = (uint8_t)(rd8(m, a4 + 0x5Fu) & 0xFBu);         /* 0x0A80F8 bfclr {13:1} */
    wr8(m, a4 + 0x5Fu, b);

    push_long(m, r, 0x000A8102u);                      /* 0x0A80FE jsr $45b2.w */
    ea_0045B2(m, r);

    if ((uint16_t)r->d[0] != 1u) {                     /* 0x0A8102 cmpi.w #1,d0 ; bne */
        b = (uint8_t)(rd8(m, a4 + 0x5Eu) & 0xFBu);     /* 0x0A811E bfclr {5:1} */
        wr8(m, a4 + 0x5Eu, b);
        wr32(m, a4 + 0x1Cu, 0x000A8D9Cu);              /* 0x0A8124 */
        r->a[0] = a4 + 0x34u;                          /* 0x0A812C lea $34(a4),a0 */
        wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x0A8130 */
        wr16(m, a4 + 0x44u, 0u);                       /* 0x0A8134 clr.w $44(a4) */
        r->a[7] = sp + 4u;                             /* 0x0A8138 rts */
        return 0;
    }

    wr32(m, a4 + 0x1Cu, 0x000A8F62u);                  /* 0x0A8108 */
    r->a[0] = a4 + 0x34u;                              /* 0x0A8110 lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x0A8114 */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x0A8118 clr.w $44(a4) */
    r->a[7] = sp + 4u;                                 /* 0x0A811C rts */
    return 0;
}
