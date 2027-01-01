/* ROM 0x09BCB6: center sprite A4->+4->+4 by its tile dimensions (bytes 1,0 of *(a0)) and queue via Pb_08A5E2 unless A5+0x30FE is nonzero. */
#include "pb_auto.h"

int Pb_09BCB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x30FEu) == 0u) {               /* 0x09BCB6..0x09BCBA tst.b $30fe(a5) ; bne.w $9bd08 */
        uint32_t a0 = rd32(m, a4 + 4u);             /* 0x09BCBE movea.l $4(a4), a0 */
        uint32_t a1;
        uint16_t d0w, d1w;
        int rc;

        a0 = rd32(m, a0 + 4u);                      /* 0x09BCC2 movea.l $4(a0), a0 */
        a1 = rd32(m, a0);                           /* 0x09BCC6 movea.l (a0), a1 */
        d0w = (uint16_t)rd8(m, a1 + 1u);            /* 0x09BCC8..0x09BCCC move.b $1(a1), d0 ; andi.w #$ff, d0 */
        d0w = (uint16_t)(d0w + 1u);                 /* 0x09BCD0 addq.w #$1, d0 */
        d0w = (uint16_t)(d0w << 3);                 /* 0x09BCD2 lsl.w #$3, d0 */
        d0w = (uint16_t)(-(int16_t)d0w);            /* 0x09BCD4 neg.w d0 */
        d0w = (uint16_t)(d0w + rd16(m, a4 + 8u));   /* 0x09BCD6 add.w $8(a4), d0 */

        d1w = (uint16_t)rd8(m, a1);                 /* 0x09BCDA..0x09BCDC move.b (a1), d1 ; andi.w #$ff, d1 */
        d1w = (uint16_t)(d1w + 1u);                 /* 0x09BCE0 addq.w #$1, d1 */
        d1w = (uint16_t)(d1w << 4);                 /* 0x09BCE2 lsl.w #$4, d1 */
        d1w = (uint16_t)(-(int16_t)d1w);            /* 0x09BCE4 neg.w d1 */
        d1w = (uint16_t)(d1w + rd16(m, a4 + 0x0Cu));/* 0x09BCE6 add.w $c(a4), d1 */

        r->a[0] = a0;
        r->a[1] = a1;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);

        push_word(m, r, 0x0003u);                   /* 0x09BCEA move.w #$3, -(a7) */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x09BCEE move.w d2, -(a7) */
        push_word(m, r, rd16(m, a0 + 8u));          /* 0x09BCF0 move.w $8(a0), -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09BCF4 move.w #$0, -(a7) */
        push_word(m, r, d1w);                       /* 0x09BCF8 move.w d1, -(a7) */
        push_word(m, r, d0w);                       /* 0x09BCFA move.w d0, -(a7) */
        push_long(m, r, rd32(m, a0));               /* 0x09BCFC move.l (a0), -(a7) */
        push_long(m, r, 0x0009BD04u);               /* 0x09BCFE jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 0x10u;                           /* 0x09BD04 lea.l $10(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x09BD08 rts */
    return 0;
}
