/* ROM 0x09D510: wait until A5-0x03F6 >= 1, then initialize object A4 animation 09D63E, position, priority, and velocity, and advance state (A6) to 09D55E. */
#include "pb_auto.h"

/* Helper 09A806 (already validated in pb_09C780.c, not counted here). */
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

/* Helper 09A862 (already validated in pb_09C7C0.c, not counted here). */
static int helper_09A862(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint16_t d0w = (uint16_t)r->d[0];

    r->a[7] = save_sp;
    wr32(m, save_sp, r->a[0]);
    d0w = rd16(m, 0x0009A8F0u + (uint32_t)(int32_t)(int16_t)d0w * 2u);
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = rd32(m, save_sp);
    r->a[7] = sp + 4u;
    return 0;
}

int Pb_09D510(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 1) {       /* 0x09D510, 0x09D516 cmpi.w #$1,-$3f6(a5) ; blt.b $9d508 */
        wr32(m, a6, 0x0009D510u);                   /* re-arm 09D508..09D50E (separate row, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, a4);                            /* 0x09D518 move.l a4,-(a7) */
    push_long(m, r, 0x0009D63Eu);                   /* 0x09D51A move.l #$9d63e,-(a7) */
    push_long(m, r, 0x0009D526u);                   /* 0x09D520 jsr $8a414.l */
    if (Pb_08A414(m, r) < 0) {
        return -1;
    }
    r->a[7] += 8u;                                  /* 0x09D526 addq.w #$8,a7 */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09D528 move.w $30fa(a5),d0 */
    push_long(m, r, 0x0009D532u);                   /* 0x09D52C jsr $9a806.l */
    helper_09A806(m, r);
    wr16(m, a4 + 0x08u, (uint16_t)r->d[0]);         /* 0x09D532 move.w d0,$8(a4) */
    wr16(m, a4 + 0x28u, (uint16_t)r->d[1]);         /* 0x09D536 move.w d1,$28(a4) */
    wr16(m, a4 + 0x0Cu, 0x0190u);                   /* 0x09D53A move.w #$190,$c(a4) */

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09D540 move.w $30fa(a5),d0 */
    push_long(m, r, 0x0009D54Au);                   /* 0x09D544 jsr $9a862.l */
    helper_09A862(m, r);
    wr16(m, a4 + 0x22u, (uint16_t)r->d[0]);         /* 0x09D54A move.w d0,$22(a4) */
    wr32(m, a4 + 0x14u, 0xFFF90000u);               /* 0x09D54E move.l #$fff90000,$14(a4) */
    wr32(m, a6, 0x0009D55Eu);                       /* 0x09D556 move.l #$9d55e,(a6) */
    r->a[7] += 4u;                                  /* 0x09D55C rts */
    return 0;
}
