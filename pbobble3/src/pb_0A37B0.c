/* ROM 0x0A37B0: dispatch ending sequence phase from 0x41F774 via jump table at 0x0A37C0. */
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
        a2 += 2u;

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

/* partial 0x0A37F4: shared tail 0x0A37FC..0x0A3856 drawing two ending sprites and text */
static int sub_0A37FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x0041CDF0u;                      /* 0x0A37FC lea.l $41cdf0.l, a2 */

    push_word(m, r, 0x0000u);                       /* 0x0A3802 move.w #$0, -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x0A3806 move.w #$1a0, -(a7) */
    push_word(m, r, rd16(m, a2 + 0x0Eu));           /* 0x0A380A move.w $e(a2), -(a7) */
    push_word(m, r, rd16(m, a2 + 0x0Cu));           /* 0x0A380E move.w $c(a2), -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0A3812 move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a2));                   /* 0x0A3816 move.l (a2), -(a7) */
    r->a[2] = a2;
    push_long(m, r, 0x000A381Eu);                   /* 0x0A3818 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 0x0Eu;                               /* 0x0A381E lea.l $e(a7), a7 */

    a2 += 0x10u;                                    /* 0x0A3822 adda.l #$10, a2 */
    r->a[2] = a2;
    push_word(m, r, 0x0000u);                       /* 0x0A3828 move.w #$0, -(a7) */
    push_word(m, r, 0x01A1u);                       /* 0x0A382C move.w #$1a1, -(a7) */
    push_word(m, r, rd16(m, a2 + 0x0Eu));           /* 0x0A3830 move.w $e(a2), -(a7) */
    push_word(m, r, rd16(m, a2 + 0x0Cu));           /* 0x0A3834 move.w $c(a2), -(a7) */
    push_word(m, r, rd16(m, a2 + 0x0Au));           /* 0x0A3838 move.w $a(a2), -(a7) */
    push_long(m, r, rd32(m, a2));                   /* 0x0A383C move.l (a2), -(a7) */
    push_long(m, r, 0x000A3844u);                   /* 0x0A383E jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 0x0Eu;                               /* 0x0A3844 lea.l $e(a7), a7 */

    if (rd16(m, 0x0041F774u) >= 5u) {               /* 0x0A3848..0x0A3850 cmpi.w #$5, $41f774.l ; bcs.b $a3856 */
        push_long(m, r, 0x000A3856u);               /* 0x0A3852 bsr.w $a4396 */
        if (sub_0A4396(m, r) < 0) return -1;
    }

    r->a[7] += 4u;                                  /* 0x0A3856 rts */
    return 0;
}

