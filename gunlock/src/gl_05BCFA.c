/* ROM 0x05BCFA: state-1 body of the spinning-object chain: pick the tile bank
 * from $66(a4)>>4 (after +8), A0 = 0xC2902, project the position with 0x29BD8
 * into $24(a4), store D4 as the shade at $44, then emit the object's sprite via
 * the shared attribute path 0x47E10 (index D5 = 3*((bank)+...), step table at
 * 0x5BD42), tail-jump to the buffer's callback 0x2A04E and run 0x5BE3A. */
#include "gl_auto.h"

/* ROM 0x0308A4: set the byte at A1 + D1.b*0x1C0 for every set bit D1 of D0
 * below D2.b (collision-layer table clear). */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint8_t d1 = 0;

    do {
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)  /* 0x0308A6 btst.l d1,d0 ; 0x0308A8 beq */
            wr8(m, a1, 0xFFu);                     /* 0x0308AA st.b (a1) */
        a1 += 0x1C0u;                              /* 0x0308AC lea.l $1c0(a1),a1 */
        r->a[1] = a1;
        d1 = (uint8_t)(d1 + 1u);                   /* 0x0308B0 addq.w #$1,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)d1;
    } while ((uint16_t)d1 < ((uint16_t)r->d[2] & 0xFFu)); /* 0x0308B4 bcs.b $308a6 */
    r->a[7] += 4u;                                 /* 0x0308B6 rts */
}

/* ROM 0x030880: release the object's collision layers in A5+0x464A and
 * A5+0x544A from the bit masks at A4+0x3C/0x3E, then zero that long. */
static int sGl_030880(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[4] + 0x3Cu;

    r->a[0] = a0;                                  /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = 8u;                                  /* 0x030884 moveq #$8,d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0); /* 0x030886 move.b (a0),d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                 /* 0x030888 beq.b $30892 */
        r->a[1] = 0x408000u + 0x464Au;             /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x030892u);                /* 0x03088E jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 2u); /* 0x030892 move.b $2(a0),d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                 /* 0x030896 beq.b $308a0 */
        r->a[1] = 0x408000u + 0x544Au;             /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x0308A0u);                /* 0x03089C jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    wr32(m, a0, 0u);                               /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                 /* 0x0308A2 rts */
    return 0;
}

/* Shared tail 0x5BE3A: drop the object from the screen when its projected
 * position leaves the playfield (0x30880 + clr.w (a4)), else hand it to the
 * sprite/hit routines 0x30738 or 0x3058A. */
static int sGl_5BE3A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0x41u) == 1u) goto L_5BE6E;    /* 0x05BE3A cmpi.b #$1,$41(a4) ; 0x05BE40 beq */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0x4000) goto L_5BE90; /* 0x05BE42 cmpi.l #$4000 ; 0x05BE4A bge */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x05BE4C movem.w $24(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[0] + 0x88u); /* 0x05BE52 addi.w #$88,d0 */
    if ((uint16_t)r->d[0] > 0x0110u) goto L_5BE64; /* 0x05BE56 cmpi.w #$110 ; 0x05BE5A bhi */
    if ((int16_t)r->d[1] > 0xFF20 - 0x10000) {     /* 0x05BE5C cmpi.w #$ff20,d1 ; 0x05BE60 bgt */
        /* 0x05BE60 bgt.w $5be90 */
        goto L_5BE90;
    }
  L_5BE64:
    push_long(m, r, 0x05BE6Au);                    /* 0x05BE64 jsr $30880 */
    if (sGl_030880(m, r) < 0) return -1;
    wr16(m, a4, 0u);                               /* 0x05BE6A clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x05BE6C rts */
    return 0;

  L_5BE6E:
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x05BE6E movem.w $24(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[0] + 0x00D0u); /* 0x05BE74 addi.w #$d0,d0 */
    if ((uint16_t)r->d[0] > 0x01A0u) goto L_5BE86; /* 0x05BE78 cmpi.w #$1a0 ; 0x05BE7C bhi */
    if ((int16_t)r->d[1] > 0x0110) goto L_5BE86;   /* 0x05BE7E cmpi.w #$110,d1 ; 0x05BE82 bgt */
    r->a[7] += 4u;                                 /* 0x05BE84 rts */
    return 0;
  L_5BE86:
    push_long(m, r, 0x05BE8Cu);                    /* 0x05BE86 jsr $30880 */
    if (sGl_030880(m, r) < 0) return -1;
    wr16(m, a4, 0u);                               /* 0x05BE8C clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x05BE8E rts */
    return 0;

  L_5BE90:
    if (rd8(m, a4 + 0x64u) != 0u) {                /* 0x05BE90 tst.b $64(a4) ; 0x05BE94 bne */
        r->a[7] += 4u;                             /* 0x05BEB0 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)                 /* 0x05BE96 tst.l $10(a4) ; 0x05BE9A bne */
        return Gl_030738(m, r);                    /* 0x05BE9C jmp $30738.l */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x05BEA2 move.b $44(a4),d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 4u;        /* 0x05BEA6 move.w #$4,d2 */
    return Gl_03058A(m, r);                        /* 0x05BEAA jmp $3058a.l */
}

