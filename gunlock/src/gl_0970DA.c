/* ROM 0x0970DA: per-object timer tick at A4+0x76: while the timer is positive,
 * burn A4+0xD0 units of it against the accumulator A4+0xD4 (timer += 0x20000 on
 * expiry) and publish A4+0x76>>8 as the A4+0xA4 byte-pair counter. */
#include "gl_auto.h"

int Gl_0970DA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t w;
    int16_t  sw;

    /* 0x0970DA  move.w $76(a4),d0 */
    d0 = (uint32_t)rd16(m, a4 + 0x0076u);

    /* 0x0970DE  cmpi.w #$0,d0 ; 0x0970E2 ble.b $97108 */
    if ((int16_t)d0 <= 0)
        goto reset;

    /* 0x0970E4  move.w #$4,$c8(a4) */
    wr16(m, a4 + 0x00C8u, 0x0004u);

    /* 0x0970EA  move.l $d0(a4),d0 */
    d0 = rd32(m, a4 + 0x00D0u);

    /* 0x0970EE  sub.l d0,$d4(a4) */
    wr32(m, a4 + 0x00D4u, rd32(m, a4 + 0x00D4u) - d0);

    /* 0x0970F2  move.l $d4(a4),d0 */
    d0 = rd32(m, a4 + 0x00D4u);

    /* 0x0970F6  asr.l #$8,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 8);

    /* 0x0970F8  sub.w d0,$76(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x0076u) - (uint16_t)d0);
    wr16(m, a4 + 0x0076u, w);

    /* 0x0970FC  bmi.b $97108 */
    sw = (int16_t)w;
    if (sw < 0)
        goto reset;

    /* 0x0970FE  addi.l #$75,$d0(a4) */
    wr32(m, a4 + 0x00D0u, rd32(m, a4 + 0x00D0u) + 0x75u);

    /* 0x097106  bra.b $9711e */
    goto tail;

reset:
    /* 0x097108  move.w #$1,$c8(a4) */
    wr16(m, a4 + 0x00C8u, 0x0001u);
    /* 0x09710E  clr.l $d0(a4) */
    wr32(m, a4 + 0x00D0u, 0u);
    /* 0x097112  move.l #$20000,$d4(a4) */
    wr32(m, a4 + 0x00D4u, 0x00020000u);
    /* 0x09711A  clr.w $76(a4) */
    wr16(m, a4 + 0x0076u, 0u);

tail:
    /* 0x09711E  move.w $76(a4),d0 */
    d0 = (uint32_t)rd16(m, a4 + 0x0076u);
    /* 0x097122  lsr.w #$8,d0 */
    d0 = (uint32_t)((d0 >> 8) & 0xFFFFu);
    /* 0x097124  move.w d0,$a4(a4) */
    wr16(m, a4 + 0x00A4u, (uint16_t)d0);

    /* 0x097128  rts */
    r->a[7] = r->a[7] + 4u;
    r->d[0] = d0;
    return 0;
}
