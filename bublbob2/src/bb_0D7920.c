/* ROM 0x0D7920: when bit 7 of an enemy record's +2 status byte is set, mark
 * the record (+2 bit 4) and bump its animation counter +0x6D, then store
 * 0x03041249 into the per-slot table at A5+0x2E8+slot*4, where slot is the
 * record's index in the enemy array at 0x404148 (stride 0x80). */
#include "bb_auto.h"

int Bb_0D7920(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    if ((rd8(m, a6 + 2u) & 0x80u) != 0u) {     /* 0x0D7920 btst.b #7,2(a6) ; beq 0x0D794E */
        uint16_t slot;

        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x10u)); /* 0x0D7928 bset.b #4 */
        wr8(m, a6 + 0x6Du, (uint8_t)(rd8(m, a6 + 0x6Du) + 1u)); /* 0x0D792E addq.b #1 */
        push_long(m, r, r->d[0]);              /* 0x0D7932 movem.l d0,-(a7) */
        r->d[0] = a6 - 0x404148u;              /* 0x0D7936 move.l a6,d0 ; 0x0D7938 subi.l */
        slot = (uint16_t)((uint16_t)r->d[0] >> 7); /* 0x0D793E lsr.w #7,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | slot;
        wr32(m, a5 + 0x2E8u + (uint32_t)(int32_t)(int16_t)slot * 4u, 0x03041249u); /* 0x0D7940 */
        r->d[0] = rd32(m, r->a[7]);            /* 0x0D794A movem.l (a7)+,d0 */
        r->a[7] += 4u;
    }
    r->a[7] += 4u;                             /* 0x0D794E rts */
    return 0;
}
