/* ROM 0x0A37F4: draw end-of-round/game sprites from $41CDF0/$41CE00 and show ending text when $41F774 >= 5. */
#include "pb_auto.h"

/* ROM 0x0A4554: draw NUL-terminated ASCII string at A1 at position (D1.w, D2.w) using font style 4. */
static int sub_0A4554(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] &= 0xFFFF0000u;                         /* 0x0A4554 clr.w d0 */

    for (;;) {
        uint32_t sp_a1 = r->a[7] - 4u;
        uint32_t sp_regs = sp_a1 - 12u;
        uint8_t ch;

        r->a[7] = sp_a1;                            /* 0x0A4556 movem.l a1, -(a7) */
        wr32(m, sp_a1, r->a[1]);

        r->a[7] = sp_regs;                          /* 0x0A455A movem.l d0-d2, -(a7) */
        wr32(m, sp_regs + 0u, r->d[0]);
        wr32(m, sp_regs + 4u, r->d[1]);
        wr32(m, sp_regs + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x0A455E move.b (a1, d0.w), d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0A4562 beq.b $a45c2 */
            r->d[0] = rd32(m, sp_regs + 0u);        /* 0x0A45C2 movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, sp_regs + 4u);
            r->d[2] = rd32(m, sp_regs + 8u);
            r->a[1] = rd32(m, sp_a1);               /* 0x0A45C6 movem.l (a7)+, a1 */
            r->a[7] = sp_a1 + 8u;                   /* 0x0A45CA rts */
            return 0;
        }

        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;     /* 0x0A4564 move.b d0, d3 */
        if (ch == 0x20u) {                          /* 0x0A4566..0x0A456A cmpi.b #$20, d0 ; bne.b $a4572 */
            r->d[0] = rd32(m, sp_regs + 0u);        /* 0x0A456C movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, sp_regs + 4u);
            r->d[2] = rd32(m, sp_regs + 8u);
            r->a[7] = sp_a1;
        } else {
            uint32_t sp_d3 = sp_regs - 4u;
            uint32_t sp_d2;
            int rc;

            r->a[7] = sp_d3;                        /* 0x0A4572 movem.l d3, -(a7) */
            wr32(m, sp_d3, r->d[3]);
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 4u; /* 0x0A4576 move.b #$4, d1 */
            push_long(m, r, 0x000A457Eu);           /* 0x0A457A bsr.w $a9326 */
            if ((rc = Pb_0A9326(m, r)) < 0) {
                return rc;
            }
            r->d[3] = rd32(m, sp_d3);               /* 0x0A457E movem.l (a7)+, d3 */
            r->d[0] = rd32(m, sp_regs + 0u);        /* 0x0A4582 movem.l (a7)+, d0-d2 */
            r->d[1] = rd32(m, sp_regs + 4u);
            r->d[2] = rd32(m, sp_regs + 8u);

            sp_d2 = sp_a1 - 4u;
            r->a[7] = sp_d2;                        /* 0x0A4586 movem.l d2, -(a7) */
            wr32(m, sp_d2, r->d[2]);
            if ((uint8_t)r->d[3] == 0x22u) {        /* 0x0A458A..0x0A458E */
                r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x000Au)); /* 0x0A4590 */
            }

            push_word(m, r, 0x0000u);               /* 0x0A4594 move.w #$0, -(a7) */
            push_word(m, r, 0x01A2u);               /* 0x0A4598 move.w #$1a2, -(a7) */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0A459C move.w d2, -(a7) */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x0A459E move.w d1, -(a7) */
            push_word(m, r, 0x0000u);               /* 0x0A45A0 move.w #$0, -(a7) */
            push_long(m, r, r->a[1]);               /* 0x0A45A4 move.l a1, -(a7) */
            push_long(m, r, 0x000A45ACu);           /* 0x0A45A6 jsr $2a70.l */
            if ((rc = Pb_002A70(m, r)) < 0) {
                return rc;
            }
            r->a[7] += 14u;                         /* 0x0A45AC lea.l $e(a7), a7 */
            r->d[2] = rd32(m, sp_d2);               /* 0x0A45B0 movem.l (a7)+, d2 */
            r->a[7] = sp_a1;
        }

        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 8u)); /* 0x0A45B4 addi.w #$8, d1 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0A45B8 addi.w #$1, d0 */
        r->a[1] = rd32(m, sp_a1);                   /* 0x0A45BC movem.l (a7)+, a1 */
        r->a[7] = sp_a1 + 4u;
    }
}

