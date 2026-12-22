/* ROM 0x0004E4: IRQ2 VBlank handler; validate stack/PC, run 0x096C9C/0x00054E/0x002BF0, wait on 0x408113, run 0x000746, and restore regs up to RTE. */
#include "kk_auto.h"

int Kk_0004E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;
    uint16_t d0w;
    int i;

    switch (r->pc) {
    case 0x000004E4u:
        goto L_0004E4;
    default:
        return -1;
    }

L_0004E4:
    /* 0x0004E4  st.b $408112.l */
    wr8(m, 0x00408112u, 0xFFu);
    /* 0x0004EA  clr.b $408113.l */
    wr8(m, 0x00408113u, 0x00u);
    /* 0x0004F0  movem.l d0-d7/a0-a6, -(a7) */
    for (i = 6; i >= 0; i--)
        push_long(m, r, r->a[i]);
    for (i = 7; i >= 0; i--)
        push_long(m, r, r->d[i]);
    /* 0x0004F4..0x000502  cmpa.l #$400000, a7 ; bcs $546 ; cmpa.l #$417ffe, a7 ; bcc $546 */
    if (r->a[7] < 0x00400000u || r->a[7] >= 0x00417FFEu) {
        /* `reset` only pulses the RESET line of the external devices: no RAM or register changes. */
        r->pc = 0x0000F2u;                                         /* 0x000546 reset ; 0x000548 jmp $f2.l (cold boot) */
        return 0;
    }
    /* 0x000504  move.l $3e(a7), d0 */
    d0 = rd32(m, r->a[7] + 0x3Eu);
    r->d[0] = d0;
    /* 0x000508..0x000516  cmpi.l #$0, d0 ; bcs $546 ; cmpi.l #$1fff8e, d0 ; bcc $546 */
    if (d0 >= 0x001FFF8Eu) {
        /* `reset` only pulses the RESET line of the external devices: no RAM or register changes. */
        r->pc = 0x0000F2u;                                         /* 0x000546 reset ; 0x000548 jmp $f2.l (cold boot) */
        return 0;
    }
    /* 0x000518  lea.l $410000.l, a5 */
    r->a[5] = 0x00410000u;
    /* 0x00051E  jsr $96c9c.l */
    push_long(m, r, 0x00000524u);
    if (Kk_096C9C(m, r) != 0)
        return -1;
    /* 0x000524  jsr $54e(pc) */
    push_long(m, r, 0x00000528u);
    if (Kk_00054E(m, r) != 0)
        return -1;
    /* 0x000528  jsr $2bf0.w */
    push_long(m, r, 0x0000052Cu);
    if (Kk_002BF0(m, r) != 0)
        return -1;
    /* 0x00052C  move.w #$2000, d0 */
    d0w = 0x2000u;
    /* 0x000530  tst.b -$7eed(a5) ; 0x000534  dbne d0, $530 */
    for (;;) {
        if (rd8(m, r->a[5] - 0x7EEDu) != 0u)
            break;
        d0w = (uint16_t)(d0w - 1u);
        if (d0w == 0xFFFFu)
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x000538  st.b -$7ef0(a5) */
    wr8(m, r->a[5] - 0x7EF0u, 0xFFu);
    /* 0x00053C  jsr $746(pc) */
    push_long(m, r, 0x00000540u);
    if (Kk_000746(m, r) != 0)
        return -1;
    /* 0x000540  movem.l (a7)+, d0-d7/a0-a6 */
    for (i = 0; i <= 7; i++) {
        r->d[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    for (i = 0; i <= 6; i++) {
        r->a[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    /* 0x000544  rte (exit PC for segment harness) */
    r->pc = 0x00000544u;
    return 0;
}
