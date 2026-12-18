/* ROM 0x029C6E: compute fade brightness from sine angle D7.w via Kk_02A182 and queue two 5-color palette fades via Kk_029FEE. */
#include "kk_auto.h"

int Kk_029C6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0w, d2w;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                /* 0x029C6E move.w d7,d0 */
    push_long(m, r, 0x00029C76u);                                  /* 0x029C70 jsr $2a182.l */
    if (Kk_02A182(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)((uint16_t)r->d[0] >> 6);                      /* 0x029C76 lsr.w #$6,d0 */
    d0w = (uint16_t)(-(int16_t)d0w + 0x0100);                      /* 0x029C78..0x029C7A neg.w d0 ; addi.w #$100,d0 */
    if (d0w > 0x00FFu) {                                           /* 0x029C7E..0x029C84 cmpi.w #$ff,d0 ; bls.b $29c88 */
        d0w = 0x00FFu;
    }

    d2w = d0w;                                                     /* 0x029C88 move.w d0,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], 0x3804u);                          /* 0x029C8A move.w #$3804,d0 */
    r->a[0] = 0x00028A04u;                                         /* 0x029C8E lea.l $28a04(pc),a0 */
    r->d[1] = 4u;                                                  /* 0x029C92 moveq #$4,d1 */
    r->a[1] = a6 - 0x80u;                                          /* 0x029C94 lea.l -$80(a6),a1 */
    push_long(m, r, 0x00029C9Cu);                                  /* 0x029C98 jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) {
        return -1;
    }

    d2w = (uint16_t)(r->d[2] & 0xFFFFu);
    d2w >>= 1;                                                     /* 0x029C9C lsr.w #$1,d2 */
    d0w = d2w >> 3;                                                /* 0x029C9E..0x029CA0 move.w d2,d0 ; lsr.w #$3,d0 */
    d2w = (uint16_t)(d2w + d0w);                                   /* 0x029CA2 add.w d0,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], 0x3818u);                          /* 0x029CA4 move.w #$3818,d0 */
    r->a[0] = 0x00028A0Eu;                                         /* 0x029CA8 lea.l $28a0e(pc),a0 */
    r->d[1] = 4u;                                                  /* 0x029CAC moveq #$4,d1 */
    r->a[1] = a6 - 0x40u;                                          /* 0x029CAE lea.l -$40(a6),a1 */
    return Kk_029FEE(m, r);                                        /* 0x029CB2 jmp $29fee(pc) */
}