int Gl_05BCFA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a3;
    uint16_t w, d6w, d3w;

    r->d[5] = 0u;                                  /* 0x05BCFA moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x66u); /* 0x05BCFC move.b $66(a4),d5 */
    w = (uint16_t)(uint8_t)(((uint16_t)r->d[5] & 0xFFu) + 8u); /* 0x05BD00 addi.b #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | w;
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(((uint16_t)r->d[5] & 0xFFu) >> 4); /* 0x05BD04 lsr.b #$4,d5 */
    r->a[0] = 0x000C2902u;                         /* 0x05BD06 lea.l $c2902.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                 /* 0x05BD0C movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x05BD18u);                    /* 0x05BD12 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x05BD18 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);          /* 0x05BD1E move.b d4,$44(a4) */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu); /* 0x05BD22 move.w d5,d0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[5]); /* 0x05BD24 add.w d5,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[0]); /* 0x05BD26 add.w d0,d5 */
    /* 0x05BD28 lea.l $5bd42(pc,d5.w*2),a0 ; 0x05BD2C nop */
    r->a[0] = 0x05BD42u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[5] * 2);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, r->a[0]);     /* 0x05BD2E move.w (a0)+,d5 */
    r->a[0] = r->a[0] + 2u;
    r->d[0] = 0u;                                  /* 0x05BD30 moveq #$0,d0 */
    r->d[1] = rd32(m, r->a[0]);                    /* 0x05BD32 move.l (a0),d1 */
    a3 = a4 + 0x90u;                               /* 0x05BD34 lea.l $90(a4),a3 */

    push_long(m, r, 0x05BD3Eu);                    /* 0x05BD38 jsr $47e10.l */

    /* 0x047E10 */
    r->a[3] = a3;
    r->d[0] = r->d[0] + rd32(m, a4 + 0x08u);       /* 0x047E10 add.l $8(a4),d0 */
    r->d[1] = r->d[1] + rd32(m, a4 + 0x0Cu);       /* 0x047E14 add.l $c(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                 /* 0x047E18 move.l $10(a4),d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x047E1C move.w $46(a4),d3 */

    /* 0x047E32 */
    r->d[2] = r->d[2] + 0x0100u;                   /* 0x047E32 addi.l #$100,d2 */
    r->a[0] = rd32(m, a3 + 4u);                    /* 0x047E38 movea.l $4(a3),a0 */
    w = (uint16_t)(rd16(m, a3) + 1u);              /* 0x047E3C addq.w #$1,(a3) */
    wr16(m, a3, w);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;         /* 0x047E3E move.w (a3),d6 */
    d6w = rd16(m, r->a[0] + (uint32_t)(w * 2u));   /* 0x047E40 move.w (a0,d6.w*2),d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    if ((d6w & 0x8000u) != 0u) {                   /* 0x047E44 bpl.b $47e4a */
        r->d[6] = 0u;                              /* 0x047E46 moveq #$0,d6 */
        wr16(m, a3, 0u);                           /* 0x047E48 clr.w (a3) */
    }
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);   /* 0x047E4A swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a3 + 2u); /* 0x047E4C move.w $2(a3),d3 */

    switch ((uint16_t)r->d[3]) {                   /* 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    case 0:                                        /* 0x047E6A */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] << 5); /* 0x047E6A lsl.w #$5,d6 */
        w = (uint16_t)((uint16_t)r->d[5] + 4u);    /* 0x047E6C addq.w #$4,d5 */
        w = (uint16_t)(w & 0xFFu);                 /* 0x047E6E andi.w #$ff,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(w >> 3); /* 0x047E72 lsr.w #$3,d5 */
        break;
    case 1:                                        /* 0x047E76 */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] << 4); /* 0x047E76 lsl.w #$4,d6 */
        w = (uint16_t)((uint16_t)r->d[5] + 8u);    /* 0x047E78 addq.w #$8,d5 */
        w = (uint16_t)(w & 0xFFu);                 /* 0x047E7A andi.w #$ff,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(w >> 4); /* 0x047E7E lsr.w #$4,d5 */
        break;
    case 2:                                        /* 0x047E82 */
        d3w = (uint16_t)r->d[6];                   /* 0x047E82 move.w d6,d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(((uint16_t)r->d[6] << 3) - d3w); /* 0x047E84/0x047E86 */
        break;
    case 3:                                        /* 0x047E8A */
        d3w = (uint16_t)r->d[6];                   /* 0x047E8A move.w d6,d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(((uint16_t)r->d[6] << 3) - d3w); /* 0x047E8C/0x047E8E */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu); /* 0x047E90 move.w d5,d3 */
        w = (uint16_t)((uint16_t)r->d[3] >> 8);    /* 0x047E92 lsr.w #$8,d3 */
        w = (uint16_t)(w & 0x00F0u);               /* 0x047E94 andi.w #$f0,d3 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x000Fu); /* 0x047E98 andi.w #$f,d5 */
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16); /* 0x047E9C swap d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)w; /* 0x047E9E move.w d3,d5 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(w >> 3); /* 0x047EA0 lsr.w #$3,d3 */
        r->d[5] = (r->d[5] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[5] - (uint16_t)r->d[3]); /* 0x047EA2 sub.w d3,d5 */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[5]); /* 0x047EA4 add.w d5,d6 */
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16); /* 0x047EA6 swap d5 */
        break;
    case 4:                                        /* 0x047EAA */
        w = (uint16_t)r->d[5];                     /* 0x047EAA exg.l d5,d6 */
        r->d[5] = r->d[6];
        r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[6]); /* 0x047EAC add.w d6,d6 */
        break;
    default:
        return -1;                                 /* no capture reaches it yet, not counted */
    }

    /* 0x047EAE */
    d3w = (uint16_t)r->d[6];                       /* 0x047EAE move.w d6,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    d6w = (uint16_t)((uint16_t)r->d[6] << 2);      /* 0x047EB0 lsl.w #$2,d6 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)(d3w + d3w);     /* 0x047EB2 add.w d3,d3 */
    r->d[6] = (r->d[6] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)(d6w + (uint16_t)r->d[3]); /* 0x047EB4 add.w d3,d6 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);   /* 0x047EB6 swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[3] & 0x00C0u); /* 0x047EB8 andi.w #$c0,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[3] + 0x12u); /* 0x047EBC addi.w #$12,d3 */
    r->a[0] = rd32(m, a3 + 8u);                    /* 0x047EC0 movea.l $8(a3),a0 */
    r->a[0] = r->a[0] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6]; /* 0x047EC4 adda.w d6,a0 */
    a3 = rd32(m, a3 + 0x0Cu);                      /* 0x047EC6 movea.l $c(a3),a3 */
    r->a[3] = a3;
    if (a3 != 0x0002A04Eu)                         /* 0x047ECA jmp (a3) */
        return -1;                                 /* other callbacks: no capture reaches it yet, not counted */
    if (Gl_02A04E(m, r) < 0) return -1;            /* returns to the bra.w at 0x05BD3E */

    return sGl_5BE3A(m, r);                        /* 0x05BD3E bra.w $5be3a */
}
