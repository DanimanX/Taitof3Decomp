/* ROM 0x0AAFC2: project and emit up to 8x32 micro-polygon sprites at A4+0xA0 from 8 base positions at A4+0x60 via 0x0AB00C, 0x02E52E, 0x02E458, and 0x0AB108. */
#include "gl_auto.h"

/* ROM 0x0AB00C: process one 32-entry micro-polygon batch at (A3) with active flags at (A6)+. */
static int sGl_0AB00C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = 0x000AB170u;                     /* 0x0AB00C lea.l $ab170(pc), a1 */
    uint16_t cnt;

    push_word(m, r, 0x001Fu);                      /* 0x0AB010 move.w #$1f, -(a7) */

    for (;;) {
        uint8_t flag;
        uint16_t d0w, d1w, d2w, d3w, d4w, d5w;
        uint32_t a1_sub;

        wr8(m, a4 + 0x15u, (uint8_t)(rd8(m, a4 + 0x15u) + 1u)); /* 0x0AB014 addq.b #$1, $15(a4) */
        flag = rd8(m, r->a[6]++);                  /* 0x0AB018 tst.b (a6)+ */
        if (flag == 0u) {                          /* 0x0AB01A bne.b $ab040 */
            uint8_t d3b = rd8(m, a4 + 0x15u) & 7u; /* 0x0AB01C..0x0AB020 */
            r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;
            if (d3b != rd8(m, a4 + 0x14u)) {       /* 0x0AB024..0x0AB028 cmp.b $14(a4), d3 ; beq $ab040 */
                a1 += 6u;                          /* 0x0AB02A addq.l #$6, a1 */
                cnt = (uint16_t)(rd16(m, r->a[7]) - 1u); /* 0x0AB02C subq.w #$1, (a7) */
                wr16(m, r->a[7], cnt);
                if ((int16_t)cnt >= 0)             /* 0x0AB02E bpl.b $ab014 */
                    continue;
                break;
            }
        }

        /* 0x0AB040 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3]); /* 0x0AB040 movem.w (a3), d0-d2 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 2u);
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[3] + 4u);
        d0w = (uint16_t)((uint16_t)r->d[0] + rd16(m, a1)); /* 0x0AB044 add.w (a1)+, d0 */
        a1 += 2u;
        d1w = (uint16_t)((uint16_t)r->d[1] + rd16(m, a1)); /* 0x0AB046 add.w (a1)+, d1 */
        a1 += 2u;
        d2w = (uint16_t)((uint16_t)r->d[2] + rd16(m, a1)); /* 0x0AB048 add.w (a1)+, d2 */
        a1 += 2u;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        wr16(m, a4 + 0x28u, d0w);                  /* 0x0AB04A movem.w d0-d2, $28(a4) */
        wr16(m, a4 + 0x2Au, d1w);
        wr16(m, a4 + 0x2Cu, d2w);

        r->a[1] = a1;
        push_long(m, r, 0x000AB056u);              /* 0x0AB050 jsr $2e52e.l */
        if (Gl_02E52E(m, r) < 0)
            return -1;

        d3w = (uint16_t)r->d[3];
        if (d3w >= 0x0400u) {                      /* 0x0AB056..0x0AB05A cmpi.w #$400, d3 ; bcc $ab034 */
            wr8(m, r->a[6] - 1u, 0u);              /* 0x0AB034 clr.b -$1(a6) */
            cnt = (uint16_t)(rd16(m, r->a[7]) - 1u); /* 0x0AB038 subq.w #$1, (a7) */
            wr16(m, r->a[7], cnt);
            if ((int16_t)cnt >= 0)                 /* 0x0AB03A bpl.b $ab014 */
                continue;
            break;
        }

        d4w = (uint16_t)rd8(m, r->a[2] + (uint32_t)(int32_t)(int16_t)d3w); /* 0x0AB05C..0x0AB05E */
        d4w = (uint16_t)((uint16_t)(-(int16_t)d4w) + 0x00FFu); /* 0x0AB062..0x0AB064 */
        d4w = (uint16_t)(d4w >> 1);                /* 0x0AB068 lsr.w #$1, d4 */
        d5w = (uint16_t)(d4w + 0x0070u);           /* 0x0AB06A..0x0AB06C */
        d1w = (uint16_t)((uint16_t)r->d[0] + d5w); /* 0x0AB070..0x0AB072 */
        d5w = (uint16_t)(d5w + d5w);               /* 0x0AB074 add.w d5, d5 */
        r->d[4] = (uint32_t)d4w;
        r->d[5] = set_word(r->d[5], d5w);
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w > d5w) {                           /* 0x0AB076..0x0AB078 cmp.w d5, d1 ; bhi $ab034 */
            wr8(m, r->a[6] - 1u, 0u);              /* 0x0AB034 clr.b -$1(a6) */
            cnt = (uint16_t)(rd16(m, r->a[7]) - 1u); /* 0x0AB038 subq.w #$1, (a7) */
            wr16(m, r->a[7], cnt);
            if ((int16_t)cnt >= 0)                 /* 0x0AB03A bpl.b $ab014 */
                continue;
            break;
        }

        d4w = (uint16_t)(d4w + 0x00A0u);           /* 0x0AB07A addi.w #$a0, d4 */
        d1w = (uint16_t)((uint16_t)r->d[2] + d4w); /* 0x0AB07E..0x0AB080 */
        d4w = (uint16_t)(d4w + d4w);               /* 0x0AB082 add.w d4, d4 */
        r->d[4] = (uint32_t)d4w;
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w > d4w) {                           /* 0x0AB084..0x0AB086 cmp.w d4, d1 ; bhi $ab034 */
            wr8(m, r->a[6] - 1u, 0u);              /* 0x0AB034 clr.b -$1(a6) */
            cnt = (uint16_t)(rd16(m, r->a[7]) - 1u); /* 0x0AB038 subq.w #$1, (a7) */
            wr16(m, r->a[7], cnt);
            if ((int16_t)cnt >= 0)                 /* 0x0AB03A bpl.b $ab014 */
                continue;
            break;
        }

        if (d3w >= 0x0100u) {                      /* 0x0AB088..0x0AB08C cmpi.w #$100, d3 ; bcs $ab092 */
            push_long(m, r, 0x000AB092u);          /* 0x0AB08E jsr $ab108(pc) */
            if (Gl_0AB108(m, r) < 0)
                return -1;
        }

        push_long(m, r, a1);                       /* 0x0AB092 move.l a1, -(a7) */
        d0w = (uint16_t)(rd8(m, a4 + 0x15u) & 0x0Fu); /* 0x0AB094..0x0AB098 */
        r->d[0] = set_word(r->d[0], d0w);
        a1_sub = rd32(m, 0x000AB230u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0AB09C */

        /* vertex 1: 0x0AB0A2..0x0AB0BC */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x28u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x2Au);
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x2Cu);
        d0w = (uint16_t)((uint16_t)r->d[0] + rd16(m, a1_sub)); a1_sub += 2u;
        d1w = (uint16_t)((uint16_t)r->d[1] + rd16(m, a1_sub)); a1_sub += 2u;
        d2w = (uint16_t)((uint16_t)r->d[2] + rd16(m, a1_sub)); a1_sub += 2u;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] = a1_sub;
        push_long(m, r, 0x000AB0B4u);              /* 0x0AB0AE jsr $2e458.l */
        if (Gl_02E458(m, r) < 0)
            return -1;
        if ((uint16_t)r->d[3] <= 0x0380u) {        /* 0x0AB0B4..0x0AB0B8 cmpi.w #$380, d3 ; bhi $ab0be */
            push_long(m, r, 0x000AB0BEu);          /* 0x0AB0BA jsr $ab108(pc) */
            if (Gl_0AB108(m, r) < 0)
                return -1;
        }

        /* vertex 2: 0x0AB0BE..0x0AB0D8 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x28u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x2Au);
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x2Cu);
        d0w = (uint16_t)((uint16_t)r->d[0] + rd16(m, a1_sub)); a1_sub += 2u;
        d1w = (uint16_t)((uint16_t)r->d[1] + rd16(m, a1_sub)); a1_sub += 2u;
        d2w = (uint16_t)((uint16_t)r->d[2] + rd16(m, a1_sub)); a1_sub += 2u;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] = a1_sub;
        push_long(m, r, 0x000AB0D0u);              /* 0x0AB0CA jsr $2e458.l */
        if (Gl_02E458(m, r) < 0)
            return -1;
        if ((uint16_t)r->d[3] <= 0x0380u) {        /* 0x0AB0D0..0x0AB0D4 cmpi.w #$380, d3 ; bhi $ab0da */
            push_long(m, r, 0x000AB0DAu);          /* 0x0AB0D6 jsr $ab108(pc) */
            if (Gl_0AB108(m, r) < 0)
                return -1;
        }

        /* vertex 3: 0x0AB0DA..0x0AB0F6 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x28u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x2Au);
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x2Cu);
        d0w = (uint16_t)((uint16_t)r->d[0] + rd16(m, a1_sub)); a1_sub += 2u;
        d1w = (uint16_t)((uint16_t)r->d[1] + rd16(m, a1_sub)); a1_sub += 2u;
        d2w = (uint16_t)((uint16_t)r->d[2] + rd16(m, a1_sub)); a1_sub += 2u;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[1] = a1_sub;
        push_long(m, r, 0x000AB0ECu);              /* 0x0AB0E6 jsr $2e458.l */
        if (Gl_02E458(m, r) < 0)
            return -1;
        if ((uint16_t)r->d[3] <= 0x0380u) {        /* 0x0AB0EC..0x0AB0F0 cmpi.w #$380, d3 ; bhi $ab0f6 */
            push_long(m, r, 0x000AB0F6u);          /* 0x0AB0F2 jsr $ab108(pc) */
            if (Gl_0AB108(m, r) < 0)
                return -1;
        }

        a1 = rd32(m, r->a[7]);                     /* 0x0AB0F6 movea.l (a7)+, a1 */
        r->a[7] += 4u;
        wr8(m, r->a[6] - 1u, 1u);                  /* 0x0AB0F8 move.b #$1, -$1(a6) */

        cnt = (uint16_t)(rd16(m, r->a[7]) - 1u);   /* 0x0AB0FE subq.w #$1, (a7) */
        wr16(m, r->a[7], cnt);
        if ((int16_t)cnt < 0)                      /* 0x0AB100 bpl.w $ab014 */
            break;
    }

    r->a[1] = a1;
    r->a[7] += 2u;                                 /* 0x0AB03C / 0x0AB104 addq.l #$2, a7 */
    r->a[7] += 4u;                                 /* 0x0AB03E / 0x0AB106 rts */
    return 0;
}

