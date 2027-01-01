/* ROM 0x09E708: queue sprite entry from object A4 via Pb_08A5E2 when A5+0x30FE and A5+0x3108 are clear. */
#include "pb_auto.h"

int Pb_09E708(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    int rc;

    if (rd8(m, a5 + 0x30FEu) != 0u) {               /* 0x09E708..0x09E70C tst.b $30fe(a5) ; bne.b $9e73a */
        goto done;
    }
    if (rd8(m, a5 + 0x3108u) != 0u) {               /* 0x09E70E..0x09E712 tst.b $3108(a5) ; bne.b $9e73a */
        goto done;
    }

    push_word(m, r, rd16(m, a4 + 0x24u));           /* 0x09E714 move.w $24(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x22u));           /* 0x09E718 move.w $22(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x20u));           /* 0x09E71C move.w $20(a4), -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09E720 move.w #$0, -(a7) */
    push_word(m, r, rd16(m, a4 + 0x0Cu));           /* 0x09E724 move.w $c(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x08u));           /* 0x09E728 move.w $8(a4), -(a7) */
    push_long(m, r, rd32(m, a4 + 0x1Cu));           /* 0x09E72C move.l $1c(a4), -(a7) */
    push_long(m, r, 0x0009E736u);                   /* 0x09E730 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x09E736 lea.l $10(a7), a7 */

done:
    r->a[7] += 4u;                                  /* 0x09E73A rts */
    return 0;
}
