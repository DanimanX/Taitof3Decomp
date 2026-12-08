/* ROM 0x09CBBA: queue one explosion-sprite record: D3 = 0x28 (sprite id),
 * D0/D1 = the object's staged screen pair at A4+0x48, A0 points at the
 * fixed 0x0C4A04 descriptor, then hand both coordinates to the sprite
 * queue helper 0x02A454.  If D1 <= -0xF8 the object is off-screen and the
 * routine continues at 0x09CB9A instead of returning. */
#include "gl_auto.h"

int Gl_09CBBA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1w;

    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0028u;         /* 0x09CBBA move.w #$28,d3 */

    /* movem.w loads sign-extend the whole register */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x48u); /* 0x09CBBE movem.w $48(a4) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[4] + 0x4Au);

    r->a[0] = 0x000C4A04u;                                /* 0x09CBC4 lea.l $c4a04.l,a0 */

    push_long(m, r, 0x09CBD0u);                           /* 0x09CBCA jsr $2A454 */
    Gl_02A454(m, r);

    d1w = r->d[1] & 0xFFFFu;                              /* 0x09CBD0 cmpi.w #$ff08,d1 ; ble.b $9cb9a */
    if ((int16_t)d1w > (int16_t)0xFF08u) {
        r->a[7] += 4u;                                    /* 0x09CBD6 rts */
        return 0;
    }

    /* falls into 0x09CB9A, outside this routine's body */
    return -1;
}
