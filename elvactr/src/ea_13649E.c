/* ROM 0x13649E: append the sprite records of set (A5-0x6104 & 7) to display
 * queue 2 (free-slot count at A5+0x1CFA, write pointer at A5+0x1D14).  The set
 * is a long pointer table at 0x136506; a set is a run of coordinate word
 * pairs in ROM that ends at the first word with bit 15 set.  Per pair it
 * pushes an 18-byte node
 *     { long 0x0003A312, 0, 0, x, y, size, 0, 0 }
 * below the queue pointer and decrements the free-slot count; when the queue
 * is full the pair is skipped but the record is still walked.
 *
 *   13649E  ori.b #$0,d0 ; 1364A2 ori.b #$0,d0   (two no-op padding words)
 *   1364A6  move.w -$6104(a5),d0 ; andi.w #7,d0
 *   1364AE  tst.l $136506(PC,D0.w*4) ; beq 136504 (rts)
 *   1364BA  movea.l $136506(PC,D0.w*4),a0 ; move.l #$3a312,d1
 *   1364C8  tst.l (a0) ; bmi 136504 (rts)
 *   1364CE  d2 = (a0)+ ; d3 = (a0)+ ; d2 += $36e0(a5) ; d3 += $36e4(a5)
 *   1364DA  tst.w $1cfa(a5) ; beq 136502 (skip the push)
 *   1364E0  a1 = $1d14(a5) ; push size,$d3,$d2,0,0 and long $d1
 *   1364FA  subq.w #1,$1cfa(a5) ; 1364FE $1d14(a5) = a1
 *   136502  bra 1364C8 ; 136504 rts
 *
 * Word-size ops keep the upper half of a data register (the capture shows
 * move.w/andi.w/add.w preserving D0[31:16]), hence set_word everywhere. */
#include "ea_auto.h"

int Ea_13649E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0, a1 = r->a[1], rec;

    /* 0x13649E / 0x1364A2: ori.b #$0,d0 twice — flag-setting no-ops. */
    d0 = set_word(d0, rd16(m, a5 - 0x6104u));           /* 0x1364A6 */
    d0 = set_word(d0, (uint16_t)(d0 & 7u));             /* 0x1364AA */
    rec = rd32(m, 0x136506u + (uint16_t)(d0 & 7u) * 4u); /* 0x1364AE tst.l */
    if (rec == 0u) {                                    /* 0x1364B6 beq */
        r->d[0] = d0;
        r->a[7] += 4u;
        return 0;
    }
    a0 = rec;                                           /* 0x1364BA */
    d1 = 0x0003A312u;                                   /* 0x1364C2 */
    for (;;) {
        if (rd32(m, a0) & 0x80000000u)                  /* 0x1364C8 tst.l */
            break;                                      /* 0x1364CA bmi.w */
        d2 = set_word(d2, rd16(m, a0)); a0 += 2u;       /* 0x1364CE */
        d3 = set_word(d3, rd16(m, a0)); a0 += 2u;       /* 0x1364D0 */
        d2 = set_word(d2, (uint16_t)(d2 + rd16(m, a5 + 0x36E0u))); /* 0x1364D2 */
        d3 = set_word(d3, (uint16_t)(d3 + rd16(m, a5 + 0x36E4u))); /* 0x1364D6 */
        if (rd16(m, a5 + 0x1CFAu) != 0u) {              /* 0x1364DA tst.w */
            uint16_t size = rd16(m, 0x136526u + (uint16_t)(d0 & 7u) * 2u);
            a1 = rd32(m, a5 + 0x1D14u);                 /* 0x1364E0 */
            a1 -= 2u; wr16(m, a1, 0u);                  /* 0x1364E4 clr.w */
            a1 -= 2u; wr16(m, a1, 0u);                  /* 0x1364E6 clr.w */
            a1 -= 2u; wr16(m, a1, size);                /* 0x1364E8 */
            a1 -= 2u; wr16(m, a1, (uint16_t)d3);        /* 0x1364F0 */
            a1 -= 2u; wr16(m, a1, (uint16_t)d2);        /* 0x1364F2 */
            a1 -= 2u; wr16(m, a1, 0u);                  /* 0x1364F4 clr.w */
            a1 -= 2u; wr16(m, a1, 0u);                  /* 0x1364F6 clr.w */
            a1 -= 4u; wr32(m, a1, d1);                  /* 0x1364F8 */
            wr16(m, a5 + 0x1CFAu,                       /* 0x1364FA subq.w */
                 (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
            wr32(m, a5 + 0x1D14u, a1);                  /* 0x1364FE */
        }
        /* 0x136502 bra.s 0x1364C8 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x136504 rts */
    return 0;
}
