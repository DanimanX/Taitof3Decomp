/* ROM 0x132392: claim the first free 0x20-byte slot of the 5-entry table at
 * A5-0x4F70 (0x403090) and roll its parameters: flag +0 = 1, then six
 * 0x1338 RNG draws give +2 (bit 0), +4 (2 bits), +6 (0x150..0x18F),
 * +0xA (0x50..0x5F), +0xE = (signed draw << 3) - 0x100000 and
 * +0x12 = (signed draw << 2) - 0x40000.  Returns from the first free slot,
 * otherwise walks all five (D1 = 4 down) and rts. */
#include "ea_auto.h"

int Ea_132392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = a5 - 0x4F70u;                        /* 0x132392 lea -$4f70(a5),a0 */
    uint32_t sp = r->a[7];

    d0 = 0x20u;                                        /* 0x132396 moveq #$20,d0 */
    d1 = (d1 & 0xFFFF0000u) | 0x0004u;                 /* 0x132398 move.w #$4,d1 */

    for (;;) {
        if (rd16(m, a0) == 0u) {                       /* 0x13239C tst.w (a0) / bne */
            wr16(m, a0, 1u);                           /* 0x1323A2 move.w #$1,(a0) */

            push_long(m, r, 0x1323ACu);                /* 0x1323A6 jsr $1338.l */
            Ea_001338(m, r);
            d0 = r->d[0];
            d0 = (d0 & 0xFFFF0000u) | (d0 & 0x0001u);  /* 0x1323AC andi.w #$1,d0 */
            wr16(m, a0 + 2u, (uint16_t)d0);            /* 0x1323B0 move.w d0,$2(a0) */

            push_long(m, r, 0x1323BAu);                /* 0x1323B4 jsr $1338.l */
            Ea_001338(m, r);
            d0 = r->d[0];
            d0 = (d0 & 0xFFFF0000u) | (d0 & 0x0003u);  /* 0x1323BA andi.w #$3,d0 */
            wr16(m, a0 + 4u, (uint16_t)d0);            /* 0x1323BE move.w d0,$4(a0) */

            push_long(m, r, 0x1323C8u);                /* 0x1323C2 jsr $1338.l */
            Ea_001338(m, r);
            d0 = r->d[0];
            d0 = (d0 & 0xFFFF0000u) | (d0 & 0x003Fu);  /* 0x1323C8 andi.w #$3f,d0 */
            d0 = (d0 & 0xFFFF0000u) | ((d0 + 0x150u) & 0xFFFFu); /* 0x1323CC addi.w */
            wr16(m, a0 + 6u, (uint16_t)d0);            /* 0x1323D0 move.w d0,$6(a0) */

            push_long(m, r, 0x1323DAu);                /* 0x1323D4 jsr $1338.l */
            Ea_001338(m, r);
            d0 = r->d[0];
            d0 = (d0 & 0xFFFF0000u) | (d0 & 0x000Fu);  /* 0x1323DA andi.w #$f,d0 */
            d0 = (d0 & 0xFFFF0000u) | ((d0 + 0x50u) & 0xFFFFu);  /* 0x1323DE addi.w */
            wr16(m, a0 + 0x0Au, (uint16_t)d0);         /* 0x1323E2 move.w d0,$a(a0) */

            push_long(m, r, 0x1323ECu);                /* 0x1323E6 jsr $1338.l */
            Ea_001338(m, r);
            d0 = r->d[0];
            d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;   /* 0x1323EC ext.l d0 */
            d0 <<= 3;                                  /* 0x1323EE lsl.l #3,d0 */
            d0 += 0xFFF00000u;                         /* 0x1323F0 addi.l #$fff00000 */
            wr32(m, a0 + 0x0Eu, d0);                   /* 0x1323F6 move.l d0,$e(a0) */

            push_long(m, r, 0x132400u);                /* 0x1323FA jsr $1338.l */
            Ea_001338(m, r);
            d0 = r->d[0];
            d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;   /* 0x132400 ext.l d0 */
            d0 <<= 2;                                  /* 0x132402 lsl.l #2,d0 */
            d0 += 0xFFFC0000u;                         /* 0x132404 addi.l #$fffc0000 */
            wr32(m, a0 + 0x12u, d0);                   /* 0x13240A move.l d0,$12(a0) */

            r->d[0] = d0;                              /* 0x13240E rts */
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[7] = sp + 4u;
            return 0;
        }

        a0 += d0;                                      /* 0x132410 adda.l d0,a0 */
        d1 = (d1 & 0xFFFF0000u) | ((d1 - 1u) & 0xFFFFu); /* 0x132412 dbra d1 */
        if ((d1 & 0xFFFFu) == 0xFFFFu)
            break;
    }

    r->d[0] = d0;                                      /* 0x132416 rts */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;
}
