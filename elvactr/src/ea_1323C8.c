/* ROM 0x1323C8: seed four fields of the object at A0 from three random draws
 * (Ea_001338): word at +6 = 0x150 + (rand&0x3F), word at +A = 0x50 + (rand&0xF),
 * long at +E = (ext(rand) << 3) - 0x100000, long at +12 = (ext(rand) << 2) - 0x40000.
 *
 *   1323C8  andi.w #$3F,D0 ; addi.w #$150,D0 ; move.w D0,$6(A0)
 *   1323D4  jsr $1338 ; andi.w #$F,D0 ; addi.w #$50,D0 ; move.w D0,$A(A0)
 *   1323E6  jsr $1338 ; ext.l D0 ; lsl.l #3,D0 ; addi.l #$FFF00000,D0 ; move.l D0,$E(A0)
 *   1323FA  jsr $1338 ; ext.l D0 ; lsl.l #2,D0 ; addi.l #$FFFC0000,D0 ; move.l D0,$12(A0)
 *   13240E  rts
 *
 * A0 is never written; only the four object fields change. */
#include "ea_auto.h"

int Ea_1323C8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w;
    uint32_t v;

    /* 0x1323C8..0x1323D0: andi.w #$3F / addi.w #$150 / move.w D0,$6(A0) */
    w = (uint16_t)((((uint16_t)r->d[0]) & 0x003Fu) + 0x0150u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, r->a[0] + 0x06u, w);

    /* 0x1323D4 jsr $1338 */
    push_long(m, r, 0x1323DAu);
    Ea_001338(m, r);

    /* 0x1323DA..0x1323E2: andi.w #$F / addi.w #$50 / move.w D0,$A(A0) */
    w = (uint16_t)((((uint16_t)r->d[0]) & 0x000Fu) + 0x0050u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    wr16(m, r->a[0] + 0x0Au, w);

    /* 0x1323E6 jsr $1338 */
    push_long(m, r, 0x1323E6u);
    Ea_001338(m, r);

    /* 0x1323EC..0x1323F6: ext.l / lsl.l #3 / addi.l #$FFF00000 / move.l D0,$E(A0) */
    v = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0]) << 3;
    v += 0xFFF00000u;
    r->d[0] = v;
    wr32(m, r->a[0] + 0x0Eu, v);

    /* 0x1323FA jsr $1338 */
    push_long(m, r, 0x1323FAu);
    Ea_001338(m, r);

    /* 0x132400..0x13240A: ext.l / lsl.l #2 / addi.l #$FFFC0000 / move.l D0,$12(A0) */
    v = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0]) << 2;
    v += 0xFFFC0000u;
    r->d[0] = v;
    wr32(m, r->a[0] + 0x12u, v);

    /* 0x13240E rts: pop the caller's return address */
    r->a[7] += 4u;
    return 0;
}
