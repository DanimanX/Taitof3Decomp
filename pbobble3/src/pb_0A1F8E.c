/* ROM 0x0A1F8E: dispatch in-game sub-state 0x41F774 via jump table 0x0A1F9E. */
#include "pb_auto.h"

/* partial 0x0ACFDA: P2 (0x41F83E bit 7 set) helper (workaround for pb_0ACFDA.c passing flip=1 on 0x0AD22A/0x0AD2BE). */
static int sub_0ACFDA_ae008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae0be(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    r->d[2] = (d2w == 0xFFFFu)
        ? (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u)
        : set_word(r->d[2], d2w);
    r->a[1] = rd32(m, a1 + 4u);
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    r->d[2] = (d2w == 0xFFFFu)
        ? (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u)
        : set_word(r->d[2], d2w);
    r->a[1] = rd32(m, a1 + 4u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4));
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_flip(const f3mem_t *m, f3regs_t *r, uint8_t flip, uint32_t ret_addr)
{
    push_long(m, r, r->d[3]);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | flip;
    push_long(m, r, ret_addr);
    if (sub_0ACFDA_ae008(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_p2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d2w;
    uint8_t d3b;
    uint32_t a2;

    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    /* 0x0ACFF4 */
    push_long(m, r, 0x000ACFE2u);
    r->d[0] = set_word(r->d[0], 0x0008u);
    r->d[1] = set_word(r->d[1], 0x009Du);
    r->d[2] = set_word(r->d[2], (rd16(m, 0x0041F76Eu) == 1u) ? 0x002Bu : 0x001Bu);
    push_long(m, r, 0x000AD014u);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD01Au);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD01C */
    push_long(m, r, 0x000ACFE6u);
    a2 = 0x000AD0BAu + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 3);
    r->a[2] = a2;
    d3b = (uint8_t)(rd8(m, a0 + 0x10u) + 0x40u);
    while (d3b >= 9u) d3b = (uint8_t)(d3b - 9u);
    r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)d3b);
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 6u) + 1u));
    push_long(m, r, 0x000AD09Cu);
    sub_0ACFDA_ae092(m, r);
    d0w = rd16(m, a2 + 2u);
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
    push_long(m, r, 0x000AD0B8u);
    if (sub_0ACFDA_flip(m, r, 1u, 0x000ADFFEu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD1AC */
    push_long(m, r, 0x000ACFEAu);
    a2 = 0x000AD232u + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 1);
    r->a[2] = a2;
    d0w = 0x0014u;
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00AEu);
    d2w = (uint16_t)(rd16(m, a2) + 1u);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD22Au);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD230u);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD240 */
    push_long(m, r, 0x000ACFEEu);
    a2 = 0x000AD2C6u + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 1);
    r->a[2] = a2;
    d0w = 0x0018u;
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00C6u);
    d2w = (uint16_t)(rd16(m, a2) + 1u);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD2BEu);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD2C4u);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0A9E06: update hurry-up / danger gauge counter at A0+0x9A/0x9C. */
