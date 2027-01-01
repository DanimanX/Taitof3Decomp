/* ROM 0x09C8E8: play SFX 0x1E, initialize object A4 position/velocity and script $9CBAC for player A5+0x30FA, and advance (A6) to $9C92E. */
#include "pb_auto.h"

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

int Pb_09C8E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int rc;

    push_word(m, r, 0x001Eu);                       /* 0x09C8E8 move.w #$1e, -(a7) */
    push_long(m, r, 0x0009C8F2u);                   /* 0x09C8EC jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x09C8F2 lea.l $2(a7), a7 */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09C8F6 move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009C900u);                   /* 0x09C8FA jsr $9a806.l */
    if ((rc = helper_09A806(m, r)) < 0) {
        return rc;
    }

    wr16(m, a4 + 8u, (uint16_t)r->d[0]);            /* 0x09C900 move.w d0, $8(a4) */
    wr16(m, a4 + 0x0Cu, 0xFFC0u);                   /* 0x09C904 move.w #$ffc0, $c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x09C90A clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x09C90E clr.w $e(a4) */
    wr32(m, a4 + 0x14u, 0u);                        /* 0x09C912 clr.l $14(a4) */

    push_long(m, r, a4);                            /* 0x09C916 move.l a4, -(a7) */
    push_long(m, r, 0x0009CBACu);                   /* 0x09C918 move.l #$9cbac, -(a7) */
    push_long(m, r, 0x0009C924u);                   /* 0x09C91E jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x09C924 addq.w #$8, a7 */

    wr32(m, r->a[6], 0x0009C92Eu);                  /* 0x09C926 move.l #$9c92e, (a6) */
    r->a[7] += 4u;                                  /* 0x09C92C rts */
    return 0;
}
