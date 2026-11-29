/* ROM 0x14E402: every-4-frame tick that bumps the word counter at $3736(A5),
 * selects one of two script pointers out of a ROM table and passes it to
 * 0x000E0E together with the constants 0x10, 2 and 0x800. */
#include "ea_auto.h"

int Ea_14E402(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint16_t v;
    int32_t idx;

    /* 0x14E402 subq.w #1,$3734(A5) ; 0x14E406 bgt.w 0x14E44C */
    v = (uint16_t)(rd16(m, a5 + 0x3734u) - 1u);
    wr16(m, a5 + 0x3734u, v);
    if ((int16_t)v <= 0) {
        /* 0x14E40A move.w $3736(A5),D0 ; 0x14E40E andi.w #1,D0 */
        d0 = set_word(d0, rd16(m, a5 + 0x3736u));
        d0 = set_word(d0, (uint16_t)(d0 & 1u));

        /* 0x14E412 move.w #4,$3734(A5) */
        wr16(m, a5 + 0x3734u, 4u);
        /* 0x14E418 addq.w #1,$3736(A5) */
        wr16(m, a5 + 0x3736u, (uint16_t)(rd16(m, a5 + 0x3736u) + 1u));

        /* 0x14E41C move.l $14E44E(PC,D0.w*4),D1
         *   brief ext word at 0x14E41E: D0.w, scale 4, disp $30
         *   -> pointer at 0x14E41E + $30 + D0*4 = 0x14E44E + D0*4 */
        idx = (int16_t)(d0 & 0xFFFFu);
        d1 = rd32(m, 0x14E44Eu + (uint32_t)(idx * 4));
        /* 0x14E424 move.l $14E452(PC,D0.w*4),D2
         *   brief ext word at 0x14E426: D0.w, scale 4, disp $2C
         *   -> pointer at 0x14E426 + $2C + D0*4 = 0x14E452 + D0*4 */
        d2 = rd32(m, 0x14E452u + (uint32_t)(idx * 4));

        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;

        /* 0x14E42C..0x14E440 move.l #$10,-(A7) ; #$2 ; #$800 ; D2 ; D1 */
        push_long(m, r, 0x10u);
        push_long(m, r, 0x2u);
        push_long(m, r, 0x800u);
        push_long(m, r, d2);
        push_long(m, r, d1);

        /* 0x14E442 jsr 0x000E0E ; 0x14E448 lea.l $14(A7),A7 */
        push_long(m, r, 0x14E448u);
        Ea_000E0E(m, r);
        r->a[7] = sp;                  /* A7 was sp-20, +$14 restores it */
    }

    /* 0x14E44C rts */
    r->a[7] = sp + 4u;
    return 0;
}
