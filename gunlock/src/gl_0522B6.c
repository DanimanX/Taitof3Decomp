/* ROM 0x0522B6: dispatch the segmented turret state stored at (A3). */
#include "gl_auto.h"

/* 0x03A3B8 (no capture reaches it yet, not counted): take a free 0x180-byte slot from the effect pool at 0x414208
 * (or backwards from 0x418A08, direction toggled by A5+0x6209), fill it
 * from the 4-byte handler table at 0x3904C indexed by D3.w and return it
 * in A1 (0 when the pool is full). D0-D4 are the initial state, D7 is
 * saved/restored. */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t nb;

    /* 0x03A3B8 move.l d7,-(a7) */
    push_long(m, r, r->d[7]);

    nb = (uint8_t)~rd8(m, a5 + 0x6209u);    /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, nb);
    if ((nb & 0x80u) != 0u) {               /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                   /* 0x03A3DE lea.l $418a08.l,a1 */
        d7 = 0x2Fu;                         /* 0x03A3E4 move.w #$2f,d7 */
        for (;;) {
            a1 -= 0x180u;                   /* 0x03A3E8 lea.l -$180(a1),a1 */
            if (rd16(m, a1) == 0u)          /* 0x03A3EC tst.w (a1) ; beq.b $3a3fc */
                goto alloc;
            d7 = (uint16_t)(d7 - 1u);       /* 0x03A3F0 dbra d7,$3a3e8 */
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        a1 = 0x00414208u;                   /* 0x03A3C0 lea.l $414208.l,a1 */
        d7 = 0x2Fu;                         /* 0x03A3C6 move.w #$2f,d7 */
        for (;;) {
            if (rd16(m, a1) == 0u)          /* 0x03A3CA tst.w (a1) ; beq.b $3a3fc */
                goto alloc;
            a1 += 0x180u;                   /* 0x03A3CE lea.l $180(a1),a1 */
            d7 = (uint16_t)(d7 - 1u);       /* 0x03A3D2 dbra d7,$3a3ca */
            if (d7 == 0xFFFFu)
                break;
        }
    }

    /* 0x03A3D6/0x03A3F4 (no capture reaches it yet, not counted) */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;

alloc:
    /* 0x03A3FC move.w d3,(a1) */
    wr16(m, a1, (uint16_t)r->d[3]);
    /* 0x03A3FE move.l $ec4c(a16,d3.w*4),$4(a1)  (base 0x03904C) */
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu
                            + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u));
    /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 8u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    /* 0x03A40C move.l d4,$40(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);
    /* 0x03A410 clr.l $3c(a1) ; 0x03A414 clr.w $34(a1) ; 0x03A418 clr.w $3a(a1) */
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    /* 0x03A41C move.w #$7ff,$24(a1) ; 0x03A422 move.w #$7ff,$26(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    /* 0x03A428 move.l (a7)+,d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x03A42A tst.l a1 ; 0x03A42C rts */
    r->a[1] = a1;
    r->a[7] += 4u;
    return 0;
}

int Gl_0522B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;
    uint8_t b;

    switch (rd32(m, a3)) {                      /* 0x0522B6 jmp ([a3]) */
    case 0x0522BAu:
        wr32(m, a3, 0x0522C0u);                  /* 0x0522BA */
        break;
    case 0x0522C0u: break;
    case 0x0522F0u: goto active;
    case 0x052358u: goto fire;
    case 0x05243Cu: goto cooldown;
    case 0x052448u: goto retract;
    default: return -1;
    }
    /* 0x0522C0 addq.w #$1, $16(a3) */
    w = (uint16_t)(rd16(m, a3 + 0x16u) + 1u);
    wr16(m, a3 + 0x16u, w);
    /* 0x0522C4 cmpi.w #$8, $16(a3) ; bcs.w $5245e */
    if (w < 8u) {
        r->a[7] += 4u;                          /* 0x05245E rts */
        return 0;
    }

    /* 0x0522CE move.w #$8, $16(a3) ; 0x0522D4 move.l #$522f0, (a3) */
    wr16(m, a3 + 0x16u, 8u);
    wr32(m, a3, 0x000522F0u);
    /* 0x0522DA move.w -$5cf0(a5), d0 ; lsr.w #1, d0 ; neg.w d0 ; addi.w #$14, d0 */
    w = rd16(m, a5 - 0x5CF0u) >> 1;
    w = (uint16_t)((uint16_t)(0u - w) + 0x0014u);
    r->d[0] = set_word(r->d[0], w);
    /* 0x0522E6 move.w d0, $10(a3) ; 0x0522EA move.b #$3, $12(a3) */
    wr16(m, a3 + 0x10u, w);
    wr8(m, a3 + 0x12u, 3u);

