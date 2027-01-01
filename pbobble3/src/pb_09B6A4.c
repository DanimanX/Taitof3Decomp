/* ROM 0x09B6A4: reset queues/transition sprite via $9B770, register task 1 at $9B78E, enqueue palettes, and advance A5-0x3DA to $9B6EA. */
#include "pb_auto.h"

/* Helper $8A516 (already validated in pb_09C780.c, not counted here). */
static int helper_08A516(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x0A0Cu, 0u);
    r->a[7] += 4u;
    return 0;
}

/* Helper $9A806 (already validated in pb_09C780.c, not counted here). */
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

/* Helper $9A776 (already validated in pb_09C780.c, not counted here). */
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
    if ((rc = helper_09A806(m, r)) < 0) {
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

/* Helper $9B770: reset queues and transition sprite state (not counted here). */
static int helper_09B770(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009B776u);
    if ((rc = Pb_08A480(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009B77Cu);
    if ((rc = helper_08A516(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0009B782u);
    if ((rc = helper_09A776(m, r)) < 0) {
        return rc;
    }

    wr16(m, a5 - 0x03F6u, 0xFFFFu);
    wr8(m, a5 - 0x03EEu, 0u);
    r->a[7] += 4u;
    return 0;
}

int Pb_09B6A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009B6A8u);                   /* 0x09B6A4 bsr.w $9b770 */
    if ((rc = helper_09B770(m, r)) < 0) {
        return rc;
    }

    r->d[0] = 0x00000001u;                          /* 0x09B6A8 moveq #$1, d0 */
    r->a[0] = 0x0009B78Eu;                          /* 0x09B6AA lea.l $9b78e.l, a0 */
    push_long(m, r, 0x0009B6B6u);                   /* 0x09B6B0 jsr $8a648.l */
    if ((rc = Pb_08A648(m, r)) < 0) {
        return rc;
    }

    r->a[0] = 0x0009BE0Cu;                          /* 0x09B6B6 lea.l $9be0c.l, a0 */
    push_long(m, r, 0x0009B6C2u);                   /* 0x09B6BC jsr $8ab8c.l */
    if ((rc = Pb_08AB8C(m, r)) < 0) {
        return rc;
    }

    r->a[0] = 0x0009BE04u;                          /* 0x09B6C2 lea.l $9be04.l, a0 */
    r->d[0] = 0u;                                   /* 0x09B6C8 moveq #$0, d0 */
    push_word(m, r, 0x0010u);                       /* 0x09B6CA move.w #$10, -(a7) */
    push_word(m, r, 0x01D2u);                       /* 0x09B6CE move.w #$1d2, -(a7) */
    push_long(m, r, rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x09B6D2 move.l (a0, d0.w * 4), -(a7) */
    push_long(m, r, 0x0009B6DCu);                   /* 0x09B6D6 jsr $2e0e.l */
    if ((rc = Pb_002E0E(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x09B6DC lea.l $8(a7), a7 */

    wr32(m, a5 - 0x03DAu, 0x0009B6EAu);             /* 0x09B6E0 move.l #$9b6ea, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09B6E8 rts */
    return 0;
}
