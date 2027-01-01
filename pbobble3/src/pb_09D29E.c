/* ROM 0x09D29E: draw 4-part banner row using D1/D2/D3 highlight palette via Pb_08A5E2. */
#include "pb_auto.h"

int Pb_09D29E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0, d7;

    if (rd8(m, a5 + 0x3104u) != 0u) {               /* 0x09D29E..0x09D2A2 tst.b $3104(a5) ; bne.w $9d302 */
        r->a[7] += 4u;                              /* 0x09D302 rts */
        return 0;
    }
    if (rd8(m, a5 + 0x30FEu) != 0u) {               /* 0x09D2A6..0x09D2AA tst.b $30fe(a5) ; bne.w $9d302 */
        r->a[7] += 4u;                              /* 0x09D302 rts */
        return 0;
    }

    a0 = 0x0009D304u;                               /* 0x09D2AE lea.l $9d304.l, a0 */
    if (rd16(m, 0x001FFFFEu) != 1u) {               /* 0x09D2B4..0x09D2BC cmpi.w #$1, $1ffffe.l ; beq.w $9d2c6 */
        a0 = 0x0009D314u;                           /* 0x09D2C0 lea.l $9d314.l, a0 */
    }
    r->a[0] = a0;

    d0 = 0x005Bu;                                   /* 0x09D2C6 move.w #$5b, d0 */
    d7 = 0x0000u;                                   /* 0x09D2CA move.w #$0, d7 */
    r->d[0] = set_word(r->d[0], d0);
    r->d[7] = set_word(r->d[7], d7);

    for (;;) {
        uint16_t d4 = (uint16_t)r->d[1];            /* 0x09D2CE move.w d1, d4 */
        if (d7 == (uint16_t)r->d[3]) {              /* 0x09D2D0..0x09D2D2 cmp.w d3, d7 ; bne.b $9d2d6 */
            d4 = (uint16_t)r->d[2];                 /* 0x09D2D4 move.w d2, d4 */
        }
        r->d[4] = set_word(r->d[4], d4);

        push_word(m, r, 0x0001u);                   /* 0x09D2D6 move.w #$1, -(a7) */
        push_word(m, r, d4);                        /* 0x09D2DA move.w d4, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09D2DC move.w #$0, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09D2E0 move.w #$0, -(a7) */
        push_word(m, r, d0);                        /* 0x09D2E4 move.w d0, -(a7) */
        push_word(m, r, 0x0060u);                   /* 0x09D2E6 move.w #$60, -(a7) */
        push_long(m, r, rd32(m, r->a[0]));           /* 0x09D2EA move.l (a0)+, -(a7) */
        r->a[0] += 4u;

        push_long(m, r, 0x0009D2F2u);               /* 0x09D2EC jsr $8a5e2.l */
        if (Pb_08A5E2(m, r) != 0) {
            return -1;
        }
        r->a[7] += 0x10u;                           /* 0x09D2F2 lea.l $10(a7), a7 */

        d0 = (uint16_t)(d0 + 0x0018u);              /* 0x09D2F6 addi.w #$18, d0 */
        d7 = (uint16_t)(d7 + 1u);                   /* 0x09D2FA addq.w #$1, d7 */
        r->d[0] = set_word(r->d[0], d0);
        r->d[7] = set_word(r->d[7], d7);
        if ((int16_t)d7 >= 4) {                     /* 0x09D2FC..0x09D300 cmpi.w #$4, d7 ; blt.b $9d2ce */
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x09D302 rts */
    return 0;
}
