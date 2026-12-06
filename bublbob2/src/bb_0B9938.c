/* ROM 0x0B9938: stepper of a flying object. NOTE: this entry is 8 bytes
 * inside the data table at 0x0B9918 (the words 0x0070 0x0070 0x00A0 0x00A0
 * 0x4856 0x4EB9 ... belong to the table, not to code); the body the game
 * really runs starts at 0x0B9940 (`pea.l (a6) ; jsr 0x0431AE`). Executed as
 * registered, the three leading ORI instructions are the table words being
 * executed as code: a word OR into (A0 + D0.w - 0x60), a long OR into -(A0)
 * and a byte OR into D4 - so the jsr 0x0431AE that belongs to the real body
 * at 0x0B9940 does NOT run here. Then A6's position +6/+0xA is advanced by
 * its velocities +0x2C/+0x28. If the
 * resulting y is below -0x10, above 0x150, or bit 5 of byte +3 is set, the
 * object is killed: byte +0x22 and the handler long at +0 are cleared.
 * Captured 6/6 pairs by injection at 0x01B6E0 with A6 = A0 = 0x404148 (a live
 * enemy slot) and D0 = 0.
 * Fix (full-register check): the abort capture stops at the kill path's rts
 * 0x0B997C, so SP is entry + 4 (the 0x0B9948 lea only); the rts pop is not
 * modelled there. */
#include "bb_auto.h"

int Bb_0B9938(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint32_t d0;
    uint32_t ea;

    ea = a0 + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) - 0x60u; /* 0x0B9938 */
    wr16(m, ea, (uint16_t)(rd16(m, ea) | 0x0070u));   /* ori.w #$70,$70(a0,d0.w) with
                                                       * brief ext $00a0 = D0.w, disp -$60 */
    a0 -= 4u;                                         /* 0x0B993E ori.l #$48564eb9,-(a0) */
    wr32(m, a0, rd32(m, a0) | 0x48564EB9u);
    r->a[0] = a0;
    r->d[4] = (r->d[4] & 0xFFFFFF00u)
              | (uint32_t)((uint8_t)((uint8_t)(r->d[4] & 0xFFu) | 0xAEu)); /* 0x0B9944 ori.b #$ae,d4 */
    r->a[7] += 4u;                                    /* 0x0B9948 lea.l $4(a7),a7 */

    d0 = rd32(m, a6 + 0x2Cu);                         /* 0x0B994C move.l $2c(a6),d0 */
    r->d[0] = d0;
    wr32(m, a6 + 0x06u, rd32(m, a6 + 0x06u) + d0);    /* 0x0B9950 add.l d0,$6(a6) */
    d0 = rd32(m, a6 + 0x28u);                         /* 0x0B9954 move.l $28(a6),d0 */
    r->d[0] = d0;
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + d0);    /* 0x0B9958 add.l d0,$a(a6) */

    if ((int16_t)rd16(m, a6 + 0x06u) < (int16_t)0xFFF0) { /* 0x0B995C cmpi.w #$fff0 ; 0x0B9962 blt */
        goto kill;                                    /* 0x0B9976 */
    }
    if ((int16_t)rd16(m, a6 + 0x06u) > (int16_t)0x0150) { /* 0x0B9964 cmpi.w #$150 ; 0x0B996A bgt */
        goto kill;                                    /* 0x0B9976 */
    }
    if (rd8(m, a6 + 0x03u) & 0x20u) {                 /* 0x0B996C btst #5,$3(a6) ; 0x0B9972 bne */
        goto kill;                                    /* 0x0B9976 */
    }
    r->a[7] += 4u;                                    /* 0x0B9974 rts */
    return 0;
kill:
    wr8(m, a6 + 0x22u, 0u);                           /* 0x0B9976 clr.b $22(a6) */
    wr32(m, a6 + 0x00u, 0u);                          /* 0x0B997A clr.l (a6) */
    /* 0x0B997C rts: the capture is aborted AT this rts (post PC 0x0B997C), so
     * its post SP is the one the 0x0B9948 lea left (entry + 4); no pop here. */
    return 0;
}
