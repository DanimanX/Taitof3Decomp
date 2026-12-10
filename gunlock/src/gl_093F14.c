/* ROM 0x093F14: Process damage, sprites and collision slots for the first object phase. */
#include "gl_auto.h"

/* ROM 0x03043A: Dispatch the collision-slot update. */
static int update_collision(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] + 0x45ECu) >= 0) /* 0x03043A–0x03043E */
        return Gl_030446(m, r);                 /* 0x030446 (no capture reaches it yet, not counted) */
    return Gl_030884(m, r);                     /* 0x030440 */
}

/* ROM 0x030880: Release collision slots owned by the object. */
static int release_collision(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;                 /* 0x030880 */
    return Gl_030884(m, r);                     /* 0x030884 */
}

int Gl_093F14(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x093F14 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    push_long(m, r, 0x93F20u); /* 0x093F1A jsr $302d8.l */
    if (Gl_0302D8(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], r->d[1]); /* 0x093F20 move.w d1, d0 */
    if ((uint16_t)r->d[0] == 0) /* 0x093F22 beq.b $93f2e */
        goto check_ground_hit;
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu); /* 0x093F24 andi.w #$3fff, d0 */
    wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]); /* 0x093F28 sub.w d0, $36(a4) */
    if ((int16_t)rd16(m, r->a[4] + 0x36u) < 0) /* 0x093F2C bmi.b $93f42 */
        goto handle_damage;

check_ground_hit:
    push_long(m, r, 0x93F34u); /* 0x093F2E jsr $25632.l */
    if (Gl_025632(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], r->d[1]); /* 0x093F34 move.w d1, d0 */
    if ((uint16_t)r->d[0] == 0) /* 0x093F36 beq.b $93f5a */
        goto draw_sprites;
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu); /* 0x093F38 andi.w #$3fff, d0 */
    wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]); /* 0x093F3C sub.w d0, $36(a4) */
    if ((int16_t)rd16(m, r->a[4] + 0x36u) >= 0) /* 0x093F40 bpl.b $93f5a */
        goto draw_sprites;

handle_damage:
    r->d[0] = 0x5000u; /* 0x093F42 move.l #$5000, d0 */
    push_long(m, r, 0x93F4Eu); /* 0x093F48 jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x88u, 0x1u); /* 0x093F4E move.w #$1, $88(a4) */
    push_long(m, r, 0x93F5Au); /* 0x093F54 jsr $30880.l */
    if (release_collision(m, r) < 0)
        return -1;

draw_sprites:
    /* 0x093F5A btst.b #$0, $79(a4) */
    if ((uint8_t)(rd8(m, r->a[4] + 0x79u) & (1u << 0x0u)) != 0) /* 0x093F60 bne.b $93f86 */
        goto draw_overlay;
    r->a[0] = 0xC45B4u; /* 0x093F62 lea.l $c45b4.l, a0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x093F68 move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu); /* 0x093F6C move.l $c(a4), d1 */
    r->d[3] = set_word(r->d[3], 0x22u); /* 0x093F70 move.w #$22, d3 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u)); /* 0x093F74 move.w $44(a4), d4 */
    push_long(m, r, 0x93F7Eu); /* 0x093F78 jsr $2d044.l */
    if (Gl_02D044(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x24u, r->d[0]); /* 0x093F7E move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x26u, r->d[1]); /* 0x093F82 move.w d1, $26(a4) */

draw_overlay:
    /* 0x093F86 cmpi.w #$2, $7e(a4) */
    if ((uint16_t)rd16(m, r->a[4] + 0x7Eu) == (uint16_t)0x2u) /* 0x093F8C beq.b $93fae */
        goto update_slots;
    r->a[0] = 0xC3AA4u; /* 0x093F8E lea.l $c3aa4.l, a0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x093F94 move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu); /* 0x093F98 move.l $c(a4), d1 */
    r->d[3] = set_word(r->d[3], 0x22u); /* 0x093F9C move.w #$22, d3 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x86u)); /* 0x093FA0 move.w $86(a4), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[4] + 0x7Eu)); /* 0x093FA4 move.w $7e(a4), d5 */
    push_long(m, r, 0x93FAEu); /* 0x093FA8 jsr $2d284.l */
    if (Gl_02D284(m, r) < 0)
        return -1;

update_slots:
    /* 0x093FAE tst.w $88(a4) */
    if ((uint16_t)rd16(m, r->a[4] + 0x88u) != 0) /* 0x093FB2 bne.b $93fde */
        goto advance_timer;
    r->d[0] = set_word(r->d[0], 0xC0u); /* 0x093FB4 move.w #$c0, d0 */
    r->d[1] = set_word(r->d[1], 0xC0u); /* 0x093FB8 move.w #$c0, d1 */
    r->a[0] = r->a[4] + 0x3Cu; /* 0x093FBC lea.l $3c(a4), a0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x7Cu)); /* 0x093FC0 move.w $7c(a4), d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16); /* 0x093FC4 swap d2 */
    r->d[2] = set_word(r->d[2], 0x8000u); /* 0x093FC6 move.w #$8000, d2 */
    r->d[3] = set_word(r->d[3], 0x8000u); /* 0x093FCA move.w #$8000, d3 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u)); /* 0x093FCE move.w $44(a4), d4 */
    r->d[5] = rd32(m, r->a[4] + 0x8u); /* 0x093FD2 movem.l $8(a4), d5-d7 */
    r->d[6] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[7] = rd32(m, r->a[4] + 0x8u + 8u);
    push_long(m, r, 0x93FDEu); /* 0x093FD8 jsr $3043a.l */
    if (update_collision(m, r) < 0)
        return -1;

advance_timer:
    wr16(m, r->a[4] + 0x78u, rd16(m, r->a[4] + 0x78u) + 0x1u); /* 0x093FDE addq.w #$1, $78(a4) */
    r->a[7] += 4u; /* 0x093FE2 rts */
    return 0;
}
