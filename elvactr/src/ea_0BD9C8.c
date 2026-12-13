/* ROM 0x0BD9C8: locate the map cell under (D0, D1) and pick the range record
 * whose key covers it - the point is mapped onto the A5+0x990 strip grid, the
 * strip's key table is walked to the key just below D1, and the object list at
 * 0x41B81C (count 0x41B818, negative = empty) is scanned keeping the record
 * with the best key. Returns the key in D0 and the record box in A0 (0x7FFF
 * and 0x0BD5AE when the coordinates fall outside the grid). */
#include "ea_auto.h"

int Ea_0BD9C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2, d3, d4;
    uint32_t a0 = r->a[0], a1 = r->a[1], a2;

    r->a[7] = sp - 20u;                            /* 0x0BD9C8 movem.l d2-d4/a1-a2 */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);
    d2 = r->d[2];
    d3 = r->d[3];
    d4 = r->d[4];

    d3 = set_word(d3, 0u);                         /* 0x0BD9CC moveq #$0,d3 */
    d2 = set_word(d2, (uint16_t)d0);               /* 0x0BD9CE move.w d0,d2 */
    d4 = set_word(d4, (uint16_t)d1);               /* 0x0BD9D0 move.w d1,d4 */
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 - rd16(m, a5 + 0x0998u)));
    d4 = set_word(d4, (uint16_t)((int16_t)(uint16_t)d4 >> 2)); /* 0x0BD9D6 asr.w #2 */
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Cu))     /* 0x0BD9D8 bcc.b $bd9bc */
        goto out_grid;
    d4 = set_word(d4, (uint16_t)d0);               /* 0x0BD9DE move.w d0,d4 */
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 - rd16(m, a5 + 0x099Au)));
    d4 = set_word(d4, (uint16_t)((int16_t)(uint16_t)d4 >> 1)); /* 0x0BD9E4 asr.w #1 */
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Eu))     /* 0x0BD9E6 bcc.b $bd9bc */
        goto out_grid;
    a0 = rd32(m, a5 + 0x0990u);                    /* 0x0BD9EC movea.l $990(a5),a0 */
    goto join;

out_grid:
    d0 = set_word(d0, 0x7FFFu);                    /* 0x0BD9BC move.w #$7fff,d0 */
    a0 = 0x000BD5AEu;                              /* 0x0BD9C0 movea.l #$bd5ae,a0 */
    goto scan;                                     /* 0x0BD9C6 bra.b $bda30: the strip lookup is skipped */

join:
    /* 0x0BDA1A: the strip table gives the offset to the key table. The brief
     * extension word at 0x0BDA22 is 0x42FE: D4.w, scale 2, disp -2. */
    d4 = set_word(d4, rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2)));
    d4 = set_word(d4, (uint16_t)(0u - (uint16_t)d4));          /* 0x0BDA1E neg.w d4 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(
            m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2) - 2u); /* 0x0BDA20 */
    a0 -= 4u;                                                   /* 0x0BDA24 */
    do {                                                        /* 0x0BDA26 */
        a0 += 4u;
    } while ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0));      /* 0x0BDA28 bgt */
    d0 = set_word(d0, rd16(m, a0));                             /* 0x0BDA2C */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);              /* 0x0BDA2E */

    /* 0x0BDA30: scan the object list (D3 = 0 here, so the 0xBDA8E half of the
     * shared body is dead for this entry). */
scan:
    a2 = 0x0041B81Cu;
    d3 = set_word(d3, rd16(m, 0x0041B818u));                    /* 0x0BDA3A */
    if ((int16_t)(uint16_t)d3 >= 0) {                           /* 0x0BDA40 bmi */
        for (;;) {
            a1 = rd32(m, a2);                                   /* 0x0BDA44 */
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0u &&                    /* 0x0BDA46 */
                (int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a1 + 0x2Cu) &&
                (int16_t)(uint16_t)d2 <= (int16_t)rd16(m, a1 + 0x2Eu) &&
                (int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1 + 0x24u) &&
                (int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x24u)) {
                d0 = set_word(d0, rd16(m, a1 + 0x24u));         /* 0x0BDA60 */
                a0 = a1 + 0x2Cu;                                /* 0x0BDA64 */
            }
            if ((int16_t)(uint16_t)d2 >= (int16_t)rd16(m, a1 + 0x3Cu) && /* 0x0BDA68 */
                (int16_t)(uint16_t)d2 <= (int16_t)rd16(m, a1 + 0x3Eu) &&
                (int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1 + 0x34u) &&
                (int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x34u)) {
                d0 = set_word(d0, rd16(m, a1 + 0x34u));         /* 0x0BDA7C */
                a0 = a1 + 0x3Cu;                                /* 0x0BDA80 */
            }
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u));   /* 0x0BDA84 dbra */
            if ((uint16_t)d3 == 0xFFFFu)
                break;
        }
    }

    r->d[0] = d0;                                  /* 0x0BDA88 movem.l (a7)+ */
    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                             /* 0x0BDA8C rts */
    return 0;
}
