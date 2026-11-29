/* ROM 0x0CAFD2: guarded "arrived" latch for the actor record at A0. Only when
 * its word +2 is negative, its long +0x9C is positive, its word +0x66 is
 * 0xFD28, its pointer long +0xAE is positive and the DWORD at
 * ([$ae,a0],$c) has bit 17 set: stamp 0xFF into A0+0x84A, A5+0x34FA and
 * A5+0x1C54, and copy the record word +4 to A5+0x1C9E. D0 ends holding
 * (that DWORD & 0x20000) whenever the pointer was read, unchanged otherwise. */
#include "ea_auto.h"

int Ea_0CAFD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a5 = r->a[5];
    uint32_t d0 = r->d[0];

    /* 0x0CAFD2 tst.w $2(a0) ; 0x0CAFD6 bpl.b $cb010 */
    if ((int16_t)rd16(m, a0 + 0x0002u) >= 0)
        goto done;
    /* 0x0CAFD8 tst.l $9c(a0) ; 0x0CAFDC ble.b $cb010 */
    if ((int32_t)rd32(m, a0 + 0x009Cu) <= 0)
        goto done;
    /* 0x0CAFDE cmpi.w #$fd28,$66(a0) ; 0x0CAFE4 bne.w $cb010 */
    if (rd16(m, a0 + 0x0066u) != 0xFD28u)
        goto done;
    /* 0x0CAFE8 tst.l $ae(a0) ; 0x0CAFEC ble.b $cb010 */
    if ((int32_t)rd32(m, a0 + 0x00AEu) <= 0)
        goto done;
    /* 0x0CAFEE move.l ([$ae,a0],$c),d0 ; 0x0CAFF6 andi.l #$20000,d0 ;
     * 0x0CAFFC beq.b $cb010 - the pointer held at A0+0xAE, then +0x0C */
    d0 = rd32(m, rd32(m, a0 + 0x00AEu) + 0x000Cu) & 0x00020000u;
    if (d0 == 0u)
        goto done;

    wr8(m, a0 + 0x084Au, 0xFFu);                    /* 0x0CAFFE st.b $84a(a0) */
    wr8(m, a5 + 0x34FAu, 0xFFu);                    /* 0x0CB002 st.b $34fa(a5) */
    wr8(m, a5 + 0x1C54u, 0xFFu);                    /* 0x0CB006 st.b $1c54(a5) */
    wr16(m, a5 + 0x1C9Eu, rd16(m, a0 + 0x0004u));   /* 0x0CB00A move.w $4(a0),$1c9e(a5) */

done:
    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x0CB010 rts */
    return 0;
}
