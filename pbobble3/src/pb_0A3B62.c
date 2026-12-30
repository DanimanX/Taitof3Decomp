/* ROM 0x0A3B62: start palette fade-in for ending portraits via 0x002FF4, advance step, and draw sprites. */
#include "pb_auto.h"

/* ROM 0x0A4554: draw null-terminated string A1 at (D1.w, D2.w) using font style 4. */
static int sub_0A4554(const f3mem_t *m, f3regs_t *r)
{
    uint8_t ch;

    r->d[0] = set_word(r->d[0], 0u);                    /* 0x0A4554 clr.w d0 */

    for (;;) {
        push_long(m, r, r->a[1]);                       /* 0x0A4556 movem.l a1,-(a7) */
        r->a[7] -= 12u;                                 /* 0x0A455A movem.l d0-d2,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->d[2]);

        ch = rd8(m, r->a[1] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x0A455E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                 /* 0x0A4562 beq.b $a45c2 */
            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0A45C2 movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[1] = rd32(m, r->a[7]);                 /* 0x0A45C6 movem.l (a7)+,a1 */
            r->a[7] += 4u;
            r->a[7] += 4u;                              /* 0x0A45CA rts */
            return 0;
        }

        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;         /* 0x0A4564 move.b d0,d3 */
        if (ch == 0x20u) {                              /* 0x0A4566..0x0A456A */
            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0A456C movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
        } else {
            push_long(m, r, r->d[3]);                   /* 0x0A4572 movem.l d3,-(a7) */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x04u;  /* 0x0A4576 move.b #$4,d1 */
            push_long(m, r, 0x000A457Eu);               /* 0x0A457A bsr.w $a9326 */
            if (Pb_0A9326(m, r) < 0)
                return -1;

            r->d[3] = rd32(m, r->a[7]);                 /* 0x0A457E movem.l (a7)+,d3 */
            r->a[7] += 4u;
            r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0A4582 movem.l (a7)+,d0-d2 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            push_long(m, r, r->d[2]);                   /* 0x0A4586 movem.l d2,-(a7) */
            if ((uint8_t)r->d[3] == 0x22u) {            /* 0x0A458A..0x0A458E */
                r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x000Au)); /* 0x0A4590 */
            }
            push_word(m, r, 0x0000u);                   /* 0x0A4594 */
            push_word(m, r, 0x01A2u);                   /* 0x0A4598 */
            push_word(m, r, (uint16_t)r->d[2]);         /* 0x0A459C */
            push_word(m, r, (uint16_t)r->d[1]);         /* 0x0A459E */
            push_word(m, r, 0x0000u);                   /* 0x0A45A0 */
            push_long(m, r, r->a[1]);                   /* 0x0A45A4 */
            push_long(m, r, 0x000A45ACu);               /* 0x0A45A6 jsr $2a70.l */
            if (Pb_002A70(m, r) < 0)
                return -1;
            r->a[7] += 0x0Eu;                           /* 0x0A45AC lea $e(a7),a7 */
            r->d[2] = rd32(m, r->a[7]);                 /* 0x0A45B0 movem.l (a7)+,d2 */
            r->a[7] += 4u;
        }

        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 8u)); /* 0x0A45B4 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x0A45B8 */
        r->a[1] = rd32(m, r->a[7]);                     /* 0x0A45BC movem.l (a7)+,a1 */
        r->a[7] += 4u;
    }
}

/* ROM 0x0A4396: draw ending text lines for character index 0x41F80C (1..7). */
static int sub_0A4396(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1;
    uint32_t a1, a2;

    r->a[7] -= 12u;                                     /* 0x0A4396 movem.l d1/a1-a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);

    d1 = rd16(m, 0x0041F80Cu);                          /* 0x0A439A move.w $41f80c.l,d1 */
    r->d[1] = set_word(r->d[1], d1);
    if (d1 != 0u && d1 < 8u) {                          /* 0x0A43A0..0x0A43A6 */
        d1 = (uint16_t)(d1 - 1u);                       /* 0x0A43AE subi.w #$1,d1 */
        a2 = rd32(m, 0x000A43D8u + (uint32_t)(int32_t)(int16_t)d1 * 4u); /* 0x0A43B2..0x0A43B8 */
        d1 = rd16(m, a2);                               /* 0x0A43BC move.w (a2)+,d1 */
        a2 += 2u;
        do {
            a1 = rd32(m, a2);                           /* 0x0A43BE movea.l (a2)+,a1 */
            a2 += 4u;
            r->a[7] -= 8u;                              /* 0x0A43C0 movem.l d1/a2,-(a7) */
            wr32(m, r->a[7] + 0u, set_word(r->d[1], d1));
            wr32(m, r->a[7] + 4u, a2);

            r->d[1] = set_word(r->d[1], rd16(m, a1));   /* 0x0A43C4 move.w (a1)+,d1 */
            a1 += 2u;
            r->d[2] = set_word(r->d[2], rd16(m, a1));   /* 0x0A43C6 move.w (a1)+,d2 */
            a1 += 2u;
            r->a[1] = a1;
            r->a[2] = a2;
            push_long(m, r, 0x000A43CEu);               /* 0x0A43C8 jsr $a4554.l */
            if (sub_0A4554(m, r) < 0)
                return -1;

            r->d[1] = rd32(m, r->a[7] + 0u);            /* 0x0A43CE movem.l (a7)+,d1/a2 */
            a2 = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            d1 = (uint16_t)((uint16_t)r->d[1] - 1u);    /* 0x0A43D2 dbra d1,$a43be */
            r->d[1] = set_word(r->d[1], d1);
        } while (d1 != 0xFFFFu);
    }

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x0A43A8 movem.l (a7)+,d1/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                      /* 0x0A43AC rts */
    return 0;
}

