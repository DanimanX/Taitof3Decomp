/* ROM 0x04EC82: state-2 tick of the object: waits for the ground/entry
 * transition (A4+0x72 sub-state), spawns the afterimage (0x4EED0), advances
 * the vertical position by A4+0x1C and then runs the shared "walking" block
 * at 0x4EDD8 (collision height, sprite draw, off-screen teardown). */
#include "gl_auto.h"

/* 0x03A3B8: allocate a 0x180-byte effect-pool slot (0x414208 forward /
 * 0x418A08 backward, toggled by A5+0x6209) from the handler table at
 * 0x3904C indexed by D3.w; A1 = slot or 0. D7 saved. */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t nb;

    push_long(m, r, r->d[7]);               /* 0x03A3B8 move.l d7,-(a7) */
    nb = (uint8_t)~rd8(m, a5 + 0x6209u);    /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, nb);
    if ((nb & 0x80u) != 0u) {               /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;
        d7 = 0x2Fu;
        for (;;) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u)
                goto alloc;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        a1 = 0x00414208u;
        d7 = 0x2Fu;
        for (;;) {
            if (rd16(m, a1) == 0u)
                goto alloc;
            a1 += 0x180u;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    }
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;
alloc:
    wr16(m, a1, (uint16_t)r->d[3]);         /* 0x03A3FC move.w d3,(a1) */
    wr32(m, a1 + 4u, rd32(m, 0x003904Cu
                            + (uint32_t)(int32_t)(int16_t)(r->d[3] & 0xFFFFu) * 4u)); /* 0x03A3FE */
    wr32(m, a1 + 8u, r->d[0]);              /* 0x03A406 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);           /* 0x03A40C move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                /* 0x03A410 clr.l $3c(a1) */
    wr16(m, a1 + 0x34u, 0u);                /* 0x03A414 clr.w $34(a1) */
    wr16(m, a1 + 0x3Au, 0u);                /* 0x03A418 clr.w $3a(a1) */
    wr16(m, a1 + 0x24u, 0x07FFu);           /* 0x03A41C */
    wr16(m, a1 + 0x26u, 0x07FFu);           /* 0x03A422 */
    r->d[7] = rd32(m, r->a[7]);             /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                          /* 0x03A42C rts */
    return 0;
}