static int sub_0A9E06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sum = (uint32_t)rd16(m, a0 + 0x80u) + (uint32_t)rd16(m, a0 + 0x82u);
    uint16_t d0w = (sum > 0xFFFFu) ? 0xFFFFu : (uint16_t)sum;
    uint16_t d1w = (uint16_t)r->d[1];
    int rc;

    if (d0w < rd16(m, a0 + 0x9Cu)) {
        wr16(m, a0 + 0x9Cu, d0w);
        wr16(m, a0 + 0x9Au, 0u);
    }
    d0w = (uint16_t)(d0w - rd16(m, a0 + 0x9Cu));
    wr16(m, a0 + 0x9Au, d0w);
    if (d0w != 0u) {
        wr16(m, a0 + 0x9Au, (uint16_t)(d0w - 1u));
        wr16(m, a0 + 0x9Cu, (uint16_t)(rd16(m, a0 + 0x9Cu) + 1u));
    }
    wr16(m, 0x0041F7CAu, 0u);

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        d1w = 0x0094u;
        d0w = rd16(m, a0 + 0x9Cu);
        if (d0w != 0u) {
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w >= 7u) {
                d0w = (uint16_t)(d0w - 7u);
                d1w = (uint16_t)(d1w - 8u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0152u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D798u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9E94u);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w != 0u) {
                d0w = (uint16_t)(d0w - 1u);
                d1w = (uint16_t)(d1w - 8u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0154u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D792u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9EDAu);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
        }
    } else {
        d1w = 0x00A4u;
        d0w = rd16(m, a0 + 0x9Cu);
        if (d0w != 0u) {
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w >= 7u) {
                d0w = (uint16_t)(d0w - 7u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0152u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D798u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9F28u);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                d1w = (uint16_t)(d1w + 8u);
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w != 0u) {
                d0w = (uint16_t)(d0w - 1u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0154u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D792u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9F6Cu);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                d1w = (uint16_t)(d1w + 8u);
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0B497A: early-exit check when aim guide bit clear. */
static int sub_0B497A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t m72 = rd16(m, 0x0041F772u);

    if ((rd8(m, 0x0041F838u) & 0x80u) == 0u ||
        (rd8(m, 0x0040AFE4u) == 0u && m72 != 1u && m72 != 2u) ||
        (rd8(m, a0) & 0x80u) == 0u || (rd8(m, a0) & 0x08u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

/* partial 0x0A8FC4: dispatch Pb_0ACFDA for P1 and sub_0ACFDA_p2 for P2. */
static int sub_0A8FC4_p2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, 0x0041F772u);
    int rc;

    if (st == 1u || st == 2u) {
        push_long(m, r, 0x000A9020u);
        if ((rc = sub_0A9E06(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9026u);
        if ((rc = sub_0ACFDA_p2(m, r)) < 0) return rc;
        push_long(m, r, 0x000A902Cu);
        if ((rc = Pb_0ABBF2(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9030u);
        if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9036u);
        if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;
        push_long(m, r, 0x000A903Cu);
        if ((rc = sub_0B497A(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9042u);
        if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9048u);
        if ((rc = Pb_0ACD18(m, r)) < 0) return rc;
        push_long(m, r, 0x000A904Eu);
        if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9054u);
        if ((rc = Pb_0AFA34(m, r)) < 0) return rc;
        push_long(m, r, 0x000A905Au);
        if ((rc = Pb_0A9F80(m, r)) < 0) return rc;
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, 0x000A8FDEu);
    if ((rc = sub_0A9E06(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FE4u);
    if ((rc = sub_0ACFDA_p2(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FE8u);
    if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FEEu);
    if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FF4u);
    if ((rc = sub_0B497A(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FFAu);
    if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9000u);
    if ((rc = Pb_0ACD18(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9006u);
    if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A900Cu);
    if ((rc = Pb_0ABBF2(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9012u);
    if ((rc = Pb_0AFA34(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9018u);
    if ((rc = Pb_0A9F80(m, r)) < 0) return rc;
    r->a[7] += 4u;
    return 0;
}

static int call_0A8FC4(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        return Pb_0A8FC4(m, r);
    }
    return sub_0A8FC4_p2(m, r);
}

/* Helper 0x0A2156 (tail of 0x0A2150): tick round-end delay counter 0x41F7DA and run per-frame player update 0x0A2082. */
static int sub_0A2156(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    push_long(m, r, 0x000A215Cu);                   /* 0x0A2156 jsr $a5f26.l */
    if (Pb_0A5F26(m, r) < 0) return -1;

    cnt = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u);    /* 0x0A215C addi.w #$1, $41f7da.l */
    wr16(m, 0x0041F7DAu, cnt);

    if (cnt < 0x0064u) {                            /* 0x0A2164..0x0A216C */
        goto L_0A2082;
    }
    if (rd16(m, 0x00407954u) == 0u && rd16(m, 0x00407958u) == 0u && cnt < 0x00C8u) { /* 0x0A216E..0x0A2186 */
        goto L_0A2082;
    }

    if (rd16(m, 0x0041F774u) == 2u) {               /* 0x0A2188..0x0A2190 */
        push_long(m, r, 0x000A2198u);               /* 0x0A2192 jsr $a5db4.l */
        if (Pb_0A5DB4(m, r) < 0) return -1;
    } else {
        push_long(m, r, 0x000A21A2u);               /* 0x0A219C jsr $a5db4.l */
        if (Pb_0A5DB4(m, r) < 0) return -1;
        push_long(m, r, 0x000A21A8u);               /* 0x0A21A2 jsr $a5dd4.l */
        if (Pb_0A5DD4(m, r) < 0) return -1;
    }

    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A2074 clr.w $41f7da.l */
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A207A addi.w #$1, $41f774.l */

L_0A2082:
    {
        static const struct {
            int (*fn)(const f3mem_t *, f3regs_t *);
            uint32_t ret;
        } steps[] = {
            { Pb_0A905C, 0x000A2088u },
            { Pb_0A81E8, 0x000A208Eu },
            { Pb_0AFEA6, 0x000A2094u },
            { Pb_0B5072, 0x000A209Au },
            { Pb_0B2362, 0x000A20A0u },
            { call_0A8FC4, 0x000A20A6u },
            { Pb_0B462E, 0x000A20ACu },
            { Pb_0A8436, 0x000A20B2u },
            { Pb_0A829E, 0x000A20B8u },
            { Pb_0AFEA6, 0x000A20BEu },
            { Pb_0B5096, 0x000A20C4u },
            { Pb_0B2362, 0x000A20CAu },
            { call_0A8FC4, 0x000A20D0u },
            { Pb_0B462E, 0x000A20D6u },
            { Pb_0A8474, 0x000A20DCu },
            { Pb_0AA012, 0x000A20E2u },
            { Pb_0AADEC, 0x000A20E8u },
            { Pb_0A2D66, 0x000A20ECu },
        };
        int i;
        for (i = 0; i < (int)(sizeof(steps) / sizeof(steps[0])); i++) {
            push_long(m, r, steps[i].ret);
            if (steps[i].fn(m, r) < 0) return -1;
        }
    }
    r->a[7] += 4u;                                  /* 0x0A20EC rts */
    return 0;
}

int Pb_0A1F8E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = rd16(m, 0x0041F774u);            /* 0x0A1F8E move.w $41f774.l, d0 */
    uint32_t target = rd32(m, (uint32_t)(0x000A1F9E + (int32_t)(int16_t)d0w * 4)); /* 0x0A1F94 movea.l $a1f9e(pc, d0.w*4), a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = target;                               /* 0x0A1F98..0x0A1F9A nop ; nop */

    switch (target) {                               /* 0x0A1F9C jmp (a0) */
    case 0x000A1FBEu:
        return Pb_0A1FBE(m, r);
    case 0x000A20EEu:
        /* 0x0A1F9C (no capture reaches it yet, not counted) */
        return Pb_0A20EE(m, r);
    case 0x000A2156u:
        return sub_0A2156(m, r);
    case 0x000A21B0u:
        return Pb_0A21B0(m, r);
    case 0x000A2218u:
        return Pb_0A2218(m, r);
    case 0x000A2150u:
        return Pb_0A2150(m, r);
    case 0x000A2252u:
        return Pb_0A2252(m, r);
    case 0x000A2332u:
        /* 0x0A1F9C (no capture reaches it yet, not counted) */
        return Pb_0A2332(m, r);
    default:
        return -1;
    }
}
