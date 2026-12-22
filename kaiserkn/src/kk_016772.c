/* ROM 0x016772: slide 0x016648, braking part: action 0x5D with dust until the speed is 0 */
#include "kk_auto.h"

int Kk_016772(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0167A4u: goto L_0167A4;
    default: goto L_016772;
    }
L_016772:
    wr16(m, a2 + 0x5Au, 0x005Du);                                      /* 0x016772 move.w #$5d, $5a(a2) */
    push_long(m, r, 0x01677Cu);                                        /* 0x016778 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01677C clr.w $62(a2) */
L_016780:
    if (rd32(m, a2 + 0x34u) == 0u) goto L_0167A6;                      /* 0x016780..0x016784 tst.l $34(a2) ; beq.b $167a6 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x62u));                  /* 0x016786 move.w $62(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0007u)); /* 0x01678A andi.w #$7, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_0167A0;                        /* 0x01678E bne.b $167a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x016790 move.w $4(a2), d0 */
    push_long(m, r, r->d[0]);                                          /* 0x016794 move.l d0, -(a7) */
    push_word(m, r, 0x0026u);                                          /* 0x016796 move.w #$26, -(a7) */
    push_long(m, r, 0x01679Eu);                                        /* 0x01679A jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) return -1;
    r->a[7] += 0x6u;                                                   /* 0x01679E addq.l #$6, a7 */
L_0167A0:
    push_long(m, r, 0x0167A4u);                                        /* 0x0167A0 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_0167A4:
    goto L_016780;                                                     /* 0x0167A4 bra.b $16780 */
L_0167A6:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x0167A6 clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x0167AA..0x0167AE clr.w $5e(a2) ; bra.w $153a4 */
    r->pc = 0x0153A4u; return 0;
}
