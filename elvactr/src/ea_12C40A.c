/* ROM 0x12C40A: walk the string at A1 and queue one 16-byte display entry per
 * character for the handler's draw list: each character byte indexes the
 * 16-byte record table at A0, its +4 word becomes an x offset (scaled by the
 * A6+0x12 attribute complement) and its +8 word feeds the running +0x0C/A6
 * accumulator. Entries go through the A5+0x1CF0 counters and the A5+0x1D00
 * write pointers indexed by (A6+0x16) & 7. */
#include "ea_auto.h"

int Ea_12C40A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint32_t d0, d1, d2, d4, d6;
    uint32_t slot;
    uint8_t c;

    d0 = 0u;                                             /* 0x12C40A clr.l d0 */
    d1 = 0u;                                             /* 0x12C40C clr.l d1 */
    d0 = set_word(d0, rd16(m, a6 + 0x000Cu));            /* 0x12C40E */
    d1 = set_word(d1, rd16(m, a6 + 0x000Eu));            /* 0x12C412 */
    d2 = set_word(r->d[2], rd16(m, a6 + 0x0012u));       /* 0x12C416 */
    d2 = set_word(d2, (uint16_t)~(uint16_t)d2);          /* 0x12C41A not.w */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 & 0x00FFu)); /* 0x12C41C */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u));    /* 0x12C420 */
    d4 = r->d[4];
    d6 = r->d[6];

    for (;;) {
        /* 0x12C422 move.b (a1)+, d4 ; 0x12C424 beq.w $12c48a */
        c = rd8(m, a1);
        a1 += 1u;
        d4 = (d4 & 0xFFFFFF00u) | (uint32_t)c;
        if (c == 0u)
            break;
        d4 = set_word(d4, (uint16_t)(int16_t)(int8_t)c); /* 0x12C428 ext.w */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 - 0x0020u)); /* 0x12C42A */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 << 4));      /* 0x12C42E */
        a2 = a0 + (uint32_t)(int32_t)(int16_t)d4;        /* 0x12C430 */

        d4 = set_word(d4, rd16(m, a2 + 0x0004u));        /* 0x12C434 */
        d4 = (uint32_t)((int32_t)(int16_t)d2        /* 0x12C438 muls.w d2,d4 */
                        * (int32_t)(int16_t)(uint16_t)d4);
        d4 = (uint32_t)((int32_t)d4 >> 8);               /* 0x12C43A asr.l #8 */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 + (uint16_t)d0)); /* 0x12C43C */

        d6 = set_word(d6, rd16(m, a6 + 0x0016u));        /* 0x12C43E */
        d6 = set_word(d6, (uint16_t)((uint16_t)d6 & 7u)); /* 0x12C442 */
        a3 = a5 + 0x1CF0u;                               /* 0x12C446 */
        a3 += (uint32_t)(int32_t)(int16_t)(uint16_t)d6 * 2u; /* 0x12C44A */
        if (rd16(m, a3) != 0u) {                         /* 0x12C44E beq */
            wr16(m, a3, (uint16_t)(rd16(m, a3) - 1u));   /* 0x12C452 */
            a3 = a5 + 0x1D00u;                           /* 0x12C454 */
            a3 += (uint32_t)(int32_t)(int16_t)(uint16_t)d6 * 4u; /* 0x12C458 */
            slot = a3;                                   /* 0x12C45C move.l a3,d6 */
            a3 = rd32(m, a3);                            /* 0x12C45E */
            a3 -= 2u; wr16(m, a3, 0u);                   /* 0x12C460 clr.w */
            a3 -= 2u; wr16(m, a3, 0u);                   /* 0x12C462 clr.w */
            a3 -= 2u; wr16(m, a3, rd16(m, a6 + 0x0010u)); /* 0x12C464 */
            a3 -= 2u; wr16(m, a3, (uint16_t)d1);         /* 0x12C468 */
            a3 -= 2u; wr16(m, a3, (uint16_t)d4);         /* 0x12C46A */
            a3 -= 2u; wr16(m, a3, rd16(m, a6 + 0x0012u)); /* 0x12C46C */
            a3 -= 2u; wr16(m, a3, rd16(m, a6 + 0x0014u)); /* 0x12C470 */
            a3 -= 4u; wr32(m, a3, rd32(m, a2));          /* 0x12C474 */
            wr32(m, slot, a3);                           /* 0x12C476 move.l a3,(d16,a0) */
        }
        d4 = set_word(d4, rd16(m, a2 + 0x0008u));        /* 0x12C47A */
        d4 = (uint32_t)((int32_t)(int16_t)d2        /* 0x12C47E muls.w d2,d4 */
                        * (int32_t)(int16_t)(uint16_t)d4);
        d4 = d4 << 8;                                    /* 0x12C480 asl.l #8 */
        d0 = (d0 << 16) | (d0 >> 16);                    /* 0x12C482 swap d0 */
        d0 += d4;                                        /* 0x12C484 add.l d4,d0 */
        d0 = (d0 << 16) | (d0 >> 16);                    /* 0x12C486 swap d0 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[4] = d4;
    r->d[6] = d6;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] = sp + 4u;
    return 0;
}
