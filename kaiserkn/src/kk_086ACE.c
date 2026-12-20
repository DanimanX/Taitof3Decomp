/* ROM 0x086ACE: task body; set A5+0x40DC=0xF0, pick A0=0x626200+(0x1C0 if A5-0x7EFA!=0 else 0x3E), then loop writing A5+0x40DC to (A0) and yielding 1 frame via jsr $A86. */
#include "kk_auto.h"

int Kk_086ACE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00086ACEu:
        goto L_086ACE;
    case 0x00086AF4u:
        goto L_086AF4;
    default:
        return -1;
    }

L_086ACE:
    wr16(m, a5 + 0x40DCu, 0x00F0u);                                /* 0x086ACE move.w #$f0, $40dc(a5) */
    r->d[5] = 0x0000003Eu;                                         /* 0x086AD4 moveq #$3e, d5 */
    if (rd8(m, a5 - 0x7EFAu) != 0u) {                              /* 0x086AD6..0x086ADA tst.b -$7efa(a5) ; beq.b $86ae0 */
        r->d[5] = set_word(r->d[5], 0x01C0u);                      /* 0x086ADC move.w #$1c0, d5 */
    }
    r->a[0] = 0x00626200u;                                         /* 0x086AE0 lea.l $626200.l, a0 */
    r->a[0] = (uint32_t)(r->a[0] + (int32_t)(int16_t)r->d[5]);     /* 0x086AE6 adda.w d5, a0 */
    goto L_086AE8;

L_086AF4:
    r->a[7] += 2u;                                                 /* 0x086AF4 addq.l #$2, a7 */
    /* 0x086AF6 bra.b $86ae8 */

L_086AE8:
    wr16(m, r->a[0], rd16(m, a5 + 0x40DCu));                       /* 0x086AE8 move.w $40dc(a5), (a0) */
    push_word(m, r, 1u);                                           /* 0x086AEC move.w #$1, -(a7) */
    push_long(m, r, 0x00086AF4u);                                  /* 0x086AF0 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
