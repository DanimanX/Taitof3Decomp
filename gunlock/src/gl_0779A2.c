/* ROM 0x0779A2: per-tick logic of a lock-on "beam" object: run the collision
 * layer countdown at A4+0x36 (two stages 0x30798 / 0x25632), spawn the beam
 * segments through 0x29BD8, queue the sprite through 0x2DB44 / 0x2C0DE and,
 * when the object leaves the screen, retire it through 0x30738/0x30880. */
#include "gl_auto.h"

/* ROM 0x0308B8: (entry 0x0308BC) drop both lock-on layer bytes of A4+0x3C. */
static int sGl_0308B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = a4 + 0x3Cu;

    r->a[0] = a0;                                       /* 0x0308B8 lea.l $3c(a4), a0 */
    if (rd8(m, a0) != 0u) {                             /* 0x0308BC tst.b (a0) ; beq.b $308ce */
        r->a[1] = a5 + 0x4600u;                         /* 0x0308C0 lea.l $4600(a5), a1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x4000u;    /* 0x0308C4 move.w #$4000, d1 */
        push_long(m, r, 0x000308CCu);                   /* 0x0308C8 jsr $308e4(pc) */
        if (Gl_0308E4(m, r) < 0)
            return -1;
    }
    wr16(m, a0, 0u);                                    /* 0x0308CC clr.w (a0) */
    a0 += 2u;                                           /* 0x0308CE addq.l #$2, a0 */
    r->a[0] = a0;
    if (rd8(m, a0) != 0u) {                             /* 0x0308D0 tst.b (a0) ; beq.b $308e2 */
        r->a[1] = a5 + 0x5400u;                         /* 0x0308D4 lea.l $5400(a5), a1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x8000u;    /* 0x0308D8 move.w #$8000, d1 */
        push_long(m, r, 0x000308E0u);                   /* 0x0308DC jsr $308e4(pc) */
        if (Gl_0308E4(m, r) < 0)
            return -1;
    }
    wr16(m, a0, 0u);                                    /* 0x0308E0 clr.w (a0) */
    r->a[7] += 4u;                                      /* 0x0308E2 rts */
    return 0;
}

int Gl_0779A2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t w;

    push_long(m, r, 0x000779A8u);                       /* 0x0779A2 jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x0779A8 move.w d1, d0 */
    if ((r->d[0] & 0xFFFFu) != 0u) {                    /* 0x0779AA beq.b $779ba */
        w = (uint16_t)((uint16_t)r->d[0] & 0x3FFFu);    /* 0x0779AC andi.w #$3fff, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        w = (uint16_t)(rd16(m, a4 + 0x36u) - w);        /* 0x0779B0 sub.w d0, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u)                        /* 0x0779B4 bmi.w $77adc */
            goto retire_draw;
    } else {
        push_long(m, r, 0x000779C0u);                   /* 0x0779BA jsr $25632.l */
        if (Gl_025632(m, r) < 0)
            return -1;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x0779C0 move.w d1, d0 */
        if ((r->d[0] & 0xFFFFu) == 0u)                  /* 0x0779C2 beq.b $779dc */
            goto alive;
        w = (uint16_t)((uint16_t)r->d[0] & 0x3FFFu);    /* 0x0779C4 andi.w #$3fff, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        w = (uint16_t)(rd16(m, a4 + 0x36u) - w);        /* 0x0779C8 sub.w d0, $36(a4) */
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u)                        /* 0x0779CC bmi.w $77ab0 */
            goto retire_lock;
    }

    /* 0x0779D0 tst.w $3a(a4) ; bpl.b $779dc */
    if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
        wr16(m, a4 + 0x3Au, 1u);                        /* 0x0779D6 move.w #$1, $3a(a4) */