/* 0x04EED0: spawn the periodic shadow sprite (see gl_04EED0.c). */
static int sub_04EED0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d4;
    uint16_t d2;

    if (rd8(m, a4 + 0x8Bu) != 0u) {         /* 0x04EED0 tst.b $8b(a4) ; beq */
        wr8(m, a4 + 0x8Bu, (uint8_t)(rd8(m, a4 + 0x8Bu) - 1u)); /* 0x04EED6 subq.b */
        r->a[7] += 4u;                      /* 0x04EF4A rts */
        return 0;
    }
    wr8(m, a4 + 0x8Bu, rd8(m, a4 + 0x8Cu)); /* 0x04EEDE move.b $8c(a4),$8b(a4) */
    d2 = 0;                                 /* 0x04EEE4 moveq #$0,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 - 0x7F0Au); /* 0x04EEE6 */
    for (;;) {
        r->d[1] = (r->d[1] >> 3) | (r->d[1] << 29);          /* 0x04EEEA ror.l #3,d1 */
        d4 = (r->d[1] & 0xFFFF0000u)
           | (uint16_t)((r->d[1] & 0xFFFFu) + rd16(m, a4 + 2u)); /* 0x04EEEC..0x04EEEE */
        d4 &= 0x0000007Fu;                  /* 0x04EEF2 andi.l #$7f,d4 */
        r->d[4] = d4;
        r->d[0] = (r->d[0] & 0xFFFFFF00u)
                | (uint8_t)(rd8(m, a4 + 0x8Au) - (d4 & 0xFFu)); /* 0x04EEF8..0x04EEFC */
        if ((r->d[0] & 0x80u) != 0u) {      /* 0x04EEFE bpl */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(0u - (r->d[0] & 0xFFu)); /* 0x04EF00 */
        }
        if ((uint8_t)r->d[0] >= 0x15u)      /* 0x04EF02 cmpi.b #$15 ; bge */
            break;
        d2 = (uint16_t)(d2 + 1u);           /* 0x04EF08 addq.w #1,d2 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if ((int16_t)d2 >= 4)               /* 0x04EF0A cmpi.w #4,d2 ; bge */
            break;
    }
    d4 = r->d[4] & 0x7Fu;
    wr8(m, a4 + 0x8Au, (uint8_t)d4);        /* 0x04EF12 move.b d4,$8a(a4) */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)d4;      /* 0x04EF16 ext.w d4 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (d4 & 0xFFFFu);           /* 0x04EF18 */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d4 & 0xFFFFu) + (d4 & 0xFFFFu)); /* 0x04EF1A */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d4 & 0xFFFFu) + (r->d[3] & 0xFFFFu)); /* 0x04EF1C */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((int16_t)(d4 & 0xFFFFu) >> 2); /* 0x04EF1E */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)((d4 & 0xFFu) - 0x2Fu);    /* 0x04EF20 */
    d4 = (d4 & 0xFFFFFF00u) | (uint8_t)((d4 & 0xFFu) + 0x40u);    /* 0x04EF24 */
    d4 = (d4 << 16) | (d4 >> 16);                                 /* 0x04EF28 swap d4 */
    d4 = (d4 & 0xFFFFFF00u) | 0x04u;                              /* 0x04EF2A */
    r->d[4] = d4;
    r->d[0] = rd32(m, a4 + 8u);             /* 0x04EF2E movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += 0u;                          /* 0x04EF34 addi.l #$0,d0 */
    r->d[1] += 0x00000E00u;                 /* 0x04EF3A addi.l #$e00,d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x002Au; /* 0x04EF40 move.w #$2a,d3 */
    push_long(m, r, 0x04EF4Au);             /* 0x04EF44 jsr $3a3b8 */
    (void)sub_03A3B8(m, r);
    r->a[7] += 4u;                          /* 0x04EF4A rts */
    return 0;
}

/* 0x0308A4: set the sprite slot byte of every bit in D0 (D2 slots, stride
 * 0x1C0) starting at A1. */
static void sub_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d1 = 0;
    uint16_t d2 = (uint16_t)r->d[2];

    for (;;) {
        /* 0x0308A6 btst.l d1,d0 ; beq.b $308ac ; 0x0308AA st.b (a1) */
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)
            wr8(m, a1, 0xFFu);
        a1 += 0x1C0u;                       /* 0x0308AC lea.l $1c0(a1),a1 */
        d1 = (uint16_t)(d1 + 1u);           /* 0x0308B0 addq.w #$1,d1 */
        if (d1 >= d2)                       /* 0x0308B2 cmp.w d2,d1 ; bcs.b $308a6 */
            break;
    }
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                          /* 0x0308B6 rts */
}

/* 0x030880: release the object's collision-layer bits: clear the slot bytes
 * for A4+0x3C at A5+0x464A and for A4+0x3E at A5+0x544A, then zero the long. */
static int sub_030880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[4] + 0x3Cu;
    uint8_t d0;

    r->a[0] = a0;                           /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 8u; /* 0x030884 moveq #$8,d2 */
    d0 = rd8(m, a0);                        /* 0x030886 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {                         /* 0x030888 beq.b $30892 */
        r->a[1] = a5 + 0x464Au;             /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x030892u);         /* 0x03088E jsr $308a4(pc) */
        sub_0308A4(m, r);
    }
    d0 = rd8(m, a0 + 2u);                   /* 0x030892 move.b $2(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (d0 != 0u) {                         /* 0x030896 beq.b $308a0 */
        r->a[1] = a5 + 0x544Au;             /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x0308A0u);         /* 0x03089C jsr $308a4(pc) */
        sub_0308A4(m, r);
    }
    wr32(m, a0, 0u);                        /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                          /* 0x0308A2 rts */
    return 0;
}

