/* ROM 0x007760: service mode color bar / monitor test screen; initializes palette ramps and tilemap, toggles patterns via Pb_0075B4/Pb_0076E8, and yields via 0x0010F2 until exit input. */
#include "pb_auto.h"

/* Yield task via 0x0010F2 -> 0x001108 with 68020 format-0 exception frame. */
static int yield_10f2(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint16_t saved_sr = r->sr;

    push_long(m, r, ret_pc);                        /* jsr $10f2.l */
    wr16(m, r->a[5] - 0x250Cu, saved_sr);           /* 0x0010F2 move.w sr, -$250c(a5) */
    r->sr |= 0x0700u;                               /* 0x0010F6 ori.w #$700, sr */
    wr32(m, r->a[7] - 2u, rd32(m, r->a[7]));        /* 0x0010FA move.l (a7), -$2(a7) */
    wr16(m, r->a[7] + 2u, 0u);                      /* 0x0010FE clr.w $2(a7) */
    r->a[7] -= 2u;                                  /* 0x001102 subq.l #$2, a7 */
    push_word(m, r, saved_sr);                      /* 0x001104 move.w -$250c(a5), -(a7) */
    r->pc = 0x00001108u;                            /* 0x001108 trap #5 handler */
    return 0;
}

int Pb_007760(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6_frame;
    uint32_t save_sp;
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint32_t a0, a2, a3;
    int rc;

    switch (r->pc) {
    case 0x007760u: goto L_007760;
    case 0x007884u: goto L_007884;
    case 0x00788Cu: goto L_00788C;
    default: return -1;
    }

L_007760:
    a6_frame = r->a[7] - 4u;                        /* 0x007760 link.w a6, #$ffec */
    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    save_sp = a6_frame - 0x14u - 32u;
    r->a[7] = save_sp;                              /* 0x007764 movem.l d2-d7/a2-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);
    wr32(m, save_sp + 16u, r->d[6]);
    wr32(m, save_sp + 20u, r->d[7]);
    wr32(m, save_sp + 24u, r->a[2]);
    wr32(m, save_sp + 28u, r->a[3]);

    a2 = 0x0003166Cu;                               /* 0x007768 movea.l #$3166c, a2 */
    a3 = 0x000316A4u;                               /* 0x00776E movea.l #$316a4, a3 */
    r->a[2] = a2;
    r->a[3] = a3;

    push_long(m, r, 0x0000777Au);                   /* 0x007774 jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;

    for (d3 = 0u; (int32_t)d3 < 0x30; d3++) {       /* 0x00777A..0x007790 */
        wr32(m, 0x0061EC00u + d3 * 4u, rd32(m, 0x0003155Cu + d3 * 4u)); /* 0x00777C */
    }
    d0 = 0x30u;                                     /* 0x00778C moveq #$30, d0 */

    for (d2 = 0u; (int32_t)d2 < 0x0F; d2++) {       /* 0x007792..0x0077B8 */
        uint32_t pal = rd32(m, 0x0003161Cu + d2 * 4u);
        for (d3 = 0u; (int32_t)d3 < 8; d3++) {      /* 0x007794..0x0077B0 */
            a0 = d3 + d2 * 8u;                      /* 0x007796..0x007798 */
            wr32(m, 0x0061ECC0u + a0 * 4u, pal);    /* 0x00779C */
        }
    }
    d0 = 0x0Fu;                                     /* 0x0077B4 moveq #$f, d0 */
    r->a[0] = a0;

    wr32(m, a6_frame - 0x10u, 0u);                  /* 0x0077BA clr.l -$10(a6) */
    d7 = 0x00000201u;                               /* 0x0077BE move.l #$201, d7 */

    for (d2 = 0u; (int32_t)(d2 - 7u) < 0; d2++) {   /* 0x0077C4..0x007872 */
        d6 = (uint32_t)rd16(m, a2 + d2 * 8u);       /* 0x0077C6..0x0077C8 */
        d5 = (uint32_t)rd16(m, a2 + 2u + d2 * 8u);  /* 0x0077CC..0x0077CE */
        d4 = (uint32_t)rd16(m, a2 + 4u + d2 * 8u);  /* 0x0077D2..0x0077D4 */

        d0 = (uint32_t)rd16(m, a3 + d2 * 8u) - d6;  /* 0x0077D8..0x0077DE */
        if ((int32_t)d0 < 0) d0 += 0x1Fu;           /* 0x0077E0..0x0077E2 */
        d0 = (uint32_t)((int32_t)d0 >> 5);          /* 0x0077E8 asr.l #$5, d0 */
        wr32(m, a6_frame - 0x0Cu, d0);              /* 0x0077EA */

        d0 = (uint32_t)rd16(m, a3 + 2u + d2 * 8u) - d5; /* 0x0077EE..0x0077F4 */
        if ((int32_t)d0 < 0) d0 += 0x1Fu;           /* 0x0077F6..0x0077F8 */
        d0 = (uint32_t)((int32_t)d0 >> 5);          /* 0x0077FE asr.l #$5, d0 */
        wr32(m, a6_frame - 0x08u, d0);              /* 0x007800 */

        d0 = (uint32_t)rd16(m, a3 + 4u + d2 * 8u) - d4; /* 0x007804..0x00780A */
        if ((int32_t)d0 < 0) d0 += 0x1Fu;           /* 0x00780C..0x00780E */
        d0 = (uint32_t)((int32_t)d0 >> 5);          /* 0x007814 asr.l #$5, d0 */
        wr32(m, a6_frame - 0x04u, d0);              /* 0x007816 */

        for (d3 = 0u; (int32_t)d3 < 0x20; d3++) {   /* 0x00781A..0x00786A */
            d0 = (d6 & 0xFF00u) << 8;               /* 0x00781C..0x007824 */
            d1 = d5 & 0xFF00u;                      /* 0x007826..0x00782A */
            d0 |= d1;                               /* 0x00782E */
            d1 = (uint32_t)((int32_t)(d4 & 0xFF00u) >> 8); /* 0x007830..0x007838 */
            d0 |= d1;                               /* 0x00783A */
            wr32(m, 0x00440000u + d7 * 4u, d0);     /* 0x00783C */

            d6 += rd32(m, a6_frame - 0x0Cu);        /* 0x007844 */
            d5 += rd32(m, a6_frame - 0x08u);        /* 0x007848 */
            d4 += rd32(m, a6_frame - 0x04u);        /* 0x00784C */
            {
                uint32_t cnt = rd32(m, a6_frame - 0x10u) + 1u; /* 0x007850 */
                wr32(m, a6_frame - 0x10u, cnt);
                d7 += 1u;                           /* 0x007854 */
                d0 = 0x0Eu;                         /* 0x007856 */
                if ((int32_t)0x0Eu < (int32_t)cnt) { /* 0x007858..0x00785C */
                    wr32(m, a6_frame - 0x10u, 0u);  /* 0x00785E */
                    d7 += 1u;                       /* 0x007862 */
                }
            }
        }
        d0 = 0x20u;                                 /* 0x007866 moveq #$20, d0 */
    }
    d0 = d2 - 7u;                                   /* 0x00786E..0x007870 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;

    wr32(m, a6_frame - 0x14u, 0u);                  /* 0x007876 clr.l -$14(a6) */
    push_long(m, r, 0x0000787Eu);                   /* 0x00787A jsr $75b4(pc) */
    if ((rc = Pb_0075B4(m, r)) < 0) return rc;
    r->sr &= 0xFF00u;                               /* CCR after Pb_0075B4: move.l (a7)+, d3 (d3=0x1D -> N=0,Z=0,V=0,C=0), X=0 */
    return yield_10f2(m, r, 0x00007884u);           /* 0x00787E jsr $10f2.l */

