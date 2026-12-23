/* ROM 0x064098: fade/increment 0x81 words of layer RAM at 0x626280+(int16)(A5-0x7EF8) by 0x0100 per 2-frame step until the first word's 0x0F00 nibble reaches 0x0F00, then return at 0x0640CC. */
#include "kk_auto.h"

int Kk_064098(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x0640CCu) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x0640CC rts */
        r->a[7] += 4u;
        return 0;
    }

    uint32_t a0;
    uint16_t d0w, d1w;

    switch (r->pc) {
    case 0x00064098u:
        goto L_064098;
    case 0x000640C6u:
        r->a[7] += 2u;                                             /* 0x0640C6 addq.l #$2, a7 */
        goto L_064098;                                             /* 0x0640C8 bra.w $64098 */
    default:
        return -1;
    }

L_064098:
    a0 = 0x00626200u;                                              /* 0x064098 lea.l $626200.l, a0 */
    a0 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u)); /* 0x06409E adda.w -$7ef8(a5), a0 */
    a0 += 0x00000080u;                                             /* 0x0640A2 adda.w #$80, a0 */
    r->a[0] = a0;

    d0w = 0x0080u;                                                 /* 0x0640A6 move.w #$80, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    d1w = rd16(m, a0);                                             /* 0x0640AA move.w (a0), d1 */
    d1w &= 0x0F00u;                                                /* 0x0640AC andi.w #$f00, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w == 0x0F00u) {                                          /* 0x0640B0..0x0640B4 cmpi.w #$f00, d1 ; beq.b $640cc */
        r->pc = 0x000640CCu;                                       /* Stop before the return instruction. */
        return 0;
    }

    do {
        wr16(m, a0, (uint16_t)(rd16(m, a0) + 0x0100u));            /* 0x0640B6 addi.w #$100, (a0)+ */
        a0 += 2u;
        d0w = (uint16_t)(d0w - 1u);                                /* 0x0640BA dbra d0, $640b6 */
    } while (d0w != 0xFFFFu);
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);

    push_word(m, r, 0x0002u);                                      /* 0x0640BE move.w #$2, -(a7) */
    push_long(m, r, 0x000640C6u);                                  /* 0x0640C2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