/* 0x04EDD8: shared "walking" block: refresh the collision height, pick the
 * sprite frame, draw it and tear the object down when it leaves the screen. */
static int sub_04EDD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a0;
    uint16_t w;

    /* 0x04EDD8 move.w #$1c,$46(a4) */
    wr16(m, a4 + 0x46u, 0x001Cu);
    push_long(m, r, 0x04EDE4u);             /* 0x04EDDE jsr $25632.l */
    Gl_025632(m, r);
    /* 0x04EDE4 move.w d1,d0 ; beq.b $4ee02 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    if ((r->d[0] & 0xFFFFu) != 0u) {
        /* 0x04EDE8 andi.w #$3fff,d0 ; 0x04EDEC sub.w d0,$36(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFFFu) & 0x3FFFu);
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (r->d[0] & 0xFFFFu));
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0)                 /* 0x04EDF0 bmi.w $4ee88 */
            return -1;                      /* destroy path uses 0x3AD4A (not translated) */
        /* 0x04EDF4 tst.w $3a(a4) ; bpl.b $4ee22 */
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {
            wr16(m, a4 + 0x3Au, 1u);        /* 0x04EDFA move.w #$1,$3a(a4) */
        }
    } else {
        push_long(m, r, 0x04EE08u);         /* 0x04EE02 jsr $30798.l */
        Gl_030798(m, r);
        /* 0x04EE08 move.w d1,d0 ; beq.b $4ee22 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
        if ((r->d[0] & 0xFFFFu) != 0u) {
            /* 0x04EE0C andi.w #$3fff,d0 ; 0x04EE10 sub.w d0,$36(a4) */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | ((r->d[0] & 0xFFFFu) & 0x3FFFu);
            w = (uint16_t)(rd16(m, a4 + 0x36u) - (r->d[0] & 0xFFFFu));
            wr16(m, a4 + 0x36u, w);
            if ((int16_t)w < 0)             /* 0x04EE14 bmi.b $4edb6 */
                return -1;                  /* destroy path (0x4EDB6) not modelled here */
            /* 0x04EE16 tst.w $3a(a4) ; bpl.b $4ee22 */
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0) {
                wr16(m, a4 + 0x3Au, 1u);    /* 0x04EE1C move.w #$1,$3a(a4) */
            }
        }
    }

    /* 0x04EE22 move.w $46(a4),d3 ; 0x04EE26 tst.w $3a(a4) ; bmi.b $4ee34 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    if ((int16_t)rd16(m, a4 + 0x3Au) >= 0) {
        w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);   /* 0x04EE2C subq.w #$1,$3a(a4) */
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w < 0)                 /* 0x04EE30 bmi.b $4ee34 */
            goto frame;
        r->d[3] = 2u;                       /* 0x04EE32 moveq #$2,d3 */
    }
