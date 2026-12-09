/* ROM 0x07C2B2: per-frame enemy hit handling.  Count the active collision
 * layers (0x30798) and subtract them from A4+0x36 (the shield); if the shield
 * goes negative the enemy dies, otherwise run the player-shot collision
 * (0x25632) and subtract the hit flags, then draw the sprite with the rounded
 * angle from A4+0x38 (0x2DB44), run the depth/scroll update (0x2B310), and
 * despawning when the object left the screen (0x30880). */
#include "gl_auto.h"

int Gl_07C2B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d5;
    uint16_t v;

    wr16(m, a4 + 0x60u, (uint16_t)(rd16(m, a4 + 0x60u) + 1u)); /* 0x07C2B2 addq.w #1 */
    wr8(m, a4 + 0x3Bu, 0u);                        /* 0x07C2B6 sf.b $3b(a4) */

    push_long(m, r, 0x07C2C0u);                    /* 0x07C2BA jsr $30798 */
    if (Gl_030798(m, r) < 0) {
        return -1;
    }
    if ((r->d[1] & 0xFFFFu) != 0u) {               /* 0x07C2C0 beq (tst.w d1) */
        v = (uint16_t)(rd16(m, a4 + 0x36u) - (r->d[1] & 0xFFFFu));
        wr16(m, a4 + 0x36u, v);                    /* 0x07C2C2 sub.w d1,$36(a4) */
        if ((v & 0x8000u) != 0u) {                 /* 0x07C2C6 bmi.w $7c364 */
            /* 0x07C364: shield gone -> explode.  0x308B8 is not translated. */
            return -1;
        }
        wr8(m, a4 + 0x3Bu, 0xFFu);                 /* 0x07C2CA st.b $3b(a4) */
    }

    push_long(m, r, 0x07C2D4u);                    /* 0x07C2CE jsr $25632 */
    if (Gl_025632(m, r) < 0) {
        return -1;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x07C2D4 move.w d1,d0 */
    if ((r->d[1] & 0xFFFFu) != 0u) {               /* 0x07C2D6 beq */
        d0 = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0x3FFFu)); /* 0x07C2D8 andi.w #$3fff */
        r->d[0] = d0;
        v = (uint16_t)(rd16(m, a4 + 0x36u) - (d0 & 0xFFFFu));
        wr16(m, a4 + 0x36u, v);                    /* 0x07C2DC sub.w d0,$36(a4) */
        if ((v & 0x8000u) != 0u) {                 /* 0x07C2E0 bmi.w $7c382 */
            /* 0x07C382: killed by the player.  0x30880 is not translated. */
            return -1;
        }
        wr8(m, a4 + 0x3Bu, 0xFFu);                 /* 0x07C2E4 st.b $3b(a4) */
    }

    if (rd8(m, a4 + 0x3Au) != 0u) {                /* 0x07C2E8 tst.b $3a(a4) ; bne */
        wr8(m, a4 + 0x3Au, 0u);                    /* 0x07C304 sf.b $3a(a4) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x07C308 */
    } else if (rd8(m, a4 + 0x3Bu) != 0u) {         /* 0x07C2EE tst.b $3b(a4) ; beq */
        wr8(m, a4 + 0x3Au, 0xFFu);                 /* 0x07C2F4 st.b $3a(a4) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) |
                  ((rd16(m, a4 + 0x46u) & 0xC0u) + 2u); /* 0x07C2F8..0x07C300 */
    } else {
        wr8(m, a4 + 0x3Au, 0u);                    /* 0x07C304 sf.b $3a(a4) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x07C308 */
    }

    r->d[0] = rd32(m, a4 + 0x8u);                  /* 0x07C30C movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[5] = 0u;                                  /* 0x07C312 moveq #0,d5 */
    d5 = (uint32_t)rd8(m, a4 + 0x38u);             /* 0x07C314 move.b $38(a4),d5 */
    d5 = (d5 + 8u) & 0xFFu;                        /* 0x07C318 addq.b #8,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (d5 >> 4); /* 0x07C31A lsr.b #4,d5 */
    r->a[0] = 0x000C2484u;                         /* 0x07C31C lea $c2484,a0 */

    push_long(m, r, 0x07C328u);                    /* 0x07C322 jsr $2db44 */
    if (Gl_02DB44(m, r) < 0) {
        return -1;
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x07C328 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    r->d[0] = rd32(m, a4 + 0x8u);                  /* 0x07C32E movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x07C334 */

    push_long(m, r, 0x07C33Eu);                    /* 0x07C338 jsr $2b310 */
    if (Gl_02B310(m, r) < 0) {
        return -1;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u); /* 0x07C33E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((r->d[0] & 0xFFFFu) + 0xC8u);       /* 0x07C342 */
    if ((r->d[0] & 0xFFFFu) > 0x190u) {            /* 0x07C346 cmpi.w #$190 ; bhi */
        push_long(m, r, 0x07C3ACu);                /* 0x07C3A6 jsr $30880 (not translated) */
        return -1;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x26u); /* 0x07C34E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((r->d[0] & 0xFFFFu) + 0x110u);      /* 0x07C352 */
    if ((r->d[0] & 0xFFFFu) > 0x220u) {            /* 0x07C356 cmpi.w #$220 ; bhi */
        push_long(m, r, 0x07C3ACu);                /* 0x07C3A6 jsr $30880 (not translated) */
        return -1;
    }

    return Gl_030738(m, r);                        /* 0x07C35E jmp $30738 (tail) */
}
