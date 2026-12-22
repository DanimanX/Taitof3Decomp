/* ROM 0x006506: advance animation sprite frame pointer A1 when timer A2+0x62 reaches (A4), select facing X-offset A2+0x1C, and tail-jump to Kk_0075F8. */
#include "kk_auto.h"

int Kk_006506(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w, xw;
    int facing_right;

    d0w = rd16(m, a4);                                             /* 0x006506 move.w (a4),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w <= (int16_t)rd16(m, a2 + 0x62u)) {            /* 0x00650A..0x00650E cmp.w $62(a2),d0 ; bgt.b $6524 */
        a1 += 0x0Eu;                                               /* 0x006510 lea.l $e(a1),a1 */
        r->d[7] = 0u;                                              /* 0x006514 moveq #$0,d7 */
        wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x01u));      /* 0x006516 bclr.b #$0,$3(a2) */
        if ((int16_t)rd16(m, a1) < 0) {                            /* 0x00651C..0x00651E tst.w (a1) ; bpl.b $6524 */
            a1 = rd32(m, a1 + 2u);                                 /* 0x006520 movea.l $2(a1),a1 */
        }
    }
    r->a[1] = a1;

    facing_right = (rd8(m, a2 + 0x0Cu) & 0x01u) != 0u;             /* 0x006524..0x00652A btst.b #$0,$c(a2) ; beq.b $6548 */
    wr16(m, a2 + 0x1Cu, rd16(m, a1 + 8u));                         /* 0x00652C/0x006548 move.w $8(a1),$1c(a2) */
    d0w = (uint16_t)(rd16(m, a5 + 0x615Eu) + 0x00A0u);             /* 0x006532..0x006536 / 0x00654E..0x006552 */
    r->d[0] = set_word(r->d[0], d0w);
    xw = rd16(m, a2 + 4u);                                         /* 0x00653A/0x006556 cmp.w $4(a2),d0 */
    if (facing_right) {
        if ((int16_t)d0w > (int16_t)xw) {                          /* 0x00653E ble.b $6562 */
            wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x0Au));              /* 0x006540 move.w $a(a1),$1c(a2) ; 0x006546 bra.b $6562 */
        }
    } else if ((int16_t)d0w <= (int16_t)xw) {                      /* 0x00655A bgt.b $6562 */
        wr16(m, a2 + 0x1Cu, rd16(m, a1 + 0x0Au));                  /* 0x00655C move.w $a(a1),$1c(a2) */
    }

    r->a[0] = rd32(m, a2 + 0xAAu);                                 /* 0x006562 movea.l $aa(a2),a0 */
    return Kk_0075F8(m, r);                                        /* 0x006566 jmp $75f8(pc) */
}
