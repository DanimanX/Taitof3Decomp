/* ROM 0x0E997C: edge detector for the input byte 0x4A0003. Clears the "input
 * processed" flag A5-0x7ECE, latches a pending bit 2 (A5-0x7ECD), and either
 * returns (flag set) or re-reads the port: bit 6 set = start/select pulse
 * (0x100 into A5-0x7ED4, clears the pending latch), otherwise the previous
 * byte (A5-0x7ECC) is compared with the new one and a newly pressed bit 2
 * arms A5-0x7ED6, while no new press clears both timers. The port byte is
 * replayed from the capture (F3_PORTS). The port bits 2 and 6 of 0x4A0003
 * never change in the captured runs (0xFE/0xFF), so the 0x0E99CC pulse and the
 * 0x0E99DC edge branches are written but not reached by the capture. */
#include "bb_auto.h"

int Bb_0E997C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0, d1 = (uint8_t)r->d[1];

    wr8(m, a5 - 0x7ECEu, 0u);                   /* 0x0E997C clr.b -$7ece(a5) */
    d0 = (uint8_t)~rd8(m, 0x4A0003u);           /* 0x0E9980-0x0E9986 move.b ; not.b */
    if (d0 & 4u)                                /* 0x0E9988 btst.b #2,d0 */
        wr8(m, a5 - 0x7ECDu, 0xFFu);            /* 0x0E998E st.b -$7ecd(a5) */
    if (rd8(m, a5 - 0x7ECDu) == 0u) {           /* 0x0E9992 tst.b ; bne */
        wr8(m, a5 - 0x7ECEu, 0xFFu);            /* 0x0E9998 st.b -$7ece(a5) */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
        r->a[7] += 4u;                          /* 0x0E999C rts */
        return 0;
    }

    d0 = (uint8_t)~rd8(m, 0x4A0003u);           /* 0x0E999E-0x0E99A4 */
    if (d0 & 0x40u) {                           /* 0x0E99A6 btst.b #6,d0 */
        wr16(m, a5 - 0x7ED4u, 0x100u);          /* 0x0E99CC move.w #$100,-$7ed4(a5) (port bit 6; no capture reaches it yet, not counted) */
        wr8(m, a5 - 0x7ECDu, 0u);               /* 0x0E99D2 clr.b -$7ecd(a5) */
    } else {
        d1 = rd8(m, a5 - 0x7ECCu);              /* 0x0E99AC move.b -$7ecc(a5),d1 */
        wr8(m, a5 - 0x7ECCu, d0);               /* 0x0E99B0 move.b d0,-$7ecc(a5) */
        d1 = (uint8_t)((uint8_t)(d1 ^ d0) & d0); /* 0x0E99B4 eor.b d0,d1 ; 0x0E99B6 and.b d0,d1 */
        if (d1 & 4u) {                          /* 0x0E99B8 btst.b #2,d1 */
            wr16(m, a5 - 0x7ED6u, 0x100u);      /* 0x0E99DC move.w #$100,-$7ed6(a5) (port bit 2 edge; no capture reaches it yet, not counted) */
        } else {
            wr16(m, a5 - 0x7ED4u, 0u);          /* 0x0E99BE clr.w -$7ed4(a5) */
            wr16(m, a5 - 0x7ED6u, 0u);          /* 0x0E99C2 clr.w -$7ed6(a5) */
        }
    }
    wr8(m, a5 - 0x7ECEu, 0xFFu);                /* 0x0E99D6 / 0x0E99E2 st.b -$7ece(a5) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    r->a[7] += 4u;                              /* 0x0E99E6 rts */
    return 0;
}
