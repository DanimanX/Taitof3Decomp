/* ROM 0x03E834: countdown/turn state of the 0x3E6xx flyer.  A live +0xD0
 * hands over to 0x03F0AC; otherwise the timer +0x88 counts down and, at zero,
 * the angle +0x38 is stepped toward the byte +0x60 (0x03A982) and the state
 * changes to 0x3E890 when the two agree.  Every exit runs the sine velocity
 * step 0x03F2B2 and the 0x03F4EA sprite tail. */
#include "gl_auto.h"

int Gl_03E834(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w, old;

    if (rd8(m, a4 + 0xD0u) != 0u)                                      /* 0x03E834 tst.b $d0(a4) ; 0x03E838 bne.w $3f0ac */
        return -1;                                /* 0x03F0AC not translated */

    old = rd16(m, a4 + 0x88u);                                         /* 0x03E83C subq.w #$1, $88(a4) */
    w = (uint16_t)(old - 1u);
    wr16(m, a4 + 0x88u, w);
    if (w != 0u && old != 0u)                                          /* 0x03E840 bhi.b $3e87e */
        goto l_3E87E;

    wr32(m, a4 + 0x04u, 0x0003E84Eu);                                  /* 0x03E842 move.l #$3e84e, $4(a4) */
    wr8(m, a4 + 0xF2u, 0u);                                            /* 0x03E84A sf.b $f2(a4) */

    push_long(m, r, 0x03E852u);                                        /* 0x03E84E jsr $3f2e8(pc) */
    Gl_03F2E8(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x38u);           /* 0x03E852 move.w $38(a4), d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;                       /* 0x03E856 move.w #$200, d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);            /* 0x03E85A move.b $60(a4), d2 */
    push_long(m, r, 0x03E864u);                                        /* 0x03E85E jsr $3a982.l */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);                            /* 0x03E864 move.w d0, $38(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
               | (uint16_t)((uint16_t)((int16_t)(r->d[0] & 0xFFFFu) >> 8)); /* 0x03E868 asr.w #$8, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
               | (uint8_t)((uint8_t)r->d[0] - rd8(m, a4 + 0x60u));     /* 0x03E86A sub.b $60(a4), d0 */
    if ((uint8_t)r->d[0] != 0u)                                        /* 0x03E86E bne.b $3e87e */
        goto l_3E87E;
    wr32(m, a4 + 0x04u, 0x0003E890u);                                  /* 0x03E870 move.l #$3e890, $4(a4) */
    wr16(m, a4 + 0x88u, 0x0028u);                                      /* 0x03E878 move.w #$28, $88(a4) */

l_3E87E:
    r->d[2] = rd32(m, a4 + 0x64u);                                     /* 0x03E87E move.l $64(a4), d2 */
    r->d[6] = 0u;                                                      /* 0x03E882 moveq #$0, d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);            /* 0x03E884 move.b $60(a4), d6 */
    push_long(m, r, 0x03E88Cu);                                        /* 0x03E888 jsr $3f2b2(pc) */
    Gl_03F2B2(m, r);
    return Gl_03F4EA(m, r);                                            /* 0x03E88C jmp $3f4ea(pc) */
}
