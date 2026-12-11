/* ROM 0x0A5ABC: ending sequence task; checks player counts 0x402302/0x402304, initializes 0x413008 objects and yields via 0x0014F2 or exits via 0x0016D0. */
#include "gl_auto.h"

/* ROM 0x0016D0: release the current task and resume the scheduler. */
static int finish_task(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x413000u);                          /* 0x0016D0 movea.l $413000.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                            /* 0x0016D6 clr.w -$2(a6) */
    for (;;) {                                             /* 0x0016DA bra.w $1512 */
        r->a[6] += 0x1FEu;                                 /* 0x001512 lea.l $1fe(a6), a6 */
        if (r->a[6] >= 0x413000u) {                        /* 0x001516..0x00151C */
            r->a[7] = rd32(m, 0x413004u);                  /* 0x001520 movea.l $413004.l, a7 */
            break;
        }
        /* 0x0014B6..0x0014F0 (no capture reaches it yet, not counted) */
        if ((rd16(m, r->a[6]) & 0x8000u) == 0u) {
            r->a[6] += 2u;
            continue;
        }
        return -1;
    }
    r->sr &= 0xF0FFu;                                      /* 0x001526 andi.w #$f0ff, sr */
    r->pc = rd32(m, r->a[7]) & 0xFFFFFFu;                  /* 0x00152A rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0B563E: sound/command helper (early exit when A5+0x70A0 != 0). */
static int sub_0B563E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {                /* 0x0B563E..0x0B5642 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    r->a[7] -= 24u;                                        /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, r->a[2]);

    if (rd8(m, a5 + 0x70A0u) == 0u)                        /* 0x0B5648..0x0B564C (no capture reaches it yet, not counted) */
        return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                       /* 0x0B5688 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                         /* 0x0B568C rts */
    return 0;
}

/* ROM 0x0016A0: kill tasks with ID stack arg1 and allocate a new TCB slot. */
static int spawn_task(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[7] + 4u);                   /* 0x0016A0 */
    uint32_t slot;

    push_word(m, r, id);
    push_long(m, r, 0x000016A8u);                          /* 0x0016A4 jsr $152c(pc) */
    if (Gl_00152C(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                         /* 0x0016A8 */
    r->sr |= 0x0700u;                                      /* 0x0016AA */
    push_long(m, r, r->a[6]);                              /* 0x0016AE */

    for (slot = 0x00412E00u; slot >= 0x00410000u; slot -= 0x200u) {
        if (rd16(m, slot) == 0u) {
            uint32_t a6 = slot;
            uint32_t a0;
            uint16_t d0w;

            push_word(m, r, (uint16_t)r->d[0]);            /* 0x00165E */
            d0w = rd16(m, r->a[7] + 0x0Au);                /* 0x001660 */
            push_long(m, r, r->a[0]);                      /* 0x001664 */
            wr16(m, a6, 0xFF01u);                          /* 0x001666 */
            a6 += 2u;
            a0 = a6 + 0x1BAu;                              /* 0x00166A */
            wr32(m, a6, a0);                               /* 0x00166E */
            a6 += 4u;
            wr16(m, a6, d0w);                              /* 0x001670 */
            wr32(m, a6 + 0x0Cu, 0xABCDABCDu);              /* 0x001672 */
            a0 += 0x3Cu;                                   /* 0x00167A */
            wr32(m, a0 - 8u, 0x00408000u);                 /* 0x00167E */
            d0w = (uint16_t)(d0w << 2);                    /* 0x001686 */
            wr32(m, a0, rd32(m, 0x00001746u + (int32_t)(int16_t)d0w)); /* 0x001688..0x00168C */
            a0 += 4u;
            wr32(m, a0, rd32(m, r->a[7] + 0x10u));         /* 0x001690 */

            r->a[0] = rd32(m, r->a[7]);                    /* 0x001694 */
            r->a[7] += 4u;
            r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); /* 0x001696 */
            r->a[7] += 2u;
            r->a[6] = rd32(m, r->a[7]);                    /* 0x001698 */
            r->a[7] += 4u;
            r->sr &= 0xF0FFu;                              /* 0x00169A */
            r->a[7] += 4u;                                 /* 0x00169E */
            return 0;
        }
    }
    return -1;
}

