/* ROM 0x0A80A4: refresh a floor-walking actor's facing flag. When the flags
 * byte A4+0x5E has bit 7 (and bit 6) set the actor switches to script 0x0A8E62
 * with its +0x34 block and a cleared A4+0x44. Otherwise 0x0471A returns the
 * x/y of the nearer live player and bit 0 of A4+0xAD is set when that player is
 * to the right of A4+0x46 (or when the actor is flagged into it), else cleared. */
#include "ea_auto.h"

int Ea_0A80A4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint8_t flags = rd8(m, a4 + 0x5Eu);

    /* 0x0A80A4 bftst $5e(a4){7:1} / beq ; 0x0A80AC {6:1} / bne $a80de */
    if ((flags & 0x01u) != 0u && (flags & 0x02u) != 0u) {
        wr32(m, a4 + 0x1Cu, 0x000A8E62u);           /* 0x0A80DE move.l #$a8e62,$1c(a4) */
        r->a[0] = a4 + 0x34u;                       /* 0x0A80E6 lea.l $34(a4),a0 */
        wr32(m, a4 + 0x20u, r->a[0]);               /* 0x0A80EA move.l a0,$20(a4) */
        wr16(m, a4 + 0x44u, 0u);                    /* 0x0A80EE clr.w $44(a4) */
        r->a[7] += 4u;                              /* 0x0A80F2 rts */
        return 0;
    }

    push_long(m, r, 0x000A80B8u);                   /* 0x0A80B4 jsr $471a.w */
    Ea_00471A(m, r);                                /* the callee pops that address */

    /* 0x0A80B8 cmp.w $46(a4),d0 ; 0x0A80BC ble.b $a80ce ; 0x0A80BE bftst {7:1} */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x46u)
        && (flags & 0x01u) == 0u) {
        wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) | 0x01u)); /* 0x0A80C6 bset.b #0 */
    } else if ((flags & 0x02u) != 0u) {             /* 0x0A80CE bftst {6:1} / bne $a80c6 */
        wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) | 0x01u)); /* 0x0A80C6 */
    } else {
        wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) & (uint8_t)~0x01u)); /* 0x0A80D6 */
    }

    r->a[7] += 4u;                                  /* 0x0A80DC rts */
    return 0;
}