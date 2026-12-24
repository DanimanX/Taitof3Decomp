/* ROM 0x068868: advance and render sprite animation slot 6 (id 0x0075, max 4 frames) via 0x05FB8A. */
#include "kk_auto.h"

/* ROM 0x05FB8A: tick and draw sprite animation slot (D0 high byte = slot, low word = id, D1.b = max frame). */
static int sKk_05FB8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t slot, timer, d2w, d3w, d5w;
    uint32_t a0, a1, a2;

    if (rd8(m, a5 + 0x67C2u) == 0x44u) {                           /* 0x05FB8A cmpi.b #$44,$67c2(a5) */
        /* 0x05FB90 (not run in this copy, not counted here: validated in another file) */
        r->a[7] = sp + 4u;                                         /* 0x05FC46 rts */
        return 0;
    }

    r->a[7] = sp - 52u;                                            /* 0x05FB94 movem.l d0-d7/a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);
    wr32(m, r->a[7] + 32u, r->a[0]);
    wr32(m, r->a[7] + 36u, r->a[1]);
    wr32(m, r->a[7] + 40u, r->a[2]);
    wr32(m, r->a[7] + 44u, r->a[3]);
    wr32(m, r->a[7] + 48u, r->a[4]);

    slot = (uint16_t)((r->d[0] >> 16) & 0xFFu);                    /* 0x05FB98..0x05FB9C */
    slot = (uint16_t)(slot << 2);                                  /* 0x05FBA0..0x05FBA2 */
    r->d[2] = set_word(r->d[2], slot);
    a0 = rd32(m, 0x0005F884u + (uint32_t)(int32_t)(int16_t)slot); /* 0x05FBA4..0x05FBAA */
    r->a[0] = a0;

    wr8(m, a0 + 0x0Eu, (uint8_t)r->d[1]);                          /* 0x05FBAC move.b d1,$e(a0) */
    timer = rd16(m, a0 + 4u);                                      /* 0x05FBB0 move.w $4(a0),d1 */
    r->d[1] = set_word(r->d[1], timer);
    a1 = rd32(m, a0);                                              /* 0x05FBB4 movea.l (a0),a1 */
    r->a[1] = a1;

    if ((int16_t)timer >= (int16_t)rd16(m, a1)) {                  /* 0x05FBB6..0x05FBBC */
        if ((int8_t)rd8(m, a0 + 0x0Eu) >= 0) {                     /* 0x05FBC0..0x05FBC4 */
            uint8_t idx = rd8(m, a0 + 0x0Fu);                      /* 0x05FBC8..0x05FBCA */
            r->d[1] = (uint32_t)idx;
            if (idx == rd8(m, a0 + 0x0Eu)) {                       /* 0x05FBCE..0x05FBD2 */
                /* 0x05FBD2 (not run in this copy, not counted here: validated in another file) */
                goto draw;
            }
        }
        wr32(m, a0 + 6u, rd32(m, a0 + 6u) + 2u);                   /* 0x05FBD6 addq.l #$2,$6(a0) */
        wr8(m, a0 + 0x0Fu, (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u));    /* 0x05FBDA addq.b #$1,$f(a0) */
        a2 = rd32(m, a0 + 6u);                                     /* 0x05FBDE movea.l $6(a0),a2 */
        r->a[2] = a2;
        if ((int16_t)rd16(m, a2) < 0) {                            /* 0x05FBE2..0x05FBE4 */
            /* 0x05FBE8 (not run in this copy, not counted here: validated in another file) */
            if ((int32_t)r->d[0] < 0) {
                wr32(m, a0 + 6u, rd32(m, a0 + 6u) - 2u);
                wr8(m, a0 + 0x0Fu, (uint8_t)(rd8(m, a0 + 0x0Fu) - 1u));
            } else {
                wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));
                wr8(m, a0 + 0x0Fu, 0u);
            }
        }
        wr16(m, a0 + 4u, 0u);                                      /* 0x05FC0A move.w #$0,$4(a0) */
    }

draw:
    a2 = rd32(m, a0 + 6u);                                         /* 0x05FC10 movea.l $6(a0),a2 */
    r->a[2] = a2;
    if (rd16(m, a2) != 0u) {                                       /* 0x05FC14..0x05FC16 */
        r->d[0] = set_word(r->d[0], rd16(m, a2));                  /* 0x05FC1A move.w (a2),d0 */
        d2w = (uint16_t)(rd16(m, a1 + 2u) + rd16(m, a5 + 0x677Eu));/* 0x05FC1C, 0x05FC24 */
        d3w = (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x6782u));/* 0x05FC20, 0x05FC28 */
        d5w = rd16(m, a1 + 6u);                                    /* 0x05FC2C move.w $6(a1),d5 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[5] = set_word(r->d[5], d5w);

        push_long(m, r, a0);                                       /* 0x05FC30 movem.l a0,-(a7) */
        push_long(m, r, 0x0005FC3Au);                              /* 0x05FC34 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
        r->a[0] = rd32(m, r->a[7]);                                /* 0x05FC3A movem.l (a7)+,a0 */
        r->a[7] += 4u;
    }

    wr16(m, r->a[0] + 4u, (uint16_t)(rd16(m, r->a[0] + 4u) + 1u)); /* 0x05FC3E addq.w #$1,$4(a0) */

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05FC42 movem.l (a7)+,d0-d7/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);
    r->a[7] = sp + 4u;                                             /* 0x05FC46 rts */
    return 0;
}

int Kk_068868(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 4u;                                             /* 0x068868 movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    r->d[1] = set_word(r->d[1], 4u);                               /* 0x06886C move.w #$4,d1 */
    r->d[0] = 0x00060075u;                                         /* 0x068870 move.l #$60075,d0 */
    push_long(m, r, 0x0006887Cu);                                  /* 0x068876 jsr $5fb8a.l */
    if (sKk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                                    /* 0x06887C movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                                             /* 0x068880 rts */
    return 0;
}
