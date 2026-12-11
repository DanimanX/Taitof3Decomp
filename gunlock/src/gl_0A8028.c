/* ROM 0x0A8028: attract-sequence beam/tunnel effect task; queues palettes via 0x0A9816, projects dual blocks 0xC65CE/0xC65FE via 0x02E704, and yields per frame via 0x0014F2. */
#include "gl_auto.h"

/* ROM 0x0B562A: sound/command helper (early exit when sound flags disabled). */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0) {                /* 0x0B562A..0x0B562E */
        if (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u) { /* 0x0B5630..0x0B563A */
            r->a[7] += 4u;                                  /* 0x0B563C rts */
            return 0;
        }
    }
    /* 0x0B563E..0x0B568C (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x0A9816: upload 10 palette strips (0x4B84..0x5004) via 0x002C50. */
static int sub_0A9816(const f3mem_t *m, f3regs_t *r)
{
    for (uint32_t i = 0; i < 10u; ++i) {
        r->d[0] = set_word(r->d[0], (uint16_t)(0x4B84u + i * 0x80u));
        r->d[1] = set_word(r->d[1], 0x001Eu);
        r->a[0] = 0x000A9BEEu + i * 0x3Eu;
        push_long(m, r, 0x000A982Au + i * 0x14u);
        if (Gl_002C50(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;                                          /* 0x0A98DE rts */
    return 0;
}

/* ROM 0x02E704: project (D0,D1,D2) via 0x02E458 and queue a 0x3257E display entry. */
static int sub_02E704(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3w, d4w, d6w;
    uint32_t a1, d4;

    if ((int16_t)rd16(m, a5 - 0x291Au) >= 0x7F) {           /* 0x02E704..0x02E70A (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0x07FFu);
        r->d[3] = set_word(r->d[3], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, (uint16_t)r->d[3]);                     /* 0x02E70E move.w d3, -(a7) */
    push_long(m, r, 0x0002E714u);                           /* 0x02E710 jsr $2e458(pc) */
    if (Gl_02E458(m, r) < 0)
        return -1;

    d3w = (uint16_t)r->d[3];
    if ((int16_t)d3w < 0) {                                 /* 0x02E714..0x02E71A (no capture reaches it yet, not counted) */
        r->a[7] += 2u;
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0x07FFu);
        r->d[3] = set_word(r->d[3], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    d6w = (uint16_t)(rd16(m, a5 - 0x291Au) + 1u);           /* 0x02E71E..0x02E722 */
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x291Au, d6w);                             /* 0x02E724 move.w d6, -$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                             /* 0x02E728 */
    wr16(m, a1, d6w);                                       /* 0x02E72C */
    a1 += 2u;
    wr16(m, a1, d3w);                                       /* 0x02E72E */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                              /* 0x02E730 */

    a1 = rd32(m, a5 - 0x2914u);                             /* 0x02E734 */
    wr16(m, a1, 0u);                                        /* 0x02E738 */
    a1 += 2u;

    if (d3w >= 0x0800u) {                                   /* 0x02E73A..0x02E74E (no capture reaches it yet, not counted) */
        int32_t q = 0x00010000 / (int16_t)d3w;
        int32_t rem = 0x00010000 % (int16_t)d3w;
        d4 = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
        d4w = (uint16_t)(-(int16_t)(uint16_t)d4 + 0x0100);
        d4 = set_word(d4, d4w);
    } else {
        d4 = (r->d[4] & 0xFFFFFF00u) | rd8(m, 0x0002EE74u + (uint32_t)d3w); /* 0x02E750 */
    }
    r->d[4] = d4;

    wr16(m, a1, (uint16_t)d4);                              /* 0x02E756 */
    a1 += 2u;
    wr16(m, a1, rd16(m, r->a[7]));                          /* 0x02E758 */
    r->a[7] += 2u;
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                         /* 0x02E75A */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[2]);                         /* 0x02E75C */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                         /* 0x02E75E */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                   /* 0x02E760 */
    a1 += 4u;
    wr32(m, a1, 0x0003257Eu);                               /* 0x02E762 */
    a1 += 4u;

    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                              /* 0x02E768 */
    r->a[7] += 4u;                                          /* 0x02E76C rts */
    return 0;
}

static void save_d0_d7(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 32u;
    for (uint32_t i = 0; i < 8u; ++i)
        wr32(m, r->a[7] + i * 4u, r->d[i]);
}

static void restore_d0_d7(const f3mem_t *m, f3regs_t *r)
{
    for (uint32_t i = 0; i < 8u; ++i)
        r->d[i] = rd32(m, r->a[7] + i * 4u);
    r->a[7] += 32u;
}

int Gl_0A8028(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;
    uint16_t d6w;

    push_word(m, r, 0x0019u);                               /* 0x0A8028 move.w #$19, -(a7) */
    push_long(m, r, 0x000A8032u);                           /* 0x0A802C jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x0A8032 addq.l #$2, a7 */

    push_long(m, r, 0x000A803Au);                           /* 0x0A8034 jsr $a9816.l */
    if (sub_0A9816(m, r) < 0)
        return -1;

    push_long(m, r, r->a[2]);                               /* 0x0A803A link.w a2, #$fff8 */
    a2 = r->a[7];
    r->a[7] -= 8u;
    a2 -= 4u; wr32(m, a2, 0u);                              /* 0x0A803E move.l #$0, -(a2) */
    a2 -= 4u; wr32(m, a2, 0u);                              /* 0x0A8044 move.l #$0, -(a2) */
    r->a[2] = a2;

    wr16(m, a2 + 0u, rd16(m, 0x0040F05Eu));                 /* 0x0A804A */
    wr16(m, a2 + 2u, rd16(m, 0x0040F062u));                 /* 0x0A8050 */
    wr16(m, a2 + 4u, rd16(m, 0x0040F066u));                 /* 0x0A8058 */
    r->d[7] = 0x13u;                                        /* 0x0A8060 moveq #$13, d7 */

    d6w = rd16(m, a2 + 6u);                                 /* 0x0A8062 move.w $6(a2), d6 */
    r->d[6] = set_word(r->d[6], d6w);
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0u));          /* 0x0A8066 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 2u));          /* 0x0A8068 */
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u));          /* 0x0A806C */
    r->d[3] = set_word(r->d[3], (uint16_t)(0x012Eu + d6w + d6w)); /* 0x0A8070..0x0A8076 */
    r->d[5] = set_word(r->d[5], 2u);                        /* 0x0A8078 */

    for (;;) {
        r->a[0] = 0x000C65CEu;                              /* 0x0A807C lea.l $c65ce.l, a0 */
        save_d0_d7(m, r);                                   /* 0x0A8082 movem.l d0-d7, -(a7) */
        push_long(m, r, 0x000A808Cu);                       /* 0x0A8086 jsr $2e704.l */
        if (sub_02E704(m, r) < 0)
            return -1;
        restore_d0_d7(m, r);                                /* 0x0A808C movem.l (a7)+, d0-d7 */

        r->a[0] = 0x000C65FEu;                              /* 0x0A8090 lea.l $c65fe.l, a0 */
        save_d0_d7(m, r);                                   /* 0x0A8096 movem.l d0-d7, -(a7) */
        push_long(m, r, 0x000A80A0u);                       /* 0x0A809A jsr $2e704.l */
        if (sub_02E704(m, r) < 0)
            return -1;
        restore_d0_d7(m, r);                                /* 0x0A80A0 movem.l (a7)+, d0-d7 */

        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0xFFD0u)); /* 0x0A80A4 addi.w #$ffd0, d1 */
        r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 2u)); /* 0x0A80A8 subq.w #$2, d3 */
        if (d6w-- == 0u) {                                  /* 0x0A80AA dbra d6, $a807c */
            d6w = 0xFFFFu;
            break;
        }
    }
    r->d[6] = set_word(r->d[6], d6w);

    wr16(m, a2 + 2u, (uint16_t)(rd16(m, a2 + 2u) + 0xFF00u)); /* 0x0A80AE addi.w #$ff00, $2(a2) */
    if (rd16(m, a2 + 6u) < 9u)                              /* 0x0A80B4..0x0A80BA */
        wr16(m, a2 + 6u, (uint16_t)(rd16(m, a2 + 6u) + 1u)); /* 0x0A80BE */

    push_word(m, r, 1u);                                    /* 0x0A80C2 move.w #$1, -(a7) */
    push_long(m, r, 0x000A80CCu);                           /* 0x0A80C6 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A80CCu)                               /* yielded to scheduler */
        return 0;

    /* 0x0A80CC..0x0A80D8 (no capture reaches it yet, not counted) */
    return -1;
}
