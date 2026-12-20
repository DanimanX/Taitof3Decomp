/* ROM 0x040060: fill 0xE0 words at 0x626200 + (int16_t)(A5-0x7EF8) from 0x62623E or 0x6263C0 (by A5-0x7EFA), load 0x620500.w into D0, then fall through to Kk_04008A (yields at 0x000A86). */
#include "kk_auto.h"

int Kk_040060(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t fill;
    uint16_t d7w;

    if (r->pc != 0x00040060u) {
        return -1;
    }

    r->d[5] = 0x0000003Eu;                                         /* 0x040060 moveq #$3e, d5 */
    if (rd8(m, a5 - 0x7EFAu) != 0u) {                              /* 0x040062 tst.b -$7efa(a5) ; 0x040066 beq.b $4006c */
        r->d[5] = set_word(r->d[5], 0x01C0u);                      /* 0x040068 move.w #$1c0, d5 */
    }
    a0 = 0x00626200u;                                              /* 0x04006C lea.l $626200.l, a0 */
    fill = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)r->d[5]);      /* 0x040072 move.w (a0, d5.w), d5 */
    r->d[5] = set_word(r->d[5], fill);
    d7w = 0x00DFu;                                                 /* 0x040076 move.w #$df, d7 */
    a0 = (uint32_t)(a0 + (int32_t)(int16_t)rd16(m, a5 - 0x7EF8u)); /* 0x04007A adda.w -$7ef8(a5), a0 */
    do {
        wr16(m, a0, fill);                                         /* 0x04007E move.w d5, (a0)+ */
        a0 += 2u;
    } while (d7w-- != 0u);                                         /* 0x040080 dbra d7, $4007e */
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], rd16(m, 0x00620500u));             /* 0x040084 move.w $620500.l, d0 */
    return Kk_04008A(m, r);                                        /* 0x04008A..0x0400A2 -> 0x000A86 */
}
