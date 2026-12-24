/* ROM 0x0640CE: fade/decrement 0x81 words of layer RAM at 0x626280+(int16)(A5-0x7EF8) by 0x0100 per 2-frame step until the first word's 0x0F00 nibble reaches 0x0700, then return at 0x064102. */
#include "kk_auto.h"

int Kk_0640CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint16_t d0w, d1w;

    switch (r->pc) {
    case 0x064102u:                                                /* 0x064102 rts */
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;
        return 0;
    case 0x000640CEu:
        goto L_0640CE;
    case 0x000640FCu:
        r->a[7] += 2u;                                             /* 0x0640FC addq.l #$2, a7 */
        goto L_0640CE;                                             /* 0x0640FE bra.w $640ce */
    default:
        return -1;
    }

L_0640CE:
    a0 = 0x00626200u;                                              /* 0x0640CE lea.l $626200.l, a0 */
    a0 = (uint32_t)((int32_t)a0 + (int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u)); /* 0x0640D4 adda.w -$7ef8(a5), a0 */
    a0 += 0x00000080u;                                             /* 0x0640D8 adda.w #$80, a0 */
    r->a[0] = a0;

    d0w = 0x0080u;                                                 /* 0x0640DC move.w #$80, d0 */
    r->d[0] = set_word(r->d[0], d0w);

    d1w = rd16(m, a0);                                             /* 0x0640E0 move.w (a0), d1 */
    d1w &= 0x0F00u;                                                /* 0x0640E2 andi.w #$f00, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w == 0x0700u) {                                          /* 0x0640E6..0x0640EA cmpi.w #$700, d1 ; beq.b $64102 */
        r->pc = 0x00064102u;                                       /* 0x064102 rts */
        return 0;
    }

    do {
        wr16(m, a0, (uint16_t)(rd16(m, a0) - 0x0100u));            /* 0x0640EC subi.w #$100, (a0)+ */
        a0 += 2u;
        d0w = (uint16_t)(d0w - 1u);                                /* 0x0640F0 dbra d0, $640ec */
    } while (d0w != 0xFFFFu);
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);

    push_word(m, r, 0x0002u);                                      /* 0x0640F4 move.w #$2, -(a7) */
    push_long(m, r, 0x000640FCu);                                  /* 0x0640F8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
