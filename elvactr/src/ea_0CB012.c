/* ROM 0x0CB012: one-shot gate.  If the flag word at A5+0x1C52 is still zero
 * and the timer at A5+0x1BAC has reached $480, set the flag byte to $FF and
 * fill 232 words of gfx RAM from 0x62B200 with $3008 (via 0x0C9302):
 *
 *   0CB012  tst.w  $1c52(a5) ; bne exit
 *   0CB018  cmpi.w #$480,$1bac(a5) ; blt exit
 *   0CB020  st.b   $1c52(a5)
 *   0CB024  move.w #$3008,d0 ; lea.l $62b200.l,a0 ; bsr.w $c9302
 *   0CB032  rts
 *
 * Caller 0x0CAE34 (init step of the 0x0CAE28 chain).  Only the flag byte,
 * D0's low word, A0, D1's low word and the gfx block change. */
#include "ea_auto.h"

int Ea_0CB012(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    if (rd16(m, a5 + 0x1C52u) != 0u)                      /* 0x0CB012 tst.w / bne.b */
        goto exit;
    if ((int16_t)rd16(m, a5 + 0x1BACu) < (int16_t)0x0480) /* 0x0CB018 cmpi.w / blt.b */
        goto exit;

    wr8(m, a5 + 0x1C52u, 0xFFu);                    /* 0x0CB020 st.b $1c52(a5) */
    r->d[0] = set_word(r->d[0], 0x3008u);           /* 0x0CB024 move.w #$3008,d0 */
    r->a[0] = 0x0062B200u;                          /* 0x0CB028 lea.l $62b200.l,a0 */
    push_long(m, r, 0x0CB032u);                     /* 0x0CB02E bsr.w $c9302 */
    Ea_0C9302(m, r);                                /* fills 232 words, A0 += 0x1D0+0x30, D1 = -1 */

exit:
    r->a[7] = sp + 4u;                              /* 0x0CB032 rts */
    return 0;
}
