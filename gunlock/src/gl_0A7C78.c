/* ROM 0x0A7C78: attract-sequence fighter fly-in task; plays sound 0x3A via 0x0B562A, queues projected display blocks 0xC6532/0xC6538 via 0x02E59C/0x02EAD2, and yields per frame via 0x0014F2. */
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

/* ROM 0x02E59C: project (D0,D1,D2) via 0x02E458 and queue a 0x32686 display entry. */
static int sub_02E59C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3w, d4w, d6w;
    uint32_t a1, d4;

    if ((int16_t)rd16(m, a5 - 0x291Au) >= 0x7F) {           /* 0x02E59C..0x02E5A2 (no capture reaches it yet, not counted) */
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0x07FFu);
        r->d[3] = set_word(r->d[3], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, (uint16_t)r->d[3]);                     /* 0x02E5A6 move.w d3, -(a7) */
    push_long(m, r, 0x0002E5ACu);                           /* 0x02E5A8 jsr $2e458(pc) */
    if (Gl_02E458(m, r) < 0)
        return -1;

    d3w = (uint16_t)r->d[3];
    if ((int16_t)d3w < 0) {                                 /* 0x02E5AC..0x02E5B2 (no capture reaches it yet, not counted) */
        r->a[7] += 2u;
        r->d[0] = set_word(r->d[0], 0x07FFu);
        r->d[2] = set_word(r->d[2], 0x07FFu);
        r->d[3] = set_word(r->d[3], 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    d6w = (uint16_t)(rd16(m, a5 - 0x291Au) + 1u);           /* 0x02E5B6..0x02E5BA */
    r->d[6] = set_word(r->d[6], d6w);
    wr16(m, a5 - 0x291Au, d6w);                             /* 0x02E5BC move.w d6, -$291a(a5) */

    a1 = rd32(m, a5 - 0x2918u);                             /* 0x02E5C0 */
    wr16(m, a1, d6w);                                       /* 0x02E5C4 */
    a1 += 2u;
    wr16(m, a1, d3w);                                       /* 0x02E5C6 */
    a1 += 2u;
    wr32(m, a5 - 0x2918u, a1);                              /* 0x02E5C8 */

    a1 = rd32(m, a5 - 0x2914u);                             /* 0x02E5CC */
    wr16(m, a1, 0u);                                        /* 0x02E5D0 */
    a1 += 2u;

    if (d3w >= 0x0800u) {                                   /* 0x02E5D2..0x02E5E6 (no capture reaches it yet, not counted) */
        int32_t q = 0x00010000 / (int16_t)d3w;
        int32_t rem = 0x00010000 % (int16_t)d3w;
        d4 = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
        d4w = (uint16_t)(-(int16_t)(uint16_t)d4 + 0x0100);
        d4 = set_word(d4, d4w);
    } else {
        d4 = (r->d[4] & 0xFFFFFF00u) | rd8(m, 0x0002EE74u + (uint32_t)d3w); /* 0x02E5E8 */
    }
    r->d[4] = d4;

    wr16(m, a1, (uint16_t)d4);                              /* 0x02E5EE */
    a1 += 2u;
    wr16(m, a1, rd16(m, r->a[7]));                          /* 0x02E5F0 */
    r->a[7] += 2u;
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[0]);                         /* 0x02E5F2 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[2]);                         /* 0x02E5F4 */
    a1 += 2u;
    wr16(m, a1, (uint16_t)r->d[5]);                         /* 0x02E5F6 */
    a1 += 2u;
    wr32(m, a1, r->a[0]);                                   /* 0x02E5F8 */
    a1 += 4u;
    wr32(m, a1, 0x00032686u);                               /* 0x02E5FA */
    a1 += 4u;

    r->a[1] = a1;
    wr32(m, a5 - 0x2914u, a1);                              /* 0x02E600 */
    r->a[7] += 4u;                                          /* 0x02E604 rts */
    return 0;
}