frame:
    /* 0x04EE34 lea.l $c1aba.l,a0 */
    a0 = 0x000C1ABAu;
    r->a[0] = a0;
    /* 0x04EE3A movem.l $8(a4),d0-d2 */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    /* 0x04EE40 moveq #$0,d5 ; 0x04EE42 move.b $78(a4),d5 */
    r->d[5] = rd8(m, a4 + 0x78u);
    push_long(m, r, 0x04EE4Cu);             /* 0x04EE46 jsr $2da84.l */
    Gl_02DA84(m, r);
    /* 0x04EE4C move.w d0,$24(a4) ; 0x04EE50 move.w d1,$26(a4) ; 0x04EE54 move.w d4,$44(a4) */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    /* 0x04EE58 addi.w #$80,d0 ; 0x04EE5C cmpi.w #$100,d0 ; bhi.w $4eea6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) + 0x80u);
    if ((uint16_t)r->d[0] > 0x0100u) {
        push_long(m, r, 0x04EEACu);         /* 0x04EEA6 jsr $30880.l */
        sub_030880(m, r);
        wr16(m, a4, 0u);                    /* 0x04EEAC clr.w (a4) */
        r->a[7] += 4u;                      /* 0x04EEAE rts */
        return 0;
    }
    /* 0x04EE64 addi.w #$b8,d1 ; 0x04EE68 cmpi.w #$170,d1 ; bhi.w $4eea6 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((r->d[1] & 0xFFFFu) + 0x00B8u);
    if ((uint16_t)r->d[1] > 0x0170u) {
        push_long(m, r, 0x04EEACu);         /* 0x04EEA6 jsr $30880.l */
        sub_030880(m, r);
        wr16(m, a4, 0u);                    /* 0x04EEAC clr.w (a4) */
        r->a[7] += 4u;                      /* 0x04EEAE rts */
        return 0;
    }
    /* 0x04EE70 move.w $24(a4),d0 ; 0x04EE74 move.w $26(a4),d1
     * 0x04EE78 move.w #$4,d2 ; 0x04EE7C move.w $44(a4),d4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x24u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x26u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 4u;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x44u);
    push_long(m, r, 0x04EE86u);             /* 0x04EE80 jsr $30738.l */
    Gl_030738(m, r);
    r->a[7] += 4u;                          /* 0x04EE86 rts */
    return 0;
}

int Gl_04EC82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x04EC82 cmpi.w #$1,$72(a4) ; beq.b $4ecb8 */
    if ((uint16_t)rd16(m, a4 + 0x72u) == 1u) {
        push_long(m, r, 0x04ECBCu);         /* 0x04ECB8 jsr $4eed0(pc) */
        if (sub_04EED0(m, r) != 0)
            return -1;
        /* 0x04ECBC addq.w #$1,$7a(a4) ; 0x04ECC0 cmpi.w #$32,$7a(a4) ; bne.b $4ece0 */
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x7Au) + 1u);
        wr16(m, a4 + 0x7Au, w);
        if (w == 0x0032u)
            wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + 1u)); /* 0x04ECC8 addq.w #$1,$72(a4) */
    } else if ((uint16_t)rd16(m, a4 + 0x72u) == 2u) {
        /* 0x04ECCE subi.w #$30,$78(a4) ; 0x04ECD4 cmpi.w #$0,$78(a4) ; bne.b $4ece0 */
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x78u) - 0x30u);
        wr16(m, a4 + 0x78u, w);
        if (w == 0u)
            wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + 1u)); /* 0x04ECDC addq.w #$1,$72(a4) */
    } else if ((uint16_t)rd16(m, a4 + 0x72u) == 3u) {
        /* 0x04EC92 cmpi.w #$3,$72(a4) ; beq.b $4ece0 */
    } else {
        /* 0x04EC9A cmpi.l #$7000,$c(a4) ; bgt.b $4ece0 */
        if ((int32_t)rd32(m, a4 + 0x0Cu) <= 0x7000) {
            /* 0x04ECA4 addi.w #$60,$78(a4) */
            wr16(m, a4 + 0x78u, (uint16_t)(rd16(m, a4 + 0x78u) + 0x60u));
            /* 0x04ECAA cmpi.b #$2,$78(a4) ; bne.b $4ece0 */
            if (rd8(m, a4 + 0x78u) == 2u)
                wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + 1u)); /* 0x04ECB2 addq.w #$1,$72(a4) */
        }
    }

    /* 0x04ECE0 move.l $1c(a4),d0 ; 0x04ECE4 add.l d0,$c(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    /* 0x04ECE8 bra.w $4edd8 */
    return sub_04EDD8(m, r);
}
