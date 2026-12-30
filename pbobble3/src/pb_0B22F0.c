/* ROM 0x0B22F0: compact active particle slots from A3 using count at 0x41F7B2 and update 0x41F7B2 / 0x41F768. */
#include "pb_auto.h"

int Pb_0B22F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    r->a[7] = sp - 12u;                             /* 0x0B22F0 movem.l d0/a1-a2, -(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, a1);
    wr32(m, r->a[7] + 8u, a2);

    a1 = a3;                                        /* 0x0B22F4 movea.l a3, a1 */
    a2 = a3;                                        /* 0x0B22F6 movea.l a3, a2 */
    d0 = set_word(d0, rd16(m, 0x0041F7B2u));        /* 0x0B22F8 move.w $41f7b2.l, d0 */
    if ((uint16_t)d0 != 0u) {                       /* 0x0B22FE beq.b $b2350 */
        d0 = set_word(d0, (uint16_t)(d0 << 4));     /* 0x0B2300 lsl.w #$4, d0 */
        a2 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x0B2302 adda.w d0, a2 */
        d0 = set_word(d0, 0u);                      /* 0x0B2304 clr.w d0 */

        do {
            if ((rd8(m, a1) & 0x80u) == 0u) {       /* 0x0B2306..0x0B230A btst.b #$7, (a1) ; bne.b $b2342 */
                int found = 0;
                for (;;) {
                    if ((rd8(m, a2) & 0x80u) != 0u) { /* 0x0B230C..0x0B2310 btst.b #$7, (a2) ; beq.b $b2336 */
                        wr32(m, a1 + 0u, rd32(m, a2 + 0u));   /* 0x0B2312 */
                        wr32(m, a1 + 4u, rd32(m, a2 + 4u));   /* 0x0B2314 */
                        wr32(m, a1 + 8u, rd32(m, a2 + 8u));   /* 0x0B231A */
                        wr32(m, a1 + 12u, rd32(m, a2 + 12u)); /* 0x0B2320 */
                        wr32(m, a2 + 0u, 0u);       /* 0x0B2326 */
                        wr32(m, a2 + 4u, 0u);       /* 0x0B2328 */
                        wr32(m, a2 + 8u, 0u);       /* 0x0B232C */
                        wr32(m, a2 + 12u, 0u);      /* 0x0B2330 */
                        found = 1;                  /* 0x0B2334 bra.b $b2342 */
                        break;
                    }
                    a2 -= 0x10u;                    /* 0x0B2336 suba.l #$10, a2 */
                    if (a1 >= a2) {                 /* 0x0B233C..0x0B233E cmpa.l a2, a1 ; bcs.b $b230c */
                        break;                      /* 0x0B2340 bra.b $b2350 */
                    }
                }
                if (!found) {
                    break;
                }
            }
            d0 = set_word(d0, (uint16_t)(d0 + 1u)); /* 0x0B2342 addi.w #$1, d0 */
            a1 += 0x10u;                            /* 0x0B2346 adda.l #$10, a1 */
        } while (a1 < a2);                          /* 0x0B234C..0x0B234E cmpa.l a2, a1 ; bcs.b $b2306 */
    }

    wr16(m, 0x0041F7B2u, (uint16_t)d0);             /* 0x0B2350 move.w d0, $41f7b2.l */
    wr32(m, 0x0041F768u, a1);                       /* 0x0B2356 move.l a1, $41f768.l */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B235C movem.l (a7)+, d0/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                              /* 0x0B2360 rts */
    return 0;
}
