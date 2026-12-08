/* ROM 0x093EEA: if the object's type word at $7E(A4) is 2 do nothing, otherwise
 * stage the object's fields into D0-D5 and tail-call the object-alloc/update
 * helper at 0x02D284. */
#include "gl_auto.h"

int Gl_093EEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t type;

    /* 0x093EEA  cmpi.w #$2,$7e(a4) */
    type = rd16(m, a4 + 0x007Eu);

    if (type == 2u) {
        /* 0x093EF0  beq.b $93f12 -> 0x093F12 rts */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x093EF2  lea.l $c3aa4.l,a0 */
    r->a[0] = 0x000C3AA4u;

    /* 0x093EF8  move.l $8(a4),d0 */
    r->d[0] = rd32(m, a4 + 0x0008u);
    /* 0x093EFC  move.l $c(a4),d1 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    /* 0x093F00  move.w #$22,d3  (move.w zero-extends the result) */
    r->d[3] = 0x00000022u;
    /* 0x093F04  move.w $86(a4),d4 */
    r->d[4] = (uint32_t)rd16(m, a4 + 0x0086u);
    /* 0x093F08  move.w $7e(a4),d5 */
    r->d[5] = (uint32_t)type;

    /* 0x093F0C  jsr $2d284.l */
    push_long(m, r, 0x093F12u);
    Gl_02D284(m, r);

    /* 0x093F12  rts */
    r->a[7] = sp + 4u;
    return 0;
}