/* ROM 0x0028AE: clear scroll/layer control bits at A5-0x7F1E..0x7F22. */
static void sub_0028AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = 0xDFFFu;                                /* 0x0028AE */

    wr16(m, a5 - 0x7F1Eu, rd16(m, a5 - 0x7F1Eu) & d0w);    /* 0x0028B2 */
    wr16(m, a5 - 0x7F1Cu, rd16(m, a5 - 0x7F1Cu) & d0w);    /* 0x0028B6 */
    wr16(m, a5 - 0x7F1Au, rd16(m, a5 - 0x7F1Au) & d0w);    /* 0x0028BA */
    wr16(m, a5 - 0x7F18u, rd16(m, a5 - 0x7F18u) & d0w);    /* 0x0028BE */
    wr16(m, a5 - 0x7F24u, rd16(m, a5 - 0x7F24u) & d0w);    /* 0x0028C2 */
    d0w = 0xFDFFu;                                         /* 0x0028C6 */
    wr16(m, a5 - 0x7F22u, rd16(m, a5 - 0x7F22u) & d0w);    /* 0x0028CA */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                         /* 0x0028CE rts */
}

/* ROM 0x00276A: reset display layers and yield via 0x0014F2. */
static int sub_00276A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000276Eu);                          /* 0x00276A jsr $28ae(pc) */
    sub_0028AE(m, r);
    push_word(m, r, 1u);                                   /* 0x00276E move.w #$1, -(a7) */
    push_long(m, r, 0x00002778u);                          /* 0x002772 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00002778u)                              /* yielded to scheduler */
        return 0;
    /* 0x002778..0x0027DC (no capture resumes past the first yield yet, not counted) */
    return -1;
}

