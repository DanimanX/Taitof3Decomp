/* ROM 0x04F7D4: Initialize the multipart object, allocate two sprites and launch its task. */
#include "gl_auto.h"
/* DATA 0x04F7D4-0x04F813: long offsets indexed by 0x04F55C. Code starts at 0x04F814. */
/* ROM 0x03A3B8: allocate a free 0x180-byte slot in sprite bank 0x414208
 * (0x30 slots, upward) or 0x418A08 (downward), chosen by flipping the flag
 * A5+0x6209; fill it from D3/D4/D0-D2 and the state table at ROM 0x3904C.
 * Leaves A1 = the slot (0 when the bank is full); D7 is preserved. */
static void sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    uint16_t i;
    int found = 1;

    push_long(m, r, r->d[7]);                           /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);                 /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                               /* 0x03A3DE lea.l $418a08.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3E4 move.w #$2f,d7 */
            a1 -= 0x180u;                               /* 0x03A3E8 lea.l -$180(a1),a1 */
            r->a[1] = a1;
            if (rd16(m, a1) == 0u)                      /* 0x03A3EC tst.w (a1) */
                break;
            if (i == 0x2Fu) {                           /* 0x03A3F0 dbra d7,$3a3e8 */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3F6 suba.l a1,a1 */
            r->a[1] = a1;
        }
    } else {
        a1 = 0x00414208u;                               /* 0x03A3C0 lea.l $414208.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3C6 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u)                      /* 0x03A3CA tst.w (a1) */
                break;
            a1 += 0x180u;                               /* 0x03A3CE lea.l $180(a1),a1 */
            r->a[1] = a1;
            if (i == 0x2Fu) {                           /* 0x03A3D2 dbra d7,$3a3ca */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3D8 suba.l a1,a1 */
            r->a[1] = a1;
        }
    }

    if (found) {
        /* 0x03A3FC move.w d3,(a1) ; move.l $ec4c(a16,d3.w*4),$4(a1) */
        wr16(m, a1, (uint16_t)r->d[3]);
        wr32(m, a1 + 4u,
             rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);                   /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A40C move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A41C move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A422 move.w #$7ff,$26(a1) */
    }
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x03A42C rts */
}

/* ROM 0x0B55EA: copy the length-prefixed message built at A5+$7122 into the
 * sound DPRAM ring at A1+D1 (index wraps at 0x3FF), advancing D1. */
static void s0B55EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = a5 + 0x7122u;
    uint32_t a1 = r->a[1];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t len = rd8(m, a2);
    uint16_t i;

    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1, len);    /* 0x0B55EE..0x0B55F2 */
    a2++;
    d1 = (uint16_t)((d1 + 1u) & 0x03FFu);                /* 0x0B55FE..0x0B5600 */
    for (i = 1u; i < len; ++i) {                         /* 0x0B55FA dbra */
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)d1, rd8(m, a2));
        a2++;
        d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                       /* 0x0B5608 rts */
}

