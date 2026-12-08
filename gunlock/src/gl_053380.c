/* ROM 0x053380: install the handler 0x53636 on the object at A3 and seed it:
 * clamps D0 to <= 0x8000 and D1 to <= 0xB000, biases both by the signed bytes
 * at A5-0x7F0A / A5-0x7F09 shifted left 6, and stores A5-0x7F08*4 at 0xC(A3)
 * and (A5-0x7F07)*2 - 0x180 at 0x10(A3). */
#include "gl_auto.h"

int Gl_053380(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    int16_t w;
    int32_t v;

    wr32(m, a3 + 0x0u, 0x00053636u);            /* 0x053380 move.l #$53636,(a3) */
    wr16(m, a3 + 0x4u, 0u);                     /* 0x053386 clr.w $4(a3) */
    wr16(m, a3 + 0x6u, 0u);                     /* 0x05338A clr.w $6(a3) */

    if ((int32_t)d0 > 0x8000)                   /* 0x05338E cmpi.l #$8000,d0 ; 0x053394 ble.s */
        d0 = 0x8000u;                           /* 0x053396 move.l #$8000,d0 */
    w = (int16_t)((uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x7F0Au) << 6); /* 0x05339C..0x0533A2 */
    d0 += (uint32_t)(int32_t)(int32_t)w;        /* 0x0533A4 ext.l ; 0x0533A6 add.l d2,d0 */
    wr32(m, a3 + 0x14u, d0);                    /* 0x0533A8 move.l d0,$14(a3) */

    if ((int32_t)d1 > 0xB000)                   /* 0x0533AC cmpi.l #$b000,d1 ; 0x0533B2 ble.s */
        d1 = 0xB000u;                           /* 0x0533B4 move.l #$b000,d1 */
    w = (int16_t)((uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x7F09u) << 6); /* 0x0533BA..0x0533C0 */
    d1 += (uint32_t)(int32_t)(int32_t)w;        /* 0x0533C2 ext.l ; 0x0533C4 add.l d2,d1 */
    wr32(m, a3 + 0x18u, d1);                    /* 0x0533C6 move.l d1,$18(a3) */

    w = (int16_t)((uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x7F08u) << 2); /* 0x0533CA..0x0533D0 */
    wr32(m, a3 + 0x0Cu, (uint32_t)(int32_t)(int32_t)w); /* 0x0533D2 ext.l ; 0x0533D4 */

    w = (int16_t)((uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x7F07u) << 1); /* 0x0533D8..0x0533E0 */
    v = (int32_t)w - 0x180;                     /* 0x0533E2 subi.l #$180,d2 */
    wr32(m, a3 + 0x10u, (uint32_t)v);           /* 0x0533E8 move.l d2,$10(a3) */

    r->d[0] = d0;                               /* D0/D1 keep the clamped+biased value */
    r->d[1] = d1;
    r->d[2] = (uint32_t)v;                      /* D2 = the last computed long */
    r->a[7] += 4u;                              /* 0x0533EC rts */
    return 0;
}
