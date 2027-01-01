/* ROM 0x09E27C: initialize scene queues via 09E438, register task 1 at 09E45E, enqueue palette 0x31FA (0x1A2, 0x10), and set state A5-0x3DA to 09E2BC. */
#include "pb_auto.h"

/* Local helper for 0x08A516 (already in pb_09C780.c, not counted here). */
static int helper_08A516(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x0A0Cu, 0u);
    r->a[7] += 4u;
    return 0;
}

/* Local helper for 0x09A806 (already in pb_09C780.c, not counted here). */
static int helper_09A806(const f3mem_t *m, f3regs_t *r)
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
static int helper_09A776(const f3mem_t *m, f3regs_t *r)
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
    if ((rc = helper_09A806(m, r)) < 0) return rc;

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

/* ROM 0x09E438: reset object/sprite queues, init transition sprite, and clear state flags. */
static int sub_09E438(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009E43Eu);               /* 0x09E438 jsr $8a480.l */
    if ((rc = Pb_08A480(m, r)) < 0) return rc;
    push_long(m, r, 0x0009E444u);               /* 0x09E43E jsr $8a516.l */
    if ((rc = helper_08A516(m, r)) < 0) return rc;
    push_long(m, r, 0x0009E44Au);               /* 0x09E444 jsr $9a776.l */
    if ((rc = helper_09A776(m, r)) < 0) return rc;

    wr16(m, a5 - 0x03F6u, 0xFFFFu);             /* 0x09E44A move.w #$ffff, -$3f6(a5) */
    wr8(m, a5 - 0x03EEu, 0u);                   /* 0x09E450 clr.b -$3ee(a5) */
    wr8(m, a5 + 0x3108u, 0u);                   /* 0x09E454 clr.b $3108(a5) */
    wr16(m, a5 - 0x03F2u, 0u);                  /* 0x09E458 clr.w -$3f2(a5) */
    r->a[7] += 4u;                              /* 0x09E45C rts */
    return 0;
}

int Pb_09E27C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009E280u);               /* 0x09E27C bsr.w $9e438 */
    if ((rc = sub_09E438(m, r)) < 0) return rc;
    r->d[0] = 1u;                               /* 0x09E280 moveq #$1, d0 */
    r->a[0] = 0x0009E45Eu;                      /* 0x09E282 lea.l $9e45e.l, a0 */
    push_long(m, r, 0x0009E28Eu);               /* 0x09E288 jsr $8a648.l */
    if ((rc = Pb_08A648(m, r)) < 0) return rc;

    wr16(m, a5 - 0x0660u, 0xFFA8u);             /* 0x09E28E move.w #$ffa8, -$660(a5) */
    wr16(m, a5 - 0x0658u, 0xFF18u);             /* 0x09E294 move.w #$ff18, -$658(a5) */
    push_word(m, r, 0x0010u);                   /* 0x09E29A move.w #$10, -(a7) */
    push_word(m, r, 0x01A2u);                   /* 0x09E29E move.w #$1a2, -(a7) */
    push_long(m, r, 0x000031FAu);               /* 0x09E2A2 move.l #$31fa, -(a7) */
    push_long(m, r, 0x0009E2AEu);               /* 0x09E2A8 jsr $2e0e.l */
    if ((rc = Pb_002E0E(m, r)) < 0) return rc;
    r->a[7] += 8u;                              /* 0x09E2AE lea.l $8(a7), a7 */
    wr32(m, a5 - 0x03DAu, 0x0009E2BCu);         /* 0x09E2B2 move.l #$9e2bc, -$3da(a5) */
    r->a[7] += 4u;                              /* 0x09E2BA rts */
    return 0;
}