int Gl_0A5ABC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t p1 = rd16(m, 0x00402302u);                    /* 0x0A5ABC */
    uint16_t p2 = rd16(m, 0x00402304u);                    /* 0x0A5AC8 */
    uint16_t sum;
    uint32_t a2, a3, a0;
    uint16_t d0w, d3w, d7w;

    if (p1 >= 8u || p2 >= 8u) {                            /* 0x0A5AC4, 0x0A5AD0 -> 0x0A694C */
        r->d[0] = set_word(r->d[0], 0x0404u);              /* 0x0A694C */
        r->d[1] = 0x0000000Eu;                             /* 0x0A6950 */
        r->a[0] = 0x000A6C2Au;                             /* 0x0A6952 */
        push_long(m, r, 0x000A695Eu);                      /* 0x0A6958 jsr $2c50.l */
        if (Gl_002C50(m, r) < 0)
            return -1;
        push_word(m, r, 1u);                               /* 0x0A695E */
        push_long(m, r, 0x000A6968u);                      /* 0x0A6962 jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x000A6968u)                          /* yielded to scheduler */
            return 0;
        /* 0x0A6968.. (no capture resumes past the first yield yet, not counted) */
        return -1;
    }

    sum = (uint16_t)(p1 + p2);                             /* 0x0A5AD4..0x0A5ADA */
    r->d[0] = set_word(r->d[0], sum);
    if (sum == 0u) {                                       /* 0x0A5AE0 beq.w $a60d6 */
        wr16(m, a5 - 0x5CF4u, 0xFFFFu);                    /* 0x0A60D6 */
        push_long(m, r, 0x000A60E2u);                      /* 0x0A60DC jsr $16d0.l */
        return finish_task(m, r);
    }

    push_word(m, r, 0x006Bu);                              /* 0x0A5AE4 */
    push_long(m, r, 0x000A5AF0u);                          /* 0x0A5AE8 jsr $b563e.l */
    if (sub_0B563E(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                         /* 0x0A5AEE */

    push_word(m, r, 4u);                                   /* 0x0A5AF0 */
    push_long(m, r, 0x000A5AFAu);                          /* 0x0A5AF4 jsr $16a0.l */
    if (spawn_task(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                         /* 0x0A5AFA */

    push_long(m, r, r->a[2]);                              /* 0x0A5AFC link.w a2, #$ff98 */
    a2 = r->a[7];
    r->a[2] = a2;
    r->a[7] -= 0x68u;

    wr32(m, a2 - 0x04u, 0u);                               /* 0x0A5B00..0x0A5B5A */
    wr32(m, a2 - 0x08u, 0u);
    wr32(m, a2 - 0x0Cu, 0u);
    wr32(m, a2 - 0x10u, 0u);
    wr16(m, a2 - 0x12u, 0u);
    wr16(m, a2 - 0x14u, 0u);
    wr16(m, a2 - 0x16u, 0u);
    wr16(m, a2 - 0x18u, 0u);
    wr16(m, a2 - 0x1Au, 0u);
    wr16(m, a2 - 0x1Cu, 0u);
    wr16(m, a2 - 0x1Eu, 0u);
    wr32(m, a2 - 0x22u, 0u);
    wr32(m, a2 - 0x26u, 0u);
    wr16(m, a2 - 0x28u, 0u);
    wr16(m, a2 - 0x2Au, 0u);
    wr16(m, a2 - 0x2Cu, 0u);
    wr16(m, a2 - 0x2Eu, 0u);
    wr32(m, a2 - 0x32u, 0u);
    wr32(m, a2 - 0x36u, 0u);
    wr32(m, a2 - 0x58u, 0u);
    wr32(m, a2 - 0x5Cu, 0u);
    wr32(m, a2 - 0x60u, 0u);
    wr16(m, a2 - 0x64u, 0u);
    wr16(m, a2 - 0x66u, 0x003Fu);                          /* 0x0A5B5E */

    wr16(m, a2 - 0x14u, rd16(m, 0x00402302u));             /* 0x0A5B64 */
    wr16(m, a2 - 0x16u, rd16(m, 0x00402304u));             /* 0x0A5B6C */

    a3 = 0x00413008u;                                      /* 0x0A5B74 */
    a0 = 0x000A6E16u;                                      /* 0x0A5B7A */
    d0w = 0u;                                              /* 0x0A5B80 */
    r->d[2] = 9u;                                          /* 0x0A5B82 */
    d3w = 0u;                                              /* 0x0A5B84 */
    d7w = 0x00B3u;                                         /* 0x0A5B86 */

    for (;;) {
        int32_t d1s;

        d1s = (int32_t)(int16_t)rd16(m, a0) << 8;          /* 0x0A5B8A..0x0A5B90 */
        a0 += 2u;
        wr32(m, a3 + (int32_t)(int16_t)d0w, (uint32_t)d1s); /* 0x0A5B92 */
        d1s = (int32_t)((uint32_t)d1s - 0xFFFFDA00u) >> 9; /* 0x0A5B96..0x0A5B9C */
        d3w = (uint16_t)(d3w + 1u);                        /* 0x0A5B9E */
        if (((rd8(m, a5 - 0x7F0Au) >> (d3w & 7u)) & 1u) != 0u) /* 0x0A5BA0..0x0A5BAA */
            d1s += 1;
        else
            d1s -= 1;
        wr32(m, a3 + (int32_t)(int16_t)d0w + 0x18, (uint32_t)d1s); /* 0x0A5BAC */

        d1s = (int32_t)(int16_t)rd16(m, a0) << 8;          /* 0x0A5BB0..0x0A5BB6 */
        a0 += 2u;
        wr32(m, a3 + (int32_t)(int16_t)d0w + 4, (uint32_t)d1s); /* 0x0A5BB8 */
        d1s = (int32_t)((uint32_t)d1s - 0xFFFFD400u) >> 9; /* 0x0A5BBC..0x0A5BC2 */
        d3w = (uint16_t)(d3w + 1u);                        /* 0x0A5BC4 */
        if (((rd8(m, a5 - 0x7F0Au) >> (d3w & 7u)) & 1u) != 0u) /* 0x0A5BC6..0x0A5BD0 */
            d1s += 1;
        else
            d1s -= 1;
        wr32(m, a3 + (int32_t)(int16_t)d0w + 0x1C, (uint32_t)d1s); /* 0x0A5BD2 */
        r->d[1] = (uint32_t)d1s;

        wr16(m, a3 + (int32_t)(int16_t)d0w + 0x10, 0u);    /* 0x0A5BD6 */
        wr16(m, a3 + (int32_t)(int16_t)d0w + 0x12, rd16(m, a0)); /* 0x0A5BDC */
        a0 += 2u;
        wr32(m, a3 + (int32_t)(int16_t)d0w + 0x14, rd32(m, a0)); /* 0x0A5BE0 */
        a0 += 4u;
        wr32(m, a3 + (int32_t)(int16_t)d0w + 8, 0u);       /* 0x0A5BE4 */
        wr32(m, a3 + (int32_t)(int16_t)d0w + 0x0C, 0u);    /* 0x0A5BEC */

        d0w = (uint16_t)(d0w + 0x20u);                     /* 0x0A5BF4 */
        if (d7w-- == 0u) {                                 /* 0x0A5BF8 dbra d7 */
            d7w = 0xFFFFu;
            break;
        }
    }

    r->a[3] = a3;
    r->a[0] = a0;
    r->d[0] = d0w;
    r->d[3] = d3w;
    r->d[7] = set_word(r->d[7], d7w);

    push_long(m, r, a2);                                   /* 0x0A5BFC movem.l a2, -(a7) */
    push_long(m, r, 0x000A5C04u);                          /* 0x0A5C00 jsr $276a.w */
    if (sub_00276A(m, r) < 0)
        return -1;
    if (r->pc != 0x000A5C04u)                              /* yielded to scheduler */
        return 0;

    /* 0x0A5C04..0x0A60E0 (no capture resumes past the first yield yet, not counted) */
    return -1;
}
