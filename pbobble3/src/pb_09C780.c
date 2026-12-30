/* ROM 0x09C780: reset object/sprite queues, initialize transition sprite state, and clear countdown/bitmask flags. */
#include "pb_auto.h"

/* ROM 0x08A516: reset sorted-sprite queue count A5+0xA0C. */
static int sub_08A516(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x0A0Cu, 0u);             /* 0x08A516 clr.w $a0c(a5) */
    r->a[7] += 4u;                              /* 0x08A51A rts */
    return 0;
}

/* ROM 0x09A806: compute transition sprite screen position (D0.w, D1.w) for player index D0.w. */
static int sub_09A806(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    int32_t idx = (int32_t)(int16_t)r->d[0];
    uint32_t ptr;
    uint16_t d2w, x, y;

    r->a[7] = save_sp;                          /* 0x09A806 movem.l d2/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->a[0]);

    /* 0x09A80A..0x09A816 lea.l $9a8e8.l, a0 ; movea.l (a0, d0.w * 4), a0 ; move.b (a0), d2 ; andi.w #$ff, d2 */
    ptr = rd32(m, (uint32_t)(0x0009A8E8 + idx * 4));
    d2w = (uint16_t)rd8(m, ptr);
    d2w = (uint16_t)((d2w << 1) + (uint16_t)idx); /* 0x09A81A..0x09A81C lsl.w #1, d2 ; add.w d0, d2 */
    /* 0x09A81E..0x09A824 lea.l $9a8f4.l, a0 ; move.w (a0, d2.w * 2), d2 */
    d2w = rd16(m, (uint32_t)(0x0009A8F4 + (int32_t)(int16_t)d2w * 2));
    /* 0x09A828..0x09A836 lea.l $9a8e0.l, a0 ; move.w 2(a0, d0.w * 4), d1 ; move.w (a0, d0.w * 4), d0 ; add.w d2, d0 */
    y = rd16(m, (uint32_t)(0x0009A8E0 + idx * 4 + 2));
    x = (uint16_t)(rd16(m, (uint32_t)(0x0009A8E0 + idx * 4)) + d2w);
    r->d[1] = set_word(r->d[1], y);
    r->d[0] = set_word(r->d[0], x);

    r->d[2] = rd32(m, save_sp + 0u);            /* 0x09A838 movem.l (a7)+, d2/a0 */
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                          /* 0x09A83C rts */
    return 0;
}

/* ROM 0x09A776: initialize transition sprite position, palette/priority, and script for A5+0x30F8. */
static int sub_09A776(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    int32_t idx;
    uint16_t char_id;
    uint32_t ptr;
    int rc;

    r->a[7] = save_sp;                          /* 0x09A776 movem.l d0/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30F8u)); /* 0x09A77A move.w $30f8(a5), d0 */
    push_long(m, r, 0x0009A782u);               /* 0x09A77E bsr.w $9a806 */
    if ((rc = sub_09A806(m, r)) < 0) return rc;

    wr16(m, a5 + 0x30F2u, (uint16_t)r->d[0]);   /* 0x09A782 move.w d0, $30f2(a5) */
    wr16(m, a5 + 0x30F4u, (uint16_t)r->d[1]);   /* 0x09A786 move.w d1, $30f4(a5) */

    idx = (int32_t)(int16_t)rd16(m, a5 + 0x30F8u); /* 0x09A78A move.w $30f8(a5), d0 */
    wr16(m, a5 + 0x30F0u, rd16(m, (uint32_t)(0x0009A8F0 + idx * 2))); /* 0x09A78E..0x09A794 */
    ptr = rd32(m, (uint32_t)(0x0009A8E8 + idx * 4)); /* 0x09A79A..0x09A7A0 */
    char_id = (uint16_t)rd8(m, ptr);            /* 0x09A7A4..0x09A7A6 move.b (a0), d0 ; andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], char_id);
    wr16(m, a5 + 0x30F6u, char_id);             /* 0x09A7AA move.w d0, $30f6(a5) */
    r->a[0] = 0x0009A968u;                      /* 0x09A7AE lea.l $9a968.l, a0 */

    push_long(m, r, 0x0040B0E4u);               /* 0x09A7B4 move.l #$40b0e4, -(a7) */
    push_long(m, r, rd32(m, r->a[0] + (uint32_t)char_id * 4u)); /* 0x09A7BA move.l (a0, d0.w * 4), -(a7) */
    push_long(m, r, 0x0009A7C4u);               /* 0x09A7BE jsr $8a414.l */
    if ((rc = Pb_08A414(m, r)) < 0) return rc;
    r->a[7] += 8u;                              /* 0x09A7C4 addq.w #$8, a7 */

    r->d[0] = rd32(m, save_sp + 0u);            /* 0x09A7C6 movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                          /* 0x09A7CA rts */
    return 0;
}

int Pb_09C780(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009C786u);               /* 0x09C780 jsr $8a480.l */
    if ((rc = Pb_08A480(m, r)) < 0) return rc;
    push_long(m, r, 0x0009C78Cu);               /* 0x09C786 jsr $8a516.l */
    if ((rc = sub_08A516(m, r)) < 0) return rc;
    push_long(m, r, 0x0009C792u);               /* 0x09C78C jsr $9a776.l */
    if ((rc = sub_09A776(m, r)) < 0) return rc;

    wr16(m, a5 - 0x03F6u, 0xFFFFu);             /* 0x09C792 move.w #$ffff, -$3f6(a5) */
    wr8(m, a5 - 0x03EEu, 0u);                   /* 0x09C798 clr.b -$3ee(a5) */
    wr16(m, a5 + 0x3102u, 0x00E8u);             /* 0x09C79C move.w #$e8, $3102(a5) */
    r->a[7] += 4u;                              /* 0x09C7A2 rts */
    return 0;
}
