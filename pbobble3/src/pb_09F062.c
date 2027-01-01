/* ROM 0x09F062: wait for A5-0x3F6 >= 1, then play sound 0x45, init jump animation at A4, and advance state (A6) to $9F0BE. */
#include "pb_auto.h"

/* Helper 0x09A806 (already validated in pb_09C780.c): compute sprite screen position (D0.w, D1.w) for player index D0.w. */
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

/* Helper 0x09A862 (already validated in pb_09C7C0.c): look up sprite palette/priority word from ROM 0x09A8F0[D0.w]. */
static int sub_09A862(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t a0 = 0x0009A8F0u;

    r->a[7] = save_sp;
    wr32(m, save_sp, r->a[0]);

    d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u);
    r->d[0] = set_word(r->d[0], d0w);

    r->a[0] = rd32(m, save_sp);
    r->a[7] = sp + 4u;
    return 0;
}

int Pb_09F062(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    int rc;

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 1) {       /* 0x09F062..0x09F068 cmpi.w #$1, -$3f6(a5) ; blt.b $9f05a */
        wr32(m, r->a[6], 0x0009F062u);              /* 0x09F05A move.l #$9f062, (a6) */
        r->a[7] += 4u;                              /* 0x09F060 rts */
        return 0;
    }

    push_word(m, r, 0x0045u);                       /* 0x09F06A move.w #$45, -(a7) */
    push_long(m, r, 0x0009F074u);                   /* 0x09F06E jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x09F074 lea.l $2(a7), a7 */

    push_long(m, r, a4);                            /* 0x09F078 move.l a4, -(a7) */
    push_long(m, r, 0x0009F16Au);                   /* 0x09F07A move.l #$9f16a, -(a7) */
    push_long(m, r, 0x0009F086u);                   /* 0x09F080 jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x09F086 addq.w #$8, a7 */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09F088 move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009F092u);                   /* 0x09F08C jsr $9a806.l */
    if ((rc = sub_09A806(m, r)) < 0) {
        return rc;
    }

    wr16(m, a4 + 8u, (uint16_t)r->d[0]);            /* 0x09F092 move.w d0, $8(a4) */
    wr16(m, a4 + 0x28u, (uint16_t)r->d[1]);         /* 0x09F096 move.w d1, $28(a4) */
    wr16(m, a4 + 0x0Cu, 0x0190u);                   /* 0x09F09A move.w #$190, $c(a4) */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09F0A0 move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009F0AAu);                   /* 0x09F0A4 jsr $9a862.l */
    if ((rc = sub_09A862(m, r)) < 0) {
        return rc;
    }

    wr16(m, a4 + 0x22u, (uint16_t)r->d[0]);         /* 0x09F0AA move.w d0, $22(a4) */
    wr32(m, a4 + 0x14u, 0xFFF90000u);               /* 0x09F0AE move.l #$fff90000, $14(a4) */
    wr32(m, r->a[6], 0x0009F0BEu);                  /* 0x09F0B6 move.l #$9f0be, (a6) */
    r->a[7] += 4u;                                  /* 0x09F0BC rts */
    return 0;
}
