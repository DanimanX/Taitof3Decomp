/* ROM 0x08D24A: select "PUSH START / BUTTON" prompt string pointer in A0 from D0.w/D1.w. */
#include "pb_auto.h"

int Pb_08D24A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint32_t a0;

    if (d0 == 0u) {                                 /* 0x08D24A..0x08D24C tst.w d0 ; beq.b $8d27a */
        r->a[0] = 0x0008D488u;                      /* 0x08D27A movea.l #$8d488, a0 */
        r->a[7] += 4u;                              /* 0x08D280 rts */
        return 0;
    }

    if ((int16_t)d0 < 0) {                          /* 0x08D24E bpl.b $8d262 */
        d0 = d1;                                    /* 0x08D250 move.w d1, d0 */
        r->d[0] = set_word(r->d[0], d0);
        if (rd16(m, 0x001FFFFEu) != 2u) {           /* 0x08D252..0x08D25A cmpi.w #$2, $1ffffe.l ; beq.b $8d262 */
            r->a[0] = 0x0008D464u;                  /* 0x08D25C lea.l $8d464(pc), a0 */
            r->a[7] += 4u;                          /* 0x08D280 rts */
            return 0;
        }
    }

    a0 = 0x00080890u;                               /* 0x08D262 lea.l $80890.l, a0 */
    if (d0 == d1) {                                 /* 0x08D268..0x08D26A cmp.w d1, d0 ; bne.b $8d272 */
        a0 = 0x000808B4u;                           /* 0x08D26C lea.l $808b4.l, a0 */
    }
    d0 = (uint16_t)(d0 - 1u);                       /* 0x08D272 subq.w #$1, d0 */
    r->d[0] = set_word(r->d[0], d0);
    r->a[0] = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x08D274 movea.l (a0, d0.w*4), a0 */
    r->a[7] += 4u;                                  /* 0x08D280 rts */
    return 0;
}
