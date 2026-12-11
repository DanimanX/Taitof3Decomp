/* ROM 0x07C9A4: (re)initialise a 0x414xxx object: project its +0x8/+0x14
 * position through the 0x2A0AA fixed-point scaler into +0x48, clear the motion
 * accumulators, seed the +0x38..+0x6c animation fields from +0x41, then run the
 * shared draw tail 0x7CB90 that queues the two sprite records (0x2A214/0x2A1D4
 * for +0x42 != 1) and finally tail-calls 0x3058A (or releases the layers). */
#include "gl_auto.h"

/* divs.w with the 68k's overflow behaviour: Dn is left untouched when the
 * quotient does not fit, and the V flag is raised. */
static int s05_divs_w(uint32_t *dn, int16_t div)
{
    int32_t num = (int32_t)*dn;
    int32_t q, rem;

    if (div == 0)
        return 1;
    q = num / (int32_t)div;
    if (q < -32768 || q > 32767)
        return 1;
    rem = num % (int32_t)div;
    *dn = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
    return 0;
}

/* ROM 0x030880 (copy of the helper in gl_05BD78.c): release the object's
 * collision layers in A5+0x464A and A5+0x544A. */
static void s05_release_layers(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[4] + 0x3Cu;

    r->a[0] = a0;                                      /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = 8u;                                      /* 0x030884 moveq #$8,d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);    /* 0x030886 move.b (a0),d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                     /* 0x030888 beq.b $30892 */
        r->a[1] = r->a[5] + 0x464Au;                   /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x030892u);                    /* 0x03088E jsr $308a4(pc) */
        {
            uint8_t d1 = 0;
            uint32_t a1 = r->a[1];
            do {
                if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u) /* 0x0308A6 btst.l d1,d0 */
                    wr8(m, a1, 0xFFu);                     /* 0x0308AA st.b (a1) */
                a1 += 0x1C0u;                              /* 0x0308AC lea.l $1c0(a1),a1 */
                r->a[1] = a1;
                d1 = (uint8_t)(d1 + 1u);                   /* 0x0308B0 addq.w #$1,d1 */
                r->d[1] = set_word(r->d[1], d1);
            } while ((uint16_t)d1 < ((uint16_t)r->d[2] & 0xFFu)); /* 0x0308B4 bcs */
            r->a[7] += 4u;                                 /* 0x0308B6 rts */
        }
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 2u); /* 0x030892 */
    if ((r->d[0] & 0xFFu) != 0u) {                     /* 0x030896 beq.b $308a0 */
        r->a[1] = r->a[5] + 0x544Au;                   /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x0308A0u);                    /* 0x03089C jsr $308a4(pc) */
        {
            uint8_t d1 = 0;
            uint32_t a1 = r->a[1];
            do {
                if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u) /* 0x0308A6 btst.l d1,d0 */
                    wr8(m, a1, 0xFFu);                     /* 0x0308AA st.b (a1) */
                a1 += 0x1C0u;                              /* 0x0308AC lea.l $1c0(a1),a1 */
                r->a[1] = a1;
                d1 = (uint8_t)(d1 + 1u);                   /* 0x0308B0 */
                r->d[1] = set_word(r->d[1], d1);
            } while ((uint16_t)d1 < ((uint16_t)r->d[2] & 0xFFu)); /* 0x0308B4 */
            r->a[7] += 4u;                                 /* 0x0308B6 rts */
        }
    }
    wr32(m, a0, 0u);                                   /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                     /* 0x0308A2 rts */
}

