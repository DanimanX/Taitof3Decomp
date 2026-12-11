/* ROM 0x04B19E: frame body of a large background/foreground object (A4 state
 * block, +0x24/+0x26 screen coords): after its 0x4B1DE arming delay it runs the
 * 0x4B4F6 / 0x3A982 / 0x4B69A animation chain and the 0x48B8A shadow draws.
 * Every captured call expires the +0x26 window immediately, so they run the
 * 0x4B306 tail: 0x30798 mask scan, position reload, then two 0x2A514/0x2A454
 * sprite quads and the 0x3058A hand-off. */
#include "gl_auto.h"

int Gl_04B19E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0;
    uint16_t w;

    w = (uint16_t)(rd16(m, a5 - 0x5CF0u) + 0x70u);       /* 0x04B19E move.w -$5cf0(a5),d0 ; 0x04B1A2 addi.w #$70 */
    if ((uint16_t)w < rd16(m, a4 + 0x26u)) {             /* 0x04B1A6 cmp.w $26(a4),d0 ; 0x04B1AA bcs.w $4b306 */
        goto tail;
    }

    /* 0x04B1AE arming arm: callbacks 0x4B1DE, +0x60 delay, then 0x4B1DE..0x4B2F4.
       0x04B1DE..0x04B2F4 (no capture reaches it yet, not counted) */
    wr32(m, a4 + 4u, 0x0004B1DEu);
    w = (uint16_t)(0u - rd16(m, a5 - 0x5CF0u));          /* 0x04B1B6 neg.w d0 */
    w = (uint16_t)(w + 0x28u);                           /* 0x04B1BC addi.w #$28 */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x60u, w);                              /* 0x04B1C0 move.w d0,$60(a4) */
    return -1;

tail:
    push_long(m, r, 0x04B30Cu);                          /* 0x04B306 jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) != 0u) {                     /* 0x04B30C beq.b $4b322 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)(r->d[1] & 0xFFFFu));
        wr16(m, a4 + 0x36u, w);                          /* 0x04B30E sub.w d1,$36(a4) */
        if ((int16_t)w < 0) {                            /* 0x04B312 bmi.w $4b3ec */
            /* 0x04B3EC death path (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)            /* 0x04B316 tst.w $3a(a4) ; 0x04B31A bpl */
            wr16(m, a4 + 0x3Au, 1u);                     /* 0x04B31C move.w #$1,$3a(a4) */
    }

    d0 = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);    /* 0x04B322 movem.l $14(a4),d0 ; 0x04B326 sub.l */
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, d0);                             /* 0x04B32A move.l d0,$c(a4) */

    if (rd8(m, a4 + 0x42u) != 0u) {                      /* 0x04B32E tst.b $42(a4) ; 0x04B332 bne.b $4b368 */
        r->d[3] = set_word(r->d[3], 0x34u);        /* 0x04B368 move.w #$34,d3 */
        w = rd16(m, a4 + 0x3Au);                         /* 0x04B36C tst.w $3a(a4) ; 0x04B370 bmi */
        if ((int16_t)w >= 0) {
            w = (uint16_t)(w - 1u);                      /* 0x04B372 subq.w #$1,$3a(a4) */
            wr16(m, a4 + 0x3Au, w);
            if ((int16_t)w >= 0)                         /* 0x04B376 bmi */
                r->d[3] = 0x00000002u;         /* 0x04B378 moveq #$2,d3 */
        }
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x04B37A movem.w $48(a4),d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->d[5] = 0u;                                    /* 0x04B380 moveq #$0,d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x04B382 move.b $68(a4),d5 */
        r->d[5] = set_word(r->d[5], (uint16_t)((r->d[5] & 0xFFFFu) >> 4)); /* 0x04B386 lsr.w #$4,d5 */
        r->d[5] = set_word(r->d[5], (uint16_t)((uint8_t)(r->d[5] & 0xFFu) + (uint8_t)(r->d[5] & 0xFFu))); /* 0x04B388 add.b d5,d5 */
        r->a[0] = 0x000C2D34u;                           /* 0x04B38A lea.l $c2d34.l,a0 */
        push_long(m, r, 0x04B396u);                      /* 0x04B390 jsr $2a514.l */
        if (Gl_02A514(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);          /* 0x04B396 movem.w d0-d1,$24(a4) */
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x04B39C movem.w $48(a4),d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->d[3] = 0x00000028u;              /* 0x04B3A2 moveq #$28,d3 */
        r->a[0] = 0x000C1198u;                           /* 0x04B3A4 lea.l $c1198.l,a0 */
        push_long(m, r, 0x04B3B0u);                      /* 0x04B3AA jsr $2a454.l */
        if (Gl_02A454(m, r) < 0)
            return -1;

        r->d[3] = set_word(r->d[3], 0x26u);        /* 0x04B3B0 move.w #$26,d3 */
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x04B3B4 movem.w $48(a4),d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->a[0] = 0x000C480Cu;                           /* 0x04B3BA lea.l $c480c.l,a0 */
        push_long(m, r, 0x04B3C6u);                      /* 0x04B3C0 jsr $2a454.l */
        if (Gl_02A454(m, r) < 0)
            return -1;
    } else {
        r->d[3] = set_word(r->d[3], 0x28u);        /* 0x04B334 move.w #$28,d3 */
        w = rd16(m, a4 + 0x3Au);                         /* 0x04B338 tst.w $3a(a4) ; 0x04B33C bmi */
        if ((int16_t)w >= 0) {
            w = (uint16_t)(w - 1u);                      /* 0x04B33E subq.w #$1,$3a(a4) */
            wr16(m, a4 + 0x3Au, w);
            if ((int16_t)w >= 0)                         /* 0x04B342 bmi */
                r->d[3] = 0x00000002u;         /* 0x04B344 moveq #$2,d3 */
        }
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x04B346 movem.w $48(a4),d0-d1 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
        r->d[5] = 0u;                                    /* 0x04B34C moveq #$0,d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x04B34E move.b $68(a4),d5 */
        r->d[5] = set_word(r->d[5], (uint16_t)((r->d[5] & 0xFFFFu) >> 4)); /* 0x04B352 lsr.b #$4,d5 (word form) */
        r->a[0] = 0x000C11A4u;                           /* 0x04B354 lea.l $c11a4.l,a0 */
        push_long(m, r, 0x04B360u);                      /* 0x04B35A jsr $2a514.l */
        if (Gl_02A514(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);          /* 0x04B360 movem.w d0-d1,$24(a4) */
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
        /* 0x04B366 bra $4b3c6 */
    }

    if ((int16_t)rd16(m, a4 + 0x26u) < (int16_t)0xFF40) /* 0x04B3C6 cmpi.w #$ff40,$26(a4) ; 0x04B3CC bge */
    {
        /* 0x04B3CE jsr $30880 ; 0x04B3D4 clr.w (a4) ; 0x04B3D6 rts
           (no capture reaches it yet, not counted) */
        return -1;
    }
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {              /* 0x04B3D8 tst.w $36(a4) ; 0x04B3DC bmi */
        r->a[7] += 4u;                                   /* 0x04B3EA rts */
        return 0;
    }
    r->d[4] = 0u;                                        /* 0x04B3DE moveq #$0,d4 */
    r->d[2] = set_word(r->d[2], 4u);                     /* 0x04B3E0 move.w #$4,d2 */
    return Gl_03058A(m, r);                              /* 0x04B3E4 jmp $3058a.l */
}
