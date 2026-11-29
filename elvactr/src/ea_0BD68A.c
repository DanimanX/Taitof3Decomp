/* ROM 0x0BD68A: the south/vertical twin of the 0x0BD6E0 ray walker. It maps
 * the three word arguments at SP+4, SP+6, SP+8 through the column scale at
 * A5+0x998/A5+0x99C (offset and count) — the first argument halved through
 * A5+0x99A/A5+0x99E — and then walks the collision/line table at A5+0x984
 * (0x408984) between the two row entries it just looked up, keeping the
 * largest key below the first argument's raw value and the pointer that key
 * points at. Results are written back over the arguments: the word key at
 * SP+4 and the long pointer at SP+6. When the first argument falls out of
 * range it returns the sentinel key 0x8000 and the base table 0x0BD5AE.
 *
 * Only the argument words in the caller's frame leave a trace; the seven
 * saved registers are restored exactly.
 *
 *   0BD68A  movem.l d0-d3/a0-a2
 *   0BD68E  d0 = (SP+4 - A5+0x99A) >> 1 ; bcc fail when >= A5+0x99E
 *   0BD6A0  d2 = clamp2(SP+8 - A5+0x998) ; d1 = clamp2(SP+6 - A5+0x998)
 *   0BD6D8  a1 = *(long*)(A5+0x984)
 *   0BD732  d1 = a1[d1] ; d2 = a1[d2] - d1
 *   0BD73C  d0 = 0x8000 ; d3 = SP+4 (raw) ; a0 = 0x0BD5AE
 *   0BD74A  d1 = 2 * (-d1 - 1)                      index of the first row
 *   0BD750  per row: a2 = a1 + word[a1+d1], step forward while word[a2] <= d3
 *           (signed), keep the best entry below d0 and its target pointer
 *   0BD76E  store the key at SP+4 and the pointer at SP+6 ; restore ; rts */
#include "ea_auto.h"

int Ea_0BD68A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];

    r->a[7] = sp0 - 28u;                                 /* 0x0BD68A movem.l */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, a0);
    wr32(m, r->a[7] + 20u, a1);
    wr32(m, r->a[7] + 24u, a2);

    /* 0x0BD68E: the raw argument halved through the A5+0x99A/0x99E window */
    d0 = set_word(d0, rd16(m, sp0 + 4u));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x99Au)));
    d0 = set_word(d0, (uint16_t)((uint16_t)((int16_t)(uint16_t)d0 >> 1)));
    if ((uint16_t)d0 >= rd16(m, a5 + 0x99Eu))            /* 0x0BD698 bcc */
        goto fail;

    /* 0x0BD6A0: third argument -> D2, quartered and clamped to the count */
    d2 = set_word(d2, rd16(m, sp0 + 8u));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - rd16(m, a5 + 0x998u)));
    if ((int16_t)(uint16_t)d2 < 0) {                     /* 0x0BD6A8 bpl */
        d2 = set_word(d2, 0u);                           /* 0x0BD6AA */
    } else {
        d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 2)); /* 0x0BD6AE */
        if ((uint16_t)d2 >= rd16(m, a5 + 0x99Cu))        /* 0x0BD6B0 bcs */
            d2 = set_word(d2, (uint16_t)(rd16(m, a5 + 0x99Cu) - 1u)); /* 0x0BD6B6 */
    }

    /* 0x0BD6BC: second argument -> D1, the same clamp */
    d1 = set_word(d1, rd16(m, sp0 + 6u));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x998u)));
    if ((int16_t)(uint16_t)d1 < 0) {                     /* 0x0BD6C4 bpl */
        d1 = set_word(d1, 0u);                           /* 0x0BD6C6 */
    } else {
        d1 = set_word(d1, (uint16_t)((int16_t)(uint16_t)d1 >> 2)); /* 0x0BD6CA */
        if ((uint16_t)d1 >= rd16(m, a5 + 0x99Cu))        /* 0x0BD6CC bcs */
            d1 = set_word(d1, (uint16_t)(rd16(m, a5 + 0x99Cu) - 1u)); /* 0x0BD6D2 */
    }

    a1 = rd32(m, a5 + 0x984u);                           /* 0x0BD6D8 */

    /* 0x0BD732: the row pair the two clamped indices select */
    d1 = set_word(d1, rd16(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 2u));
    d2 = set_word(d2, rd16(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 2u));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d1));
    d0 = set_word(d0, 0x8000u);                          /* 0x0BD73C */
    d3 = set_word(d3, rd16(m, sp0 + 4u));                /* 0x0BD740 */
    a0 = 0x0BD5AEu;                                      /* 0x0BD744 */
    d1 = set_word(d1, (uint16_t)(-(int16_t)(uint16_t)d1)); /* 0x0BD74A neg.w */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u));    /* 0x0BD74C */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d1)); /* 0x0BD74E */

    for (;;) {
        a2 = a1 + (uint32_t)(int32_t)(int16_t)
             rd16(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1); /* 0x0BD750/52 */
        a2 -= 4u;                                        /* 0x0BD756 */
        do {
            a2 += 4u;                                    /* 0x0BD758 */
        } while ((int16_t)(uint16_t)d3 < (int16_t)rd16(m, a2));      /* 0x0BD75A blt */
        if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a2)) {          /* 0x0BD75E bge */
            d0 = set_word(d0, rd16(m, a2));              /* 0x0BD762 move.w (a2)+,d0 */
            a2 += 2u;
            a0 = a2;                                     /* 0x0BD764 lea (a2),a0 */
            a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a2); /* 0x0BD766 adda.w (a2) */
        }
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 2u)); /* 0x0BD768 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x0BD76A dbra d2 */
        if ((uint16_t)d2 != 0xFFFFu)
            continue;
        break;
    }

    wr16(m, sp0 + 4u, (uint16_t)d0);                     /* 0x0BD76E */
    wr32(m, sp0 + 6u, a0);                               /* 0x0BD772 */
    goto restore;

fail:
    wr16(m, sp0 + 4u, 0x8000u);                          /* 0x0BD77C */
    wr32(m, sp0 + 6u, 0x0BD5AEu);                        /* 0x0BD782 */

restore:
    d0 = rd32(m, r->a[7] + 0u);                          /* 0x0BD776 movem.l (a7)+ */
    d1 = rd32(m, r->a[7] + 4u);
    d2 = rd32(m, r->a[7] + 8u);
    d3 = rd32(m, r->a[7] + 12u);
    a0 = rd32(m, r->a[7] + 16u);
    a1 = rd32(m, r->a[7] + 20u);
    a2 = rd32(m, r->a[7] + 24u);
    r->a[7] = sp0 + 4u;                                  /* 0x0BD77A rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    return 0;
}
