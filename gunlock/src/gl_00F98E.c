/* ROM 0x00F98E: rasterize horizontal edge spans across D7+1 vertices from (A4)+ into line buffer A2 using color index table A3. */
#include "gl_auto.h"

static int do_divs_w(int32_t dividend, int16_t divisor, uint32_t *reg)
{
    if (divisor == 0)
        return -1;
    int32_t q = dividend / (int32_t)divisor;
    int32_t rem = dividend % (int32_t)divisor;
    if (q < -32768 || q > 32767)
        return 1; /* V=1, reg unchanged */
    *reg = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
    return 0;
}

int Gl_00F98E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d5w = (uint16_t)r->d[5];
    uint16_t d6w = (uint16_t)r->d[6];
    uint16_t d7w = (uint16_t)r->d[7];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    int16_t div_res;

    /* 0x00F98E: initial vertex scan until first on-screen or clamped vertex */
    for (;;) {
        d1 = rd32(m, a4) - a1;                              /* 0x00F98E..00F990 */
        a4 += 4u;
        int16_t den = (int16_t)rd16(m, a4);                 /* 0x00F992 */
        a4 += 2u;
        div_res = (int16_t)do_divs_w((int32_t)d1, den, &d1);
        if (div_res < 0)
            return -1;
        if (div_res != 0) {                                 /* 0x00F994 bvs.b $f9b8 */
            a4 += 2u;                                       /* 0x00F9B8 addq.l #$2, a4 */
            if (d7w-- == 0u)                                /* 0x00F9BA dbra d7, $f98e */
                goto done;
            continue;
        }
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + d4w));  /* 0x00F996 add.w d4, d1 */
        if ((uint16_t)d1 >= d5w) {                          /* 0x00F998..00F99A cmp.w d5, d1 ; bcc $f9c2 */
            goto clamp_start;
        }
        d3 = set_word(d3, (uint16_t)d1);                    /* 0x00F99C move.w d1, d3 */
        a4 += 2u;                                           /* 0x00F99E addq.l #$2, a4 */
        if (d7w-- == 0u)                                    /* 0x00F9A0 dbra d7, $f9fa */
            goto done;
        goto main_loop;
    }

clamp_start:
    /* 0x00F9C2..00F9DC */
    for (;;) {
        uint16_t diff = (uint16_t)((uint16_t)d1 - d4w);     /* 0x00F9C2 sub.w d4, d1 */
        d1 = set_word(d1, diff);
        if ((diff & 0x8000u) != 0u) {                       /* 0x00F9C4 bmi.b $f9d4 */
            d3 = 0u;                                        /* 0x00F9D4 moveq #$0, d3 */
        } else {
            d3 = set_word(d3, 0x00DFu);                     /* 0x00F9C6 move.w #$df, d3 */
        }
        a4 += 2u;                                           /* 0x00F9CA / 0x00F9D6 addq.l #$2, a4 */
        if (d7w-- == 0u)                                    /* 0x00F9CC / 0x00F9D8 dbra d7, $f9a8 */
            goto done;

        /* 0x00F9A8 */
        d1 = rd32(m, a4) - a1;                              /* 0x00F9A8..00F9AA */
        a4 += 4u;
        int16_t den = (int16_t)rd16(m, a4);                 /* 0x00F9AC */
        a4 += 2u;
        div_res = (int16_t)do_divs_w((int32_t)d1, den, &d1);
        if (div_res < 0)
            return -1;
        if (div_res != 0) {                                 /* 0x00F9AE bvs.b $f9b8 */
            a4 += 2u;                                       /* 0x00F9B8 */
            if (d7w-- == 0u)                                /* 0x00F9BA */
                goto done;
            /* restarts at 0x00F98E */
            for (;;) {
                d1 = rd32(m, a4) - a1;
                a4 += 4u;
                int16_t den2 = (int16_t)rd16(m, a4);
                a4 += 2u;
                div_res = (int16_t)do_divs_w((int32_t)d1, den2, &d1);
                if (div_res < 0)
                    return -1;
                if (div_res != 0) {
                    a4 += 2u;
                    if (d7w-- == 0u)
                        goto done;
                    continue;
                }
                d1 = set_word(d1, (uint16_t)((uint16_t)d1 + d4w));
                if ((uint16_t)d1 >= d5w)
                    break;
                d3 = set_word(d3, (uint16_t)d1);
                a4 += 2u;
                if (d7w-- == 0u)
                    goto done;
                goto main_loop;
            }
            continue;
        }
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + d4w));  /* 0x00F9B0 */
        if ((uint16_t)d1 >= d5w)                            /* 0x00F9B2..0x00F9B4 */
            continue;
        goto cmp_d3_d1;                                     /* 0x00F9B6 bra.b $fa08 */
    }

