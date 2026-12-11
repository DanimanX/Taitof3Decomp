/* ROM 0x0A8B9C: attract/scroll transition triggered at frame 0x40F04C >= 0x334: initializes scroll at 0x334, decompresses tilemap/GFX via Gl_013090 at 0x33E, and eases 0x4000C4/0x4000C0 toward targets. */
#include "gl_auto.h"

int Gl_0A8B9C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t step = rd16(m, 0x0040F04Cu);               /* 0x0A8B9C cmpi.w #$334, $40f04c.l */
    int32_t d0s;

    if (step < 0x0334u) {                               /* 0x0A8BA4 bcs.w $a8c0a */
        r->a[7] += 4u;                                  /* 0x0A8C0A rts */
        return 0;
    }
    if (step == 0x0334u) {                              /* 0x0A8BA8 bne.w $a8bc4 */
        wr32(m, 0x004000C4u, 0x01400000u);              /* 0x0A8BAC move.l #$1400000, $4000c4.l */
        wr32(m, 0x004000C0u, 0xFF500000u);              /* 0x0A8BB6 move.l #$ff500000, $4000c0.l */
    } else if (step == 0x033Eu) {                       /* 0x0A8BC4..0x0A8BCC */
        r->a[2] = 0x000AA192u;                          /* 0x0A8BD0 lea.l $aa192.l, a2 */
        r->a[3] = 0x00616000u;                          /* 0x0A8BD6 lea.l $616000.l, a3 */
        push_long(m, r, 0x000A8BE2u);                   /* 0x0A8BDC jsr $13090.l */
        if (Gl_013090(m, r) < 0)
            return -1;
    }

    d0s = (int32_t)rd32(m, 0x004000C4u) - 0x01200000;   /* 0x0A8BE2..0x0A8BE8 */
    d0s >>= 4;                                          /* 0x0A8BEE asr.l #$4, d0 */
    wr32(m, 0x004000C4u, rd32(m, 0x004000C4u) - (uint32_t)d0s); /* 0x0A8BF0 */

    d0s = (int32_t)rd32(m, 0x004000C0u) - 0x00700000;   /* 0x0A8BF6..0x0A8BFC */
    d0s >>= 5;                                          /* 0x0A8C02 asr.l #$5, d0 */
    r->d[0] = (uint32_t)d0s;
    wr32(m, 0x004000C0u, rd32(m, 0x004000C0u) - (uint32_t)d0s); /* 0x0A8C04 */

    r->a[7] += 4u;                                      /* 0x0A8C0A rts */
    return 0;
}
