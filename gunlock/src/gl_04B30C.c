/* ROM 0x04B30C: per-frame step of the "hit" reaction of one player-shot target
 * object (A4): refresh its screen-relative position, queue its sprite (2A514 /
 * 2A454) and then either let Gl_03058A run its damage update or clear the
 * object. The entry is the return point of the jsr $30798 at 0x04B306, whose
 * body ends with `tst.w d1` (D1 = number of lasers on target), so the leading
 * `beq` tests D1.w == 0. */
#include "gl_auto.h"

/* ROM 0x0308A4: set the laser-slot flags named by the bits of D0 (8 slots,
 * stride 0x1C0) at A1, i.e. st.b 0xFF into every hit slot. */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d1 = 0u;                                  /* 0x0308A4 moveq #$0,d1 */
    uint16_t d2 = (uint16_t)r->d[2];
    uint8_t d0 = (uint8_t)r->d[0];

    do {
        if ((d0 & (1u << (d1 & 31u))) != 0u) {          /* 0x0308A6 btst.l d1,d0 ; beq */
            wr8(m, a1, 0xFFu);                          /* 0x0308AA st.b (a1) */
        }
        a1 += 0x1C0u;                                   /* 0x0308AC lea.l $1c0(a1),a1 */
        d1 = (uint16_t)(d1 + 1u);                        /* 0x0308B0 addq.w #$1,d1 */
    } while (d1 < d2);                                  /* 0x0308B4 cmp.w d2,d1 ; bcs */
    r->d[1] = d1;                                       /* moveq cleared the high word */
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x0308B6 rts */
}

/* ROM 0x030880: clear the laser-slot flags of this target (A4+0x3C, A4+0x3E)
 * and mark every slot they name as used, base A5+0x4648 / A5+0x5448. */
static void sGl_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint8_t d0;

    r->a[0] = a0;                                       /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = 8u;                                       /* 0x030884 moveq #$8,d2 */
    d0 = rd8(m, a0);                                    /* 0x030886 move.b (a0),d0 */
    if (d0 != 0u) {                                     /* 0x030888 beq.b $30892 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
        r->a[1] = r->a[5] + 0x464Au;                    /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x00030892u);                   /* 0x03088E jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    d0 = rd8(m, a0 + 2u);                               /* 0x030892 move.b $2(a0),d0 */
    if (d0 != 0u) {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
        r->a[1] = r->a[5] + 0x544Au;                    /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x000308A0u);                   /* 0x03089C jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    wr32(m, a0, 0u);                                    /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                      /* 0x0308A2 rts */
}

int Gl_04B30C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d0w, d1w, w;

    /* 0x04B30C beq.b $4b322: Z comes from the `tst.w d1` that ends the
     * jsr $30798 callee, i.e. from the caller's D1 word. */
    if ((uint16_t)r->d[1] == 0u) {
        goto at_04B322;
    }

    /* 0x04B30E sub.w d1,$36(a4) ; 0x04B312 bmi.w $4b3ec
     * 0x04B316 tst.w $3a(a4) ; 0x04B31A bpl.b $4b322
     * 0x04B31C move.w #$1,$3a(a4)
     * (no capture reaches it yet, not counted) */
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
    wr16(m, a4 + 0x36u, w);
    if ((w & 0x8000u) != 0u) {
        goto at_04B3EC;
    }
    if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {
        wr16(m, a4 + 0x3Au, 1u);
    }

