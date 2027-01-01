/* ROM 0x09F45A: initialize transition scene tasks, palettes, and character portrait fades, setting state 9F49C. */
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
    if ((rc = sub_09A806(m, r)) < 0) return rc;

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
    if ((rc = Pb_08A414(m, r)) < 0) return rc;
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
    if ((rc = Pb_08CB44(m, r)) < 0) return rc;

    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);
    push_long(m, r, 0x0008CCC2u);
    if ((rc = Pb_08AC0C(m, r)) < 0) return rc;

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
    if ((rc = sub_08CC82(m, r)) < 0) return rc;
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
        if ((rc = Pb_00304C(m, r)) < 0) return rc;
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

/* ROM 0x09F5A2: reset object/sprite queues, initialize transition sprite state, and clear countdown flags. */
static int sub_09F5A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009F5A8u);                   /* 0x09F5A2 jsr $8a480.l */
    if ((rc = Pb_08A480(m, r)) < 0) return rc;
    push_long(m, r, 0x0009F5AEu);                   /* 0x09F5A8 jsr $8a516.l */
    if ((rc = sub_08A516(m, r)) < 0) return rc;
    push_long(m, r, 0x0009F5B4u);                   /* 0x09F5AE jsr $9a776.l */
    if ((rc = sub_09A776(m, r)) < 0) return rc;

    wr16(m, a5 - 0x03F6u, 0xFFFFu);                 /* 0x09F5B4 move.w #$ffff, -$3f6(a5) */
    wr8(m, a5 - 0x03EEu, 0u);                       /* 0x09F5BA clr.b -$3ee(a5) */
    r->a[7] += 4u;                                  /* 0x09F5BE rts */
    return 0;
}

int Pb_09F45A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009F45Eu);                   /* 0x09F45A bsr.w $9f5a2 */
    if ((rc = sub_09F5A2(m, r)) < 0) return rc;

    r->d[0] = 1u;                                   /* 0x09F45E moveq #$1, d0 */
    r->a[0] = 0x0009F5C0u;                          /* 0x09F460 lea.l $9f5c0.l, a0 */
    push_long(m, r, 0x0009F46Cu);                   /* 0x09F466 jsr $8a648.l */
    if ((rc = Pb_08A648(m, r)) < 0) return rc;

    r->a[0] = 0x000A0154u;                          /* 0x09F46C lea.l $a0154.l, a0 */
    r->d[0] = 5u;                                   /* 0x09F472 moveq #$5, d0 */
    push_long(m, r, 0x0009F47Au);                   /* 0x09F474 jsr $8ac0c.l */
    if ((rc = Pb_08AC0C(m, r)) < 0) return rc;

    r->d[0] = set_word(r->d[0], 8u);                /* 0x09F47A move.w #$8, d0 */
    r->d[1] = set_word(r->d[1], 3u);                /* 0x09F47E move.w #$3, d1 */
    r->d[2] = set_word(r->d[2], 5u);                /* 0x09F482 move.w #$5, d2 */
    push_long(m, r, 0x0009F48Cu);                   /* 0x09F486 jsr $8cc6e.l */
    if ((rc = sub_08CC6E(m, r)) < 0) return rc;

    push_long(m, r, 0x0009F492u);                   /* 0x09F48C jsr $9a722.l */
    if ((rc = sub_09A722(m, r)) < 0) return rc;

    wr32(m, a5 - 0x03DAu, 0x0009F49Cu);             /* 0x09F492 move.l #$9f49c, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09F49A rts */
    return 0;
}
