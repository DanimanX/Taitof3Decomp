/* ROM 0x005766: spawn the two halves of the object's "shadow" sprite. Unless
 * A5-0x60B6 is already busy, it stages the same 5-word record twice in the
 * A5-0x60C6..-0x60C0 block (position from A4+0x5C / A4+0x46+0x10 / A4+0x4A,
 * command 0x0037 then 0x0038), calling 0x393C after each, then re-arms the
 * object on the handler at A5+0x4E18:
 *
 *   005766  tst.w -$60b6(a5) ; bne rts
 *   00576C  -$60c0(a5) = $5c(a4) ; D0 = $46(a4)+0x10 ; -$60c6(a5) = D0.w
 *           -$60c4(a5) = $4a(a4) ; -$60c2(a5) = 0x37 ; jsr 0x393C
 *   005790  same with -$60c2(a5) = 0x38 ; jsr 0x393C
 *   0057B4  $1c(a4) = *(a5+0x4e18) ; clr.w $44(a4)
 */
#include "ea_auto.h"

int Ea_005766(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];

    if (rd16(m, a5 - 0x60B6u) != 0u) {          /* 0x005766 tst.w ; 0x00576A bne */
        r->a[7] += 4u;                          /* 0x0057BE rts */
        return 0;
    }

    wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x005Cu)); /* 0x00576C */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x0046u) + 0x0010u);
    r->d[0] = d0;                               /* 0x005772..0x005776 */
    wr16(m, a5 - 0x60C6u, (uint16_t)d0);        /* 0x00577A */
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x004Au)); /* 0x00577E */
    wr16(m, a5 - 0x60C2u, 0x0037u);             /* 0x005784 */
    push_long(m, r, 0x00005790u);               /* 0x00578A jsr $393c.l */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x005Cu)); /* 0x005790 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x0046u) + 0x0010u);
    r->d[0] = d0;                               /* 0x005796..0x00579A */
    wr16(m, a5 - 0x60C6u, (uint16_t)d0);        /* 0x00579E */
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x004Au)); /* 0x0057A2 */
    wr16(m, a5 - 0x60C2u, 0x0038u);             /* 0x0057A8 */
    push_long(m, r, 0x000057B4u);               /* 0x0057AE jsr $393c.l */
    if (Ea_00393C(m, r) != 0) return -1;

    wr32(m, a4 + 0x001Cu, rd32(m, a5 + 0x4E18u)); /* 0x0057B4 move.l */
    wr16(m, a4 + 0x0044u, 0u);                  /* 0x0057BA clr.w $44(a4) */
    r->a[7] += 4u;                              /* 0x0057BE rts */
    return 0;
}
