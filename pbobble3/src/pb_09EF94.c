/* ROM 0x09EF94: draw 8 paired icon and number sprites via Pb_08A5E2 when 0x310E(A5)==0. */
#include "pb_auto.h"

int Pb_09EF94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2;
    uint16_t d0w, d1w, d2w, d7w;
    int rc;

    if (rd8(m, a5 + 0x310Eu) != 0u) {              /* 0x09EF94..0x09EF98 tst.b $310e(a5) ; bne.w $9f008 */
        r->a[7] += 4u;                              /* 0x09F008 rts */
        return 0;
    }

    a0 = 0x0009F00Au;                               /* 0x09EF9C lea.l $9f00a.l, a0 */
    a1 = 0x0009F02Au;                               /* 0x09EFA2 lea.l $9f02a.l, a1 */
    a2 = 0x0009F03Au;                               /* 0x09EFA8 lea.l $9f03a.l, a2 */
    d7w = 0u;                                       /* 0x09EFAE move.w #$0, d7 */

    for (;;) {
        d0w = rd16(m, a2); a2 += 2u;                /* 0x09EFB2 move.w (a2)+, d0 */
        d1w = rd16(m, a2); a2 += 2u;                /* 0x09EFB4 move.w (a2)+, d1 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->a[2] = a2;

        push_word(m, r, 0x0008u);                   /* 0x09EFB6 move.w #$8, -(a7) */
        push_word(m, r, rd16(m, a1)); a1 += 2u;     /* 0x09EFBA move.w (a1)+, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09EFBC move.w #$0, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09EFC0 move.w #$0, -(a7) */
        push_word(m, r, d1w);                       /* 0x09EFC4 move.w d1, -(a7) */
        push_word(m, r, d0w);                       /* 0x09EFC6 move.w d0, -(a7) */
        push_long(m, r, rd32(m, a0)); a0 += 4u;     /* 0x09EFC8 move.l (a0)+, -(a7) */
        r->a[0] = a0;
        r->a[1] = a1;
        push_long(m, r, 0x0009EFD0u);               /* 0x09EFCA jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 16u;                             /* 0x09EFD0 lea.l $10(a7), a7 */

        d0w = (uint16_t)(d0w - 8u);                 /* 0x09EFD4 subq.w #$8, d0 */
        d1w = (uint16_t)(d1w - 8u);                 /* 0x09EFD6 subq.w #$8, d1 */
        d2w = 0u;                                   /* 0x09EFD8 move.w #$0, d2 */
        d2w = (uint16_t)(d2w + d7w);                /* 0x09EFDC add.w d7, d2 */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);

        push_word(m, r, d2w);                       /* 0x09EFDE move.w d2, -(a7) */
        push_word(m, r, 0x01A2u);                   /* 0x09EFE0 move.w #$1a2, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09EFE4 move.w #$0, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09EFE8 move.w #$0, -(a7) */
        push_word(m, r, d1w);                       /* 0x09EFEC move.w d1, -(a7) */
        push_word(m, r, d0w);                       /* 0x09EFEE move.w d0, -(a7) */
        push_long(m, r, 0x0001F06Au);               /* 0x09EFF0 move.l #$1f06a, -(a7) */
        push_long(m, r, 0x0009EFFCu);               /* 0x09EFF6 jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 16u;                             /* 0x09EFFC lea.l $10(a7), a7 */

        d7w = (uint16_t)(d7w + 1u);                 /* 0x09F000 addq.w #$1, d7 */
        if ((int16_t)d7w >= 8) {                    /* 0x09F002..0x09F006 cmpi.w #$8, d7 ; blt.b $9efb2 */
            break;
        }
    }
    r->d[7] = set_word(r->d[7], d7w);

    r->a[7] += 4u;                                  /* 0x09F008 rts */
    return 0;
}