/* ROM 0x0A4396: draw ending message lines from table 0x0A43D8 indexed by $41F80C (1..7). */
static int sub_0A4396(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint16_t d1w;

    r->a[7] = save_sp;                              /* 0x0A4396 movem.l d1/a1-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->a[1]);
    wr32(m, save_sp + 8u, r->a[2]);

    d1w = rd16(m, 0x0041F80Cu);                     /* 0x0A439A move.w $41f80c.l, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    if (d1w != 0u && d1w < 8u) {                    /* 0x0A43A0..0x0A43A6 */
        uint32_t a2;
        int16_t cnt;

        d1w = (uint16_t)(d1w - 1u);                 /* 0x0A43AE subi.w #$1, d1 */
        a2 = rd32(m, 0x000A43D8u + (uint32_t)(int32_t)(int16_t)d1w * 4u); /* 0x0A43B2..0x0A43B8 */
        cnt = (int16_t)rd16(m, a2);                 /* 0x0A43BC move.w (a2)+, d1 */
        a2 += 4u - 2u;                              /* (a2)+ advances 2 */

        do {
            uint32_t a1 = rd32(m, a2);              /* 0x0A43BE movea.l (a2)+, a1 */
            uint32_t loop_sp = save_sp - 8u;
            int rc;

            a2 += 4u;
            r->d[1] = set_word(r->d[1], (uint16_t)cnt);
            r->a[2] = a2;
            r->a[7] = loop_sp;                      /* 0x0A43C0 movem.l d1/a2, -(a7) */
            wr32(m, loop_sp + 0u, r->d[1]);
            wr32(m, loop_sp + 4u, r->a[2]);

            r->d[1] = set_word(r->d[1], rd16(m, a1)); /* 0x0A43C4 move.w (a1)+, d1 */
            a1 += 2u;
            r->d[2] = set_word(r->d[2], rd16(m, a1)); /* 0x0A43C6 move.w (a1)+, d2 */
            a1 += 2u;
            r->a[1] = a1;

            push_long(m, r, 0x000A43CEu);           /* 0x0A43C8 jsr $a4554.l */
            if ((rc = sub_0A4554(m, r)) < 0) {
                return rc;
            }

            r->d[1] = rd32(m, loop_sp + 0u);        /* 0x0A43CE movem.l (a7)+, d1/a2 */
            r->a[2] = rd32(m, loop_sp + 4u);
            r->a[7] = save_sp;
            a2 = r->a[2];
            cnt = (int16_t)((uint16_t)r->d[1] - 1u); /* 0x0A43D2 dbra d1, $a43be */
            r->d[1] = set_word(r->d[1], (uint16_t)cnt);
        } while (cnt != -1);
    }

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x0A43A8 movem.l (a7)+, d1/a1-a2 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[2] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x0A43AC rts */
    return 0;
}

int Pb_0A37F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x0041CDF0u;
    int rc;

    wr8(m, 0x0041F87Au, 0xF0u);                     /* 0x0A37F4 move.b #$f0, $41f87a.l */

    push_word(m, r, 0x0000u);                       /* 0x0A3802 move.w #$0, -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x0A3806 move.w #$1a0, -(a7) */
    push_word(m, r, rd16(m, a2 + 0x0Eu));           /* 0x0A380A move.w $e(a2), -(a7) */
    push_word(m, r, rd16(m, a2 + 0x0Cu));           /* 0x0A380E move.w $c(a2), -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0A3812 move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a2));                   /* 0x0A3816 move.l (a2), -(a7) */
    r->a[2] = a2;
    push_long(m, r, 0x000A381Eu);                   /* 0x0A3818 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x0A381E lea.l $e(a7), a7 */

    a2 += 0x10u;                                    /* 0x0A3822 adda.l #$10, a2 */
    r->a[2] = a2;
    push_word(m, r, 0x0000u);                       /* 0x0A3828 move.w #$0, -(a7) */
    push_word(m, r, 0x01A1u);                       /* 0x0A382C move.w #$1a1, -(a7) */
    push_word(m, r, rd16(m, a2 + 0x0Eu));           /* 0x0A3830 move.w $e(a2), -(a7) */
    push_word(m, r, rd16(m, a2 + 0x0Cu));           /* 0x0A3834 move.w $c(a2), -(a7) */
    push_word(m, r, rd16(m, a2 + 0x0Au));           /* 0x0A3838 move.w $a(a2), -(a7) */
    push_long(m, r, rd32(m, a2));                   /* 0x0A383C move.l (a2), -(a7) */
    push_long(m, r, 0x000A3844u);                   /* 0x0A383E jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x0A3844 lea.l $e(a7), a7 */

    if (rd16(m, 0x0041F774u) >= 5u) {               /* 0x0A3848..0x0A3850 cmpi.w #$5, $41f774.l ; bcs.b $a3856 */
        push_long(m, r, 0x000A3856u);               /* 0x0A3852 bsr.w $a4396 */
        if ((rc = sub_0A4396(m, r)) < 0) {
            return rc;
        }
    }

    r->a[7] += 4u;                                  /* 0x0A3856 rts */
    return 0;
}
