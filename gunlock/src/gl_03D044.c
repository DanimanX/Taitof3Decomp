/* ROM 0x03D044: converts D0 to the byte index ((D0 >> 8) + 0x100) used by the
 * 0x2EE74 byte table, picks one of the four state entries of the 0x3D05C long
 * table from D1.b bits 3-2 into A0, then jumps to 0x02941E. */
#include "gl_auto.h"

int Gl_03D044(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = (uint32_t)((int32_t)r->d[0] >> 8); /* 0x03D044 asr.l #$8,d0 */
    uint32_t d1;
    uint8_t b;

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + 0x0100u); /* 0x03D046 addi.w */
    b = (uint8_t)r->d[1];
    b = (uint8_t)((b << 2) | (b >> 6));           /* 0x03D04A rol.b #$2,d1 */
    d1 = (r->d[1] & 0xFFFF0000u) | b;
    d1 = (d1 & 0xFFFF0000u) | ((d1 & 0xFFFFu) & 0x0003u); /* 0x03D04C andi.w #$3,d1 */

    r->d[0] = d0;
    r->d[1] = d1;
    /* 0x03D050 movea.l $3d05c(pc,d1.w*4),a0 — brief ext word 0x140a, disp8
     * 0x0a, base 0x3d052 + 8 -> table at 0x3d05c */
    r->a[0] = rd32(m, 0x0003D05Cu + (uint32_t)((int32_t)(int16_t)(d1 & 0xFFFFu) * 4));
    /* 0x03D056 jmp $2941e.l — tail jump: the callee's rts returns to our caller */
    return Gl_02941E(m, r);
}
