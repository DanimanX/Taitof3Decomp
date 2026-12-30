/* ROM 0x0587BC: look up indexed ROM tables at 0x13A22E/0x13A23A/0x13A226 and return sum in D0.w and field in D1.w. */
#include "pb_auto.h"

int Pb_0587BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    int16_t idx = (int16_t)(uint16_t)r->d[0];
    uint32_t a0;
    uint16_t d2w, d1w, d0w;

    wr32(m, save_sp + 0u, r->d[2]);                    /* 0x0587BC movem.l d2/a0, -(a7) */
    wr32(m, save_sp + 4u, r->a[0]);

    a0 = rd32(m, (uint32_t)(0x0013A22Eu + (int32_t)idx * 4)); /* 0x0587C0..0x0587C6 */
    d2w = (uint16_t)rd8(m, a0);                         /* 0x0587CA..0x0587CC move.b (a0), d2 ; andi.w #$ff, d2 */
    d2w = (uint16_t)(d2w << 1);                         /* 0x0587D0 lsl.w #1, d2 */
    d2w = (uint16_t)(d2w + (uint16_t)idx);              /* 0x0587D2 add.w d0, d2 */
    d2w = rd16(m, (uint32_t)(0x0013A23Au + (int32_t)(int16_t)d2w * 2)); /* 0x0587D4..0x0587DA */

    d1w = rd16(m, (uint32_t)(0x0013A228u + (int32_t)idx * 4)); /* 0x0587DE..0x0587E4 move.w $2(a0, d0.w*4), d1 */
    d0w = rd16(m, (uint32_t)(0x0013A226u + (int32_t)idx * 4)); /* 0x0587E8 move.w (a0, d0.w*4), d0 */
    d0w = (uint16_t)(d0w + d2w);                        /* 0x0587EC add.w d2, d0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    r->d[2] = rd32(m, save_sp + 0u);                    /* 0x0587EE movem.l (a7)+, d2/a0 */
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                                  /* 0x0587F2 rts */
    return 0;
}