/* ROM 0x0A3878: initialize ending sprite structs at 0x41CDF0/0x41CE00 and palettes via Pb_002E0E, then advance 0x41F774. */
static int sub_0A3878(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0041CDF0u;                      /* 0x0A3878 lea.l $41cdf0.l, a0 */
    uint16_t d0w = 0x001Fu;                         /* 0x0A387E move.w #$1f, d0 */
    uint16_t d1w, d2w;
    uint32_t a1, a2, a3;
    uint32_t sp_save;

    do {
        wr32(m, a0 + 0u, 0u);                       /* 0x0A3882..0x0A3888 clr.l (a0)+ x4 */
        wr32(m, a0 + 4u, 0u);
        wr32(m, a0 + 8u, 0u);
        wr32(m, a0 + 12u, 0u);
        a0 += 16u;
    } while (d0w-- != 0u);                          /* 0x0A388A dbra d0, $a3882 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0xFFFFu);

    a2 = 0x0041CDF0u;                               /* 0x0A388E lea.l $41cdf0.l, a2 */
    d1w = rd16(m, 0x0041F80Eu);                     /* 0x0A3894 move.w $41f80e.l, d1 */
    a1 = rd32(m, 0x000A3968u + (uint32_t)(int32_t)(int16_t)d1w * 4u); /* 0x0A389A..0x0A38A0 */
    a3 = rd32(m, a1); a1 += 4u;                     /* 0x0A38A4 movea.l (a1)+, a3 */
    wr32(m, a2, rd32(m, a1)); a1 += 4u;             /* 0x0A38A6 move.l (a1)+, (a2) */
    wr16(m, a2 + 0x0Cu, rd16(m, a1)); a1 += 2u;     /* 0x0A38A8 move.w (a1)+, $c(a2) */
    wr16(m, a2 + 0x0Eu, rd16(m, a1)); a1 += 2u;     /* 0x0A38AC move.w (a1)+, $e(a2) */

    sp_save = r->a[7] - 8u;
    r->a[7] = sp_save;                              /* 0x0A38B0 movem.l a1-a2, -(a7) */
    wr32(m, sp_save + 0u, a1);
    wr32(m, sp_save + 4u, a2);
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, 0x0010u);                       /* 0x0A38B4 move.w #$10, -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x0A38B8 move.w #$1a0, -(a7) */
    push_long(m, r, 0x000031FAu);                   /* 0x0A38BC move.l #$31fa, -(a7) */
    push_long(m, r, 0x000A38C8u);                   /* 0x0A38C2 jsr $2e0e.l */
    if (Pb_002E0E(m, r) < 0) return -1;
    r->a[7] += 8u;                                  /* 0x0A38C8 lea.l $8(a7), a7 */

    push_word(m, r, 0x0010u);                       /* 0x0A38CC move.w #$10, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x0A38D0 move.w #$1a2, -(a7) */
    push_long(m, r, 0x000031FAu);                   /* 0x0A38D4 move.l #$31fa, -(a7) */
    push_long(m, r, 0x000A38E0u);                   /* 0x0A38DA jsr $2e0e.l */
    if (Pb_002E0E(m, r) < 0) return -1;
    r->a[7] += 8u;                                  /* 0x0A38E0 lea.l $8(a7), a7 */

    a1 = rd32(m, sp_save + 0u);                     /* 0x0A38E4 movem.l (a7)+, a1-a2 */
    a2 = rd32(m, sp_save + 4u);
    r->a[7] = sp_save + 8u;

    a2 += 0x10u;                                    /* 0x0A38E8 adda.l #$10, a2 */
    a3 = rd32(m, a1); a1 += 4u;                     /* 0x0A38EE movea.l (a1)+, a3 */
    if (rd8(m, 0x0041F85Eu) != 1u) {                /* 0x0A38F0..0x0A38F8 cmpi.b #$1, $41f85e.l ; beq.b $a3916 */
        uint32_t sp_tmp = r->a[7] - 8u;
        uint32_t tmp_a1;
        r->a[7] = sp_tmp;                           /* 0x0A38FA movem.l d1/a1, -(a7) */
        wr32(m, sp_tmp + 0u, r->d[1]);
        wr32(m, sp_tmp + 4u, a1);
        d1w = rd16(m, 0x0041F80Eu);                 /* 0x0A38FE move.w $41f80e.l, d1 */
        tmp_a1 = rd32(m, 0x000A3968u + (uint32_t)(int32_t)(int16_t)d1w * 4u); /* 0x0A3904..0x0A390A */
        a3 = rd32(m, tmp_a1 + 0x20u);               /* 0x0A390E movea.l $20(a1), a3 */
        r->d[1] = rd32(m, sp_tmp + 0u);             /* 0x0A3912 movem.l (a7)+, d1/a1 */
        a1 = rd32(m, sp_tmp + 4u);
        r->a[7] = sp_tmp + 8u;
    }

    wr32(m, a2, rd32(m, a1)); a1 += 4u;             /* 0x0A3916 move.l (a1)+, (a2) */
    d1w = rd16(m, 0x0041F80Cu);                     /* 0x0A391E move.w $41f80c.l, d1 */
    d1w = rd16(m, 0x000A3AA8u + 2u + (uint32_t)(int32_t)(int16_t)d1w * 4u); /* 0x0A3918..0x0A3924 */
    d2w = rd16(m, 0x0041F80Eu);                     /* 0x0A392E move.w $41f80e.l, d2 */
    d2w = rd16(m, 0x000A3AC8u + 2u + (uint32_t)(int32_t)(int16_t)d2w * 4u); /* 0x0A3928..0x0A3934 */
    d1w = (uint16_t)(d1w - d2w);                    /* 0x0A3938 sub.w d2, d1 */

    wr16(m, a2 + 0x0Cu, 0x0140u);                   /* 0x0A393A move.w #$140, $c(a2) */
    wr16(m, a2 + 0x0Eu, d1w);                       /* 0x0A3940 move.w d1, $e(a2) */
    wr8(m, a2 + 0x08u, 1u);                         /* 0x0A3944 move.b #$1, $8(a2) */
    wr16(m, a2 + 0x0Au, 0u);                        /* 0x0A394A move.w #$0, $a(a2) */

    r->a[1] = 0x000A3AC8u;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);

    push_word(m, r, 0x0010u);                       /* 0x0A3950 move.w #$10, -(a7) */
    push_word(m, r, 0x01A1u);                       /* 0x0A3954 move.w #$1a1, -(a7) */
    push_long(m, r, a3);                            /* 0x0A3958 move.l a3, -(a7) */
    push_long(m, r, 0x000A3960u);                   /* 0x0A395A jsr $2e0e.l */
    if (Pb_002E0E(m, r) < 0) return -1;
    r->a[7] += 8u;                                  /* 0x0A3960 lea.l $8(a7), a7 */

    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A3868 clr.w $41f7da.l */
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A386E addi.w #$1, $41f774.l */
    r->a[7] += 4u;                                  /* 0x0A3856 rts */
    return 0;
}