int Gl_07C9A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t w;
    int16_t dw;

    wr16(m, a4 + 0x46u, 0x0022u);                            /* 0x07C9A4 */
    wr16(m, a4 + 0x36u, 0x00DFu);                            /* 0x07C9AA */

    d0 = rd8(m, a4 + 0x42u);                                 /* 0x07C9B0 move.b */
    if (d0 == 0u) {                                          /* 0x07C9B4 beq $7c9d2 */
        d0 = rd32(m, a4 + 0x08u);                            /* 0x07C9D2 */
        d1 = rd32(m, a4 + 0x14u);
        dw = (int16_t)rd16(m, a5 - 0x40FCu);                  /* 0x02A0D4 */
        s05_divs_w(&d0, dw);
        d1 -= rd32(m, a5 - 0x4100u);
        s05_divs_w(&d1, dw);
        wr16(m, a4 + 0x48u, (uint16_t)d0);                   /* 0x07C9E0 movem.w */
        wr16(m, a4 + 0x4Au, (uint16_t)d1);
    } else if (d0 != 1u) {                                   /* 0x07C9B6 cmpi.b #1 */
        d0 = rd32(m, a4 + 0x08u);                            /* 0x07C9BC */
        d1 = rd32(m, a4 + 0x14u);
        dw = (int16_t)rd16(m, a5 - 0x46FCu);                  /* 0x02A0AA */
        s05_divs_w(&d0, dw);
        d1 -= rd32(m, a5 - 0x4700u);
        s05_divs_w(&d1, dw);
        wr16(m, a4 + 0x48u, (uint16_t)d0);                   /* 0x07C9CA */
        wr16(m, a4 + 0x4Au, (uint16_t)d1);
    }

  /* 0x07C9E6 */
    wr32(m, a4 + 0x18u, 0u);
    wr32(m, a4 + 0x1Cu, 0u);
    wr32(m, a4 + 0x20u, 0u);
    w = (uint16_t)((uint16_t)rd8(m, a4 + 0x41u) << 8);       /* 0x07C9F2..0x07C9F6 */
    wr16(m, a4 + 0x38u, w);                                  /* 0x07C9F8 */
    wr16(m, a4 + 0x66u, w);
    wr16(m, a4 + 0x68u, w);
    wr16(m, a4 + 0x6Au, w);
    wr16(m, a4 + 0x6Cu, w);
    wr8(m, a4 + 0x62u, rd8(m, a5 - 0x7F0Au));                /* 0x07CA0C */
    wr32(m, a4 + 0x04u, 0x0007CA1Eu);                        /* 0x07CA12 */
    /* 0x07CA1A bra.w $7cb90: skip the active state 0x7CA1E..0x7CB20
     * (no capture starts there; $4 points at it for the next frame). */

    /* 0x07CB90 move.l $14(a4),d0 ; sub.l A5-0x2964 ; move.l d0,$c(a4) */
    d0 = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);
    wr32(m, a4 + 0x0Cu, d0);

    if (rd8(m, a4 + 0x42u) == 1u) {                          /* 0x07CB9C cmpi.b #1 */
        /* 0x07CC0E path: two 0x2A04E/0x29FF2 records. No capture reaches it. */
        r->d[3] = 0x22u;                                     /* 0x07CC0E moveq */
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {             /* 0x07CC10 tst.w ; bmi */
            w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);        /* 0x07CC16 subq.w */
            wr16(m, a4 + 0x3Au, w);
            if ((w & 0x8000u) == 0u)                         /* 0x07CC1A bmi */
                r->d[3] = (uint16_t)((r->d[3] & 0x00C0u) + 2u); /* 0x07CC1C..0x07CC20 */
        }
        r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07CC24 movem.l */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u) + 0x100u;              /* 0x07CC2A addi.l */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x07CC30 */
        r->d[5] = (uint32_t)(uint8_t)(rd8(m, a4 + 0x6Au) >> 4); /* 0x07CC36..0x07CC3A */
        r->a[0] = 0x000C3B22u;                               /* 0x07CC3C */
        push_long(m, r, 0x0007CC48u);                        /* 0x07CC42 jsr $2a04e */
        if (Gl_02A04E(m, r) < 0)
            return -1;
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);              /* 0x07CC48 movem.w */
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
        r->d[3] = 0x22u;                                     /* 0x07CC4E moveq */
        r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x07CC50 movem.l */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u) + 0x200u;              /* 0x07CC56 addi.l */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x07CC5C */
        r->d[5] = 0u;                                        /* 0x07CC60 moveq #0 */
        r->a[0] = 0x000C348Au;                               /* 0x07CC62 */
        push_long(m, r, 0x0007CC6Eu);                        /* 0x07CC68 jsr $29ff2 */
        if (Gl_029FF2(m, r) < 0)
            return -1;
        goto L_7CC6E;
    }

    r->d[3] = 0x22u;                                         /* 0x07CBA4 moveq #$22,d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {                 /* 0x07CBA6 tst.w ; bmi */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);            /* 0x07CBAC subq.w */
        wr16(m, a4 + 0x3Au, w);
        if ((w & 0x8000u) == 0u)                             /* 0x07CBB0 bmi */
            r->d[3] = (uint16_t)((r->d[3] & 0x00C0u) + 2u);  /* 0x07CBB2..0x07CBB6 */
    }

    /* 0x07CBBA movem.w $48(a4),d0-d1 ; moveq #0,d5 ; move.b $6a(a4),d5 ;
       lsr.b #$4,d5 ; lea $c3b22,a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[5] = (uint32_t)(uint8_t)(rd8(m, a4 + 0x6Au) >> 4);
    r->a[0] = 0x000C3B22u;

    if (rd8(m, a4 + 0x42u) != 0u) {                          /* 0x07CBCE tst.b ; bne */
        push_long(m, r, 0x0007CBE2u);                        /* 0x07CBDC jsr $2a214 */
        if (Gl_02A214(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x0007CBDAu);                        /* 0x07CBD4 jsr $2a514 */
        if (Gl_02A514(m, r) < 0)
            return -1;
        goto L_7CBE2;
    }

  L_7CBE2:
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                  /* 0x07CBE2 movem.w */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    r->d[3] = 0x22u;                                         /* 0x07CBE8 moveq */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[5] = 0u;                                            /* 0x07CBF0 moveq #0 */
    r->a[0] = 0x000C348Au;                                   /* 0x07CBF2 */

    if (rd8(m, a4 + 0x42u) != 0u) {                          /* 0x07CBF8 tst.b ; bne */
        push_long(m, r, 0x0007CC0Cu);                        /* 0x07CC06 jsr $2a1d4 */
        if (Gl_02A1D4(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x0007CC04u);                        /* 0x07CBFE jsr $2a4d4 */
        if (Gl_02A4D4(m, r) < 0)
            return -1;
        goto L_7CC6E;
    }

  L_7CC6E:
    if ((int16_t)rd16(m, a4 + 0x26u) >= (int16_t)0xFF40u)    /* 0x07CC6E cmpi.w ; bge */
        goto L_7CC80;
    push_long(m, r, 0x0007CC7Cu);                            /* 0x07CC76 jsr $30880 */
    s05_release_layers(m, r);
    wr16(m, a4, 0u);                                         /* 0x07CC7C clr.w (a4) */
    r->a[7] += 4u;                                           /* 0x07CC7E rts */
    return 0;

  L_7CC80:
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {                  /* 0x07CC80 tst.w ; bmi */
        r->a[7] += 4u;                                       /* 0x07CC92 rts */
        return 0;
    }
    r->d[4] = 0u;                                            /* 0x07CC86 moveq #0,d4 */
    r->d[2] = set_word(r->d[2], 3u);                         /* 0x07CC88 move.w #$3,d2 */
    return Gl_03058A(m, r);                                  /* 0x07CC8C jmp $3058a */

    /* 0x07CB80 bmi.w $7CC94 (debris spawn path: needs 0x308B8/0x3A606,
     * not reached by this capture). */
}
