/* ROM 0x04BBAC: fill a line/column range in layer scroll/zoom RAM using fixed-point step D3/D4/D5. */
#include "pb_auto.h"

/* ROM 0x04B824: compute layer table pointer in A0 (0x62A000..0x62A600 + A5-0x626 + 2*D1.w). */
static int sub_04B824(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x04B824 andi.w #$3,d0 */
    int16_t off = (int16_t)rd16(m, r->a[5] - 0x0626u);
    int16_t d1w = (int16_t)r->d[1];
    uint32_t a0 = rd32(m, 0x0004B83Au + (uint32_t)d0w * 4u); /* 0x04B828 movea.l $4b83a(pc,d0.w*4),a0 */

    a0 += (uint32_t)(int32_t)off;                   /* 0x04B830 adda.w -$626(a5),a0 */
    a0 += (uint32_t)(int32_t)d1w;                   /* 0x04B834 adda.w d1,a0 */
    a0 += (uint32_t)(int32_t)d1w;                   /* 0x04B836 adda.w d1,a0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x04B838 rts */
    return 0;
}

/* ROM 0x04B7C0: compute layer table pointer in A0 (0x628000..0x628600 + A5-0x626 + 2*D1.w). */
static int sub_04B7C0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x04B7C0 andi.w #$3,d0 */
    int16_t off = (int16_t)rd16(m, r->a[5] - 0x0626u);
    int16_t d1w = (int16_t)r->d[1];
    uint32_t a0 = rd32(m, 0x0004B7D6u + (uint32_t)d0w * 4u); /* 0x04B7C4 movea.l $4b7d6(pc,d0.w*4),a0 */

    a0 += (uint32_t)(int32_t)off;                   /* 0x04B7CC adda.w -$626(a5),a0 */
    a0 += (uint32_t)(int32_t)d1w;                   /* 0x04B7D0 adda.w d1,a0 */
    a0 += (uint32_t)(int32_t)d1w;                   /* 0x04B7D2 adda.w d1,a0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x04B7D4 rts */
    return 0;
}

/* ROM 0x04B970: compute zoom scale via Pb_04B950 followed by Pb_04B92C. */
static int sub_04B970(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    push_long(m, r, 0x0004B972u);                   /* 0x04B970 bsr.b $4b950 */
    rc = Pb_04B950(m, r);
    if (rc < 0) return rc;
    push_long(m, r, 0x0004B974u);                   /* 0x04B972 bsr.b $4b92c */
    rc = Pb_04B92C(m, r);
    if (rc < 0) return rc;
    r->a[7] += 4u;                                  /* 0x04B974 rts */
    return 0;
}

int Pb_04BBAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint32_t d3, d4, d5;
    uint16_t d0w, d1w, d6w, d7w;
    int16_t cnt;
    int rc;

    push_long(m, r, r->a[6]);                       /* 0x04BBAC link.w a6,#$0 */
    r->a[6] = r->a[7];
    a6 = r->a[6];

    /* 0x04BBB0 movem.l d0-d7/a0-a2,-(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    d0w = rd16(m, a6 + 0x08u);                      /* 0x04BBB4 move.w $8(a6),d0 */
    d1w = rd16(m, a6 + 0x0Au);                      /* 0x04BBB8 move.w $a(a6),d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, 0x0004BBC0u);                   /* 0x04BBBC bsr.w $4b824 */
    sub_04B824(m, r);
    r->a[1] = r->a[0];                              /* 0x04BBC0 movea.l a0,a1 */

    push_long(m, r, 0x0004BBC6u);                   /* 0x04BBC2 bsr.w $4b7c0 */
    sub_04B7C0(m, r);

    d3 = rd32(m, a6 + 0x10u);                       /* 0x04BBC6 move.l $10(a6),d3 */
    d4 = rd32(m, a6 + 0x14u);                       /* 0x04BBCA move.l $14(a6),d4 */
    d5 = rd32(m, a6 + 0x18u);                       /* 0x04BBCE move.l $18(a6),d5 */
    d6w = 2u;                                       /* 0x04BBD2 moveq #$2,d6 */
    d7w = rd16(m, a6 + 0x0Cu);                      /* 0x04BBD4 move.w $c(a6),d7 */
    d7w = (uint16_t)(d7w - d1w);                    /* 0x04BBD8 sub.w d1,d7 */
    if ((int16_t)d7w < 0) {                         /* 0x04BBDA bpl.b $4bbe0 */
        d6w = (uint16_t)(-(int16_t)d6w);            /* 0x04BBDC neg.w d6 */
        d7w = (uint16_t)(-(int16_t)d7w);            /* 0x04BBDE neg.w d7 */
    }
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = set_word(0x00000002u, d6w);
    r->d[7] = set_word(r->d[7], d7w);

    d1w = (uint16_t)r->d[0];                        /* 0x04BBE0 move.w d0,d1 */
    r->d[1] = set_word(r->d[1], d1w);
    {
        int16_t d2w = (int16_t)(rd16(m, a6 + 0x0Eu) + 0x17u); /* 0x04BBE2..0x04BBE6 move.w $e(a6),d2 ; addi.w #$17,d2 */
        r->d[2] = (uint32_t)(int32_t)d2w;           /* 0x04BBEA ext.l d2 */
    }

    cnt = (int16_t)d7w;
    do {
        uint16_t w;
        r->d[0] = d3;                               /* 0x04BBEC move.l d3,d0 */
        push_long(m, r, 0x0004BBF2u);               /* 0x04BBEE bsr.w $4b912 */
        rc = Pb_04B912(m, r);
        if (rc < 0) return rc;

        push_long(m, r, r->d[0]);                   /* 0x04BBF2 movem.l d0,-(a7) */
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16); /* 0x04BBF6 swap d1 */
        w = rd16(m, r->a[0]);                       /* 0x04BBF8 move.w (a0),d1 */
        w = (uint16_t)((w & 0x00FFu) | (((uint16_t)r->d[0] & 0x00FFu) << 8)); /* 0x04BBFA bfins d0,d1{16:8} */
        wr16(m, r->a[0], w);                        /* 0x04BBFE move.w d1,(a0) */
        r->d[1] = set_word(r->d[1], w);
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16); /* 0x04BC00 swap d1 */
        r->d[0] = rd32(m, r->a[7]);                 /* 0x04BC02 movem.l (a7)+,d0 */
        r->a[7] += 4u;

        push_long(m, r, 0x0004BC0Au);               /* 0x04BC06 bsr.w $4b970 */
        rc = sub_04B970(m, r);
        if (rc < 0) return rc;

        wr16(m, r->a[1], (uint16_t)r->d[0]);        /* 0x04BC0A move.w d0,(a1) */
        d3 += d4;                                   /* 0x04BC0C add.l d4,d3 */
        d4 += d5;                                   /* 0x04BC0E add.l d5,d4 */
        r->d[3] = d3;
        r->d[4] = d4;
        r->a[0] += (uint32_t)(int32_t)(int16_t)d6w; /* 0x04BC10 adda.w d6,a0 */
        r->a[1] += (uint32_t)(int32_t)(int16_t)d6w; /* 0x04BC12 adda.w d6,a1 */
        cnt--;                                      /* 0x04BC14 dbra d7,$4bbec */
    } while (cnt != -1);

    /* 0x04BC18 movem.l (a7)+,d0-d7/a0-a2 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;

    r->a[7] = a6;                                   /* 0x04BC1C unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x04BC1E rts */
    return 0;
}
