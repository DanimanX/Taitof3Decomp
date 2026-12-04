/* ROM 0x0ADE28: step the 12-bit scroll/palette counter A5+0x6B9C by 0x10
 * (wrapping past 0x5FF) and hand the palette block at 0x441B84 to the
 * Line-A 0xA037 palette call, then run 0x0431AE on A4. */
#include "bb_auto.h"

int Bb_0ADE28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t v = (uint16_t)(rd16(m, a5 + 0x6B9Cu) + 0x10u); /* 0x0ADE28 addi.w #$10,$6b9c(a5) */

    wr16(m, a5 + 0x6B9Cu, v);                    /* 0x0ADE28 */
    if ((int16_t)v > 0x5FF)                      /* 0x0ADE2E cmpi.w #$5ff ; 0x0ADE34 ble.b */
        v = (uint16_t)(v - 0x5FFu);              /* 0x0ADE36 subi.w #$5ff,$6b9c(a5) */
    wr16(m, a5 + 0x6B9Cu, v);
    /* 0x0ADE3C..0x0ADE50 dc.w $a037: Line-A palette update of 0x441B84 with the
     * count word 1 and the table at A5+0x6B9C. It touches palette RAM only (the
     * capture shows no work-RAM or register change), so it is not modelled. */
    push_long(m, r, a4);                         /* 0x0ADE52 pea.l (a4) */
    push_long(m, r, 0x000ADE5Au);                /* 0x0ADE54 jsr $431ae */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0ADE5A lea $4(a7),a7 */
    r->a[7] += 4u;                               /* 0x0ADE5E rts */
    return 0;
}
