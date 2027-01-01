/* ROM 0x09DC56: task state flashing sprite/prompt and transitioning to 09DCBC after 32 frames. */
#include "pb_auto.h"

int Pb_09DC56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d0w;
    uint16_t cnt;
    int rc;

    d0w = rd16(m, a4 + 0x28u);                      /* 0x09DC56 move.w $28(a4), d0 */
    d0w &= 0x0010u;                                 /* 0x09DC5A andi.w #$10, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if (d0w != 0u) {                                /* 0x09DC5E bne.b $9dc94 */
        goto L_09DC94;
    }
    if (rd8(m, a5 + 0x3106u) != 0u) {               /* 0x09DC60 tst.b $3106(a5) ; 0x09DC64 bne.b $9dc94 */
        goto L_09DC94;
    }
    if (rd8(m, a5 + 0x30FEu) != 0u) {               /* 0x09DC66 tst.b $30fe(a5) ; 0x09DC6A bne.b $9dc94 */
        goto L_09DC94;
    }

    push_word(m, r, 0x0001u);                       /* 0x09DC6C move.w #$1, -(a7) */
    push_word(m, r, 0x01D0u);                       /* 0x09DC70 move.w #$1d0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09DC74 move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09DC78 move.w #$0, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x09DC7C move.w #$8, -(a7) */
    push_word(m, r, 0x0014u);                       /* 0x09DC80 move.w #$14, -(a7) */
    push_long(m, r, 0x00017DAEu);                   /* 0x09DC84 move.l #$17dae, -(a7) */
    push_long(m, r, 0x0009DC90u);                   /* 0x09DC8A jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) return rc;
    r->a[7] += 16u;                                 /* 0x09DC90 lea.l $10(a7), a7 */

L_09DC94:
    cnt = (uint16_t)(rd16(m, a4 + 0x28u) + 1u);     /* 0x09DC94 addq.w #$1, $28(a4) */
    wr16(m, a4 + 0x28u, cnt);
    if ((int16_t)cnt < 0x0020) {                    /* 0x09DC98 cmpi.w #$20, $28(a4) ; 0x09DC9E blt.b $9dc4e */
        r->pc = 0x0009DC4Eu;
        return 0;
    }

    push_word(m, r, 0x0025u);                       /* 0x09DCA0 move.w #$25, -(a7) */
    push_long(m, r, 0x0009DCAAu);                   /* 0x09DCA4 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x09DCAA lea.l $2(a7), a7 */
    wr16(m, a5 - 0x03F6u, 0x0001u);                 /* 0x09DCAE move.w #$1, -$3f6(a5) */
    wr32(m, a6, 0x0009DCBCu);                       /* 0x09DCB4 move.l #$9dcbc, (a6) */
    r->pc = 0x0009DCBAu;                            /* 0x09DCBA rts */
    return 0;
}
