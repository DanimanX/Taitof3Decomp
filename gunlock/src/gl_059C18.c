/* ROM 0x059C18: initial phase handler for an enemy object; counts down A4+0x88, switches state to 0x59C2E (ramping via 0x059BCE), then runs 0x05A2DA and 0x05A398. */
#include "gl_auto.h"

/* ROM 0x05A398: shared enemy collision, sprite-queue, and bounds-check tail. */
static int sGl_05A398(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, d3w, d5w;

    if (rd8(m, a4 + 0xD0u) != 0u)                          /* 0x05A398 tst.b $d0(a4) */
        wr8(m, a4 + 0xD1u, 0xFFu);                          /* 0x05A39E st.b $d1(a4) */

    if (rd16(m, a5 - 0x5CE4u) != 0u) {                      /* 0x05A3A2 tst.w -$5ce4(a5) */
        /* 0x05A3A8..0x05A3AE (no capture reaches it yet, not counted) */
        return -1;
    }

    push_long(m, r, 0x0005A3B8u);                           /* 0x05A3B2 jsr $30798.l */
    if (Gl_030798(m, r) < 0)
        return -1;

    d1w = (uint16_t)r->d[1];                                /* 0x05A3B8 move.w d1, d0 */
    r->d[0] = set_word(r->d[0], d1w);
    if (d1w != 0u) {                                        /* 0x05A3BA beq.b $5a3d0 */
        /* 0x05A3BC..0x05A3CE (no capture reaches it yet, not counted) */
        return -1;
    }

    d3w = rd16(m, a4 + 0x46u);                              /* 0x05A3D0 move.w $46(a4), d3 */
    r->d[3] = set_word(r->d[3], d3w);
    d0w = rd16(m, a4 + 0x3Au);                              /* 0x05A3D4 move.w $3a(a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {                                /* 0x05A3D8 bmi.b $5a3e4 */
        d0w = (uint16_t)(d0w - 1u);                         /* 0x05A3DA subq.w #$1, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + 0x3Au, d0w);                           /* 0x05A3DC move.w d0, $3a(a4) */
        if ((int16_t)d0w >= 0) {                            /* 0x05A3E0 bmi.b $5a3e4 */
            r->d[3] = 2u;                                   /* 0x05A3E2 moveq #$2, d3 */
        }
    }

    if (rd8(m, a4 + 0x8Au) != 0u) {                         /* 0x05A3E4 tst.b $8a(a4) / bne.w $5a358 */
        /* 0x05A358..0x05A376 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd16(m, a4 + 0x76u) != 0u) {                        /* 0x05A3EC tst.w $76(a4) / bne.w $5a37a */
        /* 0x05A37A..0x05A396 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[0] = 0x000C0EDAu;                                  /* 0x05A3F4 lea.l $c0eda.l, a0 */
    d5w = (uint16_t)((uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4); /* 0x05A3FA..05A402 */
    r->d[5] = (uint32_t)d5w;

    r->d[0] = rd32(m, a4 + 8u);                             /* 0x05A404 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0xCu);                           /* 0x05A408 move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                          /* 0x05A40C move.l $10(a4), d2 */
    push_long(m, r, 0x0005A416u);                           /* 0x05A410 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                 /* 0x05A416 move.w d0, $24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                 /* 0x05A41A move.w d1, $26(a4) */
    if (rd32(m, a4 + 0x10u) <= 0x00007F00u) {               /* 0x05A41E cmpi.l #$7f00, $10(a4) / bhi.b $5a44a */
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | (r->d[4] & 0xFFu); /* 0x05A428 move.b d4, d7 */
        push_long(m, r, r->d[1]);                           /* 0x05A42A movem.l d0-d1, -(a7) */
        push_long(m, r, r->d[0]);
        r->d[0] = rd32(m, a4 + 8u);                         /* 0x05A42E move.l $8(a4), d0 */
        r->d[1] = rd32(m, a4 + 0xCu);                       /* 0x05A432 move.l $c(a4), d1 */
        r->d[2] = rd32(m, a4 + 0x10u);                      /* 0x05A436 move.l $10(a4), d2 */
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));   /* 0x05A43A move.w $46(a4), d3 */
        push_long(m, r, 0x0005A444u);                       /* 0x05A43E jsr $2b310.l */
        if (Gl_02B310(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, r->a[7]);                         /* 0x05A444 movem.l (a7)+, d0-d1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (r->d[7] & 0xFFu); /* 0x05A448 move.b d7, d4 */
    }

    r->d[2] = set_word(r->d[2], 0u);                        /* 0x05A44A move.w #$0, d2 */
    push_long(m, r, 0x0005A454u);                           /* 0x05A44E jsr $3058a.l */
    if (Gl_03058A(m, r) < 0)
        return -1;

    uint32_t d0 = rd32(m, a4 + 0x3Cu) & 0xFF00FF00u;        /* 0x05A454..05A458 */
    r->d[0] = d0;
    wr8(m, a4 + 0xD0u, (d0 != 0u) ? 0xFFu : 0x00u);         /* 0x05A45E sne.b $d0(a4) */

    d0w = rd16(m, a4 + 0x24u);                              /* 0x05A462 move.w $24(a4), d0 */
    d1w = (uint16_t)(rd16(m, a4 + 0x26u) + 0x0100u);        /* 0x05A466..05A46A */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w > 0x0200u) {                                    /* 0x05A46E cmpi.w #$200, d1 / bhi.w $5a6ae */
        r->d[0] = set_word(r->d[0], d0w);
        /* 0x05A6AE..0x05A6B6 (no capture reaches it yet, not counted) */
        return -1;
    }

    d0w = (uint16_t)(d0w + 0x00D8u);                        /* 0x05A476 addi.w #$d8, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x01B0u) {                                    /* 0x05A47A cmpi.w #$1b0, d0 / bhi.w $5a6ae */
        /* 0x05A6AE..0x05A6B6 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->a[7] += 4u;                                          /* 0x05A482 rts */
    return 0;
}

int Gl_059C18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t t = (int16_t)(rd16(m, a4 + 0x88u) - 1u);        /* 0x059C18 subq.w #$1, $88(a4) */
    wr16(m, a4 + 0x88u, (uint16_t)t);

    if (t < 0) {                                            /* 0x059C1C bpl.w $59d16 */
        wr16(m, a4 + 0x88u, 0x0018u);                       /* 0x059C20 move.w #$18, $88(a4) */
        wr32(m, a4 + 4u, 0x00059C2Eu);                      /* 0x059C26 move.l #$59c2e, $4(a4) */
        push_long(m, r, 0x00059C32u);                       /* 0x059C2E jsr $59bce(pc) */
        if (Gl_059BCE(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x88u, (uint16_t)(rd16(m, a4 + 0x88u) - 1u)); /* 0x059C32 subq.w #$1, $88(a4) */
        /* 0x059C36 bhi.w $59d16 (0x17 > 0, always taken) */
    }

    push_long(m, r, 0x00059D1Au);                           /* 0x059D16 jsr $5a2da(pc) */
    if (Gl_05A2DA(m, r) < 0)
        return -1;

    return sGl_05A398(m, r);                                /* 0x059D1A jmp $5a398(pc) */
}
