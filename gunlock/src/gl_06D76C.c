/* ROM 0x06D76C: fifth entry of the 0x06D734 dispatch table - the part that
 * enters from the top of the screen: A4+0x10 is converted (minus the camera
 * base at 0x4056A0, >>8) into an index of the 0x2EE74 shade table, that byte
 * becomes D4, and the routine then runs the shared body at 0x06D78C (see the
 * copy of it below). */
/* ROM 0x06D786: per-frame body of the mid-boss parts: store the vertex pair
 * passed in D0/D1 into A4+0x48, clamp the flip byte (D4) into A4+0x44, let
 * 0x030798 count the collision layers, consume the hit points at A4+0x82 /
 * the display timer at A4+0x36 and finally queue the sprite records: the aimed
 * pair at A4+0x48 plus up to four shifted copies of the position block at
 * A4+0x94 through either the object's own queue routine (pointer at A4+0x74,
 * for the small parts) or 0x02A04E, then the shadow/behind copies and the
 * off-screen check at the end.
 *
 * 0x06D76C is the fifth entry of the 0x06D734 dispatch table (the "enter from
 * the top of the screen" variant): it converts A4+0x10 into a table index for
 * the 0x2EE74 shade table into D4 and then joins this body at 0x06D78C. */
#include "gl_auto.h"

/* ROM 0x0308A4: stamp a sprite-layer flag byte every 0x1C0 bytes of A1 for
 * each set bit (0..D2-1) of D0. */
static void s0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d1 = 0;
    uint16_t d2 = (uint16_t)r->d[2];

    do {
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)  /* 0x0308A6 btst.l d1,d0 */
            wr8(m, a1, 0xFFu);                     /* 0x0308AA st.b (a1) */
        a1 += 0x01C0u;                             /* 0x0308AC lea.l $1c0(a1),a1 */
        d1 = (uint16_t)(d1 + 1u);                  /* 0x0308B0 addq.w #$1,d1 */
    } while (d1 < d2);                             /* 0x0308B2 cmp.w d2,d1 ; bcs */
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                 /* 0x0308B6 rts */
}

/* ROM 0x030880: release the object's two collision-layer masks (A4+0x3C and
 * A4+0x3E) in the layer tables at A5+0x464A and A5+0x544A, then clear both. */
static void s030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = a4 + 0x003Cu;
    uint8_t  d0;

    r->a[0] = a0;                                  /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0008u;   /* 0x030884 moveq #$8,d2 */
    d0 = rd8(m, a0);                               /* 0x030886 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {                                /* 0x030888 beq.b $30892 */
        r->a[1] = 0x40C64Au;                       /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x030892u);                /* 0x03088E bsr 0x308A4 */
        s0308A4(m, r);
    }
    d0 = rd8(m, a0 + 2u);                          /* 0x030892 move.b $2(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {                                /* 0x030896 beq.b $308A0 */
        r->a[1] = 0x40D44Au;                       /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x0308A0u);                /* 0x03089C bsr 0x308A4 */
        s0308A4(m, r);
    }
    wr32(m, a0, 0u);                               /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                 /* 0x0308A2 rts */
}

/* 0x06D93A / 0x06D99A jsr ([$74,a4]): the object's own vertex queue routine.
 * The captured objects point at 0x02AA14 or 0x02A04E (both translated). */
static int s_queue74(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t target = rd32(m, r->a[4] + 0x0074u);

    push_long(m, r, ret);
    if (target == 0x0002AA14u)
        return Gl_02AA14(m, r);
    if (target == 0x0002A04Eu)
        return Gl_02A04E(m, r);
    return -1;                                     /* target not translated */
}

