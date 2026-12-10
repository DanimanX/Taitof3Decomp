/* ROM 0x093FE4: Process damage, sprites and collision slots for the second object phase. */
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

int Gl_093FE4(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x093FE4 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[2] = rd32(m, r->a[4] + 0x8u + 8u);
    push_long(m, r, 0x93FF0u); /* 0x093FEA jsr $302d8.l */
    if (Gl_0302D8(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], r->d[1]); /* 0x093FF0 move.w d1, d0 */
    if ((uint16_t)r->d[0] == 0) /* 0x093FF2 beq.b $94000 */
        goto check_ground_hit;
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu); /* 0x093FF4 andi.w #$3fff, d0 */
    wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]); /* 0x093FF8 sub.w d0, $36(a4) */
    if ((int16_t)rd16(m, r->a[4] + 0x36u) < 0) /* 0x093FFC bmi.w $94016 */
        goto handle_damage;

check_ground_hit:
    push_long(m, r, 0x94006u); /* 0x094000 jsr $25632.l */
    if (Gl_025632(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], r->d[1]); /* 0x094006 move.w d1, d0 */
    if ((uint16_t)r->d[0] == 0) /* 0x094008 beq.b $9402e */
        goto draw_sprites;
    r->d[0] = set_word(r->d[0], r->d[0] & 0x3FFFu); /* 0x09400A andi.w #$3fff, d0 */
    wr16(m, r->a[4] + 0x36u, rd16(m, r->a[4] + 0x36u) - r->d[0]); /* 0x09400E sub.w d0, $36(a4) */
    if ((int16_t)rd16(m, r->a[4] + 0x36u) >= 0) /* 0x094012 bpl.w $9402e */
        goto draw_sprites;

handle_damage:
    r->d[0] = 0x5000u; /* 0x094016 move.l #$5000, d0 */
    push_long(m, r, 0x94022u); /* 0x09401C jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x88u, 0x1u); /* 0x094022 move.w #$1, $88(a4) */
    push_long(m, r, 0x9402Eu); /* 0x094028 jsr $30880.l */
    if (release_collision(m, r) < 0)
        return -1;

draw_sprites:
    /* 0x09402E btst.b #$0, $79(a4) */
    if ((uint8_t)(rd8(m, r->a[4] + 0x79u) & (1u << 0x0u)) != 0) /* 0x094034 bne.b $94072 */
        goto update_slots;
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x74u)); /* 0x094036 move.w $74(a4), d0 */
    r->a[0] = rd32(m, 0x940BEu + 4u * (int16_t)r->d[0]); /* 0x09403A movea.l $82(a16, d0.w * 4), a0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x094040 move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu); /* 0x094044 move.l $c(a4), d1 */
    r->d[3] = set_word(r->d[3], 0x24u); /* 0x094048 move.w #$24, d3 */
    push_long(m, r, 0x94052u); /* 0x09404C jsr $2d0c4.l */
    if (Gl_02D0C4(m, r) < 0)
        return -1;
    r->a[0] = 0xC45B4u; /* 0x094052 lea.l $c45b4.l, a0 */
    r->d[0] = rd32(m, r->a[4] + 0x8u); /* 0x094058 move.l $8(a4), d0 */
    r->d[1] = rd32(m, r->a[4] + 0xCu); /* 0x09405C move.l $c(a4), d1 */
    r->d[3] = set_word(r->d[3], 0x22u); /* 0x094060 move.w #$22, d3 */
    push_long(m, r, 0x9406Au); /* 0x094064 jsr $2d004.l */
    if (Gl_02D004(m, r) < 0)
        return -1;
    wr16(m, r->a[4] + 0x24u, r->d[0]); /* 0x09406A move.w d0, $24(a4) */
    wr16(m, r->a[4] + 0x26u, r->d[1]); /* 0x09406E move.w d1, $26(a4) */

update_slots:
    /* 0x094072 tst.w $88(a4) */
    if ((uint16_t)rd16(m, r->a[4] + 0x88u) != 0) /* 0x094076 bne.b $940a2 */
        goto advance_timer;
    r->d[0] = set_word(r->d[0], 0xC0u); /* 0x094078 move.w #$c0, d0 */
    r->d[1] = set_word(r->d[1], 0xC0u); /* 0x09407C move.w #$c0, d1 */
    r->a[0] = r->a[4] + 0x3Cu; /* 0x094080 lea.l $3c(a4), a0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[4] + 0x7Cu)); /* 0x094084 move.w $7c(a4), d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16); /* 0x094088 swap d2 */
    r->d[2] = set_word(r->d[2], 0x8000u); /* 0x09408A move.w #$8000, d2 */
    r->d[3] = set_word(r->d[3], 0x8000u); /* 0x09408E move.w #$8000, d3 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0x44u)); /* 0x094092 move.w $44(a4), d4 */
    r->d[5] = rd32(m, r->a[4] + 0x8u); /* 0x094096 movem.l $8(a4), d5-d7 */
    r->d[6] = rd32(m, r->a[4] + 0x8u + 4u);
    r->d[7] = rd32(m, r->a[4] + 0x8u + 8u);
    push_long(m, r, 0x940A2u); /* 0x09409C jsr $3043a.l */
    if (update_collision(m, r) < 0)
        return -1;

advance_timer:
    wr16(m, r->a[4] + 0x78u, rd16(m, r->a[4] + 0x78u) + 0x1u); /* 0x0940A2 addq.w #$1, $78(a4) */
    r->a[7] += 4u; /* 0x0940A6 rts */
    return 0;
}
