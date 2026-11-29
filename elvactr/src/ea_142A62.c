/* ROM 0x142A62: animation tick for the record at A1 owned by the A0 object.
 * While the object is in state 4 (w(A4+0x1C)) the record is restarted at
 * frame index 8 with timer 2; otherwise the A1+0xC timer counts down and, when
 * it expires, the A1+0xA frame index advances and wraps back to 0 once it
 * reaches the per-direction frame count (7 or 8), then 0x142B44 re-arms the
 * timer from the per-direction frame table.
 *
 *   142A62  w(A4+0x1C) == 4 -> frame index 8, timer 2, 0x142B44
 *   142A84  else: timer(A1+0xC) -= 1 ; still positive -> rts
 *   142A98  frame index += 1 ; >= count -> 0
 *   142AAA  bsr 0x142B44: timer = table[A0+0x4E][frame index]
 *
 * The three per-direction tables all index w(A0+0x4E) (0..2):
 *   0x142AB0: 0x0007 x3 (the first branch's index), 0x142AB6: 0x0008 x3 (the
 *   frame count), 0x142B5C: the three frame-timer lists.
 */
#include "ea_auto.h"

/* ROM 0x142B44: A2 = long(0x142B5C + w(A0+0x4E)*4) ; w(A1+0xC) = word(A2 +
 * w(A1+0xA)*2) */
static void s_142B44(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0];
    const uint32_t a1 = r->a[1];
    uint32_t d0, a2;

    /* 0x142B44 move.w $4e(a0),d0 ; 0x142B48 movea.l $142b5c(pc,d0.w),a2 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a0 + 0x4Eu);
    a2 = rd32(m, 0x00142B5Cu + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));
    r->d[0] = d0;
    r->a[2] = a2;

    /* 0x142B50 move.w $a(a1),d0 ;
     * 0x142B54 move.w (a2,d0.w*2),$c(a1) ; 0x142B5A rts */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x0Au);
    r->d[0] = d0;
    wr16(m, a1 + 0x0Cu,
         rd16(m, a2 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)));
    r->a[7] += 4u;
}

int Ea_142A62(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0];
    const uint32_t a1 = r->a[1];
    const uint32_t a4 = r->a[4];
    const uint32_t sp = r->a[7];
    uint32_t d0, d1;

    /* 0x142A62 cmpi.w #$4,$1c(a4) ; 0x142A68 bne.w $142a84 */
    if (rd16(m, a4 + 0x1Cu) == 4u) {
        /* 0x142A6C move.w #$2,$8(a1) ; 0x142A72 move.w $4e(a0),d0 ;
         * 0x142A76 move.w $142ab6(pc,d0.w),$a(a1) ; 0x142A80 bra.w $142aaa */
        wr16(m, a1 + 0x08u, 2u);
        d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a0 + 0x4Eu);
        r->d[0] = d0;
        wr16(m, a1 + 0x0Au,
             rd16(m, 0x00142AB6u +
                  (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)));
    } else {
        /* 0x142A84 subq.w #$1,$c(a1) ; 0x142A88 bgt.w $142aae */
        wr16(m, a1 + 0x0Cu, (uint16_t)(rd16(m, a1 + 0x0Cu) - 1u));
        if ((int16_t)rd16(m, a1 + 0x0Cu) > 0)
            goto done;

        /* 0x142A8C move.w $4e(a0),d0 ; 0x142A90 move.w $142ab0(pc,d0.w),d1 ;
         * 0x142A98 addq.w #$1,$a(a1) ; 0x142A9C cmp.w $a(a1),d1 ;
         * 0x142AA0 bcc.w $142aaa */
        d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a0 + 0x4Eu);
        r->d[0] = d0;
        d1 = (r->d[1] & 0xFFFF0000u) |
             rd16(m, 0x00142AB0u +
                  (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2));
        r->d[1] = d1;
        wr16(m, a1 + 0x0Au, (uint16_t)(rd16(m, a1 + 0x0Au) + 1u));
        if ((uint16_t)d1 < rd16(m, a1 + 0x0Au)) {
            /* 0x142AA4 move.w #$0,$a(a1) */
            wr16(m, a1 + 0x0Au, 0u);
        }
    }

    /* 0x142AAA bsr.w $142b44 */
    push_long(m, r, 0x00142AAEu);
    s_142B44(m, r);

done:
    /* 0x142AAE rts */
    r->a[7] = sp + 4u;
    return 0;
}
