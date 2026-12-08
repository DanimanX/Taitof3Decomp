/* ROM 0x042C44: advance the marker's sprite index A4+0x70 and pick the sprite
   code A4+0x6A from the ROM table at 0xC7A62 (bit 0 of A4+0x71 selects a row). */
#include "gl_auto.h"

int Gl_042C44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x042C44 btst.b #$0,$71(a4) ; 0x042C4A sne.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
            | ((rd8(m, a4 + 0x71u) & 0x01u) ? 0xFFu : 0x00u);
    /* 0x042C4C andi.b #$24,d0 ; 0x042C50 ext.w d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((uint8_t)r->d[0] & 0x24u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[0];
    /* 0x042C52 lea.l $42c72(pc),a0 */
    r->a[0] = 0x00042C72u;
    /* 0x042C58 move.w $68(a4),d1 ; 0x042C5C add.w (a0,d1.w*2),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x68u);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[0]
                         + rd16(m, 0x00042C72u + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u));
    /* 0x042C60 lea.l $c7a62.l,a0 ; 0x042C66 move.w $4a(a0,d0.w),$6a(a4) */
    r->a[0] = 0x000C7A62u;
    wr16(m, a4 + 0x6Au, rd16(m, 0x000C7A62u + 0x4Au
                              + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]));
    /* 0x042C6C addq.w #$1,$70(a4) */
    wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) + 1u));

    r->a[7] += 4u;                                              /* 0x042C70 rts */
    return 0;
}