static int body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2;
    uint16_t w;
    int32_t  d4;

    /* 0x06D78C andi.w #$ff,d4 ; 0x06D790 subi.w #$40,d4 ; 0x06D794 bpl */
    d4 = (int16_t)(uint16_t)((r->d[4] & 0x00FFu) - 0x0040u);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)d4;
    if (d4 < 0)
        r->d[4] = r->d[4] & 0xFFFF0000u;           /* 0x06D796 clr.w d4 */
    wr8(m, a4 + 0x0044u, (uint8_t)r->d[4]);        /* 0x06D798 move.b d4,$44(a4) */

    push_long(m, r, 0x06D7A2u);                    /* 0x06D79C jsr 0x30798 */
    if (Gl_030798(m, r) < 0)
        return -1;
    if ((r->d[1] & 0xFFFFu) == 0u)                 /* 0x06D7A2 beq.w $6d8de */
        goto L06D8DE;

    w = (uint16_t)(r->d[1] & 0x3FFFu);             /* 0x06D7A6 move.w d1,d0 ; andi.w #$3fff */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;

    if ((int16_t)rd16(m, a4 + 0x0082u) >= 0) {     /* 0x06D7AC tst.w $82(a4) ; bmi */
        wr16(m, a4 + 0x0082u, (uint16_t)(rd16(m, a4 + 0x0082u) - w)); /* 0x06D7B2 sub.w */
        if ((int16_t)rd16(m, a4 + 0x0082u) < 0)    /* 0x06D7B6 bmi.b $6d7e4 */
            goto L06D7E4;
        if ((int16_t)rd16(m, a4 + 0x008Eu) >= 0)   /* 0x06D7B8 tst.w $8e(a4) ; bpl.w */
            goto L06D8DE;
        wr16(m, a4 + 0x008Eu, 0x0001u);            /* 0x06D7C0 move.w #$1,$8e(a4) */
        goto L06D8DE;                              /* 0x06D7C6 bra.w */
    }

    wr16(m, a4 + 0x0036u, (uint16_t)(rd16(m, a4 + 0x0036u) - w)); /* 0x06D7CA sub.w d0,$36(a4) */
    if ((int16_t)rd16(m, a4 + 0x0036u) < 0)        /* 0x06D7CE bmi.w $6dcc2 */
        goto L06DCC2;
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0)       /* 0x06D7D2 tst.w $3a(a4) ; bpl.w */
        goto L06D8DE;
    wr16(m, a4 + 0x003Au, 0x0001u);                /* 0x06D7DA move.w #$1,$3a(a4) */
    goto L06D8DE;                                  /* 0x06D7E0 bra.w */

L06D7E4:
    r->d[0] = 0x00000200u;                         /* 0x06D7E4 move.l #$200,d0 */
    /* 0x06D7EA jsr 0x308B8 (release the layer scripts, then 0x03A3B8 spawns
     * the explosion part): neither 0x0308B8 nor 0x03A3B8 is translated. */
    return -1;

