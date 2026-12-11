/* ROM 0x04B2F6: sprite/collision tick of the 0x4B2xx object: check collision
 * tally 0x030798, update world-to-screen Y +0xC, queue one or three sprite
 * layers (0x02A514 / 0x02A454) based on +0x42, cull offscreen (< -0xC0) or run
 * hit test 0x03058A. */
#include "gl_auto.h"

/* 0x0308A4 (no capture reaches it yet, not counted): set collision flags A5+0x464A / A5+0x544A. */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr, uint32_t a1, uint16_t d2)
{
    uint16_t d1;

    push_long(m, r, rts_addr);
    for (d1 = 0u; d1 < d2; d1++) {
        r->d[1] = set_word(r->d[1], d1);
        if ((r->d[0] >> (d1 & 0x1Fu)) & 1u) {       /* 0x0308A6 btst.l d1, d0 */
            wr8(m, a1, 0xFFu);                      /* 0x0308AA st.b (a1) */
        }
        a1 += 0x1C0u;
    }
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0308B6 rts */
}

/* 0x030880 (no capture reaches it yet, not counted): release collision flags at A4+$3C/$3E. */
static void sGl_030880(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint8_t b;

    push_long(m, r, rts_addr);
    r->a[0] = a0;                                   /* 0x030880 lea.l $3c(a4), a0 */
    r->d[2] = set_word(r->d[2], 8u);                /* 0x030884 moveq #$8, d2 */
    b = rd8(m, a0);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                  /* 0x030888 beq.b $30892 */
        sGl_0308A4(m, r, 0x00030892u, a5 + 0x464Au, 8u);
    }
    b = rd8(m, a0 + 2u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                  /* 0x030896 beq.b $308a0 */
        sGl_0308A4(m, r, 0x000308A0u, a5 + 0x544Au, 8u);
    }
    wr32(m, a0, 0u);                                /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                  /* 0x0308A2 rts */
}

int Gl_04B2F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    /* 0x04B2F6 bra.b $4b306 */
    /* 0x04B306 jsr $30798.l */
    push_long(m, r, 0x0004B30Cu);
    if (Gl_030798(m, r) < 0) {
        return -1;
    }
    /* 0x04B30C beq.b $4b322 */
    if ((uint16_t)r->d[1] != 0u) {
        /* 0x04B30E (no capture reaches it yet, not counted) */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) {
            return -1;                              /* 0x04B3EC death branch */
        }
        /* 0x04B316 tst.w $3a(a4) ; 0x04B31A bpl.b $4b322 ; 0x04B31C move.w #$1, $3a(a4) */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {
            wr16(m, a4 + 0x3Au, 0x0001u);
        }
    }

    /* 0x04B322 move.l $14(a4), d0 ; 0x04B326 sub.l -$2964(a5), d0 ; 0x04B32A move.l d0, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);
    wr32(m, a4 + 0xCu, r->d[0]);

    /* 0x04B32E tst.b $42(a4) ; 0x04B332 bne.b $4b368 */
    if (rd8(m, a4 + 0x42u) == 0u) {
        /* 0x04B334 move.w #$28, d3 */
        r->d[3] = set_word(r->d[3], 0x0028u);
        /* 0x04B338 tst.w $3a(a4) ; 0x04B33C bmi.b $4b346 */
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {
            /* 0x04B33E (no capture reaches it yet, not counted) */
            w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);
            wr16(m, a4 + 0x3Au, w);
            if ((int16_t)w >= 0) {
                r->d[3] = 0x00000002u;
            }
        }
        /* 0x04B346 movem.w $48(a4), d0-d1 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        /* 0x04B34C moveq #$0, d5 ; 0x04B34E move.b $68(a4), d5 ; 0x04B352 lsr.b #$4, d5 */
        r->d[5] = (uint32_t)(rd8(m, a4 + 0x68u) >> 4);
        /* 0x04B354 lea.l $c11a4.l, a0 ; 0x04B35A jsr $2a514.l */
        r->a[0] = 0x000C11A4u;
        push_long(m, r, 0x0004B360u);
        if (Gl_02A514(m, r) < 0) {
            return -1;
        }
        /* 0x04B360 movem.w d0-d1, $24(a4) */
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    } else {
        /* 0x04B368 (no capture reaches it yet, not counted) */
        r->d[3] = set_word(r->d[3], 0x0034u);
        /* 0x04B36C tst.w $3a(a4) ; 0x04B370 bmi.b $4b37a */
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {
            /* 0x04B372 subq.w #$1, $3a(a4) ; 0x04B376 bmi.b $4b37a ; 0x04B378 moveq #$2, d3 */
            w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);
            wr16(m, a4 + 0x3Au, w);
            if ((int16_t)w >= 0) {
                r->d[3] = 0x00000002u;
            }
        }
        /* 0x04B37A movem.w $48(a4), d0-d1 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        /* 0x04B380 moveq #$0, d5 ; 0x04B382 move.b $68(a4), d5 ; 0x04B386 lsr.w #$4, d5 ; 0x04B388 add.b d5, d5 */
        r->d[5] = (uint32_t)(uint8_t)((rd8(m, a4 + 0x68u) >> 4) << 1);
        /* 0x04B38A lea.l $c2d34.l, a0 ; 0x04B390 jsr $2a514.l */
        r->a[0] = 0x000C2D34u;
        push_long(m, r, 0x0004B396u);
        if (Gl_02A514(m, r) < 0) {
            return -1;
        }
        /* 0x04B396 movem.w d0-d1, $24(a4) */
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

        /* 0x04B39C movem.w $48(a4), d0-d1 ; 0x04B3A2 moveq #$28, d3 ; 0x04B3A4 lea.l $c1198.l, a0 ; 0x04B3AA jsr $2a454.l */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->d[3] = 0x00000028u;
        r->a[0] = 0x000C1198u;
        push_long(m, r, 0x0004B3B0u);
        if (Gl_02A454(m, r) < 0) {
            return -1;
        }

        /* 0x04B3B0 move.w #$26, d3 ; 0x04B3B4 movem.w $48(a4), d0-d1 ; 0x04B3BA lea.l $c480c.l, a0 ; 0x04B3C0 jsr $2a454.l */
        r->d[3] = set_word(r->d[3], 0x0026u);
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->a[0] = 0x000C480Cu;
        push_long(m, r, 0x0004B3C6u);
        if (Gl_02A454(m, r) < 0) {
            return -1;
        }
    }

    /* 0x04B3C6 cmpi.w #$ff40, $26(a4) ; 0x04B3CC bge.b $4b3d8 */
    if ((int16_t)rd16(m, a4 + 0x26u) < (int16_t)0xFF40u) {
        /* 0x04B3CE (no capture reaches it yet, not counted) */
        sGl_030880(m, r, 0x0004B3D4u);
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    /* 0x04B3D8 tst.w $36(a4) ; 0x04B3DC bmi.b $4b3ea */
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {
        /* 0x04B3EA (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    /* 0x04B3DE moveq #$0, d4 ; 0x04B3E0 move.w #$4, d2 ; 0x04B3E4 jmp $3058a.l */
    r->d[4] = 0u;
    r->d[2] = set_word(r->d[2], 0x0004u);
    return Gl_03058A(m, r);
}
