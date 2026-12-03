/* ROM 0x0ADF68: apply gravity (+0x4000 clamped to 0x70000) to A4+0x28, add
 * velocity (A4+0x2C, A4+0x28) to (A4+6, A4+0xA), and clear (A4) once Y >= 0x12C. */
#include "bb_auto.h"

int Bb_0ADF68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t vy = (int32_t)(rd32(m, a4 + 0x28u) + 0x4000u); /* 0x0ADF68 */
    uint32_t vx;

    if (vy > 0x70000)                           /* 0x0ADF70 cmpi.l #$70000 ; ble */
        vy = 0x70000;                           /* 0x0ADF7A */
    wr32(m, a4 + 0x28u, (uint32_t)vy);
    vx = rd32(m, a4 + 0x2Cu);                   /* 0x0ADF82 */
    wr32(m, a4 + 6u, rd32(m, a4 + 6u) + vx);    /* 0x0ADF86 */
    r->d[0] = (uint32_t)vy;                     /* 0x0ADF8A */
    wr32(m, a4 + 0x0Au, rd32(m, a4 + 0x0Au) + (uint32_t)vy); /* 0x0ADF8E */
    if ((int16_t)rd16(m, a4 + 0x0Au) >= 0x012C) /* 0x0ADF92 cmpi.w #$12c,$a(a4) ; bge */
        wr32(m, a4, 0u);                        /* 0x0ADF9C clr.l (a4) */
    r->a[7] += 4u;                              /* 0x0ADF9A / 0x0ADF9E rts */
    return 0;
}
