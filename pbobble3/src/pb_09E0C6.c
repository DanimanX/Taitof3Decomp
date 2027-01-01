/* ROM 0x09E0C6: wait for A5-0x3F6 >= 2, then initialize object A4 script $9E1C2, position, and palette, and advance (A6) to $9E10C. */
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

/* Helper $9A862 (already validated in pb_09C7C0.c, not counted here). */
static int helper_09A862(const f3mem_t *m, f3regs_t *r)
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

int Pb_09E0C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int rc;

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 2) {       /* 0x09E0C6 cmpi.w #$2, -$3f6(a5) ; 0x09E0CC blt.b $9e0be */
        /* Tail at $9e0be: keep (A6) at $9E0C6 and return. */
        wr32(m, r->a[6], 0x0009E0C6u);
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, a4);                            /* 0x09E0CE move.l a4, -(a7) */
    push_long(m, r, 0x0009E1C2u);                   /* 0x09E0D0 move.l #$9e1c2, -(a7) */
    push_long(m, r, 0x0009E0DCu);                   /* 0x09E0D6 jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;                                  /* 0x09E0DC addq.w #$8, a7 */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09E0DE move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009E0E8u);                   /* 0x09E0E2 jsr $9a806.l */
    if ((rc = helper_09A806(m, r)) < 0) {
        return rc;
    }

    wr16(m, a4 + 8u, (uint16_t)r->d[0]);            /* 0x09E0E8 move.w d0, $8(a4) */
    wr16(m, a4 + 0x28u, (uint16_t)r->d[1]);         /* 0x09E0EC move.w d1, $28(a4) */
    wr16(m, a4 + 0x0Cu, 0x0190u);                   /* 0x09E0F0 move.w #$190, $c(a4) */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09E0F6 move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009E100u);                   /* 0x09E0FA jsr $9a862.l */
    if ((rc = helper_09A862(m, r)) < 0) {
        return rc;
    }

    wr16(m, a4 + 0x22u, (uint16_t)r->d[0]);         /* 0x09E100 move.w d0, $22(a4) */
    wr32(m, r->a[6], 0x0009E10Cu);                  /* 0x09E104 move.l #$9e10c, (a6) */
    r->a[7] += 4u;                                  /* 0x09E10A rts */
    return 0;
}