active:
    /* 0x0522F0 tst.b $63(a4) ; bne.w $523c2 */
    if (rd8(m, a4 + 0x63u) == 0u) {
        /* 0x0522F8 subq.w #$1, $10(a3) ; bpl.w $523c2 */
        w = (uint16_t)(rd16(m, a3 + 0x10u) - 1u);
        wr16(m, a3 + 0x10u, w);
        if ((int16_t)w < 0) {
            /* 0x052300 tst.b $12(a3) ; bmi.w $52426 */
            b = rd8(m, a3 + 0x12u);
            if ((int8_t)b < 0) {
                wr32(m, a3, 0x05243Cu);          /* 0x052426 */
                w = (uint16_t)(0x10u - (rd16(m, a5 - 0x5CF0u) >> 1)); /* 0x05242C..0x052434 */
                r->d[0] = set_word(r->d[0], w);
                wr16(m, a3 + 0x10u, w);         /* 0x052438 */
                goto cooldown;
            }
            /* 0x052308 move.b $12(a3), d1 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
            /* 0x05230C tst.b $69(a4) ; bne.b $52316 */
            if (rd8(m, a4 + 0x69u) == 0u) {
                /* 0x052312 neg.b d1 ; 0x052314 addq.b #$3, d1 */
                b = (uint8_t)((uint8_t)(0u - b) + 3u);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
            }
            /* 0x052316 move.b d1, $13(a3) */
            wr8(m, a3 + 0x13u, (uint8_t)r->d[1]);
            /* 0x05231A btst.l d1, $15(a3) ; bne.b $52348 */
            if ((rd8(m, a3 + 0x15u) & (uint8_t)(1u << (r->d[1] & 7u))) == 0u) {
                /* 0x052320 move.l $8(a3), d0 ; add.l $8(a4), d0 */
                r->d[0] = rd32(m, a3 + 8u) + rd32(m, a4 + 8u);
                /* 0x052328 moveq #$0, d1 ; move.b $13(a3), d1 */
                r->d[1] = (uint32_t)rd8(m, a3 + 0x13u);
                /* 0x05232E move.l $130(a16, d1.w * 4), d1 (base 0x052460) */
                r->d[1] = rd32(m, 0x00052460u + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 4u);
                /* 0x052334 add.l $c(a4), d1 */
                r->d[1] += rd32(m, a4 + 0x0Cu);
                /* 0x052338 move.l $10(a4), d2 ; 0x05233C moveq #$2d, d3 ; 0x05233E move.l $68(a4), d4 */
                r->d[2] = rd32(m, a4 + 0x10u);
                r->d[3] = 0x2Du;
                r->d[4] = rd32(m, a4 + 0x68u);
                /* 0x052342 jsr $3a3b8.l */
                push_long(m, r, 0x00052348u);
                if (sub_03A3B8(m, r) < 0)
                    return -1;
            }
            /* 0x052348 subq.b #$1, $12(a3) ; 0x05234C move.l #$52358, (a3) ; 0x052352 move.w #$4, $10(a3) */
            wr8(m, a3 + 0x12u, (uint8_t)(rd8(m, a3 + 0x12u) - 1u));
            wr32(m, a3, 0x00052358u);
            wr16(m, a3 + 0x10u, 4u);

            goto fire;
        }
    }
    goto render;