int Gl_0A7C78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x2968u));     /* 0x0A7C78 move.w -$2968(a5), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 - 0x2960u));     /* 0x0A7C7C move.w -$2960(a5), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 0xFFA0u)); /* 0x0A7C80 addi.w #$ffa0, d2 */
    r->d[5] = set_word(r->d[5], 0x008Eu);                   /* 0x0A7C84 move.w #$8e, d5 */
    r->a[2] = 0x000AA226u + 0x28u;                          /* 0x0A7C88..0x0A7C8E lea $aa226, a2 ; adda #$28, a2 */
    r->d[4] = set_word(r->d[4], 0xF880u);                   /* 0x0A7C92 move.w #$f880, d4 */

    push_word(m, r, 0x003Au);                               /* 0x0A7C96 move.w #$3a, -(a7) */
    push_long(m, r, 0x000A7CA0u);                           /* 0x0A7C9A jsr $b562a.l */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                          /* 0x0A7CA0 addq.l #$2, a7 */

    for (;;) {
        uint16_t d1w = rd16(m, a5 - 0x2964u);               /* 0x0A7CA2 move.w -$2964(a5), d1 */
        d1w = (uint16_t)(d1w + rd16(m, r->a[2]));           /* 0x0A7CA6 add.w (a2)+, d1 */
        r->a[2] += 2u;
        d1w = (uint16_t)(d1w + (uint16_t)r->d[4]);          /* 0x0A7CA8 add.w d4, d1 */
        r->d[1] = set_word(r->d[1], d1w);

        r->a[7] -= 24u;                                     /* 0x0A7CAA movem.l d0-d5, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);
        wr32(m, r->a[7] + 12u, r->d[3]);
        wr32(m, r->a[7] + 16u, r->d[4]);
        wr32(m, r->a[7] + 20u, r->d[5]);

        r->a[0] = 0x000C6532u;                              /* 0x0A7CAE lea.l $c6532.l, a0 */
        r->d[3] = set_word(r->d[3], 0x0124u);               /* 0x0A7CB4 move.w #$124, d3 */
        push_long(m, r, 0x000A7CBEu);                       /* 0x0A7CB8 jsr $2e59c.l */
        if (sub_02E59C(m, r) < 0)
            return -1;

        if ((rd8(m, 0x0040F04Du) & 1u) != 0u) {             /* 0x0A7CBE btst.b #$0, $40f04d.l */
            uint16_t d6w = (uint16_t)r->d[0];               /* 0x0A7CCA move.w d0, d6 */
            uint16_t d7w = (uint16_t)r->d[2];               /* 0x0A7CCC move.w d2, d7 */
            uint16_t d2w = (uint16_t)((uint16_t)r->d[3] - 1u); /* 0x0A7CCE..0x0A7CD0 */
            r->d[6] = set_word(r->d[6], d6w);
            r->d[7] = set_word(r->d[7], d7w);
            r->d[2] = set_word(r->d[2], d2w);
            if ((int16_t)d2w >= 0) {                        /* 0x0A7CD2 bmi.w $a7cf4 */
                r->d[0] = 0u;                               /* 0x0A7CD6 moveq #$0, d0 */
                r->d[1] = 0u;                               /* 0x0A7CD8 moveq #$0, d1 */
                push_long(m, r, 0x000A7CE0u);               /* 0x0A7CDA jsr $2ea64.l */
                if (Gl_02EA64(m, r) < 0)
                    return -1;
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + d6w)); /* 0x0A7CE0 */
                r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + d7w)); /* 0x0A7CE2 */
                r->d[3] = set_word(r->d[3], 0x0126u);       /* 0x0A7CE4 */
                r->a[0] = 0x000C6538u;                      /* 0x0A7CE8 */
                push_long(m, r, 0x000A7CF4u);               /* 0x0A7CEE jsr $2ead2.l */
                if (Gl_02EAD2(m, r) < 0)
                    return -1;
            }
        }

        r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0A7CF4 movem.l (a7)+, d0-d5 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->d[3] = rd32(m, r->a[7] + 12u);
        r->d[4] = rd32(m, r->a[7] + 16u);
        r->d[5] = rd32(m, r->a[7] + 20u);
        r->a[7] += 24u;

        push_word(m, r, 1u);                                /* 0x0A7CF8 move.w #$1, -(a7) */
        push_long(m, r, 0x000A7D02u);                       /* 0x0A7CFC jsr $14f2.l */
        if (Gl_0014F2(m, r) < 0)
            return -1;
        if (r->pc != 0x000A7D02u)                           /* yielded to scheduler */
            return 0;

        /* 0x0A7D02..0x0A7D66 (no capture reaches it yet, not counted) */
        return -1;
    }
}