main_loop:
    for (;;) {
        d1 = rd32(m, a4) - a1;                              /* 0x00F9FA..00F9FC */
        a4 += 4u;
        int16_t den = (int16_t)rd16(m, a4);                 /* 0x00F9FE */
        a4 += 2u;
        div_res = (int16_t)do_divs_w((int32_t)d1, den, &d1);
        if (div_res < 0)
            return -1;
        if (div_res != 0)                                   /* 0x00FA00 bvs.b $f9f6 */
            goto done;

        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + d4w));  /* 0x00FA02 add.w d4, d1 */
        if ((uint16_t)d1 >= d5w) {                          /* 0x00FA04..0x00FA06 cmp.w d5, d1 ; bcc $f9e0 */
            if ((int16_t)(uint16_t)d1 <= (int16_t)d4w) {    /* 0x00F9E0..0x00F9E2 cmp.w d4, d1 ; ble $f9f0 */
                d1 = 0xFFFFFFFFu;                           /* 0x00F9F0 moveq #$ff, d1 */
                if ((uint16_t)d3 == (uint16_t)d1)           /* 0x00F9F2..0x00F9F4 cmp.w d3, d1 ; bne $fa0c */
                    goto done;
            } else {
                d1 = set_word(d1, 0x00E0u);                 /* 0x00F9E4 move.w #$e0, d1 */
                if ((uint16_t)d3 == (uint16_t)d1)           /* 0x00F9E8..0x00F9EA cmp.w d3, d1 ; bne $fa0c */
                    goto done;
            }
            goto check_dir;
        }

cmp_d3_d1:
        if ((uint16_t)d1 == (uint16_t)d3) {                 /* 0x00FA08..0x00FA0A cmp.w d3, d1 ; beq $fa62 */
            a4 += 2u;                                       /* 0x00FA62 addq.l #$2, a4 */
            if (d7w-- == 0u)                                /* 0x00FA64 dbra d7, $f9fa */
                goto done;
            continue;
        }

check_dir:
        if ((int16_t)(uint16_t)d1 < (int16_t)(uint16_t)d3) { /* 0x00FA0C blt.b $fa38 */
            uint16_t col_idx = rd16(m, a4);                 /* 0x00FA38 move.w (a4)+, d2 */
            a4 += 2u;
            d2 = set_word(d2, col_idx);
            uint16_t d0w = (uint16_t)(d6w - (uint16_t)d3);  /* 0x00FA3A..0x00FA3C */
            a0 = a2 + 2u + (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 2); /* 0x00FA3E */
            uint16_t tbl_val = rd16(m, a3 + (uint32_t)((int32_t)(int16_t)col_idx * 2));
            do {
                d0w &= 0x01FFu;                             /* 0x00FA42 andi.w #$1ff, d0 */
                a0 -= 2u;                                   /* 0x00FA46 move.w d0, -(a0) */
                wr16(m, a0, d0w);
                d0w = (uint16_t)(d0w + 1u);                 /* 0x00FA48 addq.w #$1, d0 */
                wr8(m, a0 + 0x0388u, (uint8_t)col_idx);     /* 0x00FA4A move.b d2, $388(a0) */
                wr16(m, a0 + 0x01C4u, tbl_val);             /* 0x00FA4E move.w (a3, d2.w*2), $1c4(a0) */
                d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x00FA54 subq.w #$1, d3 */
            } while ((uint16_t)d3 != (uint16_t)d1);         /* 0x00FA56..0x00FA58 */
            d0 = set_word(d0, d0w);
        } else {
            uint16_t col_idx = rd16(m, a4);                 /* 0x00FA0E move.w (a4)+, d2 */
            a4 += 2u;
            d2 = set_word(d2, col_idx);
            uint16_t d0w = (uint16_t)(d6w - (uint16_t)d3);  /* 0x00FA10..0x00FA12 */
            a0 = a2 + (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 2); /* 0x00FA14 */
            uint16_t tbl_val = rd16(m, a3 + (uint32_t)((int32_t)(int16_t)col_idx * 2));
            do {
                wr8(m, a0 + 0x0388u, (uint8_t)col_idx);     /* 0x00FA18 move.b d2, $388(a0) */
                wr16(m, a0 + 0x01C4u, tbl_val);             /* 0x00FA1C move.w (a3, d2.w*2), $1c4(a0) */
                d0w &= 0x01FFu;                             /* 0x00FA22 andi.w #$1ff, d0 */
                wr16(m, a0, d0w);                           /* 0x00FA26 move.w d0, (a0)+ */
                a0 += 2u;
                d0w = (uint16_t)(d0w - 1u);                 /* 0x00FA28 subq.w #$1, d0 */
                d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 1u)); /* 0x00FA2A addq.w #$1, d3 */
            } while ((uint16_t)d3 != (uint16_t)d1);         /* 0x00FA2C..0x00FA2E */
            d0 = set_word(d0, d0w);
        }

        if (d7w-- == 0u)                                    /* 0x00FA30 / 0x00FA5A dbra d7, $f9fa */
            goto done;
    }

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] += 4u;                                          /* 0x00FA6C rts */
    return 0;
}