/* ROM 0x0A3AE8: wait 16 frames in ending phase 1 while drawing sprites via 0x0A37FC. */
static int sub_0A3AE8(const f3mem_t *m, f3regs_t *r)
{
    uint16_t t = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u); /* 0x0A3AE8 addi.w #$1, $41f7da.l */
    wr16(m, 0x0041F7DAu, t);
    if (t >= 0x0010u) {                             /* 0x0A3AF0..0x0A3AF8 cmpi.w #$10, $41f7da.l ; bcs.w $a37fc */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A3858 clr.w $41f7da.l */
        wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A385E */
    }
    return sub_0A37FC(m, r);                        /* 0x0A3866 / 0x0A3AF8 bra $a37fc */
}

/* ROM 0x0A3D0C: wait 120 frames in ending phase 11 while drawing sprites/text via 0x0A37FC. */
static int sub_0A3D0C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t t = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u); /* 0x0A3D0C addi.w #$1, $41f7da.l */
    wr16(m, 0x0041F7DAu, t);
    if (t >= 0x0078u) {                             /* 0x0A3D14..0x0A3D1C cmpi.w #$78, $41f7da.l ; bcs.w $a37fc */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A3858 clr.w $41f7da.l */
        wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A385E */
    }
    return sub_0A37FC(m, r);                        /* 0x0A3866 / 0x0A3D1C bra $a37fc */
}

int Pb_0A37B0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = rd16(m, 0x0041F774u);            /* 0x0A37B0 move.w $41f774.l, d0 */
    uint32_t a1 = rd32(m, 0x000A37C0u + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x0A37B6 movea.l $a37c0(pc, d0.w*4), a1 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[1] = a1;

    switch (a1) {                                   /* 0x0A37BE jmp (a1) */
    case 0x000A3878u: return sub_0A3878(m, r);
    case 0x000A3AE8u: return sub_0A3AE8(m, r);
    case 0x000A3B00u: return Pb_0A3B00(m, r);
    case 0x000A3B4Au: return Pb_0A3B4A(m, r);
    case 0x000A3B62u: return Pb_0A3B62(m, r);
    case 0x000A3BACu: return Pb_0A3BAC(m, r);
    case 0x000A3BC4u: return Pb_0A3BC4(m, r);
    case 0x000A3BDCu: return Pb_0A3BDC(m, r);
    case 0x000A3C92u: return Pb_0A3C92(m, r);
    case 0x000A3CAAu: return Pb_0A3CAA(m, r);
    case 0x000A3CF4u: return Pb_0A3CF4(m, r);
    case 0x000A3D0Cu: return sub_0A3D0C(m, r);
    case 0x000A37F4u: return Pb_0A37F4(m, r);
    default: return -1;
    }
}
