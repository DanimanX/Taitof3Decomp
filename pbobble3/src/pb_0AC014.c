/* ROM 0x0AC014: adjust D1/D2 sprite coordinates by board/screen offsets and flush staged sprites via Pb_002C9C. */
#include "pb_auto.h"

int Pb_0AC014(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1 = (uint16_t)r->d[1];
    uint16_t d2 = (uint16_t)r->d[2];

    push_long(m, r, r->a[0]);                           /* 0x0AC014 movem.l a0,-(a7) */
    if ((rd8(m, 0x0041F838u) & 0x01u) == 0u) {          /* 0x0AC018..0x0AC020 btst #0,$41f838 ; bne $ac03a */
        if ((rd8(m, 0x0041F838u) & 0x04u) != 0u) {      /* 0x0AC022..0x0AC02A btst #2,$41f838 ; beq $ac034 */
            d1 = (uint16_t)(d1 - rd16(m, 0x0041F7B4u)); /* 0x0AC02C sub.w $41f7b4,d1 */
        } else {
            d1 = (uint16_t)(d1 + rd16(m, 0x0041F7B4u)); /* 0x0AC034 add.w $41f7b4,d1 */
        }
    }
    d1 = (uint16_t)(d1 + rd16(m, 0x0041F784u));         /* 0x0AC03A add.w $41f784,d1 */
    d2 = (uint16_t)(d2 + rd16(m, 0x0041F786u));         /* 0x0AC040 add.w $41f786,d2 */
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);

    push_long(m, r, 0x000AC04Cu);                       /* 0x0AC046 jsr $2c9c */
    if (Pb_002C9C(m, r) < 0)
        return -1;

    r->a[0] = rd32(m, r->a[7]);                         /* 0x0AC04C movem.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x0AC050 rts */
    return 0;
}