/* ROM 0x0B574E: sound mode 2 handler (three variable-length command records). */
static void s0B574E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];                               /* = record + 1 */
    uint32_t ea;
    uint16_t d0;

    d0 = (uint16_t)((uint16_t)(rd8(m, a0) - 1u) << 3);   /* 0x0B574E..0x0B5756 */
    d0 = (uint16_t)((d0 & 0xFF00u) | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u))); /* 0x0B5758 add.b */
    ea = a5 + 0x7075u + (uint32_t)(int32_t)(int16_t)d0;   /* 0x0B575C pea */
    push_long(m, r, ea);
    d0 = rd8(m, ea);                                     /* 0x0B5762 */
    if (d0 != 0u) {                                      /* 0x0B5768 beq.b $b577e */
        r->a[2] = a5 + 0x7122u;                          /* 0x0B576A */
        wr16(m, a5 + 0x7122u, 0x058Fu);                  /* 0x0B576E */
        wr8(m, a5 + 0x7124u, rd8(m, a0));                /* 0x0B5772 */
        wr8(m, a5 + 0x7125u, rd8(m, a0 + 2u));           /* 0x0B5774 */
        wr8(m, a5 + 0x7126u, (uint8_t)d0);               /* 0x0B5778 */
        push_long(m, r, 0x000B577Eu);                    /* 0x0B577A bsr.w $b55ea */
        s0B55EA(m, r);
    }
    r->a[2] = a5 + 0x7122u;                              /* 0x0B577E */
    wr16(m, a5 + 0x7122u, 0x068Du);                      /* 0x0B5782 */
    wr8(m, a5 + 0x7124u, rd8(m, a0));                    /* 0x0B5786 */
    wr8(m, a5 + 0x7125u, rd8(m, a0 + 2u));               /* 0x0B5788 */
    wr8(m, a5 + 0x7126u, rd8(m, a0 + 3u));               /* 0x0B578C */
    wr8(m, a5 + 0x7127u, rd8(m, a0 + 4u));               /* 0x0B5790 */
    push_long(m, r, 0x000B5798u);                        /* 0x0B5794 bsr.w $b55ea */
    s0B55EA(m, r);

    r->a[2] = a5 + 0x7122u;                              /* 0x0B5798 */
    wr16(m, a5 + 0x7122u, 0x068Eu);                      /* 0x0B579C */
    wr8(m, a5 + 0x7124u, rd8(m, a0));                    /* 0x0B57A0 */
    wr8(m, a5 + 0x7125u, rd8(m, a0 + 2u));               /* 0x0B57A2 */
    wr8(m, a5 + 0x7126u, rd8(m, a0 + 5u));               /* 0x0B57A6 */
    wr8(m, a5 + 0x7127u, rd8(m, a0 + 1u));               /* 0x0B57AA */
    push_long(m, r, 0x000B57B2u);                        /* 0x0B57AE bsr.w $b55ea */
    s0B55EA(m, r);

    r->a[2] = rd32(m, r->a[7]);                          /* 0x0B57B2 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    wr8(m, r->a[2], rd8(m, a0 + 5u));                    /* 0x0B57B4 */
    r->a[7] += 4u;                                       /* 0x0B57B8 rts */
}

/* ROM 0x0B562A: sound command dispatcher: gate on A5 flags, look the record up
 * in the table at A5+$709C, then call its mode handler with A1 = DPRAM and
 * D1 = current ring index. */
static int s0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0, d2, mode, d1w;

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0)                /* 0x0B562A bmi.b $b563e */
        goto l3e;
    if (rd8(m, a5 - 0x5D50u) == 0u) {                    /* 0x0B5630 beq.b $b563c */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 - 0x5CF7u) != 0u)                      /* 0x0B5636 bne.b $b563e */
        goto l3e;
    r->a[7] += 4u;                                       /* 0x0B563C rts */
    return 0;

l3e:
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {              /* 0x0B563E bmi.b $b563c */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    if (rd8(m, a5 + 0x70A0u) != 0u)                      /* 0x0B5648 bne.b $b5688 */
        goto l688;
    d0 = rd16(m, r->a[7] + 0x1Cu);                       /* 0x0B564E move.w $1c(a7),d0 */
    if ((int16_t)d0 < 0)                                 /* 0x0B5652 bmi.b $b5688 */
        goto l688;
    d2 = rd16(m, 0x0B5EB4u);                             /* 0x0B5654 move.w $b5eb4.l,d2 */
    if ((int16_t)d0 > (int16_t)d2)                       /* 0x0B565A cmp.w d2,d0 ; bgt.b $b5688 */
        goto l688;

    r->a[1] = 0x00C00000u;                               /* 0x0B565E lea.l $c00000.l,a1 */
    d1w = (uint16_t)(rd16(m, r->a[1] + 0x480u) >> 1);    /* 0x0B5664..0x0B5668 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;

    r->a[0] = rd32(m, a5 + 0x709Cu);                     /* 0x0B566A movea.l $709c(a5),a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0B566E */
    mode = rd8(m, r->a[0]);                              /* 0x0B5674 move.b (a0)+,d0 */
    r->a[0] += 1u;

    /* 0x0B5676 move.w $b568e(pc,d0.w),d0 ; 0x0B567E jsr $b568e(pc,d0.w):
     * table of 16-bit offsets based at 0x0B568E. Mode 2 is the one the
     * captures issue; other modes are not translated yet. */
    (void)rd16(m, 0x0B568Eu + (uint32_t)mode * 2u);
    if (mode != 2u) {
        return -1;                                       /* (no capture reaches it yet, not counted) */
    }
    push_long(m, r, 0x000B5682u);                        /* 0x0B567E jsr $b574e */
    s0B574E(m, r);

    d1w = (uint16_t)r->d[1];
    wr16(m, r->a[1] + 0x480u, (uint16_t)(d1w + d1w));    /* 0x0B5682 add.w d1,d1 ; 0x0B5684 move.w d1,$480(a1) */

l688:
    /* 0x0B5688 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[0] = rd32(m, r->a[7]);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                       /* 0x0B568C rts */
    return 0;
}

