/* ROM 0x09CB9E: project world X/Z (A4+0x08, A4+0x14) to screen coordinates at
 * A4+0x48, set handler to 0x09CBBA, and fall through into Gl_09CBBA. */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t d0, uint16_t d2)
{
    int32_t q, rem;

    if (d2 == 0u) {
        return d0;
    }
    q = (int32_t)d0 / (int32_t)(int16_t)d2;
    rem = (int32_t)d0 % (int32_t)(int16_t)d2;
    if (q < -32768 || q > 32767) {
        return d0;
    }
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

/* ROM 0x02A0D4: D0 = (D0 / [A5-0x40FC]), D1 = (D1 - [A5-0x4100]) / [A5-0x40FC]. */
static int sGl_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = rd16(m, r->a[5] - 0x40FCu);                  /* 0x02A0D4 move.w -$40fc(a5),d2 */

    r->d[2] = set_word(r->d[2], d2);
    r->d[0] = divs_w(r->d[0], d2);                             /* 0x02A0D8 divs.w d2,d0 */
    r->d[1] = r->d[1] - rd32(m, r->a[5] - 0x4100u);            /* 0x02A0DA sub.l -$4100(a5),d1 */
    r->d[1] = divs_w(r->d[1], d2);                             /* 0x02A0DE divs.w d2,d1 */
    r->a[7] += 4u;                                             /* 0x02A0E0 rts */
    return 0;
}

int Gl_09CB9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x08u);                             /* 0x09CB9E move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                             /* 0x09CBA2 move.l $14(a4),d1 */
    push_long(m, r, 0x0009CBACu);                              /* 0x09CBA6 jsr $2a0d4.l */
    if (sGl_02A0D4(m, r) < 0) {
        return -1;
    }
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);                    /* 0x09CBAC movem.w d0-d1,$48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
    wr32(m, a4 + 0x04u, 0x0009CBBAu);                          /* 0x09CBB2 move.l #$9cbba,$4(a4) */
    return Gl_09CBBA(m, r);
}
