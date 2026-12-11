/* ROM 0x050132: Stage-11 boss "front turret" part 0 tick. Loads the part's
 * screen position from the camera (A5-$4504), runs the aim/state dispatch at
 * A4+0x80 (Gl_051FBE), applies the hit to the part's HP at A4+0x9C, draws the
 * turret (Gl_02A2D4 + Gl_030446) or arms the blink/explode sequence, and
 * finally tail-jumps through A4+0xB8 to the next part (0x050276 -> 0x0503BA ->
 * 0x0504FE -> 0x05074C), i.e. the four front-turret blocks are a straight
 * chain inside one tick. The four blocks differ only in their field offsets and
 * sprite constants, so they share one parameterised body here. */
#include "gl_auto.h"

/* 0x03A3B8: allocate a 0x180-byte effect slot from 0x414208/0x418A08, carried
 * over from the accepted gl_050752.c. */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t nb;

    push_long(m, r, r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x6209u);
    wr8(m, a5 + 0x6209u, nb);
    if ((nb & 0x80u) != 0u) {
        a1 = 0x00418A08u;
        d7 = 0x2Fu;
        for (;;) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u)
                goto alloc;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        a1 = 0x00414208u;
        d7 = 0x2Fu;
        for (;;) {
            if (rd16(m, a1) == 0u)
                goto alloc;
            a1 += 0x180u;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;

alloc:
    wr16(m, a1, (uint16_t)r->d[3]);
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u));
    wr32(m, a1 + 8u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;
    return 0;
}

/* One front-turret block: 0x80/0xA0/0xC0/0xE0 group in A4. */
typedef struct {
    uint32_t addr;                                  /* block entry address */
    uint16_t a3_off, hit_off, state_off, hp_off, flash_off, dead_off, frame_off;
    uint16_t tail_off;
    uint16_t y_off;
    uint32_t dy;
    uint32_t ret_fbe, ret_7f8, ret_2d4, ret_446, ret_1f24, ret_884, ret_3b8;
    uint32_t state_dead, ret_tail;
} ft_t;

static const ft_t FT[4] = {
    /* ROM 0x050132: front turret 0 (a3=a4+0x80), tail jmp ([$b8,a4]) */
    { 0x00050132u, 0x80u, 0x84u, 0x98u, 0x9Cu, 0x9Eu, 0x9Fu, 0x93u, 0xB8u, 0x0170u, 0x00022800u,
      0x05014Eu, 0x050158u, 0x05019Au, 0x0501C2u, 0x0501D2u, 0x0501DCu, 0x050218u,
      0x050242u, 0x050270u },
    /* ROM 0x050276: front turret 1 (a3=a4+0xA0), tail jmp ([$d8,a4]) */
    { 0x00050276u, 0xA0u, 0xA4u, 0xB8u, 0xBCu, 0xBEu, 0xBFu, 0xB3u, 0xD8u, 0x0150u, 0x0001F800u,
      0x050292u, 0x05029Cu, 0x0502DEu, 0x050306u, 0x050316u, 0x050320u, 0x05035Cu,
      0x050386u, 0x0503B4u },
    /* ROM 0x0503BA: front turret 2 (a3=a4+0xC0), tail jmp ([$f8,a4]) */
    { 0x000503BAu, 0xC0u, 0xC4u, 0xD8u, 0xDCu, 0xDEu, 0xDFu, 0xD3u, 0xF8u, 0x0090u, 0x0000D800u,
      0x0503D6u, 0x0503E0u, 0x050422u, 0x05044Au, 0x05045Au, 0x050464u, 0x0504A0u,
      0x0504CAu, 0x0504F8u },
    /* ROM 0x0504FE: front turret 3 (a3=a4+0xE0), tail jmp ([$100,a4]) */
    { 0x000504FEu, 0xE0u, 0xE4u, 0xF8u, 0xFCu, 0xFEu, 0xFFu, 0xF3u, 0x0100u, 0x0070u, 0x0000A800u,
      0x05051Au, 0x050524u, 0x050566u, 0x05058Eu, 0x05059Eu, 0x0505A6u, 0x0505DEu,
      0x05060Eu, 0x05063Cu }
};