at_04B322:
    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, r->a[5] - 0x2964u); /* 0x04B322..0x04B326 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                       /* 0x04B32A move.l d0,$c(a4) */
    if (rd8(m, a4 + 0x42u) == 0u) {                     /* 0x04B32E tst.b $42(a4) ; bne */
        d3w = 0x0028u;                                  /* 0x04B334 move.w #$28,d3 */
        if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {        /* 0x04B338 tst.w ; bmi.b $4b346 */
            w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);   /* 0x04B33E subq.w #$1,$3a(a4) */
            wr16(m, a4 + 0x3Au, w);
            if ((w & 0x8000u) == 0u) {                  /* 0x04B342 bmi.b $4b346 */
                d3w = 2u;                               /* 0x04B344 moveq #$2,d3 */
            }
        }
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        d0w = rd16(m, a4 + 0x48u);                      /* 0x04B346 movem.w $48(a4),d0-d1 */
        d1w = rd16(m, a4 + 0x4Au);
        r->d[0] = (uint32_t)(int32_t)(int16_t)d0w;
        r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;
        r->d[5] = 0u;                                   /* 0x04B34C moveq #$0,d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x68u); /* 0x04B34E */
        r->d[5] = (r->d[5] & 0xFFFFFF00u)
                | (uint32_t)(uint8_t)((uint8_t)r->d[5] >> 4);             /* 0x04B352 lsr.b #$4,d5 */
        r->a[0] = 0x000C11A4u;                          /* 0x04B354 lea.l $c11a4.l,a0 */
        push_long(m, r, 0x0004B360u);                   /* 0x04B35A jsr $2a514.l */
        if (Gl_02A514(m, r) < 0) {
            return -1;
        }
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);         /* 0x04B360 movem.w d0-d1,$24(a4) */
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
        goto at_04B3C6;                                 /* 0x04B366 bra.b $4b3c6 */
    }

    /* 0x04B368: the target is in its "damaged" pose (A4+0x42 != 0).
     * (no capture reaches it yet, not counted) */
    d3w = 0x0034u;                                      /* 0x04B368 move.w #$34,d3 */
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {            /* 0x04B36C tst.w ; bmi.b $4b37a */
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);       /* 0x04B372 subq.w #$1,$3a(a4) */
        wr16(m, a4 + 0x3Au, w);
        if ((w & 0x8000u) == 0u) {                      /* 0x04B376 bmi.b $4b37a */
            d3w = 2u;                                   /* 0x04B378 moveq #$2,d3 */
        }
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    d0w = rd16(m, a4 + 0x48u);                          /* 0x04B37A movem.w $48(a4),d0-d1 */
    d1w = rd16(m, a4 + 0x4Au);
    r->d[0] = (uint32_t)(int32_t)(int16_t)d0w;
    r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;
    r->d[5] = 0u;                                       /* 0x04B380 moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x68u); /* 0x04B382 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[5] >> 4);       /* 0x04B386 lsr.w #$4,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[5])); /* 0x04B388 add.b d5,d5 */
    r->a[0] = 0x000C2D34u;                              /* 0x04B38A lea.l $c2d34.l,a0 */
    push_long(m, r, 0x0004B396u);                       /* 0x04B390 jsr $2a514.l */
    if (Gl_02A514(m, r) < 0) {
        return -1;
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);             /* 0x04B396 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x04B39C movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0028u;        /* 0x04B3A2 moveq #$28,d3 */
    r->a[0] = 0x000C1198u;                              /* 0x04B3A4 lea.l $c1198.l,a0 */
    push_long(m, r, 0x0004B3B0u);                       /* 0x04B3AA jsr $2a454.l */
    if (Gl_02A454(m, r) < 0) {
        return -1;
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0026u;        /* 0x04B3B0 move.w #$26,d3 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x04B3B4 movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->a[0] = 0x000C480Cu;                              /* 0x04B3BA lea.l $c480c.l,a0 */
    push_long(m, r, 0x0004B3C6u);                       /* 0x04B3C0 jsr $2a454.l */
    if (Gl_02A454(m, r) < 0) {
        return -1;
    }

at_04B3C6:
    if ((int16_t)(uint16_t)(rd16(m, a4 + 0x26u) - 0xFF40u) < 0) {
        /* 0x04B3C6 cmpi.w #$ff40,$26(a4) ; 0x04B3CC bge.b $4b3d8
         * 0x04B3CE jsr $30880 ; 0x04B3D4 clr.w (a4) ; 0x04B3D6 rts
         * (no capture reaches it yet, not counted) */
        sGl_030880(m, r);
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }
    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {             /* 0x04B3D8 tst.w $36(a4) ; bmi.b $4b3ea
                                                         * (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                  /* 0x04B3EA rts */
        return 0;
    }
    r->d[4] = 0u;                                       /* 0x04B3DE moveq #$0,d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;        /* 0x04B3E0 move.w #$4,d2 */
    return Gl_03058A(m, r);                             /* 0x04B3E4 jmp $3058a.l */

at_04B3EC:
    /* 0x04B3EC tst.b $42(a4) ; bne.b $4b414
     * both arms start with `jsr $308b8`, which is not translated
     * (no capture reaches it yet, not counted) */
    if (rd8(m, a4 + 0x42u) == 0u) {
        r->d[0] = 0x00000300u;                          /* 0x04B3F2 move.l #$300,d0 */
    } else {
        r->d[0] = 0x00000200u;                          /* 0x04B414 move.l #$200,d0 */
    }
    return -1;
}