L06D8DE:
    r->d[0] = rd32(m, a4 + 0x0014u) - rd32(m, 0x40569Cu); /* 0x06D8DE..0x06D8E6 */
    wr32(m, a4 + 0x000Cu, r->d[0]);                /* 0x06D8E6 move.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x0008u);               /* 0x06D8EA movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] = rd32(m, a4 + 0x0010u) - rd32(m, 0x4056A0u); /* 0x06D8F0 sub.l */
    wr32(m, a4 + 0x0094u, r->d[0]);                /* 0x06D8F4 movem.l d0-d2,$94(a4) */
    wr32(m, a4 + 0x0098u, r->d[1]);
    wr32(m, a4 + 0x009Cu, r->d[2]);

    if ((int16_t)rd16(m, a4 + 0x0082u) >= 0) {     /* 0x06D8FA tst.w $82(a4) ; bmi.b */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x06D900 */
        if ((int16_t)rd16(m, a4 + 0x008Eu) >= 0) { /* 0x06D904 tst.w $8e(a4) ; bmi.b */
            wr16(m, a4 + 0x008Eu, (uint16_t)(rd16(m, a4 + 0x008Eu) - 1u)); /* 0x06D90A subq */
            if ((int16_t)rd16(m, a4 + 0x008Eu) >= 0) { /* 0x06D90E bmi.b $6d916 */
                r->d[3] = (r->d[3] & 0xFFFF0000u) |
                          (uint16_t)(rd16(m, a4 + 0x0046u) & 0x00C0u); /* 0x06D910 andi.w */
                r->d[3] = (r->d[3] & 0xFFFF0000u) |
                          (uint16_t)((r->d[3] & 0xFFFFu) + 2u);        /* 0x06D914 addq.w */
            }
        }
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);  /* 0x06D916 */
        r->d[5] = 0u;                                              /* 0x06D91A moveq #0,d5 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x0088u);  /* 0x06D91C */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) |
                  (uint8_t)((r->d[5] & 0xFFu) + 8u);               /* 0x06D920 addi.b #8 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) |
                  (uint16_t)((r->d[5] & 0xFFFFu) >> 4);            /* 0x06D924 lsr.w #4 */
        r->a[0] = 0x000C3B22u;                                     /* 0x06D926 */
        if (rd16(m, a4 + 0x0068u) >= 0x0004u) {                    /* 0x06D92C cmpi.w #4 ; bcc */
            r->d[0] = rd32(m, a4 + 0x0094u);                       /* 0x06D942 */
            r->d[1] = rd32(m, a4 + 0x0098u);
            r->d[2] = rd32(m, a4 + 0x009Cu) - 0x00000100u;         /* 0x06D948 subi.l */
            push_long(m, r, 0x06D954u);                            /* 0x06D94E jsr 0x2A04E */
            if (Gl_02A04E(m, r) < 0)
                return -1;
        } else {
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0048u); /* 0x06D934 */
            r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au);
            if (s_queue74(m, r, 0x06D940u) < 0)                    /* 0x06D93A jsr ([$74,a4]) */
                return -1;
        }
    }

    /* 0x06D954: the shadow copy */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u);
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) {     /* 0x06D958 tst.w $3a(a4) ; bmi.b */
        wr16(m, a4 + 0x003Au, (uint16_t)(rd16(m, a4 + 0x003Au) - 1u)); /* 0x06D95E subq */
        if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) { /* 0x06D962 bmi.b $6d96a */
            r->d[3] = (r->d[3] & 0xFFFF0000u) |
                      (uint16_t)(rd16(m, a4 + 0x0046u) & 0x00C0u); /* 0x06D964 andi.w */
            r->d[3] = (r->d[3] & 0xFFFF0000u) |
                      (uint16_t)((r->d[3] & 0xFFFFu) + 2u);        /* 0x06D968 addq.w */
        }
    }
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);  /* 0x06D96A */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x006Au); /* 0x06D96E */
    if ((r->d[5] & 0xFFFFu) != 0u) {
        r->a[0] = 0x000C3B82u;                                  /* 0x06D974 lea.l $c3b82,a0 */
    } else {
        r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u); /* 0x06D97C */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) |
                  (uint8_t)((r->d[5] & 0xFFu) + 8u);             /* 0x06D980 addi.b #8 */
        r->d[5] = (r->d[5] & 0xFFFFFF00u) |
                  (uint8_t)((r->d[5] & 0xFFu) >> 4);             /* 0x06D984 lsr.b #4 */
        r->a[0] = 0x000C3AC2u;                                  /* 0x06D986 */
    }
    if (rd16(m, a4 + 0x0068u) >= 0x0004u) {                     /* 0x06D98C cmpi.w #4 ; bcc */
        r->d[0] = rd32(m, a4 + 0x0094u);                        /* 0x06D9A8 */
        r->d[1] = rd32(m, a4 + 0x0098u);
        r->d[2] = rd32(m, a4 + 0x009Cu);
        push_long(m, r, 0x06D9B4u);                             /* 0x06D9AE jsr 0x2A04E */
        if (Gl_02A04E(m, r) < 0)
            return -1;
    } else {
        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x0048u); /* 0x06D994 */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x004Au);
        if (s_queue74(m, r, 0x06D9A0u) < 0)                     /* 0x06D99A jsr ([$74,a4]) */
            return -1;
    }
    wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);       /* 0x06D9A0 / 0x06D9B4 movem.w d0-d1,$24 */
    wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);

    if (rd8(m, a4 + 0x0078u) == 0u)                 /* 0x06D9BA tst.b $78(a4) ; beq.w */
        goto L06DC7E;

    /* 0x06D9C2: four extra offset copies of the position block */
    r->d[7] = 0x00000003u;                          /* 0x06D9C2 moveq #$3,d7 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              (uint16_t)(rd16(m, a4 + 0x0046u) & 0x00C0u);  /* 0x06D9C4..0x06D9C8 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) |
              (uint16_t)((r->d[3] & 0xFFFFu) + 0x0012u);     /* 0x06D9CC addi.w #$12 */
    r->d[4] = 0u;                                            /* 0x06D9D0 moveq #0,d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u); /* 0x06D9D2 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              (uint16_t)((r->d[4] & 0xFFFFu) + 0x0070u);     /* 0x06D9D6 addi.w #$70 */
    if ((r->d[4] & 0xFFFFu) > 0x00C0u)                        /* 0x06D9DA cmpi.w #$c0 ; bls */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x00C0u;          /* 0x06D9E0 move.w #$c0,d4 */
    wr8(m, a4 + 0x0079u, (uint8_t)(rd8(m, a4 + 0x0079u) + 1u)); /* 0x06D9E4 addq.b */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x0079u); /* 0x06D9E8 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) & 1u); /* 0x06D9EC */
    if ((r->d[5] & 0xFFFFu) == 0u)                            /* 0x06D9F0 beq.w */
        goto L06DC7E;
    r->d[5] = 0x0000000Au;                          /* 0x06D9F4 moveq #$a,d5 */
    r->a[0] = 0x000C5D8Eu;                          /* 0x06D9F6 lea.l $c5d8e,a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x006Au); /* 0x06D9FC */
    if ((r->d[0] & 0xFFFFu) != 0u) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint16_t)((r->d[0] & 0xFFFFu) - 1u);        /* 0x06DA16 subq.w #1,d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint16_t)((r->d[0] & 0xFFFFu) << 5);        /* 0x06DA18 lsl.w #$5,d0 */
        a2 = 0x06DC3Eu + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x06DA1A */
    } else {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x0038u); /* 0x06DA02 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) |
                  (uint8_t)((r->d[0] & 0xFFu) + 8u);           /* 0x06DA06 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint16_t)((r->d[0] & 0xFFFFu) & 0x00F0u);   /* 0x06DA0A andi.w #$f0 */
        a2 = 0x06DA3Eu + (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 2); /* 0x06DA0E */
    }

    do {                                            /* 0x06DA20..0x06DA36 */
        r->d[0] = rd32(m, a4 + 0x0094u);            /* 0x06DA20 movem.l $94(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0x0098u);
        r->d[2] = rd32(m, a4 + 0x009Cu);
        r->d[0] += rd32(m, a2);                     /* 0x06DA26 add.l (a2)+,d0 */
        a2 += 4u;
        r->d[1] += rd32(m, a2);                     /* 0x06DA28 add.l (a2)+,d1 */
        a2 += 4u;
        r->d[2] += 0x00000100u;                     /* 0x06DA2A addi.l #$100,d2 */
        push_long(m, r, 0x06DA36u);                 /* 0x06DA30 jsr 0x2A04E */
        if (Gl_02A04E(m, r) < 0)
            return -1;
        r->d[7] = (r->d[7] & 0xFFFF0000u) |
                  (uint16_t)((r->d[7] & 0xFFFFu) - 1u); /* 0x06DA36 dbra d7 */
    } while ((r->d[7] & 0xFFFFu) != 0xFFFFu);
    r->a[2] = a2;

