/* ROM 0x02190E: per-frame scroll/sprite update. Runs 0x021A8C and the state
 * helper 0x1310A, then, on the A4+0x10 delta D7: below -0x0C000 clears the
 * 0x2000 bit at (A2) and restarts the object (clr.l (A4)), above 0x30000 only
 * clears the bit, otherwise sets it and, for the player whose bit matches the
 * A5-0x7F62 page, decays A4+0x4A towards (A4+0x11-0x100)/8*3/4 and queues
 * sprite 0x20660 for A4+0x48 through 0x2D74. */
#include "gl_auto.h"

/* 0x01310A: d0.w = A4+0x18 - A4+0x1A; below 0x40 it returns at 0x13118, else
 * it continues into the 0x1311A state machine (not translated - no capture
 * reaches it). */
static int h1310A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(rd16(m, r->a[4] + 0x18u) - rd16(m, r->a[4] + 0x1Au));

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;       /* 0x01310A move.w $18(a4),d0 */
    if ((int16_t)d0w >= 0x40)                      /* 0x01310E..0x013116 */
        return -1;                                 /* 0x01311A, not translated */
    r->a[7] += 4u;                                 /* 0x013118 rts */
    return 0;
}

/* 0x021A8C (called by 0x02190E), see gl_021A8C.c */

static int h021A8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    d0 = rd32(m, r->a[4] + 0x44u) - rd32(m, a5 - 0x2960u); /* 0x021A8C..0x021A90 */
    wr32(m, r->a[4] + 0x10u, d0);                  /* 0x021A94 move.l d0,$10(a4) */
    d0 = (uint32_t)((int32_t)d0 >> 8);             /* 0x021A98 asr.l #$8,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + 0x0100u);
    r->d[0] = d0;                                  /* 0x021A9A addi.w #$100,d0 */
    wr16(m, r->a[4] + 0x28u, d0 & 0xFFFFu);        /* 0x021A9E move.w d0,$28(a4) */

    push_long(m, r, rd32(m, a5 - 0x2954u));        /* 0x021AA2 move.l -$2954(a5),-(a7) */
    wr32(m, a5 - 0x2954u, 0u);                     /* 0x021AA6 clr.l -$2954(a5) */
    push_long(m, r, 0x021AB0u);                    /* 0x021AAA jsr $12d4c.l */
    Gl_012D4C(m, r);
    wr32(m, a5 - 0x2954u, rd32(m, r->a[7]));       /* 0x021AB0 move.l (a7)+,-$2954(a5) */
    r->a[7] += 4u;

    d0 = rd32(m, a5 - 0x2954u) << 6;               /* 0x021AB4..0x021AB8 asl.l #$6,d0 */
    r->d[0] = d0;
    d1 = rd32(m, r->a[4] + 0x40u) + d0;            /* 0x021ABA..0x021ABE */
    wr32(m, r->a[4] + 0x40u, d1);                  /* 0x021AC0 move.l d1,$40(a4) */
    r->d[1] = d1;
    wr32(m, r->a[4] + 0x38u, rd32(m, r->a[4] + 0x38u) + d1);
                                                   /* 0x021AC4 add.l d1,$38(a4) */
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x021AC8 swap d1 */
    r->d[1] = d1;
    wr16(m, r->a[4] + 0x34u, d1 & 0xFFFFu);        /* 0x021ACA */
    wr16(m, r->a[4] + 0x18u, d1 & 0xFFFFu);        /* 0x021ACE */
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x021AD2 swap d1 */
    d1 += d1;                                      /* 0x021AD4 add.l d1,d1 */
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x021AD6 swap d1 */
    r->d[1] = d1;
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0u - (d1 & 0xFFFFu));
    r->d[1] = d1;                                  /* 0x021AD8 neg.w d1 */
    wr16(m, r->a[4] + 0x22u, d1 & 0xFFFFu);        /* 0x021ADA */
    r->a[7] = sp + 4u;                             /* 0x021ADE rts */
    return 0;
}

int Gl_02190E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint16_t w, d2w;

    push_long(m, r, r->a[2]);                      /* 0x02190E move.l a2,-(a7) */
    push_long(m, r, 0x021914u);                    /* 0x021910 jsr $21a8c(pc) */
    if (h021A8C(m, r) < 0) return -1;
    push_long(m, r, 0x02191Au);                    /* 0x021914 jsr $1310a.l */
    if (h1310A(m, r) < 0) return -1;
    r->a[2] = rd32(m, r->a[7]);                    /* 0x02191A movea.l (a7)+,a2 */
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[4] + 0x10u);            /* 0x02191C move.l $10(a4),d7 */

    if ((int32_t)r->d[7] <= (int32_t)0xFFFF4000)   /* 0x021920 ; 0x021926 ble.w */
        goto restart;
    if ((int32_t)r->d[7] <= 0x00030000)            /* 0x02192A ; 0x021930 ble */
        goto low;
    wr16(m, r->a[2], rd16(m, r->a[2]) & 0xDFFFu);  /* 0x021932 andi.w #$dfff,(a2) */
    goto out;

low:                                               /* 0x02193A */
    wr16(m, r->a[2], rd16(m, r->a[2]) | 0x2000u);  /* 0x02193A ori.w #$2000,(a2) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (rd16(m, r->a[4] + 4u) & 0x0001u);   /* 0x02193E..0x021942 */
    if ((uint16_t)(r->d[0] & 0xFFFFu) != rd16(m, a5 - 0x7F62u))
        goto out;                                  /* 0x021946 cmp.w ; 0x02194A bne */

    w = (uint16_t)(rd16(m, r->a[4] + 0x11u) - 0x0100u); /* 0x02194C..0x021950 */
    w = (uint16_t)((int16_t)w >> 3);               /* 0x021954 asr.w #$3,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | w;         /* 0x021956 move.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |
              (uint16_t)((int16_t)(r->d[1] & 0xFFFFu) >> 2); /* 0x021958 asr.w #$2,d1 */
    w = (uint16_t)(w - (r->d[1] & 0xFFFFu));       /* 0x02195A sub.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    if ((w & 0x8000u) != 0u) {                     /* 0x02195C bpl */
        w = 0u;                                    /* 0x02195E moveq #0,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    }
    d2w = (uint16_t)(rd16(m, r->a[4] + 0x4Au) - 8u); /* 0x021960..0x021964 */
    if ((int16_t)d2w < (int16_t)w)                 /* 0x021966 cmp.w d0,d2 ; 0x021968 bge */
        d2w = w;                                   /* 0x02196A move.w d0,d2 */
    wr16(m, r->a[4] + 0x4Au, d2w);                 /* 0x02196C move.w d2,$4a(a4) */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->d[1] = 0x0000001Eu;                         /* 0x021970 moveq #$1e,d1 */
    r->a[0] = 0x00020660u;                         /* 0x021972 lea $20660(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[4] + 0x48u); /* 0x021976 */
    push_long(m, r, 0x021980u);                    /* 0x02197A jsr $2d74.l */
    Gl_002D74(m, r);
    goto out;

restart:                                           /* 0x021982 */
    wr16(m, r->a[2], rd16(m, r->a[2]) & 0xDFFFu);  /* 0x021982 andi.w #$dfff,(a2) */
    wr32(m, r->a[4], 0u);                          /* 0x021986 clr.l (a4) */
out:
    r->a[7] = sp + 4u;                             /* 0x021980/0x021988 rts */
    return 0;
}