L_007884:
    goto L_0078B8;                                  /* 0x007884 bra.b $78b8 */

L_00788C:
    d1 = (uint32_t)rd8(m, 0x00407955u);             /* 0x00788C..0x00788E moveq #0,d1 ; move.b $407955.l, d1 */
    d0 = d1 & 0x10u;                                /* 0x007894..0x007896 */
    d1 &= 0x80u;                                    /* 0x00789A */
    d0 |= d1;                                       /* 0x00789E */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != 0u) {                                 /* 0x0078A0 beq.b $78b8 */
        uint32_t old14 = rd32(m, r->a[6] - 0x14u);
        uint32_t v14 = old14 + 1u;                  /* 0x0078A2 addq.l #$1, -$14(a6) */
        if (old14 == 0xFFFFFFFFu) r->sr |= 0x0010u; else r->sr &= ~0x0010u;
        v14 &= 1u;                                  /* 0x0078A6..0x0078A8 */
        wr32(m, r->a[6] - 0x14u, v14);
        r->d[0] = 1u;
        if (v14 == 0u) {                            /* 0x0078AC bne.b $78b4 */
            push_long(m, r, 0x000078B2u);           /* 0x0078AE jsr $75b4(pc) */
            if ((rc = Pb_0075B4(m, r)) < 0) return rc;
        } else {
            push_long(m, r, 0x000078B8u);           /* 0x0078B4 jsr $76e8(pc) */
            if ((rc = Pb_0076E8(m, r)) < 0) return rc;
        }
    }

L_0078B8:
    d1 = (uint32_t)rd8(m, 0x0040794Du);             /* 0x0078B8..0x0078BA moveq #0,d1 ; move.b $40794d.l, d1 */
    d0 = d1 & 0x10u;                                /* 0x0078C0..0x0078C2 */
    d1 &= 0x08u;                                    /* 0x0078C6 */
    d0 |= d1;                                       /* 0x0078CA */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 == 0u) {                                 /* 0x0078CC beq.b $7886 */
        r->sr = (r->sr & 0xFFF0u) | 0x0004u;        /* or.l d1, d0 == 0 -> Z=1, N=0, V=0, C=0, X preserved */
        return yield_10f2(m, r, 0x0000788Cu);       /* 0x007886 jsr $10f2.l */
    }

    push_long(m, r, 0x000078D4u);                   /* 0x0078CE jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;

    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x0078D4 movem.l (a7)+, d2-d7/a2-a3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[3] = rd32(m, r->a[7] + 28u);
    r->a[7] = r->a[6];                              /* 0x0078D8 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = 0x000078DAu;                            /* 0x0078DA rts */
    return 0;
}
