/* ROM 0x064194: the two side pads of the A4 object. D5 = word table 0x064174
 * [(A4+0x60) & 0xF] is stored into A4+0xB8 and both halves are drawn with
 * 0x029BD8, at (A4+8 - 0x1A00, A4+0xC - 0x1800, A4+0x10 - 0x100) with the
 * 0x0C2DF4 stream and at (A4+8 + 0x1A00, A4+0xC - 0x1800, A4+0x10 - 0x100) with
 * 0x0C2F32, both 0x00B0 high and with D5 from A4+0xB8.
 *
 *   064194  move.w $60(a4),d5 ; andi.w #$f,d5 ; move.w $64174(pc,d5.w),d5
 *   0641A0  move.w d5,$b8(a4) ; move.w #$b0,d3
 *   0641A8  x/y/z = A4+8 / A4+0xC / A4+0x10 with the first offsets
 *   0641C6  lea $c2df4,a0 ; jsr $29bd8
 *   0641D2  the same at +0x1A00 with 0x0C2F32 ; rts
 */
#include "gl_auto.h"

int Gl_064194(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x0060u); /* 0x064194 move.w $60(a4),d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x000Fu);   /* 0x064198 andi.w #$f,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | rd16(m, 0x064174u + (uint32_t)(int32_t)(int16_t)(r->d[5] & 0xFFFFu) * 2u); /* 0x06419C */
    wr16(m, a4 + 0x00B8u, (uint16_t)r->d[5]);       /* 0x0641A0 move.w d5,$b8(a4) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00B0u;    /* 0x0641A4 move.w #$b0,d3 */

    r->d[0] = rd32(m, a4 + 0x0008u) + 0xFFFFE600u;  /* 0x0641A8..0x0641B0 */
    r->d[1] = rd32(m, a4 + 0x000Cu) + 0xFFFFE800u;  /* 0x0641B6 */
    r->d[2] = rd32(m, a4 + 0x0010u) - 0x00000100u;  /* 0x0641BC..0x0641C0 */
    r->a[0] = 0x000C2DF4u;                          /* 0x0641C6 lea $c2df4.l,a0 */
    push_long(m, r, 0x000641D2u);                   /* 0x0641CC jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) {
        return -1;
    }

    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x00B8u); /* 0x0641D2 move.w $b8(a4),d5 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x00B0u;    /* 0x0641D6 move.w #$b0,d3 */
    r->d[0] = rd32(m, a4 + 0x0008u) + 0x00001A00u;  /* 0x0641DA..0x0641E2 */
    r->d[1] = rd32(m, a4 + 0x000Cu) + 0xFFFFE800u;  /* 0x0641E8 */
    r->d[2] = rd32(m, a4 + 0x0010u) - 0x00000100u;  /* 0x0641EE..0x0641F2 */
    r->a[0] = 0x000C2F32u;                          /* 0x0641F8 lea $c2f32.l,a0 */
    push_long(m, r, 0x00064204u);                   /* 0x0641FE jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) {
        return -1;
    }

    r->a[7] = sp + 4u;                              /* 0x064204 rts */
    return 0;
}
