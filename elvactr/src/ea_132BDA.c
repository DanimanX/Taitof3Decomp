/* ROM 0x132BDA: latch the five-word step record at A5+0x3612 and store the 16.16 step at A5+0x361E. */
#include "ea_auto.h"

/*   132BDA  link.w a6,#0 ; movem.l d0-d7/a0-a4,-(a7)
 *   132BE2  tst.w A5+0x3612 ; bne.w 132C40
 *   132BEA  D0..D4 = words A6+8, A6+A, A6+C, A6+E, A6+10
 *   132BFE  A5+0x3612 = D0.w ; A5+0x3614 = D0.w
 *   132C06  push D1-D4 ; push D2.w ; push D0.w ; jsr 0x342E ; drop 4
 *   132C1A  A5+0x3616 = D1.w (if that is 0, D1 = 1)
 *   132C24  A5+0x361A = D2.w ; A5+0x3618 = D3.w ; A5+0x3622 = D4.w
 *   132C30  D3 = ((D3.w - D2.w) << 16) ; D1 = ext.l(D1.w) ; divs.l D1,D3
 *   132C3C  A5+0x361E = D3.l (the quotient)
 *   132C40  movem.l (a7)+,d0-d7/a0-a4 ; unlk a6 ; rts
 *
 * Every register survives; only six A5 words change and SP ends at entry SP+4. */

int Ea_132BDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp0 = r->a[7];              /* entry SP: the return address */
    uint32_t a6 = sp0 - 4u;
    uint32_t sp1;
    uint32_t d1, d2, d3, d4;
    int32_t n, dv;

    /* 0x132BDA link.w a6,#0 */
    wr32(m, a6, r->a[6]);
    r->a[7] = a6;
    r->a[6] = a6;

    /* 0x132BDE movem.l d0-d7/a0-a4,-(a7) */
    sp1 = a6 - 52u;
    r->a[7] = sp1;
    wr32(m, sp1 + 0u, r->d[0]);
    wr32(m, sp1 + 4u, r->d[1]);
    wr32(m, sp1 + 8u, r->d[2]);
    wr32(m, sp1 + 12u, r->d[3]);
    wr32(m, sp1 + 16u, r->d[4]);
    wr32(m, sp1 + 20u, r->d[5]);
    wr32(m, sp1 + 24u, r->d[6]);
    wr32(m, sp1 + 28u, r->d[7]);
    wr32(m, sp1 + 32u, r->a[0]);
    wr32(m, sp1 + 36u, r->a[1]);
    wr32(m, sp1 + 40u, r->a[2]);
    wr32(m, sp1 + 44u, r->a[3]);
    wr32(m, sp1 + 48u, r->a[4]);

    /* 0x132BE2 tst.w $3612(a5) ; 0x132BE6 bne.w 0x132C40 */
    if (rd16(m, a5 + 0x3612u) == 0u) {
        /* 0x132BEA..0x132BFA: the five word args sit above the return address */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x08u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a6 + 0x0Au);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, a6 + 0x0Cu);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a6 + 0x0Eu);
        r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a6 + 0x10u);

        wr16(m, a5 + 0x3612u, (uint16_t)r->d[0]);      /* 0x132BFE */
        wr16(m, a5 + 0x3614u, (uint16_t)r->d[0]);      /* 0x132C02 */

        /* 0x132C06 movem.l d1-d4,-(a7) */
        r->a[7] = sp1 - 16u;
        wr32(m, r->a[7] + 0u, r->d[1]);
        wr32(m, r->a[7] + 4u, r->d[2]);
        wr32(m, r->a[7] + 8u, r->d[3]);
        wr32(m, r->a[7] + 12u, r->d[4]);
        /* 0x132C0A move.w d2,-(a7) ; 0x132C0C move.w d0,-(a7) */
        r->a[7] -= 2u;
        wr16(m, r->a[7], (uint16_t)r->d[2]);
        r->a[7] -= 2u;
        wr16(m, r->a[7], (uint16_t)r->d[0]);

        /* 0x132C0E jsr 0x342E: push the return address, the callee pops it */
        push_long(m, r, 0x132C14u);
        Ea_00342E(m, r);

        /* 0x132C14 addq.l #4,a7 ; 0x132C16 movem.l (a7)+,d1-d4 */
        r->a[7] = sp1 - 16u;
        d1 = rd32(m, sp1 - 16u);
        d2 = rd32(m, sp1 - 12u);
        d3 = rd32(m, sp1 - 8u);
        d4 = rd32(m, sp1 - 4u);

        /* 0x132C1A move.w d1,$3616(a5) ; 0x132C1E bne.w 0x132C24 */
        wr16(m, a5 + 0x3616u, (uint16_t)d1);
        if ((uint16_t)d1 == 0u)
            d1 = 1u;                                   /* 0x132C22 moveq #1,d1 */

        wr16(m, a5 + 0x361Au, (uint16_t)d2);           /* 0x132C24 */
        wr16(m, a5 + 0x3618u, (uint16_t)d3);           /* 0x132C28 */
        wr16(m, a5 + 0x3622u, (uint16_t)d4);           /* 0x132C2C */

        /* 0x132C30 sub.w d2,d3 ; 0x132C32 swap d3 ; 0x132C34 clr.w d3 */
        d3 = (uint32_t)(uint16_t)((uint16_t)d3 - (uint16_t)d2) << 16;
        d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;  /* 0x132C36 ext.l d1 */

        /* 0x132C38 divs.l d1,d3: 32/32 signed, quotient in D3 (remainder lost) */
        n = (int32_t)d3;
        dv = (int32_t)d1;
        if (dv != 0 && !(dv == -1 && n == (int32_t)0x80000000u)) {
            d3 = (uint32_t)(n / dv);
        }
        wr32(m, a5 + 0x361Eu, d3);                     /* 0x132C3C */

        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
    }

    /* 0x132C40 movem.l (a7)+,d0-d7/a0-a4 */
    r->d[0] = rd32(m, sp1 + 0u);
    r->d[1] = rd32(m, sp1 + 4u);
    r->d[2] = rd32(m, sp1 + 8u);
    r->d[3] = rd32(m, sp1 + 12u);
    r->d[4] = rd32(m, sp1 + 16u);
    r->d[5] = rd32(m, sp1 + 20u);
    r->d[6] = rd32(m, sp1 + 24u);
    r->d[7] = rd32(m, sp1 + 28u);
    r->a[0] = rd32(m, sp1 + 32u);
    r->a[1] = rd32(m, sp1 + 36u);
    r->a[2] = rd32(m, sp1 + 40u);
    r->a[3] = rd32(m, sp1 + 44u);
    r->a[4] = rd32(m, sp1 + 48u);
    r->a[7] = sp1 + 52u;

    /* 0x132C44 unlk a6 ; 0x132C46 rts */
    r->a[6] = rd32(m, a6);
    r->a[7] = sp0 + 4u;
    return 0;
}