alive:
    if ((int16_t)rd16(m, a4 + 0x68u) >= 0) {            /* 0x0779DC tst.w $68(a4) ; bmi.b $77a2e */
        uint32_t a0 = 0x000C566Eu;                      /* 0x0779E2 lea.l $c566e.l, a0 */
        uint16_t d4w;
        int16_t ix;

        r->a[0] = a0;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu); /* 0x0779E8 move.w $6c(a4), d3 */
        d4w = rd16(m, a4 + 0x68u);                      /* 0x0779EC move.w $68(a4), d4 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
        ix = (int16_t)d4w;
        /* 0x0779F0 move.w (0x7715c,PC,D4.w*2), d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x0007715Cu + (uint32_t)(int32_t)ix);

        r->d[0] = rd32(m, a4 + 8u);                     /* 0x0779F6 movem.l $8(a4), d0-d1 */
        r->d[1] = rd32(m, a4 + 12u);
        r->d[0] += 0x0A00u;                             /* 0x0779FC addi.l #$a00, d0 */
        r->d[1] += 0xFFFFF000u;                         /* 0x077A02 addi.l #$fffff000, d1 */
        r->d[2] = 0x10u;                                /* 0x077A08 moveq #$10, d2 */
        push_long(m, r, 0x00077A10u);                   /* 0x077A0A jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;

        r->d[0] = rd32(m, a4 + 8u);                     /* 0x077A10 movem.l $8(a4), d0-d1 */
        r->d[1] = rd32(m, a4 + 12u);
        r->d[0] += 0xFFFFF600u;                         /* 0x077A16 addi.l #$fffff600, d0 */
        r->d[1] += 0xFFFFF000u;                         /* 0x077A1C addi.l #$fffff000, d1 */
        r->d[2] = 0x10u;                                /* 0x077A22 moveq #$10, d2 */
        push_long(m, r, 0x00077A2Au);                   /* 0x077A24 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;

        w = (uint16_t)(rd16(m, a4 + 0x68u) - 2u);       /* 0x077A2A subq.w #$2, $68(a4) */
        wr16(m, a4 + 0x68u, w);
    }

    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x077A2E move.w $46(a4), d3 */
    w = rd16(m, a4 + 0x3Au);                            /* 0x077A32 move.w $3a(a4), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((w & 0x8000u) == 0u) {                          /* 0x077A36 bmi.b $77a42 */
        w = (uint16_t)(w - 1u);                         /* 0x077A38 subq.w #$1, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
        wr16(m, a4 + 0x3Au, w);                         /* 0x077A3A move.w d0, $3a(a4) */
        if ((w & 0x8000u) == 0u)                        /* 0x077A3E bmi.b $77a42 */
            r->d[3] = (r->d[3] & 0xFFFF0000u) | 2u;     /* 0x077A40 moveq #$2, d3 */
    }

    r->a[0] = 0x000C370Eu;                              /* 0x077A42 lea.l $c370e.l, a0 */
    r->d[0] = rd32(m, a4 + 8u);                         /* 0x077A48 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 12u);                        /* 0x077A4C move.l $c(a4), d1 */
    r->d[2] = 0u;                                       /* 0x077A50 moveq #$0, d2 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(rd16(m, a4 + 0x64u) + 5u); /* 0x077A52/0x077A56 */
    push_long(m, r, 0x00077A5Eu);                       /* 0x077A58 jsr $2db44.l */
    if (Gl_02DB44(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);             /* 0x077A5E move.w d0, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);             /* 0x077A62 move.w d1, $26(a4) */

    r->d[0] = rd32(m, a4 + 8u);                         /* 0x077A66 movem.l $8(a4), d0-d2 */
    r->d[1] = rd32(m, a4 + 12u);
    r->d[2] = rd32(m, a4 + 16u);
    push_long(m, r, 0x00077A72u);                       /* 0x077A6C jsr $2c0de.l */
    if (Gl_02C0DE(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x9Cu);                      /* 0x077A72 move.l $9c(a4), d0 */
    if ((r->d[0] & 0x80000000u) != 0u) {                /* 0x077A76 bpl.b $77a98 */
        uint16_t d0w, d1w;

        d0w = rd16(m, a4 + 0x24u);                      /* 0x077A78 move.w $24(a4), d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        d1w = rd16(m, a4 + 0x26u);                      /* 0x077A7C move.w $26(a4), d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        d0w = (uint16_t)(d0w + 0x98u);                  /* 0x077A80 addi.w #$98, d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        if (d0w > 0x130u)                               /* 0x077A84 cmpi.w #$130, d0 ; bhi.w */
            goto retire_off;                            /* 0x077B0A (no capture reaches it yet, not counted) */
        d1w = (uint16_t)(d1w + 0xB8u);                  /* 0x077A8C addi.w #$b8, d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        if (d1w > 0x170u)                               /* 0x077A90 cmpi.w #$170, d1 ; bhi.w */
            goto retire_off;                            /* 0x077B0A (no capture reaches it yet, not counted) */
    }

    push_long(m, r, rd32(m, a4 + 0x10u));               /* 0x077A98 move.l $10(a4), -(a7) */
    wr32(m, a4 + 0x10u, 0u);                            /* 0x077A9C move.l #$0, $10(a4) */
    push_long(m, r, 0x00077AAAu);                       /* 0x077AA4 jsr $30738.l */
    if (Gl_030738(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x10u, rd32(m, r->a[7]));              /* 0x077AAA move.l (a7)+, $10(a4) */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x077AAE rts */
    return 0;

retire_lock:
    /* 0x077AB0: the layer timer expired while the object was locked on. */
    wr32(m, a4 + 0x10u, 0u);                            /* 0x077AB0 move.l #$0, $10(a4) */
    r->d[0] = 0x300u;                                   /* 0x077AB8 move.l #$300, d0 */
    push_long(m, r, 0x00077AC4u);                       /* 0x077ABE jsr $1f24.l */
    if (Gl_001F24(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u); /* 0x077AC4/0x077AC6 */
    w = (uint16_t)(rd16(m, a5 - 0x4732u) + (uint16_t)r->d[0]); /* 0x077ACA add.w d0, -$4732(a5) */
    wr16(m, a5 - 0x4732u, w);
    r->a[0] = a4 + 0x3Cu;                               /* 0x077ACE jsr $30880 (lea $3c(a4), a0) */
    push_long(m, r, 0x00077AD4u);
    if (Gl_030884(m, r) < 0)
        return -1;
    r->d[4] = 0u;                                       /* 0x077AD4 moveq #$0, d4 */
    return Gl_03B198(m, r);                             /* 0x077AD6 jmp $3b198.l (tail call) */

retire_draw:
    /* 0x077ADC: the layer timer expired; redraw and retire through 0x308B8. */
    wr32(m, a4 + 0x10u, 0u);                            /* 0x077ADC move.l #$0, $10(a4) */
    r->d[0] = 0x300u;                                   /* 0x077AE4 move.l #$300, d0 */
    push_long(m, r, 0x00077AF0u);                       /* 0x077AEA jsr $308b8.l */
    if (sGl_0308B8(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u); /* 0x077AF0/0x077AF2 */
    w = (uint16_t)(rd16(m, a5 - 0x4732u) + (uint16_t)r->d[0]); /* 0x077AF6 add.w d0, -$4732(a5) */
    wr16(m, a5 - 0x4732u, w);
    /* 0x077AFA addq.w #$1, $162(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x162u) + 1u);
    wr16(m, a4 + 0x162u, w);
    r->d[4] = 0u;                                       /* 0x077B02 moveq #$0, d4 */
    return Gl_03B198(m, r);                             /* 0x077B04 jmp $3b198.l (tail call) */

retire_off:
    /* 0x077B0A: the object is off screen; drop both lock-on layers and free it.
     * (no capture reaches it yet, not counted) */
    r->a[0] = a4 + 0x3Cu;                               /* 0x077B0A jsr $30880 (lea $3c(a4), a0) */
    push_long(m, r, 0x00077B10u);
    if (Gl_030884(m, r) < 0)
        return -1;
    wr16(m, a4, 0u);                                    /* 0x077B10 clr.w (a4) */
    r->a[7] += 4u;                                      /* 0x077B12 rts */
    return 0;
}
