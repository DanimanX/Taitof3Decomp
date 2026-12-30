/* ROM 0x00504E: formatted output padding/prefix/value emitter epilogue of 0x0049C8, jumping back to 0x0049DC. */
#include "pb_auto.h"

static void fill_bytes(const f3mem_t *m, uint32_t *dst, uint32_t *cnt, uint8_t ch)
{
    int16_t old_n = (int16_t)(uint16_t)*cnt;
    uint16_t w = (uint16_t)(old_n - 1);
    *cnt = set_word(*cnt, w);
    if (old_n <= 0) {
        return;
    }
    do {
        wr8(m, (*dst)++, ch);
    } while (w-- != 0u);
    *cnt = set_word(*cnt, w);
}

static void copy_bytes(const f3mem_t *m, uint32_t *dst, uint32_t *src, uint32_t *cnt)
{
    int16_t old_n = (int16_t)(uint16_t)*cnt;
    uint16_t w = (uint16_t)(old_n - 1);
    *cnt = set_word(*cnt, w);
    if (old_n <= 0) {
        return;
    }
    do {
        wr8(m, (*dst)++, rd8(m, (*src)++));
    } while (w-- != 0u);
    *cnt = set_word(*cnt, w);
}

int Pb_00504E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t a0 = r->a[0], a1 = r->a[1], a3 = r->a[3], a6 = r->a[6];
    uint16_t tbl_off;
    uint32_t target;

    d3 = set_word(d3, (uint16_t)d3 & 0x800Eu);          /* 0x00504E andi.w #$800e, d3 */
    if (((uint16_t)d3 & 0x8000u) != 0u) {               /* 0x005052 bpl.b $5064 */
        int16_t old_d2;
        int16_t prec;
        d3 &= ~0x8000u;                                 /* 0x005054 bclr #$f, d3 */
        d2 = set_word(d2, (uint16_t)d0);                /* 0x005058 move.w d0, d2 */
        old_d2 = (int16_t)(uint16_t)d2;
        prec = (int16_t)rd16(m, a6 - 2u);               /* 0x00505A sub.w -$2(a6), d2 */
        d2 = set_word(d2, (uint16_t)(old_d2 - prec));
        if (old_d2 > prec) {                            /* 0x00505E ble.b $5064 */
            d0 = set_word(d0, (uint16_t)d0 - (uint16_t)d2); /* 0x005060 sub.w d2, d0 */
            a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x005062 adda.w d2, a0 */
        }
    }

    tbl_off = rd16(m, 0x00506Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)d3); /* 0x005064 move.w $506c(pc, d3.w), d3 */
    d3 = set_word(d3, tbl_off);
    target = 0x00506Cu + (uint32_t)(int32_t)(int16_t)tbl_off; /* 0x005068 jmp $506c(pc, d3.w) */

    switch (target) {
    case 0x00507Cu:                                     /* 0x00507C */
        if ((int16_t)(uint16_t)d5 <= (int16_t)(uint16_t)d0) { /* 0x00507C..0x00507E cmp.w d0, d5 ; ble.b $50b6 */
            goto L_50B6;
        }
        d4 = set_word(d4, (uint16_t)d4 - (uint16_t)d5); /* 0x005080 sub.w d5, d4 */
        d4 = set_word(d4, (uint16_t)d4 - (uint16_t)d1); /* 0x005082 sub.w d1, d4 */
        d2 = 0x20u;                                     /* 0x005084 moveq #$20, d2 */
        fill_bytes(m, &a3, &d4, (uint8_t)d2);           /* 0x005086..0x00508C */
        copy_bytes(m, &a3, &a1, &d1);                   /* 0x005090..0x005096 */
        d5 = set_word(d5, (uint16_t)d5 - (uint16_t)d0); /* 0x00509A sub.w d0, d5 */
        d2 = 0x30u;                                     /* 0x00509C moveq #$30, d2 */
        fill_bytes(m, &a3, &d5, (uint8_t)d2);           /* 0x00509E..0x0050A4 */
        copy_bytes(m, &a3, &a0, &d0);                   /* 0x0050A8..0x0050AE */
        break;                                          /* 0x0050B2 bra.w $49dc */

    case 0x0050B6u:                                     /* 0x0050B6 */
    L_50B6:
        d4 = set_word(d4, (uint16_t)d4 - (uint16_t)d0); /* 0x0050B6 sub.w d0, d4 */
        d4 = set_word(d4, (uint16_t)d4 - (uint16_t)d1); /* 0x0050B8 sub.w d1, d4 */
        d2 = 0x20u;                                     /* 0x0050BA moveq #$20, d2 */
        fill_bytes(m, &a3, &d4, (uint8_t)d2);           /* 0x0050BC..0x0050C2 */
        copy_bytes(m, &a3, &a1, &d1);                   /* 0x0050C6..0x0050CC */
        copy_bytes(m, &a3, &a0, &d0);                   /* 0x0050D0..0x0050D6 */
        break;                                          /* 0x0050DA bra.w $49dc */

    case 0x0050DEu:                                     /* 0x0050DE */
        d4 = set_word(d4, (uint16_t)d4 - (uint16_t)d0); /* 0x0050DE sub.w d0, d4 */
        d4 = set_word(d4, (uint16_t)d4 - (uint16_t)d1); /* 0x0050E0 sub.w d1, d4 */
        copy_bytes(m, &a3, &a1, &d1);                   /* 0x0050E2..0x0050E8 */
        d2 = 0x30u;                                     /* 0x0050EC moveq #$30, d2 */
        fill_bytes(m, &a3, &d4, (uint8_t)d2);           /* 0x0050EE..0x0050F4 */
        copy_bytes(m, &a3, &a0, &d0);                   /* 0x0050F8..0x0050FE */
        break;                                          /* 0x005102 bra.w $49dc */

    case 0x005106u:                                     /* 0x005106 */
        if ((int16_t)(uint16_t)d5 <= (int16_t)(uint16_t)d0) { /* 0x005106..0x005108 cmp.w d0, d5 ; ble.b $5140 */
            goto L_5140;
        }
        d4 = set_word(d4, (uint16_t)d4 - (uint16_t)d5); /* 0x00510A sub.w d5, d4 */
        d4 = set_word(d4, (uint16_t)d4 - (uint16_t)d1); /* 0x00510C sub.w d1, d4 */
        copy_bytes(m, &a3, &a1, &d1);                   /* 0x00510E..0x005114 */
        d5 = set_word(d5, (uint16_t)d5 - (uint16_t)d0); /* 0x005118 sub.w d0, d5 */
        d2 = 0x30u;                                     /* 0x00511A moveq #$30, d2 */
        fill_bytes(m, &a3, &d5, (uint8_t)d2);           /* 0x00511C..0x005122 */
        copy_bytes(m, &a3, &a0, &d0);                   /* 0x005126..0x00512C */
        d2 = 0x20u;                                     /* 0x005130 moveq #$20, d2 */
        fill_bytes(m, &a3, &d4, (uint8_t)d2);           /* 0x005132..0x005138 */
        break;                                          /* 0x00513C bra.w $49dc */

    case 0x005140u:                                     /* 0x005140 */
    L_5140:
        d4 = set_word(d4, (uint16_t)d4 - (uint16_t)d0); /* 0x005140 sub.w d0, d4 */
        d4 = set_word(d4, (uint16_t)d4 - (uint16_t)d1); /* 0x005142 sub.w d1, d4 */
        copy_bytes(m, &a3, &a1, &d1);                   /* 0x005144..0x00514A */
        copy_bytes(m, &a3, &a0, &d0);                   /* 0x00514E..0x005154 */
        d2 = 0x20u;                                     /* 0x005158 moveq #$20, d2 */
        fill_bytes(m, &a3, &d4, (uint8_t)d2);           /* 0x00515A..0x005160 */
        break;                                          /* 0x005164 bra.w $49dc */

    default:
        return -1;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[3] = a3;
    r->pc = 0x000049DCu;                                /* bra.w $49dc */
    return 0;
}
