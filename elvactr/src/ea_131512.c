/* ROM 0x131512: queue the two background/banner display entries for the stage
 * index at A5+0x34EA: a fixed 0x148-tagged entry when the index is >= 0xE, then
 * the per-stage 0x146 entry whose picture pointer comes from the ROM long table
 * at 0x1315FA and whose two words come from the tables at 0x1315B6/0x1315B8.
 * Both go through the A5+0x1CFE count and the A5+0x1D1C write pointer. */
#include "ea_auto.h"

int Ea_131512(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0, d1, d2;
    uint32_t idx;

    d0 = set_word(r->d[0], rd16(m, a5 + 0x34EAu));     /* 0x131512 */
    d1 = r->d[1];
    d2 = r->d[2];
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u;

    if ((uint16_t)d0 >= 0x000Eu) {                     /* 0x131516 cmpi.w #$e */
        if (rd16(m, a5 + 0x1CFEu) != 0u) {             /* 0x13151E beq */
            a1 = rd32(m, a5 + 0x1D1Cu);                /* 0x131524 */
            a1 -= 2u; wr16(m, a1, 0u);                 /* 0x131528 clr.w */
            a1 -= 2u; wr16(m, a1, 0u);                 /* 0x13152A clr.w */
            a1 -= 2u; wr16(m, a1, 0x0148u);            /* 0x13152C */
            a1 -= 2u; wr16(m, a1, 0u);                 /* 0x131530 */
            a1 -= 2u; wr16(m, a1, 0u);                 /* 0x131534 */
            a1 -= 2u; wr16(m, a1, 0u);                 /* 0x131538 clr.w */
            a1 -= 2u; wr16(m, a1, 0u);                 /* 0x13153A clr.w */
            a1 -= 4u; wr32(m, a1, 0x00024826u);        /* 0x13153C */
            wr16(m, a5 + 0x1CFEu,                      /* 0x131542 */
                 (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
            wr32(m, a5 + 0x1D1Cu, a1);                 /* 0x131546 */
        }
    }

    /* 0x13154A tst.l (0x1315FA,d0.w*4): the per-stage picture pointer */
    if (rd32(m, 0x001315FAu + idx) != 0u) {            /* 0x131552 beq */
        a0 = rd32(m, 0x001315FAu + idx);               /* 0x131556 movea.l */
        d1 = set_word(d1, rd16(m, 0x001315B6u + idx)); /* 0x13155E */
        d2 = set_word(d2, rd16(m, 0x001315B8u + idx)); /* 0x131566 */
        if (rd16(m, a5 + 0x1CFEu) != 0u) {             /* 0x131572 beq */
            a1 = rd32(m, a5 + 0x1D1Cu);                /* 0x131574 */
            a1 -= 2u; wr16(m, a1, 0u);                 /* 0x131578 clr.w */
            a1 -= 2u; wr16(m, a1, 0u);                 /* 0x13157A clr.w */
            a1 -= 2u; wr16(m, a1, 0x0146u);            /* 0x13157C */
            a1 -= 2u; wr16(m, a1, (uint16_t)d2);       /* 0x131580 */
            a1 -= 2u; wr16(m, a1, (uint16_t)d1);       /* 0x131582 */
            a1 -= 2u; wr16(m, a1, 0u);                 /* 0x131584 clr.w */
            a1 -= 2u; wr16(m, a1, 0u);                 /* 0x131586 clr.w */
            a1 -= 4u; wr32(m, a1, a0);                 /* 0x131588 */
            wr16(m, a5 + 0x1CFEu,                      /* 0x13158A */
                 (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
            wr32(m, a5 + 0x1D1Cu, a1);                 /* 0x13158E */
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;
    return 0;
}