/* partial 0x0A37F4: shared tail 0x0A37FC..0x0A3856 drawing two ending sprites and text */
static int sub_0A37FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x0041CDF0u;                          /* 0x0A37FC lea $41cdf0.l,a2 */

    push_word(m, r, 0x0000u);                           /* 0x0A3802 */
    push_word(m, r, 0x01A0u);                           /* 0x0A3806 */
    push_word(m, r, rd16(m, a2 + 0x0Eu));               /* 0x0A380A */
    push_word(m, r, rd16(m, a2 + 0x0Cu));               /* 0x0A380E */
    push_word(m, r, 0x0000u);                           /* 0x0A3812 */
    push_long(m, r, rd32(m, a2));                       /* 0x0A3816 */
    r->a[2] = a2;
    push_long(m, r, 0x000A381Eu);                       /* 0x0A3818 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 0x0Eu;                                   /* 0x0A381E lea $e(a7),a7 */

    a2 += 0x10u;                                        /* 0x0A3822 adda.l #$10,a2 */
    r->a[2] = a2;
    push_word(m, r, 0x0000u);                           /* 0x0A3828 */
    push_word(m, r, 0x01A1u);                           /* 0x0A382C */
    push_word(m, r, rd16(m, a2 + 0x0Eu));               /* 0x0A3830 */
    push_word(m, r, rd16(m, a2 + 0x0Cu));               /* 0x0A3834 */
    push_word(m, r, rd16(m, a2 + 0x0Au));               /* 0x0A3838 */
    push_long(m, r, rd32(m, a2));                       /* 0x0A383C */
    push_long(m, r, 0x000A3844u);                       /* 0x0A383E jsr $2a70.l */
    if (Pb_002A70(m, r) < 0)
        return -1;
    r->a[7] += 0x0Eu;                                   /* 0x0A3844 lea $e(a7),a7 */

    if (rd16(m, 0x0041F774u) >= 5u) {                   /* 0x0A3848..0x0A3850 */
        push_long(m, r, 0x000A3856u);                   /* 0x0A3852 bsr.w $a4396 */
        if (sub_0A4396(m, r) < 0)
            return -1;
    }
    r->a[7] += 4u;                                      /* 0x0A3856 rts */
    return 0;
}

static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[6]);                           /* 0x002FF4 link.w a6,#0 */
    r->a[6] = r->a[7];
    return Pb_002FF8(m, r);
}

int Pb_0A3B62(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = rd16(m, 0x0041F80Eu);                /* 0x0A3B62 move.w $41f80e.l,d1 */
    uint32_t a1 = rd32(m, 0x000A3968u + (uint32_t)((int32_t)(int16_t)d1w * 4)); /* 0x0A3B68..0x0A3B6E */
    uint32_t a3 = rd32(m, a1);                          /* 0x0A3B72 movea.l (a1)+,a3 */

    a1 += 4u;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = a1;
    r->a[3] = a3;

    push_word(m, r, 0x0010u);                           /* 0x0A3B74 move.w #$10,-(a7) */
    push_word(m, r, 0x0005u);                           /* 0x0A3B78 move.w #$5,-(a7) */
    push_word(m, r, 0x01A0u);                           /* 0x0A3B7C move.w #$1a0,-(a7) */
    push_long(m, r, a3);                                /* 0x0A3B80 move.l a3,-(a7) */
    push_long(m, r, 0x000A3B88u);                       /* 0x0A3B82 jsr $2ff4.l */
    if (sub_002FF4(m, r) < 0)
        return -1;
    r->a[7] += 0x0Au;                                   /* 0x0A3B88 lea.l $a(a7),a7 */

    push_word(m, r, 0x0010u);                           /* 0x0A3B8C move.w #$10,-(a7) */
    push_word(m, r, 0x0005u);                           /* 0x0A3B90 move.w #$5,-(a7) */
    push_word(m, r, 0x01A2u);                           /* 0x0A3B94 move.w #$1a2,-(a7) */
    push_long(m, r, 0x00085BF4u);                       /* 0x0A3B98 move.l #$85bf4,-(a7) */
    push_long(m, r, 0x000A3BA4u);                       /* 0x0A3B9E jsr $2ff4.l */
    if (sub_002FF4(m, r) < 0)
        return -1;
    r->a[7] += 0x0Au;                                   /* 0x0A3BA4 lea.l $a(a7),a7 */

    wr16(m, 0x0041F7DAu, 0u);                           /* 0x0A3858 clr.w $41f7da.l */
    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A385E */
    return sub_0A37FC(m, r);                            /* 0x0A3BA8 / 0x0A3866 bra $a37fc */
}
