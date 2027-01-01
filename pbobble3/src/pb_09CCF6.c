/* ROM 0x09CCF6: initialize transition scene tasks, palettes, and character portrait fades, setting state 9CD74. */
#include "pb_auto.h"

/* Local helper for 0x08A516 (already in pb_09C780.c, not counted here). */
static int sub_08A516(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x0A0Cu, 0u);
    r->a[7] += 4u;
    return 0;
}

/* Local helper for 0x09A806 (already in pb_09C780.c, not counted here). */
static int sub_09A806(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    int32_t idx = (int32_t)(int16_t)r->d[0];
    uint32_t ptr;
    uint16_t d2w, x, y;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->a[0]);

    ptr = rd32(m, (uint32_t)(0x0009A8E8 + idx * 4));
    d2w = (uint16_t)rd8(m, ptr);
    d2w = (uint16_t)((d2w << 1) + (uint16_t)idx);
    d2w = rd16(m, (uint32_t)(0x0009A8F4 + (int32_t)(int16_t)d2w * 2));
    y = rd16(m, (uint32_t)(0x0009A8E0 + idx * 4 + 2));
    x = (uint16_t)(rd16(m, (uint32_t)(0x0009A8E0 + idx * 4)) + d2w);
    r->d[1] = set_word(r->d[1], y);
    r->d[0] = set_word(r->d[0], x);

    r->d[2] = rd32(m, save_sp + 0u);
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;
    return 0;
}

/* Local helper for 0x09A776 (already in pb_09C780.c, not counted here). */
static int sub_09A776(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    int32_t idx;
    uint16_t char_id;
    uint32_t ptr;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30F8u));
    push_long(m, r, 0x0009A782u);
    if ((rc = sub_09A806(m, r)) < 0) {
        return rc;
    }

    wr16(m, a5 + 0x30F2u, (uint16_t)r->d[0]);
    wr16(m, a5 + 0x30F4u, (uint16_t)r->d[1]);

    idx = (int32_t)(int16_t)rd16(m, a5 + 0x30F8u);
    wr16(m, a5 + 0x30F0u, rd16(m, (uint32_t)(0x0009A8F0 + idx * 2)));
    ptr = rd32(m, (uint32_t)(0x0009A8E8 + idx * 4));
    char_id = (uint16_t)rd8(m, ptr);
    r->d[0] = set_word(r->d[0], char_id);
    wr16(m, a5 + 0x30F6u, char_id);
    r->a[0] = 0x0009A968u;

    push_long(m, r, 0x0040B0E4u);
    push_long(m, r, rd32(m, r->a[0] + (uint32_t)char_id * 4u));
    push_long(m, r, 0x0009A7C4u);
    if ((rc = Pb_08A414(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;

    r->d[0] = rd32(m, save_sp + 0u);
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;
    return 0;
}

/* Local helper for 0x08CC82 (already in pb_09C6A8.c, not counted here). */
static int sub_08CC82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t outer_sp = sp - 12u;
    uint32_t inner_sp = outer_sp - 4u;
    uint32_t a0 = r->a[0];
    uint32_t d3 = 0u;
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    int rc;

    r->a[7] = outer_sp;
    wr32(m, outer_sp + 0u, r->d[0]);
    wr32(m, outer_sp + 4u, r->d[1]);
    wr32(m, outer_sp + 8u, a0);

    r->a[7] = inner_sp;
    wr32(m, inner_sp, r->d[3]);

    if (rd8(m, a5 + 0x2FD0u) != 0u) {
        d3 = 4u;
    }
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3);
    d3 = (d3 & 0xFFFF0000u) | rd16(m, a5 + 0x305Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d3 * 4));

    r->d[3] = rd32(m, inner_sp);
    r->a[7] = outer_sp;

    if (rd8(m, a5 + 0x2FE4u) != 0u) {
        r->d[0] = 0xFFFFFFFFu;
        r->d[1] = 3u;
        d0w = 0xFFFFu;
        d1w = 3u;
    }
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d1w * 4));
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4));
    r->a[0] = a0;

    push_long(m, r, 0x0008CCBAu);
    if ((rc = Pb_08CB44(m, r)) < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);
    push_long(m, r, 0x0008CCC2u);
    if ((rc = Pb_08AC0C(m, r)) < 0) {
        return rc;
    }

    r->d[0] = rd32(m, outer_sp + 0u);
    r->d[1] = rd32(m, outer_sp + 4u);
    r->a[0] = rd32(m, outer_sp + 8u);
    r->a[7] = sp + 4u;
    return 0;
}