static int run_ft(const f3mem_t *m, f3regs_t *r, const ft_t *t)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, hp;
    uint32_t smoke_fn;
    uint8_t b;

    /* movem.w -$4504(a5),d0-d1 ; addi.w #$0,d0 ; addi.w #y,d1 ;
     * movem.w d0-d1,8(a3)                                             */
    d0w = rd16(m, a5 - 0x4504u);
    d1w = (uint16_t)(rd16(m, a5 - 0x4502u) + t->y_off);
    r->d[0] = (uint32_t)(int32_t)(int16_t)d0w;
    r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;
    wr16(m, a4 + t->a3_off + 0x08u, d0w);
    wr16(m, a4 + t->a3_off + 0x0Au, d1w);

    r->a[3] = a4 + t->a3_off;                           /* lea (a3_off)(a4),a3 */
    push_long(m, r, t->ret_fbe);
    if (Gl_051FBE(m, r) < 0)
        return -1;

    r->a[0] = a4 + t->hit_off;                          /* lea (hit)(a4),a0 */
    push_long(m, r, t->ret_7f8);
    if (Gl_0307F8(m, r) < 0)
        return -1;

    /* sne.b 0x11(a0): Z comes from the callee's tst.w d1 */
    b = ((uint16_t)r->d[1] != 0u) ? 0xFFu : 0x00u;
    wr8(m, a4 + t->hit_off + 0x11u, b);
    if ((uint16_t)r->d[1] == 0u) {
        wr8(m, a4 + t->flash_off, 0u);                  /* sf.b flash */
    } else {
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);              /* move.w d1,d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] & 0x3FFFu);    /* andi.w #$3fff */
        hp = (uint16_t)(rd16(m, a4 + t->hp_off) - (uint16_t)r->d[0]);
        wr16(m, a4 + t->hp_off, hp);                    /* sub.w d0,hp(a4) */
        if ((hp & 0x8000u) != 0u)
            goto dead;
        wr8(m, a4 + t->flash_off, (uint8_t)~rd8(m, a4 + t->flash_off)); /* not.b */
    }

    /* draw the live turret */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));   /* move.w $46(a4),d3 */
    if (rd8(m, a4 + t->flash_off) != 0u)                /* tst.b flash ; beq */
        r->d[3] = 0x00000042u;                          /* moveq #$42,d3 */
    r->d[0] = 0u;                                       /* moveq #$0,d0 */
    r->d[1] = set_word(r->d[1], t->y_off);              /* move.w #y,d1 */
    r->d[5] = (uint32_t)(rd8(m, a4 + t->frame_off) >> 4); /* move.b frame,d5 ; lsr.w #4 */
    r->a[0] = 0x000C4904u;                              /* lea $c4904.l,a0 */
    push_long(m, r, t->ret_2d4);
    if (Gl_02A2D4(m, r) < 0)
        return -1;

    r->d[2] = rd32(m, a4 + t->hp_off);                  /* move.l hp(a4),d2 */
    r->d[2] = set_word(r->d[2], 0x0002u);               /* move.w #$2,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[2]);     /* move.w d2,d3 */
    r->d[4] = 0u;                                       /* moveq #$0,d4 */
    r->d[5] = rd32(m, a4 + 0x08u);                      /* movem.l $8(a4),d5-d7 */
    r->d[6] = rd32(m, a4 + 0x0Cu);
    r->d[7] = rd32(m, a4 + 0x10u);
    r->d[6] += t->dy;                                   /* addi.l #dy,d6 */
    r->a[0] = a4 + t->hit_off;                          /* lea (hit)(a4),a0 */
    push_long(m, r, t->ret_446);
    if (Gl_030446(m, r) < 0)
        return -1;
    goto tail;