fire:
    /* 0x052358 subq.w #$1, $10(a3) ; bmi.b $523ac */
    w = (uint16_t)(rd16(m, a3 + 0x10u) - 1u);
    wr16(m, a3 + 0x10u, w);
    if ((int16_t)w >= 0) {
        /* 0x05235E move.b $13(a3), d1 */
        b = rd8(m, a3 + 0x13u);
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
        /* 0x052362 btst.l d1, $15(a3) ; bne.b $523c2 */
        if ((rd8(m, a3 + 0x15u) & (uint8_t)(1u << (b & 7u))) == 0u) {
            /* 0x052368 move.l $8(a3), d0 ; add.l $8(a4), d0 */
            r->d[0] = rd32(m, a3 + 8u) + rd32(m, a4 + 8u);
            /* 0x052370 moveq #$0, d1 ; move.b $13(a3), d1 */
            r->d[1] = (uint32_t)rd8(m, a3 + 0x13u);
            /* 0x052376 move.l $e8(a16, d1.w * 4), d1 (base 0x052460) */
            r->d[1] = rd32(m, 0x00052460u + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 4u);
            /* 0x05237C add.l $c(a4), d1 */
            r->d[1] += rd32(m, a4 + 0x0Cu);
            /* 0x052380 move.l $10(a4), d2 ; subi.l #$200, d2 */
            r->d[2] = rd32(m, a4 + 0x10u) - 0x200u;
            /* 0x05238A move.w $46(a4), d3 ; 0x05238E moveq #$3, d5 ; 0x052390 movea.l a3, a2 */
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
            r->d[5] = 3u;
            r->a[2] = a3;
            /* 0x052392 tst.b $14(a3) ; bne.b $5239e */
            if (rd8(m, a3 + 0x14u) == 0u) {
                r->a[3] = a4 + 0x2B0u;  /* 0x052398 lea.l $2b0(a4), a3 */
            } else {
                r->a[3] = a4 + 0x2C0u;  /* 0x05239E lea.l $2c0(a4), a3 */
            }
            /* 0x0523A2 jsr $47e32.l */
            push_long(m, r, 0x000523A8u);
            if (Gl_047E32(m, r) < 0)
                return -1;
            /* 0x0523A8 movea.l a2, a3 */
            r->a[3] = r->a[2];
        }
    } else {
        wr32(m, a3, 0x0522F0u);                   /* 0x0523AC */
        w = (uint16_t)(0x1Eu - (rd16(m, a5 - 0x5CF0u) >> 2)); /* 0x0523B2..0x0523BA */
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a3 + 0x10u, w);                   /* 0x0523BE */
    }

render:
    /* 0x0523C2 moveq #$0, d7 ; move.b $12(a3), d7 ; bpl.b $523cc */
    b = rd8(m, r->a[3] + 0x12u);
    r->d[7] = (uint32_t)b;
    if ((int8_t)b < 0) {
        r->a[7] += 4u;                          /* 0x0523CA rts */
        return 0;
    }

    /* 0x0523CC move.w #$ffd4, $8(a3) ; tst.b $14(a3) ; beq.b $523de ; move.w #$2c, $8(a3) */
    wr16(m, r->a[3] + 8u, (rd8(m, r->a[3] + 0x14u) == 0u) ? 0xFFD4u : 0x002Cu);

    /* 0x0523DE tst.b $69(a4) ; bne.b $523f4 */
    if (rd8(m, a4 + 0x69u) == 0u) {
        for (;;) {
            uint16_t d1w = (uint16_t)((uint16_t)(0u - (uint16_t)r->d[7]) + 3u); /* 0x0523E4..0523E8 */
            r->d[1] = set_word(r->d[1], d1w);
            push_long(m, r, 0x000523EEu);       /* 0x0523EA jsr $52400(pc) */
            if (Gl_052400(m, r) < 0)
                return -1;
            w = (uint16_t)((r->d[7] & 0xFFFFu) - 1u); /* 0x0523EE dbra d7, $523e4 */
            r->d[7] = set_word(r->d[7], w);
            if (w == 0xFFFFu)
                break;
        }
    } else {
        for (;;) {
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[7]); /* 0x0523F4 move.w d7, d1 */
            push_long(m, r, 0x000523FAu);       /* 0x0523F6 jsr $52400(pc) */
            if (Gl_052400(m, r) < 0)
                return -1;
            w = (uint16_t)((r->d[7] & 0xFFFFu) - 1u); /* 0x0523FA dbra d7, $523f4 */
            r->d[7] = set_word(r->d[7], w);
            if (w == 0xFFFFu)
                break;
        }
    }

    r->a[7] += 4u;                              /* 0x0523F2 / 0x0523FE rts */
    return 0;

cooldown:
    w = (uint16_t)(rd16(m, a3 + 0x10u) - 1u);     /* 0x05243C */
    wr16(m, a3 + 0x10u, w);
    if ((int16_t)w >= 0) goto done;              /* 0x052440 */
    wr32(m, a3, 0x052448u);                       /* 0x052442 */
retract:
    w = (uint16_t)(rd16(m, a3 + 0x16u) - 1u);     /* 0x052448 */
    wr16(m, a3 + 0x16u, w);
    if ((int16_t)w < 1) {                        /* 0x05244C, 0x052452 */
        wr16(m, a3 + 0x16u, 0u);                  /* 0x052454 */
        wr32(m, a3, 0x0522BAu);                   /* 0x052458 */
    }
done:
    r->a[7] += 4u;                               /* 0x05245E */
    return 0;
}
