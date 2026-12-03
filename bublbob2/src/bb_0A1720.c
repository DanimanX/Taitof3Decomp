/* ROM 0x0A1720: allocate a sprite slot at A5-0x6BB8, place it beside
 * object A3 (x-0xE, y+1, tile 0xE51, palette A5+0x23E5), clear D7 and
 * schedule continuation 0x0A1794 on task A6; deactivate A3/A6 if full. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8.
 * d0-d2/a0 are saved and restored. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

int Bb_0A1720(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a3 = r->a[3], a6 = r->a[6], a2;

    push_long(m, r, a5 - 0x6BB8u);             /* 0x0A1720 pea */
    push_word(m, r, 0x20u);                    /* 0x0A1728 */
    push_word(m, r, 0x27u);                    /* 0x0A172C */
    push_long(m, r, 0u);                       /* 0x0A1730 */
    push_long(m, r, 0x0A173Cu);                /* 0x0A1736 jsr 0x174B2 */
    h_0174B2(m, r);
    a2 = rd32(m, r->a[7]);                     /* 0x0A173C */
    r->a[2] = a2;
    r->a[7] += 0xCu;                           /* 0x0A173E */
    if (a2 == 0u) {                            /* 0x0A1742 */
        wr8(m, a3, (uint8_t)(rd8(m, a3) & 0x7Fu)); /* 0x0A17D2 */
        wr8(m, a6, (uint8_t)(rd8(m, a6) & 0x7Fu)); /* 0x0A17D6 */
        r->a[7] += 4u;                         /* 0x0A17DA rts */
        return 0;
    }
    wr8(m, a2, 0x84u);                         /* 0x0A174C */
    wr16(m, a2 + 0x10u, 0u);                   /* 0x0A1750 */
    wr16(m, a2 + 6u, (uint16_t)(rd16(m, a3 + 6u) - 0x0Eu)); /* 0x0A1756-0x0A175C */
    wr16(m, a2 + 0xAu, (uint16_t)(rd16(m, a3 + 0xAu) + 1u)); /* 0x0A1762-0x0A1768 */
    wr16(m, a2 + 4u, 0x0E51u);                 /* 0x0A176C */
    wr8(m, a2 + 0xEu, rd8(m, a5 + 0x23E5u));   /* 0x0A1772 */
    wr16(m, a2 + 0x12u, 0u);                   /* 0x0A177C */
    r->d[7] = 0u;                              /* 0x0A1782 */
    wr16(m, a6 + 8u, 0u);                      /* 0x0A1784 */
    wr32(m, a6 + 4u, 0x000A1794u);             /* 0x0A178A */
    r->a[7] += 4u;                             /* 0x0A1792 rts */
    return 0;
}