dead:
    r->d[0] = 0x00000500u;                              /* move.l #$500,d0 */
    push_long(m, r, t->ret_1f24);
    if (Gl_001F24(m, r) < 0)
        return -1;
    r->a[0] = a4 + t->hit_off;                          /* lea (hit)(a4),a0 */
    push_long(m, r, t->ret_884);
    if (Gl_030884(m, r) < 0)
        return -1;
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u)); /* addq.w #1 */
    wr32(m, a4 + t->state_off, t->state_dead);          /* move.l #state_dead,state */
    wr8(m, a4 + t->dead_off, 0xFFu);                    /* st.b dead */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F0Au);     /* move.b -$7f0a(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((uint8_t)r->d[0] & 0x03u); /* andi.b #3 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x10u);
    wr8(m, a4 + t->flash_off, (uint8_t)r->d[0]);        /* move.b d0,flash */

    r->d[0] = 0u;                                       /* moveq #$0,d0 */
    r->d[1] = t->dy;                                    /* move.l #dy,d1 */
    r->d[2] = 0xFFFFFF00u;                              /* move.l #$ffffff00,d2 */
    r->d[3] = 0x0000001Bu;                              /* moveq #$1b,d3 */
    r->d[4] = 0x40000002u;                              /* move.l #$40000002,d4 */
    push_long(m, r, t->ret_3b8);
    sub_03A3B8(m, r);
    if (r->a[1] != 0u) {                                /* beq state_dead */
        uint32_t a1 = r->a[1];
        r->a[0] = a4 + 0x08u;                           /* lea $8(a4),a0 */
        wr32(m, a1 + 0x3Cu, r->a[0]);                   /* move.l a0,$3c(a1) */
        smoke_fn = 0x00052548u;
        wr32(m, a1 + 0x60u, smoke_fn);                  /* move.l #$52548,$60(a1) */
        r->d[0] = rd32(m, a4 + 0x18u);                  /* movem.l $18(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x1Cu);
        r->d[2] = rd32(m, a4 + 0x20u);
        wr32(m, a1 + 0x18u, r->d[0]);                   /* movem.l d0-d2,$18(a1) */
        wr32(m, a1 + 0x1Cu, r->d[1]);
        wr32(m, a1 + 0x20u, r->d[2]);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F09u);    /* move.b -$7f09(a5),d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((uint8_t)r->d[0] & 0x03u);
        wr8(m, a1 + 0x64u, (uint8_t)r->d[0]);           /* move.b d0,$64(a1) */
    }

    /* state_dead: blink countdown */
    b = (uint8_t)(rd8(m, a4 + t->flash_off) - 1u);      /* subq.b #$1,flash */
    wr8(m, a4 + t->flash_off, b);
    if ((b & 0x80u) != 0u) {
        wr32(m, a4 + t->state_off, t->ret_tail);        /* move.l #tail,state */
        goto tail;
    }
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));   /* move.w $46(a4),d3 */
    r->d[0] = 0u;                                       /* moveq #$0,d0 */
    r->d[1] = set_word(r->d[1], t->y_off);              /* move.w #y,d1 */
    r->d[5] = (uint32_t)(rd8(m, a4 + t->frame_off) >> 4); /* move.b frame,d5 ; lsr.w #4 */
    r->a[0] = 0x000C4904u;                              /* lea $c4904.l,a0 */
    push_long(m, r, t->ret_tail);
    if (Gl_02A2D4(m, r) < 0)
        return -1;

tail:
    /* jmp ((tail_off),a4): next part of the chain (no return address pushed,
     * the successor's rts returns to our caller). */
    {
        uint32_t fn = rd32(m, r->a[4] + t->tail_off);

        if (fn == 0x00050276u)
            return run_ft(m, r, &FT[1]);
        if (fn == 0x000503BAu)
            return run_ft(m, r, &FT[2]);
        if (fn == 0x000504FEu)
            return run_ft(m, r, &FT[3]);
        if (fn == 0x0005074Cu)                          /* 0x05074C jmp ([$110,a4]) */
            return Gl_050752(m, r);
        return -1;                                      /* target not translated */
    }
}

int Gl_050132(const f3mem_t *m, f3regs_t *r)
{
    return run_ft(m, r, &FT[0]);
}