L06DC7E:
    /* 0x06DC7E: the sprite was drawn off the bottom - remember that */
    w = (uint16_t)(rd16(m, a4 + 0x0026u) + 0x00D0u);
    if (w > 0x01A0u) {                              /* 0x06DC8A bhi.b $6dc92 */
        if (rd8(m, a4 + 0x007Au) == 0u)             /* 0x06DC92 tst.b $7a(a4) ; beq */
            goto L06DCA2;
        wr8(m, a4 + 0x007Au, 0u);                   /* 0x06DC98 sf.b $7a(a4) */
        push_long(m, r, 0x06DCA2u);                 /* 0x06DC9C jsr 0x30880 */
        s030880(m, r);
    } else {
        wr8(m, a4 + 0x007Au, 0xFFu);                /* 0x06DC8C st.b $7a(a4) */
    }

L06DCA2:
    /* 0x06DCA2: draw the sprite with the camera offset removed */
    push_long(m, r, rd32(m, a4 + 0x0010u));         /* 0x06DCA2 move.l $10(a4),-(a7) */
    r->d[0] = rd32(m, 0x4056A0u);                   /* 0x06DCA6 move.l -$2960(a5),d0 */
    wr32(m, a4 + 0x0010u, rd32(m, a4 + 0x0010u) - r->d[0]); /* 0x06DCAA sub.l d0,$10(a4) */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;    /* 0x06DCAE move.w #$4,d2 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u); /* 0x06DCB2 */
    push_long(m, r, 0x06DCBCu);                     /* 0x06DCB6 jsr 0x3058A */
    if (Gl_03058A(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x0010u, rd32(m, r->a[7]));        /* 0x06DCBC move.l (a7)+,$10(a4) */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x06DCC0 rts */
    return 0;

L06DCC2:
    /* 0x06DCC2: the hit points ran out - 0x0308B8 (layer release) and
     * 0x03A606 (explosion part) are not translated. */
    return -1;
}

int Gl_06D76C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1;
    uint16_t d4w;

    r->d[4] = rd32(m, a4 + 0x0010u);                /* 0x06D76C move.l $10(a4),d4 */
    r->d[4] -= rd32(m, 0x4056A0u);                  /* 0x06D770 sub.l -$2960(a5),d4 */
    r->d[4] = (uint32_t)((int32_t)r->d[4] >> 8);    /* 0x06D774 asr.l #$8,d4 */
    d4w = (uint16_t)((r->d[4] & 0xFFFFu) + 0x0100u); /* 0x06D776 addi.w #$100,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    a1 = 0x0002EE74u;                               /* 0x06D77A lea.l $2ee74,a1 */
    r->a[1] = a1;
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a1 + (uint32_t)(int32_t)(int16_t)d4w); /* 0x06D780 */
    return body(m, r);                              /* 0x06D784 bra.b $6d78c */
}
