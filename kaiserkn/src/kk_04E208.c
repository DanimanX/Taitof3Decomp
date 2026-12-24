/* ROM 0x04E208: spawn A0[0]+1 particle entries at (D2.w, D3.w) + camera offset (A5+0x616A/6E) into A5+0x5798 pool via 0x04D1CE. */
#include "kk_auto.h"

int Kk_04E208(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t a1 = r->a[0];                                         /* 0x04E20C movea.l a0, a1 */
    uint16_t d7w = rd16(m, a1);                                    /* 0x04E20E move.w (a1)+, d7 */
    uint16_t d5w = (uint16_t)((uint16_t)r->d[2] + rd16(m, a5 + 0x616Au)); /* 0x04E210..0x04E214 move.w d2, d5 ; add.w $616a(a5), d5 */
    uint16_t d6w = (uint16_t)((uint16_t)r->d[3] + rd16(m, a5 + 0x616Eu)); /* 0x04E212..0x04E218 move.w d3, d6 ; add.w $616e(a5), d6 */

    r->a[7] -= 12u;                                                /* 0x04E208 movem.l d2-d3/a1, -(a7) */
    sp = r->a[7];
    wr32(m, sp + 0u, r->d[2]);
    wr32(m, sp + 4u, r->d[3]);
    wr32(m, sp + 8u, r->a[1]);
    a1 += 2u;

    do {
        int32_t d0s = (int32_t)(int16_t)rd16(m, a1);               /* 0x04E21C..0x04E220 move.w (a1)+, d0 ; ext.l d0 ; asl.l #$8, d0 */
        int32_t d1s = (int32_t)(int16_t)rd16(m, a1 + 2u);          /* 0x04E222..0x04E226 move.w (a1)+, d1 ; ext.l d1 ; asl.l #$8, d1 */
        uint32_t d2 = rd32(m, a1 + 4u);                            /* 0x04E228 move.l (a1)+, d2 */
        uint32_t d3 = (r->d[3] & 0xFFFF0000u) | rd16(m, a6 + 0x0Au); /* 0x04E22A move.w $a(a6), d3 */
        a1 += 8u;

        if ((d3 & 0x0100u) != 0u) {                                /* 0x04E22E..0x04E232 btst #$8, d3 ; beq.b $4e23a */
            d2 = (d2 << 16) | (d2 >> 16);                          /* 0x04E234 swap d2 */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)(-(int16_t)(uint16_t)d2); /* 0x04E236 neg.w d2 */
            d2 = (d2 << 16) | (d2 >> 16);                          /* 0x04E238 swap d2 */
        }
        d3 = (d3 << 16) | (d3 >> 16);                              /* 0x04E23A swap d3 */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)(rd16(m, a6 + 0x06u) + rd16(m, a1)); /* 0x04E23C..0x04E240 move.w $6(a6), d3 ; add.w (a1)+, d3 */
        a1 += 2u;

        d2 = (d2 << 16) | (d2 >> 16);                              /* 0x04E246 swap d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + d5w); /* 0x04E248 add.w d5, d2 */
        d2 = (d2 << 16) | (d2 >> 16);                              /* 0x04E24A swap d2 */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + d6w); /* 0x04E24C add.w d6, d2 */

        r->d[0] = (uint32_t)(d0s << 8);
        r->d[1] = (uint32_t)(d1s << 8);
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = set_word(r->d[4], 0x0001u);                      /* 0x04E242 move.w #$1, d4 */
        r->d[5] = set_word(r->d[5], d5w);
        r->d[6] = set_word(r->d[6], d6w);
        r->d[7] = set_word(r->d[7], d7w);
        r->a[1] = a1;

        push_long(m, r, 0x0004E254u);                              /* 0x04E24E jsr $4d1ce.l */
        Kk_04D1CE(m, r);

        d7w = (uint16_t)(d7w - 1u);                                /* 0x04E254 dbra d7, $4e21c */
    } while (d7w != 0xFFFFu);

    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->d[2] = rd32(m, sp + 0u);                                    /* 0x04E258 movem.l (a7)+, d2-d3/a1 */
    r->d[3] = rd32(m, sp + 4u);
    r->a[1] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u + 4u;                                       /* 0x04E25C rts */
    return 0;
}