/* ROM 0x047DEA: Initialize an animation record from two pointer tables. */
static void animation(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a = r->a[3];
    wr16(m, a, 0xFFFFu);                                      /* 0x047DEA */
    wr32(m, a+12, rd32(m, 0x47ECCu + 4*(int16_t)r->d[1]));    /* 0x047DEE */
    uint32_t p = rd32(m, 0x47EECu + 4*(int16_t)r->d[0]);      /* 0x047DF6 */
    wr32(m, a+8, rd32(m, p));                                 /* 0x047DFC */
    wr16(m, a+2, rd16(m, p+4));                               /* 0x047E00 */
    r->a[0] = p+6;
    wr32(m, a+4, r->a[0]);                                    /* 0x047E04 */
    r->a[7] += 4;                                              /* 0x047E08 */
}

int Gl_04F7D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a = r->a[4];
    wr16(m, a + 0x46u, 0x58u);                       /* 0x04F814 */
    wr16(m, a + 0x9cu, 0x29fu);                      /* 0x04F81A */
    wr16(m, a + 0xbcu, 0x29fu);                      /* 0x04F820 */
    wr16(m, a + 0xdcu, 0x29fu);                      /* 0x04F826 */
    wr16(m, a + 0xfcu, 0x29fu);                      /* 0x04F82C */
    wr16(m, a + 0x104u, 0x45fu);                     /* 0x04F832 */
    wr16(m, a + 0x114u, 0x45fu);                     /* 0x04F838 */
    wr16(m, a + 0x124u, 0x37fu);                     /* 0x04F83E */
    wr16(m, a + 0x134u, 0x37fu);                     /* 0x04F844 */
    wr16(m, a + 0x15cu, 0x29fu);                     /* 0x04F84A */
    wr16(m, a + 0x17cu, 0x29fu);                     /* 0x04F850 */
    wr16(m, a + 0x184u, 0x45fu);                     /* 0x04F856 */
    wr16(m, a + 0x194u, 0x45fu);                     /* 0x04F85C */
    wr16(m, a + 0x1a4u, 0xa7fu);                     /* 0x04F862 */
    wr16(m, a + 0x1b4u, 0x45fu);                     /* 0x04F868 */
    wr16(m, a + 0x1dcu, 0x45fu);                     /* 0x04F86E */
    wr16(m, a + 0x1fcu, 0x45fu);                     /* 0x04F874 */
    wr16(m, a + 0x204u, 0x45fu);                     /* 0x04F87A */
    wr16(m, a + 0x214u, 0x29fu);                     /* 0x04F880 */
    wr16(m, a + 0x224u, 0x29fu);                     /* 0x04F886 */
    wr16(m, a + 0x234u, 0x29fu);                     /* 0x04F88C */
    wr16(m, a + 0x244u, 0x29fu);                     /* 0x04F892 */
    wr16(m, a + 0x254u, 0x29fu);                     /* 0x04F898 */
    wr16(m, a + 0x264u, 0x29fu);                     /* 0x04F89E */
    wr16(m, a + 0x274u, 0x29fu);                     /* 0x04F8A4 */
    wr16(m, a + 0x284u, 0x29fu);                     /* 0x04F8AA */
    r->d[0] = 0x0u;                                  /* 0x04F8B0 */
    wr32(m, a + 0x84u, r->d[0]);                     /* 0x04F8B2 */
    wr32(m, a + 0xa4u, r->d[0]);                     /* 0x04F8B6 */
    wr32(m, a + 0xc4u, r->d[0]);                     /* 0x04F8BA */
    wr32(m, a + 0xe4u, r->d[0]);                     /* 0x04F8BE */
    wr32(m, a + 0x108u, r->d[0]);                    /* 0x04F8C2 */
    wr32(m, a + 0x118u, r->d[0]);                    /* 0x04F8C6 */
    wr32(m, a + 0x128u, r->d[0]);                    /* 0x04F8CA */
    wr32(m, a + 0x138u, r->d[0]);                    /* 0x04F8CE */
    wr32(m, a + 0x144u, r->d[0]);                    /* 0x04F8D2 */
    wr32(m, a + 0x164u, r->d[0]);                    /* 0x04F8D6 */
    wr32(m, a + 0x188u, r->d[0]);                    /* 0x04F8DA */
    wr32(m, a + 0x198u, r->d[0]);                    /* 0x04F8DE */
    wr32(m, a + 0x1a8u, r->d[0]);                    /* 0x04F8E2 */
    wr32(m, a + 0x1b8u, r->d[0]);                    /* 0x04F8E6 */
    wr32(m, a + 0x1c4u, r->d[0]);                    /* 0x04F8EA */
    wr32(m, a + 0x1e4u, r->d[0]);                    /* 0x04F8EE */
    wr32(m, a + 0x208u, r->d[0]);                    /* 0x04F8F2 */
    wr32(m, a + 0x210u, r->d[0]);                    /* 0x04F8F6 */
    wr32(m, a + 0x220u, r->d[0]);                    /* 0x04F8FA */
    wr32(m, a + 0x230u, r->d[0]);                    /* 0x04F8FE */
    wr32(m, a + 0x240u, r->d[0]);                    /* 0x04F902 */
    wr32(m, a + 0x250u, r->d[0]);                    /* 0x04F906 */
    wr32(m, a + 0x260u, r->d[0]);                    /* 0x04F90A */
    wr32(m, a + 0x270u, r->d[0]);                    /* 0x04F90E */
    wr32(m, a + 0x280u, r->d[0]);                    /* 0x04F912 */
    wr8(m, a + 0x9eu, r->d[0]);                      /* 0x04F916 */
    wr8(m, a + 0xbeu, r->d[0]);                      /* 0x04F91A */
    wr8(m, a + 0xdeu, r->d[0]);                      /* 0x04F91E */
    wr8(m, a + 0xfeu, r->d[0]);                      /* 0x04F922 */
    wr8(m, a + 0x106u, r->d[0]);                     /* 0x04F926 */
    wr8(m, a + 0x116u, r->d[0]);                     /* 0x04F92A */
    wr8(m, a + 0x126u, r->d[0]);                     /* 0x04F92E */
    wr8(m, a + 0x136u, r->d[0]);                     /* 0x04F932 */
    wr8(m, a + 0x15eu, r->d[0]);                     /* 0x04F936 */
    wr8(m, a + 0x17eu, r->d[0]);                     /* 0x04F93A */
    wr8(m, a + 0x186u, r->d[0]);                     /* 0x04F93E */
    wr8(m, a + 0x196u, r->d[0]);                     /* 0x04F942 */
    wr8(m, a + 0x1a6u, r->d[0]);                     /* 0x04F946 */
    wr8(m, a + 0x1b6u, r->d[0]);                     /* 0x04F94A */
    wr8(m, a + 0x1deu, r->d[0]);                     /* 0x04F94E */
    wr8(m, a + 0x1feu, r->d[0]);                     /* 0x04F952 */
    wr8(m, a + 0x206u, r->d[0]);                     /* 0x04F956 */
    wr8(m, a + 0x216u, r->d[0]);                     /* 0x04F95A */
    wr8(m, a + 0x226u, r->d[0]);                     /* 0x04F95E */
    wr8(m, a + 0x236u, r->d[0]);                     /* 0x04F962 */
    wr8(m, a + 0x246u, r->d[0]);                     /* 0x04F966 */
    wr8(m, a + 0x256u, r->d[0]);                     /* 0x04F96A */
    wr8(m, a + 0x266u, r->d[0]);                     /* 0x04F96E */
    wr8(m, a + 0x276u, r->d[0]);                     /* 0x04F972 */
    wr8(m, a + 0x286u, r->d[0]);                     /* 0x04F976 */
    wr8(m, a + 0x62u, r->d[0]);                      /* 0x04F97A */
    wr32(m, a + 0x68u, r->d[0]);                     /* 0x04F97E */
    wr8(m, a + 0x9fu, r->d[0]);                      /* 0x04F982 */
    wr8(m, a + 0xbfu, r->d[0]);                      /* 0x04F986 */
    wr8(m, a + 0xdfu, r->d[0]);                      /* 0x04F98A */
    wr8(m, a + 0xffu, r->d[0]);                      /* 0x04F98E */
    wr8(m, a + 0x197u, r->d[0]);                     /* 0x04F992 */
    wr16(m, a + 0x1d6u, r->d[0]);                    /* 0x04F996 */
    wr16(m, a + 0x1f6u, r->d[0]);                    /* 0x04F99A */
    wr8(m, a + 0x1d5u, r->d[0]);                     /* 0x04F99E */
    wr8(m, a + 0x1f5u, r->d[0]);                     /* 0x04F9A2 */
    wr8(m, a + 0x1d4u, r->d[0]);                     /* 0x04F9A6 */
    wr8(m, a + 0x1f4u, 255u);                        /* 0x04F9AA */
    r->d[0] = 0x40u;                                 /* 0x04F9AE */
    wr8(m, a + 0x92u, r->d[0]);                      /* 0x04F9B2 */
    wr8(m, a + 0x90u, r->d[0]);                      /* 0x04F9B6 */
    wr8(m, a + 0x93u, r->d[0]);                      /* 0x04F9BA */
    wr8(m, a + 0x94u, r->d[0]);                      /* 0x04F9BE */
    wr8(m, a + 0xb2u, r->d[0]);                      /* 0x04F9C2 */
    wr8(m, a + 0xb0u, r->d[0]);                      /* 0x04F9C6 */
    wr8(m, a + 0xb3u, r->d[0]);                      /* 0x04F9CA */
    wr8(m, a + 0xb4u, r->d[0]);                      /* 0x04F9CE */
    wr8(m, a + 0xd2u, r->d[0]);                      /* 0x04F9D2 */
    wr8(m, a + 0xd0u, r->d[0]);                      /* 0x04F9D6 */
    wr8(m, a + 0xd3u, r->d[0]);                      /* 0x04F9DA */
    wr8(m, a + 0xd4u, r->d[0]);                      /* 0x04F9DE */
    wr8(m, a + 0xf2u, r->d[0]);                      /* 0x04F9E2 */
    wr8(m, a + 0xf0u, r->d[0]);                      /* 0x04F9E6 */
    wr8(m, a + 0xf3u, r->d[0]);                      /* 0x04F9EA */
    wr8(m, a + 0xf4u, r->d[0]);                      /* 0x04F9EE */
    wr16(m, a + 0x8au, 0x7fffu);                     /* 0x04F9F2 */
    wr16(m, a + 0xaau, 0x7fffu);                     /* 0x04F9F8 */
    wr16(m, a + 0xcau, 0x7fffu);                     /* 0x04F9FE */
    wr16(m, a + 0xeau, 0x7fffu);                     /* 0x04FA04 */
    wr16(m, a + 0x148u, 0x0u);                       /* 0x04FA0A */
    wr16(m, a + 0x14au, 0x7fffu);                    /* 0x04FA10 */
    wr16(m, a + 0x168u, 0x0u);                       /* 0x04FA16 */
    wr16(m, a + 0x16au, 0x7fffu);                    /* 0x04FA1C */
    wr32(m, a + 0x98u, 0x50132u);                    /* 0x04FA22 */
    wr32(m, a + 0x80u, 0x51fc2u);                    /* 0x04FA2A */
    wr32(m, a + 0xb8u, 0x50276u);                    /* 0x04FA32 */
    wr32(m, a + 0xa0u, 0x51fc2u);                    /* 0x04FA3A */
    wr32(m, a + 0xd8u, 0x503bau);                    /* 0x04FA42 */
    wr32(m, a + 0xc0u, 0x51fc2u);                    /* 0x04FA4A */
    wr32(m, a + 0xf8u, 0x504feu);                    /* 0x04FA52 */
    wr32(m, a + 0xe0u, 0x51fc2u);                    /* 0x04FA5A */
    wr32(m, a + 0x100u, 0x50642u);                   /* 0x04FA62 */
    wr32(m, a + 0x110u, 0x50752u);                   /* 0x04FA6A */
    wr32(m, a + 0x120u, 0x50862u);                   /* 0x04FA72 */
    wr32(m, a + 0x130u, 0x50978u);                   /* 0x04FA7A */
    wr32(m, a + 0x158u, 0x50a8eu);                   /* 0x04FA82 */
    wr32(m, a + 0x140u, 0x52102u);                   /* 0x04FA8A */
    wr32(m, a + 0x178u, 0x50ba4u);                   /* 0x04FA92 */
    wr32(m, a + 0x160u, 0x52102u);                   /* 0x04FA9A */
    wr32(m, a + 0x180u, 0x50cbau);                   /* 0x04FAA2 */
    wr32(m, a + 0x190u, 0x50de8u);                   /* 0x04FAAA */
    wr32(m, a + 0x1a0u, 0x50efcu);                   /* 0x04FAB2 */
    wr32(m, a + 0x1b0u, 0x51098u);                   /* 0x04FABA */
    wr32(m, a + 0x1d8u, 0x511c6u);                   /* 0x04FAC2 */
    wr32(m, a + 0x1c0u, 0x522bau);                   /* 0x04FACA */
    wr32(m, a + 0x1f8u, 0x51690u);                   /* 0x04FAD2 */
    wr32(m, a + 0x1e0u, 0x522bau);                   /* 0x04FADA */
    wr32(m, a + 0x200u, 0x51b62u);                   /* 0x04FAE2 */
    wr32(m, a + 0x290u, 0x51cf6u);                   /* 0x04FAEA */
    wr8(m, a + 0x63u, 255u);                         /* 0x04FAF2 */
    wr8(m, a + 0x64u, 0u);                           /* 0x04FAF6 */
    wr8(m, a + 0x65u, 0u);                           /* 0x04FAFA */
    for (unsigned i = 0; i < 5; ++i) {                     /* 0x04FAFE..0x04FB3E */
        r->d[0] = i < 2 ? 3 : 6;
        r->d[1] = i < 2 ? 6 : 7;
        r->a[3] = a + 0x2B0u + 16*i;
        push_long(m, r, 0x04FB0Cu + 14*i);
        animation(m, r);
    }
    r->d[3] = 27; r->d[4] = 0;                             /* 0x04FB44..0x04FB46 */
    push_long(m, r, 0x04FB4Eu);                            /* 0x04FB48 */
    sub_03A3B8(m, r);
    wr32(m, a+0x78, r->a[1]);                              /* 0x04FB4E */
    wr16(m, a+0x74, 0);                                    /* 0x04FB52 */
    push_word(m, r, 0x54);                                 /* 0x04FB56 */
    push_long(m, r, 0x04FB60u);                            /* 0x04FB5A */
    if (s0B562A(m, r) < 0) return -1;
    r->a[7] += 2;                                          /* 0x04FB60 */
    r->d[3] = 27; r->d[4] = 1;                             /* 0x04FB62..0x04FB64 */
    push_long(m, r, 0x04FB6Cu);                            /* 0x04FB66 */
    sub_03A3B8(m, r);
    wr32(m, a+0x7C, r->a[1]);                              /* 0x04FB6C */
    wr16(m, a+0x76, 0);                                    /* 0x04FB70 */
    push_long(m, r, 0x52726u);                             /* 0x04FB74 */
    push_word(m, r, 1);                                    /* 0x04FB7A */
    push_long(m, r, 0x04FB84u);                            /* 0x04FB7E */
    if (Gl_001638(m, r) < 0) return -1;
    r->a[7] += 6;                                          /* 0x04FB84 */
    wr32(m, a+8, 0x12000u);                                /* 0x04FB86 */
    wr32(m, a+12, 0xFFFEE000u);                            /* 0x04FB8E */
    wr32(m, a+16, 0x8000u);                                /* 0x04FB96 */
    wr32(m, a+24, 0xFFFFFF20u);                            /* 0x04FB9E */
    wr32(m, a+28, 0);                                      /* 0x04FBA6 */
    wr32(m, a+32, 0);                                      /* 0x04FBAA */
    wr32(m, a+4, 0x04FBB8u);                               /* 0x04FBAE */
    r->pc = rd32(m, r->a[7]);                              /* 0x04FBB6 */
    r->a[7] += 4;
    return 0;
}