int Gl_0AAFC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    static const uint32_t ret_pcs[8] = {
        0x000AAFDCu, 0x000AAFE2u, 0x000AAFE8u, 0x000AAFEEu,
        0x000AAFF4u, 0x000AAFFAu, 0x000AB000u, 0x000AB006u
    };

    push_long(m, r, r->a[6]);                      /* 0x0AAFC2 movem.l a6, -(a7) */
    wr8(m, a4 + 0x15u, 0u);                        /* 0x0AAFC6 clr.b $15(a4) */
    r->a[2] = 0x0002EE74u;                         /* 0x0AAFCA lea.l $2ee74.l, a2 */
    r->a[3] = a4 + 0x60u;                          /* 0x0AAFD0 lea.l $60(a4), a3 */
    r->a[6] = a4 + 0xA0u;                          /* 0x0AAFD4 lea.l $a0(a4), a6 */

    for (unsigned i = 0; i < 8u; ++i) {
        if (i > 0u)
            r->a[3] += 6u;                         /* 0x0AAFDC..0x0AB000 addq.l #$6, a3 */
        push_long(m, r, ret_pcs[i]);               /* 0x0AAFD8..0x0AB002 jsr $ab00c(pc) */
        if (sGl_0AB00C(m, r) < 0)
            return -1;
    }

    r->a[6] = rd32(m, r->a[7]);                    /* 0x0AB006 movem.l (a7)+, a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x0AB00A rts */
    return 0;
}