/* Local helper for 0x08CC6E (already in pb_09C6A8.c, not counted here). */
static int sub_08CC6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp, r->a[0]);
    r->a[0] = 0x000BA306u;
    push_long(m, r, 0x0008CC7Cu);
    if ((rc = sub_08CC82(m, r)) < 0) {
        return rc;
    }
    r->a[0] = rd32(m, save_sp);
    r->a[7] = sp + 4u;
    return 0;
}

/* Local helper for 0x09A722 (already in pb_09C6A8.c, not counted here). */
static int sub_09A722(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a4 = 0x0009A8E8u;
    uint32_t a3 = 0x0009A918u;
    uint32_t a2 = 0x0009A8F0u;
    uint32_t d7 = 0u;
    uint32_t a0 = r->a[0];
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[7]);
    wr32(m, save_sp + 8u, r->a[2]);
    wr32(m, save_sp + 12u, r->a[3]);
    wr32(m, save_sp + 16u, r->a[4]);

    do {
        uint16_t d0w;
        a0 = rd32(m, a4);
        a4 += 4u;
        d0w = (uint16_t)(rd8(m, a0) & 0x0Fu);
        d0w = (uint16_t)(d0w + d0w);
        if ((rd8(m, 0x0041F85Eu) & (1u << (d7 & 7u))) != 0u) {
            d0w = (uint16_t)(d0w + (uint16_t)d7);
        }
        push_word(m, r, 0x0010u);
        push_word(m, r, 0x0005u);
        push_word(m, r, rd16(m, a2 + (uint32_t)((int32_t)(int16_t)(uint16_t)d7 * 2)));
        push_long(m, r, rd32(m, a3 + (uint32_t)((int32_t)(int16_t)d0w * 4)));
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        r->d[7] = d7;
        r->a[0] = a0;
        r->a[2] = a2;
        r->a[3] = a3;
        r->a[4] = a4;
        push_long(m, r, 0x0009A764u);
        if ((rc = Pb_00304C(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((uint16_t)d7 + 1u);
    } while ((int16_t)(uint16_t)d7 < 2);

    r->a[0] = a0;
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[7] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[3] = rd32(m, save_sp + 12u);
    r->a[4] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x09CE06: reset object/sprite queues, init transition sprite, and clear transition flags. */
static int sub_09CE06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009CE0Cu);                   /* 0x09CE06 jsr $8a480.l */
    if ((rc = Pb_08A480(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009CE12u);                   /* 0x09CE0C jsr $8a516.l */
    if ((rc = sub_08A516(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009CE18u);                   /* 0x09CE12 jsr $9a776.l */
    if ((rc = sub_09A776(m, r)) < 0) {
        return rc;
    }
    wr16(m, a5 - 0x03F6u, 0xFFFFu);                 /* 0x09CE18 move.w #$ffff, -$3f6(a5) */
    wr8(m, a5 - 0x03EEu, 0u);                       /* 0x09CE1E clr.b -$3ee(a5) */
    wr8(m, a5 + 0x3104u, 0u);                       /* 0x09CE22 clr.b $3104(a5) */
    r->a[7] += 4u;                                  /* 0x09CE26 rts */
    return 0;
}

/* ROM 0x09CE7A: look up player D0.w character palette descriptor pointer in A0 (testing alt bit D0 of 0x41F85E). */
static int sub_09CE7A(const f3mem_t *m, f3regs_t *r)
{
    int32_t idx;

    r->a[0] = 0x0009CEA2u;                          /* 0x09CE7A lea.l $9cea2.l, a0 */
    idx = (int32_t)(int16_t)(uint16_t)r->d[0];
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(idx * 4)); /* 0x09CE80 movea.l (a0, d0.w * 4), a0 */
    if ((rd8(m, 0x0041F85Eu) & (1u << (r->d[0] & 7u))) == 0u) { /* 0x09CE84..0x09CE8A btst d0, $41f85e.l ; bne.b */
        r->d[0] = 0u;                               /* 0x09CE8C moveq #$0, d0 */
    }
    r->d[1] = 0u;                                   /* 0x09CE8E moveq #$0, d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[0]); /* 0x09CE90 move.b (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] << 1)); /* 0x09CE92 lsl.w #$1, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[1])); /* 0x09CE94 add.w d1, d0 */
    r->a[0] = 0x0009CEAAu;                          /* 0x09CE96 lea.l $9ceaa.l, a0 */
    idx = (int32_t)(int16_t)(uint16_t)r->d[0];
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(idx * 4)); /* 0x09CE9C movea.l (a0, d0.w * 4), a0 */
    r->a[7] += 4u;                                  /* 0x09CEA0 rts */
    return 0;
}

static int enqueue_char_pal(const f3mem_t *m, f3regs_t *r, uint32_t player, uint16_t pal, uint32_t ret_sub, uint32_t ret_call)
{
    int rc;

    r->d[0] = player;
    push_long(m, r, ret_sub);
    if ((rc = sub_09CE7A(m, r)) < 0) {
        return rc;
    }
    push_word(m, r, 0x0010u);
    push_word(m, r, 0x0005u);
    push_word(m, r, pal);
    push_long(m, r, r->a[0]);
    push_long(m, r, ret_call);
    if ((rc = Pb_00304C(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 10u;
    return 0;
}

int Pb_09CCF6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009CCFAu);                   /* 0x09CCF6 bsr.w $9ce06 */
    if ((rc = sub_09CE06(m, r)) < 0) {
        return rc;
    }

    r->d[0] = 1u;                                   /* 0x09CCFA moveq #$1, d0 */
    r->a[0] = 0x0009CE28u;                          /* 0x09CCFC lea.l $9ce28.l, a0 */
    push_long(m, r, 0x0009CD08u);                   /* 0x09CD02 jsr $8a648.l */
    if ((rc = Pb_08A648(m, r)) < 0) {
        return rc;
    }

    r->a[0] = 0x0009D6C2u;                          /* 0x09CD08 lea.l $9d6c2.l, a0 */
    r->d[0] = 5u;                                   /* 0x09CD0E moveq #$5, d0 */
    push_long(m, r, 0x0009CD16u);                   /* 0x09CD10 jsr $8ac0c.l */
    if ((rc = Pb_08AC0C(m, r)) < 0) {
        return rc;
    }

    r->d[0] = set_word(r->d[0], 1u);                /* 0x09CD16 move.w #$1, d0 */
    r->d[1] = set_word(r->d[1], 3u);                /* 0x09CD1A move.w #$3, d1 */
    r->d[2] = set_word(r->d[2], 5u);                /* 0x09CD1E move.w #$5, d2 */
    push_long(m, r, 0x0009CD28u);                   /* 0x09CD22 jsr $8cc6e.l */
    if ((rc = sub_08CC6E(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, 0x0009CD2Eu);                   /* 0x09CD28 jsr $9a722.l */
    if ((rc = sub_09A722(m, r)) < 0) {
        return rc;
    }

    if ((rc = enqueue_char_pal(m, r, 0u, 0x01A5u, 0x0009CD34u, 0x0009CD48u)) < 0) { /* 0x09CD2E..0x09CD48 */
        return rc;
    }
    if ((rc = enqueue_char_pal(m, r, 1u, 0x01A6u, 0x0009CD52u, 0x0009CD66u)) < 0) { /* 0x09CD4C..0x09CD66 */
        return rc;
    }

    wr32(m, a5 - 0x03DAu, 0x0009CD74u);             /* 0x09CD6A move.l #$9cd74, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09CD72 rts */
    return 0;
}
