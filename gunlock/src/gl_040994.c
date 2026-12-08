/* ROM 0x040994: one enemy frame - pick the sprite table by A4+0xD2, project the
   sprite, build the collision box at A4+0x24/+0x26 and either keep or destroy. */
#include "gl_auto.h"

/* ROM 0x0308A4: for each set bit of D0 (D1 = 0..D2-1) mark sprite slot A1 as used,
   stepping 0x1C0 per slot. */
static int sGl_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];

    r->d[1] = (r->d[1] & 0xFFFF0000u);                          /* 0x0308A4 moveq #$0,d1 */
    for (;;) {
        if ((r->d[0] >> ((uint16_t)r->d[1] & 31u)) & 1u) {       /* 0x0308A6 btst.l d1,d0 */
            wr8(m, a1, 0xFFu);                                  /* 0x0308AA st.b (a1) */
        }
        a1 += 0x1C0u;                                           /* 0x0308AC lea.l $1c0(a1),a1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 1u);
        if ((uint16_t)r->d[1] >= (uint16_t)r->d[2]) {            /* 0x0308B2 cmp.w d2,d1 ; bcs */
            break;
        }
    }
    r->a[1] = a1;
    r->a[7] += 4u;                                              /* 0x0308B6 rts */
    return 0;
}

/* ROM 0x030880: release the two sprite-slot bit masks held at A4+0x3C/A4+0x3E. */
static int sGl_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x3Cu;

    r->a[0] = a0;                                               /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = 8u;                                               /* 0x030884 moveq #$8,d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);             /* 0x030886 move.b (a0),d0 */
    if ((uint8_t)r->d[0] != 0u) {                               /* 0x030888 beq.b $30892 */
        r->a[1] = r->a[5] + 0x464Au;                            /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x00030892u);                           /* 0x03088E jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 2u);        /* 0x030892 move.b $2(a0),d0 */
    if ((uint8_t)r->d[0] != 0u) {                               /* 0x030896 beq.b $308a0 */
        r->a[1] = r->a[5] + 0x544Au;                            /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x000308A0u);                           /* 0x03089C jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    wr32(m, a0, 0u);                                            /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                              /* 0x0308A2 rts */
    return 0;
}

int Gl_040994(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint32_t a4 = r->a[4];

    /* 0x040994 move.w $76(a4),d5 ; 0x040998 andi.w #$7,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((uint16_t)rd16(m, a4 + 0x76u) & 0x7u);
    /* 0x04099C cmpi.w #$4,d5 ; 0x0409A0 bmi.b $409a4 */
    if ((int16_t)(uint16_t)r->d[5] >= 4) {
        r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x4u;               /* 0x0409A2 moveq #$4,d5 */
    }
    /* 0x0409A4 tst.b $d2(a4) ; 0x0409A8 bne.b $409b2 */
    a0 = (rd8(m, a4 + 0xD2u) == 0u) ? 0x000C0E86u : 0x000C0F64u;
    r->a[0] = a0;

    /* 0x040A0C move.l $8(a4),d0 ; $c -> d1 ; $10 -> d2 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x00040A1Eu);                               /* 0x040A18 jsr $29bd8.l */
    Gl_029BD8(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                     /* 0x040A1E */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);                     /* 0x040A22 */

    /* 0x040A26 cmpi.l #$7f00,$10(a4) ; 0x040A2E bhi.b $40a52 */
    if (rd32(m, a4 + 0x10u) <= 0x7F00u) {
        /* 0x040A30 move.b d4,d7 */
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | (uint8_t)r->d[4];
        /* 0x040A32 movem.l d0-d1,-(a7) */
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);
        r->d[0] = rd32(m, a4 + 0x08u);                          /* 0x040A36 */
        r->d[1] = rd32(m, a4 + 0x0Cu);                          /* 0x040A3A */
        r->d[2] = rd32(m, a4 + 0x10u);                          /* 0x040A3E */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);/* 0x040A42 */
        push_long(m, r, 0x00040A4Cu);                           /* 0x040A46 jsr $2b310.l */
        Gl_02B310(m, r);
        /* 0x040A4C movem.l (a7)+,d0-d1 */
        r->d[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        /* 0x040A50 move.b d7,d4 */
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)r->d[7];
    }

    /* 0x040A52 move.w #$0,d2 ; 0x040A56 jsr $3058a.l */
    r->d[2] = (r->d[2] & 0xFFFF0000u);
    push_long(m, r, 0x00040A5Cu);
    Gl_03058A(m, r);

    /* 0x040A5C move.l $3c(a4),d0 ; 0x040A60 andi.l #$ff00ff00,d0 */
    r->d[0] = rd32(m, a4 + 0x3Cu) & 0xFF00FF00u;
    /* 0x040A66 sne.b $d0(a4) */
    wr8(m, a4 + 0xD0u, (r->d[0] != 0u) ? 0xFFu : 0x00u);

    /* 0x040A6A move.w $24(a4),d0 ; 0x040A6E move.w $26(a4),d1 ; 0x040A72 addi.w #$100,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 0x100u);
    /* 0x040A76 cmpi.w #$200,d1 ; 0x040A7A bhi.w $40d6a */
    if ((uint16_t)r->d[1] > 0x200u) {
        push_long(m, r, 0x00040D70u);                           /* 0x040D6A jsr $30880.l */
        sGl_030880(m, r);
        wr16(m, a4, 0u);                                        /* 0x040D70 clr.w (a4) */
        r->a[7] += 4u;                                          /* 0x040D72 rts */
        return 0;
    }
    /* 0x040A7E addi.w #$d8,d0 ; 0x040A82 cmpi.w #$1b0,d0 ; 0x040A86 bhi.w $40d6a */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 0xD8u);
    if ((uint16_t)r->d[0] > 0x1B0u) {
        push_long(m, r, 0x00040D70u);
        sGl_030880(m, r);
        wr16(m, a4, 0u);
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] += 4u;                                              /* 0x040A8A rts */
    return 0;
}
