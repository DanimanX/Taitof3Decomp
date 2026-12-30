/* ROM 0x08E604: wait until A5-0x3F6 >= 0xB (re-arming A5-0x3DA to 0x08E604),
 * then spawn object 0x08E818 via Pb_08A49C, set D7 = 0x167, and advance
 * coroutine pointer to 0x08E628. */
#include "pb_auto.h"

int Pb_08E604(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 0x000B) { /* 0x08E604..0x08E60A cmpi.w #$b, -$3f6(a5) ; blt.b $8e5fa */
        wr32(m, a5 - 0x03DAu, 0x0008E604u);         /* 0x08E5FA move.l #$8e604, -$3da(a5) */
        r->a[7] += 4u;                              /* 0x08E602 rts */
        return 0;
    }

    /* 0x08E60C..0x08E626 (no capture reaches it yet, not counted) */
    push_long(m, r, 0x0008E818u);
    push_long(m, r, 0x0008E618u);
    if (Pb_08A49C(m, r) != 0)
        return -1;
    r->a[7] += 4u;
    r->d[7] = set_word(r->d[7], 0x0167u);
    wr32(m, a5 - 0x03DAu, 0x0008E628u);
    r->a[7] += 4u;
    return 0;
}
