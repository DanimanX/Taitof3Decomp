/* ROM 0x036600: also translated in this file (lines with its addresses) */
/* ROM 0x0365E8, 0x036600: CPU AI behaviour (pointer table 0x0362FA): leave to 0x034F9E when 0x0347FC reports
   an incoming projectile (negative D0), else run one of two random command scripts from the table at 0x036632
   via 0x02AA50 (yields); afterwards, unless the opponent is airborne (D6 bit 31) or the distance D2 is > 0x50,
   issue command 0x37 via 0x02A96A; ends at 0x0337C8.
   Task segments: entry 0x0365E8 and the resume points after each yielding call (0x036614, 0x03662E).
   0x036600 is Ghidra's bogus entry inside the movea.l $36632(pc,d0.w),a0 at 0x0365FE (covered here). */
#include "kk_auto.h"

int Kk_0365E8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w;

    switch (r->pc) {
    case 0x0365E8u: goto L_0365E8;
    case 0x036614u: goto L_036614;
    case 0x03662Eu: goto L_03662E;
    default: return -1;
    }

L_0365E8:
    push_long(m, r, 0x000365EEu);                                  /* 0x0365E8 jsr $347fc.l */
    if (Kk_0347FC(m, r) < 0)
        return -1;
    if (r->d[0] & 0x8000u) {                                       /* 0x0365EE bmi.w $34f9e (N of the tst.b/neg.w ending 0x0347FC) */
        r->pc = 0x034F9Eu;
        return 0;
    }
    push_long(m, r, 0x000365F8u);                                  /* 0x0365F2 jsr $1ff4.l */
    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    if (Kk_001FFA(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x001FF8 swap d0 */
    if (Kk_001FFA(m, r) < 0)                                       /* 0x001FFA falls through, rts to 0x0365F8 */
        return -1;
    w = (uint16_t)(((uint16_t)r->d[0] & 1u) << 2);                 /* 0x0365F8 andi.w #$1,d0 ; 0x0365FC lsl.w #$2,d0 */
    r->d[0] = set_word(r->d[0], w);
    r->a[0] = rd32(m, 0x00036632u + w);                            /* 0x0365FE movea.l $36632(pc,d0.w),a0 */
    r->d[0] = set_word(r->d[0], 0x0005u);                          /* 0x036602 move.w #$5,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x036606 swap d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                 /* 0x036608 move.w (a0),d0 */
    r->d[1] = rd32(m, r->a[0] + 2u);                               /* 0x03660A move.l $2(a0),d1 */
    push_long(m, r, 0x00036614u);                                  /* 0x03660E jsr $2aa50.l (yields) */
    return Kk_02AA50(m, r);

L_036614:                                                          /* resumes here when 0x02AA50 returns */
    if ((r->d[6] & 0x80000000u) != 0u ||                           /* 0x036614 btst.b #$1f,d6 ; 0x036618 bne.w $337c8 */
        (uint16_t)r->d[2] > 0x0050u) {                             /* 0x03661C cmpi.w #$50,d2 ; 0x036620 bhi.w $337c8 */
        r->pc = 0x0337C8u;
        return 0;
    }
    r->d[0] = set_word(r->d[0], 0x0037u);                          /* 0x036624 move.w #$37,d0 */
    push_long(m, r, 0x0003662Eu);                                  /* 0x036628 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    return Kk_02A96A(m, r);

L_03662E:
    r->pc = 0x0337C8u;                                             /* 0x03662E bra.w $337c8 */
    return 0;
}
