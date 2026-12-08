/* ROM 0x05B410: initialise the falling-spinner object: angle $6a = 0x4000,
 * vertical speed $70 = 0x680, $1c/$84 = 0x680, clear $18/$20/$80/$88,
 * $66/$68 = 0, $c = -168*((depth+0x10000)>>8), $26 = -168, timer $60 = 0x19
 * and turn rate $6c = 3*|$42-0x40|; then falls into the 0x5B4A0 chain. */
#include "gl_auto.h"

static int sGl_5B4A0body(const f3mem_t *m, f3regs_t *r);
static int sGl_5B4D4body(const f3mem_t *m, f3regs_t *r);
static int sGl_5B528body(const f3mem_t *m, f3regs_t *r);
static int sGl_5B57Cbody(const f3mem_t *m, f3regs_t *r);
static int sGl_5B712(const f3mem_t *m, f3regs_t *r);

/* ---- shared callees that are not in gl_auto.h ---- */

/* ROM 0x009E4E: D0 = sign-extended word 0x9EF6[D0.b], A0 = the table. */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009EF6u;                                   /* 0x009E4E lea.l $9ef6(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu); /* 0x009E52 andi.w #$ff,d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x009EF6u
                + (uint32_t)((uint16_t)r->d[0] * 2u));     /* 0x009E56 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                         /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: D0 = sign-extended word 0x9F76[D0.b], A0 = the table. */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009F76u;                                   /* 0x009E5E lea.l $9f76(pc),a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0xFFu); /* 0x009E62 andi.w #$ff,d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x009F76u
                + (uint32_t)((uint16_t)r->d[0] * 2u));     /* 0x009E66 move.w (a0,d0.w*2),d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                         /* 0x009E6C rts */
    return 0;
}

/* ROM 0x04B638: rotate the byte/word vector (D0.b angle, D1.w length):
 * D0 = cos(angle)*len>>14, D1 = sin(angle)*len>>14 (the 16.16 product is
 * shifted by 4, i.e. swapped, then >>14 via ext.l of the high word). */
static int sGl_04B638(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2, d3;

    d2 = (r->d[0] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);      /* 0x04B638 move.b d0,d2 */
    d3 = (r->d[1] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);    /* 0x04B63A move.w d1,d3 */

    push_long(m, r, 0x04B642u);                            /* 0x04B63C jsr $9e4e.l */
    sGl_009E4E(m, r);
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x04B642 muls.w d0,d1 */
    r->d[1] = r->d[1] << 2;                                /* 0x04B644 asl.l #$2,d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);           /* 0x04B646 swap d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x04B648 ext.l d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d2 & 0xFFu);      /* 0x04B64A move.b d2,d0 */
    push_long(m, r, 0x04B652u);                            /* 0x04B64C jsr $9e5e.l */
    sGl_009E5E(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(d3 & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x04B652 muls.w d3,d0 */
    r->d[0] = r->d[0] << 2;                                /* 0x04B654 asl.l #$2,d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);           /* 0x04B656 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x04B658 ext.l d0 */
    r->a[7] += 4u;                                         /* 0x04B65A rts */
    return 0;
}

/* ROM 0x04B6DE: move D0.w by +/-(D1.w) but stay inside [0, D2.w<<8]. */
static int sGl_04B6DE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2, d3;

    (void)m;
    d2 = (uint16_t)((uint16_t)r->d[2] << 8);               /* 0x04B6DE lsl.w #$8,d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    d3 = (uint16_t)(d2 - (uint16_t)r->d[0]);               /* 0x04B6E0/0x04B6E2 */
    if ((d3 & 0x8000u) != 0u)                              /* 0x04B6E4 bpl.b $4b6f0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(0u - (uint16_t)r->d[1]); /* 0x04B6E6 neg.w d1 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    if (((uint16_t)r->d[1] & 0x8000u) == 0u) {             /* 0x04B6F0 tst.w d1 ; 0x04B6F2 bmi */
        if (d3 <= (uint16_t)r->d[1])                       /* 0x04B6F4 ; 0x04B6F6 bls.b $4b708 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d2;        /* 0x04B708 move.w d2,d0 */
        else
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1]); /* 0x04B6F8 */
    } else {
        uint16_t n1 = (uint16_t)(0u - (uint16_t)r->d[1]);  /* 0x04B6FC neg.w d1 */
        uint16_t n3 = (uint16_t)(0u - d3);                 /* 0x04B6FE neg.w d3 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | n1;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | n3;
        if (n3 <= n1)                                      /* 0x04B700 ; 0x04B702 bls.b $4b708 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d2;
        else
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint32_t)(uint16_t)((uint16_t)r->d[0] - n1); /* 0x04B704 sub.w d1,d0 */
    }
    r->a[7] += 4u;                                         /* 0x04B706/0x04B70A rts */
    return 0;
}

/* ROM 0x0308A4: for every bit set in D0 below D2.b, set the byte at
 * A1 + n*0x1C0 (collision-layer release). */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint8_t d1 = 0;

    do {
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)          /* 0x0308A6 btst.l d1,d0 ; 0x0308A8 beq */
            wr8(m, a1, 0xFFu);                             /* 0x0308AA st.b (a1) */
        a1 += 0x1C0u;                                      /* 0x0308AC lea.l $1c0(a1),a1 */
        r->a[1] = a1;
        d1 = (uint8_t)(d1 + 1u);                           /* 0x0308B0 addq.w #$1,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)d1;
    } while ((uint16_t)d1 < ((uint16_t)r->d[2] & 0xFFu));  /* 0x0308B4 bcs.b $308a6 */
    r->a[7] += 4u;                                         /* 0x0308B6 rts */
}

/* ROM 0x030880: release the collision layers listed at A4+0x3C/0x3E and
 * zero that long. */
static int sGl_030880(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[4] + 0x3Cu;

    r->a[0] = a0;                                          /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = 8u;                                          /* 0x030884 moveq #$8,d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);        /* 0x030886 move.b (a0),d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                         /* 0x030888 beq.b $30892 */
        r->a[1] = 0x408000u + 0x464Au;                     /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x030892u);                        /* 0x03088E jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 2u);   /* 0x030892 move.b $2(a0),d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                         /* 0x030896 beq.b $308a0 */
        r->a[1] = 0x408000u + 0x544Au;                     /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x0308A0u);                        /* 0x03089C jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    wr32(m, a0, 0u);                                       /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                         /* 0x0308A2 rts */
    return 0;
}

/* Shared tail 0x5BE3A: drop the object (0x30880 + clr.w (a4)) when its
 * projected position leaves the playfield, else run 0x30738 or 0x3058A. */
static int sGl_5BE3A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0x41u) == 1u) goto L_5BE6E;            /* 0x05BE3A ; 0x05BE40 beq.b $5be6e */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0x4000) goto L_5BE90; /* 0x05BE42 ; 0x05BE4A bge.b $5be90 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x05BE4C movem.w $24(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[0] + 0x0088u); /* 0x05BE52 addi.w #$88,d0 */
    if ((uint16_t)r->d[0] > 0x0110u) goto L_5BE64;         /* 0x05BE56 ; 0x05BE5A bhi.b */
    if ((int16_t)r->d[1] > (int16_t)0xFF20u) goto L_5BE90; /* 0x05BE5C ; 0x05BE60 bgt.w $5be90 */
  L_5BE64:
    push_long(m, r, 0x05BE6Au);                            /* 0x05BE64 jsr $30880 */
    if (sGl_030880(m, r) < 0) return -1;
    wr16(m, a4, 0u);                                       /* 0x05BE6A clr.w (a4) */
    r->a[7] += 4u;                                         /* 0x05BE6C rts */
    return 0;

  L_5BE6E:
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x05BE6E movem.w $24(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[0] + 0x00D0u); /* 0x05BE74 addi.w #$d0,d0 */
    if ((uint16_t)r->d[0] > 0x01A0u) goto L_5BE86;         /* 0x05BE78 ; 0x05BE7C bhi.b */
    if ((int16_t)r->d[1] > 0x0110) goto L_5BE86;           /* 0x05BE7E ; 0x05BE82 bgt.b */
    r->a[7] += 4u;                                         /* 0x05BE84 rts */
    return 0;
  L_5BE86:
    push_long(m, r, 0x05BE8Cu);                            /* 0x05BE86 jsr $30880 */
    if (sGl_030880(m, r) < 0) return -1;
    wr16(m, a4, 0u);                                       /* 0x05BE8C clr.w (a4) */
    r->a[7] += 4u;                                         /* 0x05BE8E rts */
    return 0;

  L_5BE90:
    if (rd8(m, a4 + 0x64u) != 0u) {                        /* 0x05BE90 ; 0x05BE94 bne.b $5beb0 */
        r->a[7] += 4u;                                     /* 0x05BEB0 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)                         /* 0x05BE96 ; 0x05BE9A bne.b */
        return Gl_030738(m, r);                            /* 0x05BE9C jmp $30738.l */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x05BEA2 move.b $44(a4),d4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 4u;                /* 0x05BEA6 move.w #$4,d2 */
    return Gl_03058A(m, r);                                /* 0x05BEAA jmp $3058a.l */
}

/* ROM 0x047E10: shared sprite-attribute emit. D0/D1 are screen coords, D2 the
 * depth, D3 the zoom word; A3 points at a 4-long buffer (counter, zoom index,
 * entry pointer, callback). Ends with jmp (callback). */
static int sGl_047E10(const f3mem_t *m, f3regs_t *r, uint32_t a3, uint32_t a4)
{
    uint16_t w, d6w, d3w;

    r->a[3] = a3;
    r->d[0] = r->d[0] + rd32(m, a4 + 0x08u);               /* 0x047E10 add.l $8(a4),d0 */
    r->d[1] = r->d[1] + rd32(m, a4 + 0x0Cu);               /* 0x047E14 add.l $c(a4),d1 */
    r->d[2] = rd32(m, a4 + 0x10u);                         /* 0x047E18 move.l $10(a4),d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x047E1C move.w $46(a4),d3 */

    r->d[2] = r->d[2] + 0x0100u;                           /* 0x047E32 addi.l #$100,d2 */
    r->a[0] = rd32(m, a3 + 4u);                            /* 0x047E38 movea.l $4(a3),a0 */
    w = (uint16_t)(rd16(m, a3) + 1u);                      /* 0x047E3C addq.w #$1,(a3) */
    wr16(m, a3, w);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | w;                 /* 0x047E3E move.w (a3),d6 */
    d6w = rd16(m, r->a[0] + (uint32_t)(w * 2u));           /* 0x047E40 move.w (a0,d6.w*2),d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    if ((d6w & 0x8000u) != 0u) {                           /* 0x047E44 bpl.b $47e4a */
        r->d[6] = 0u;                                      /* 0x047E46 moveq #$0,d6 */
        wr16(m, a3, 0u);                                   /* 0x047E48 clr.w (a3) */
    }
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);           /* 0x047E4A swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a3 + 2u);  /* 0x047E4C move.w $2(a3),d3 */

    switch ((uint16_t)r->d[3]) {                           /* 0x047E50 jmp ([$47e56,pc,d3.w*4]) */
    case 0:                                                /* 0x047E6A */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] << 5); /* 0x047E6A lsl.w #$5,d6 */
        w = (uint16_t)((uint16_t)r->d[5] + 4u);            /* 0x047E6C addq.w #$4,d5 */
        w = (uint16_t)(w & 0xFFu);                         /* 0x047E6E andi.w #$ff,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(w >> 3); /* 0x047E72 lsr.w #$3,d5 */
        break;
    case 1:                                                /* 0x047E76 */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] << 4); /* 0x047E76 lsl.w #$4,d6 */
        w = (uint16_t)((uint16_t)r->d[5] + 8u);            /* 0x047E78 addq.w #$8,d5 */
        w = (uint16_t)(w & 0xFFu);                         /* 0x047E7A andi.w #$ff,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)(w >> 4); /* 0x047E7E lsr.w #$4,d5 */
        break;
    case 2:                                                /* 0x047E82 */
        d3w = (uint16_t)r->d[6];                           /* 0x047E82 move.w d6,d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(((uint16_t)r->d[6] << 3) - d3w); /* 0x047E84/0x047E86 */
        break;
    case 3:                                                /* 0x047E8A */
        d3w = (uint16_t)r->d[6];                           /* 0x047E8A move.w d6,d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(((uint16_t)r->d[6] << 3) - d3w); /* 0x047E8C/0x047E8E */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu); /* 0x047E90 move.w d5,d3 */
        w = (uint16_t)((uint16_t)r->d[3] >> 8);            /* 0x047E92 lsr.w #$8,d3 */
        w = (uint16_t)(w & 0x00F0u);                       /* 0x047E94 andi.w #$f0,d3 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x000Fu); /* 0x047E98 andi.w #$f,d5 */
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);       /* 0x047E9C swap d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint32_t)w;   /* 0x047E9E move.w d3,d5 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(w >> 3); /* 0x047EA0 lsr.w #$3,d3 */
        r->d[5] = (r->d[5] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[5] - (uint16_t)r->d[3]); /* 0x047EA2 sub.w d3,d5 */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[5]); /* 0x047EA4 add.w d5,d6 */
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);       /* 0x047EA6 swap d5 */
        break;
    case 4:                                                /* 0x047EAA */
        w = (uint16_t)r->d[5];                             /* 0x047EAA exg.l d5,d6 */
        r->d[5] = r->d[6];
        r->d[6] = (r->d[6] & 0xFFFF0000u) | w;
        r->d[6] = (r->d[6] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[6]); /* 0x047EAC */
        break;
    default:
        return -1;                                         /* no capture reaches it yet, not counted */
    }

    d3w = (uint16_t)r->d[6];                               /* 0x047EAE move.w d6,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
    d6w = (uint16_t)((uint16_t)r->d[6] << 2);              /* 0x047EB0 lsl.w #$2,d6 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)(d3w + d3w);             /* 0x047EB2 add.w d3,d3 */
    r->d[6] = (r->d[6] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)(d6w + (uint16_t)r->d[3]); /* 0x047EB4 add.w d3,d6 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);           /* 0x047EB6 swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[3] & 0x00C0u);     /* 0x047EB8 andi.w #$c0,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[3] + 0x12u); /* 0x047EBC addi.w #$12,d3 */
    r->a[0] = rd32(m, a3 + 8u);                            /* 0x047EC0 movea.l $8(a3),a0 */
    r->a[0] = r->a[0] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6]; /* 0x047EC4 adda.w d6,a0 */
    r->a[3] = rd32(m, a3 + 0x0Cu);                         /* 0x047EC6 movea.l $c(a3),a3 */
    return 0;
}

/* ---- the 0x5B4A0..0x5B712 state chain, one helper per entry ---- */

static int sGl_5B712(const f3mem_t *m, f3regs_t *r);

/* ROM 0x05BCB4: state 0 - project the position with 0x2DB44 (depth 0) or
 * 0x29BD8, then run the epilogue. */
static int sGl_5BCB4body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[5] = 0u;                                          /* 0x05BCB4 moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x38u); /* 0x05BCB6 move.b $38(a4),d5 */
    w = (uint16_t)(uint8_t)(((uint16_t)r->d[5] & 0xFFu) + 8u); /* 0x05BCBA addi.b #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | w;
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(((uint16_t)r->d[5] & 0xFFu) >> 4); /* 0x05BCBE lsr.b #$4,d5 */
    r->a[0] = 0x000C27E2u;                                 /* 0x05BCC0 lea.l $c27e2.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                         /* 0x05BCC6 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);                         /* 0x05BCCC move.l $10(a4),d2 */
    if (r->d[2] != 0u) goto L_5BCE6;                       /* 0x05BCD0 bne.b $5bce6 */
    push_long(m, r, 0x05BCD8u);                            /* 0x05BCD2 jsr $2db44.l */
    if (Gl_02DB44(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                /* 0x05BCD8 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, 0u);                                /* 0x05BCDE clr.b $44(a4) */
    return sGl_5BE3A(m, r);                                /* 0x05BCE2 bra.w $5be3a */
  L_5BCE6:
    push_long(m, r, 0x05BCECu);                            /* 0x05BCE6 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                /* 0x05BCEC movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                  /* 0x05BCF2 move.b d4,$44(a4) */
    return sGl_5BE3A(m, r);                                /* 0x05BCF6 bra.w $5be3a */
}

/* ROM 0x05BCFA: state 1 - project with 0x29BD8, then emit the sprite through
 * 0x47E10 with the bank-stepped table 0x5BD42, tail-jump to 0x2A04E, epilogue. */
static int sGl_5BCFAbody(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a3;
    uint16_t w;

    r->d[5] = 0u;                                          /* 0x05BCFA moveq #$0,d5 */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a4 + 0x66u); /* 0x05BCFC move.b $66(a4),d5 */
    w = (uint16_t)(uint8_t)(((uint16_t)r->d[5] & 0xFFu) + 8u); /* 0x05BD00 addi.b #$8,d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | w;
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(((uint16_t)r->d[5] & 0xFFu) >> 4); /* 0x05BD04 lsr.b #$4,d5 */
    r->a[0] = 0x000C2902u;                                 /* 0x05BD06 lea.l $c2902.l,a0 */
    r->d[0] = rd32(m, a4 + 0x08u);                         /* 0x05BD0C movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x05BD18u);                            /* 0x05BD12 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                /* 0x05BD18 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                  /* 0x05BD1E move.b d4,$44(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu); /* 0x05BD22 move.w d5,d0 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[5]); /* 0x05BD24 */
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[5] + (uint16_t)r->d[0]); /* 0x05BD26 */
    r->a[0] = 0x05BD42u                             /* 0x05BD28 lea.l $5bd42(pc,d5.w*2),a0 */
            + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[5] * 2);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, r->a[0]);  /* 0x05BD2E move.w (a0)+,d5 */
    r->a[0] = r->a[0] + 2u;
    r->d[0] = 0u;                                          /* 0x05BD30 moveq #$0,d0 */
    r->d[1] = rd32(m, r->a[0]);                            /* 0x05BD32 move.l (a0),d1 */
    a3 = a4 + 0x90u;                                       /* 0x05BD34 lea.l $90(a4),a3 */
    push_long(m, r, 0x05BD3Eu);                            /* 0x05BD38 jsr $47e10.l */
    if (sGl_047E10(m, r, a3, a4) < 0) return -1;
    if (r->a[3] != 0x0002A04Eu)                            /* 0x047ECA jmp (a3) */
        return -1;                                         /* other callbacks: no capture reaches it yet, not counted */
    if (Gl_02A04E(m, r) < 0) return -1;                    /* returns to 0x05BD3E */
    return sGl_5BE3A(m, r);                                /* 0x05BD3E bra.w $5be3a */
}

/* ROM 0x05B712: shared tail - rotate the speed vector, integrate the position
 * with the physics velocities, then dispatch on $62(a4). */
static int sGl_5B712(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x68u); /* 0x05B712 move.b $68(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x70u); /* 0x05B716 move.w $70(a4),d1 */
    push_long(m, r, 0x05B720u);                            /* 0x05B71A jsr $4b638.l */
    sGl_04B638(m, r);
    r->d[1] = (uint32_t)(-(int32_t)r->d[1]);               /* 0x05B720 neg.l d1 */
    wr32(m, a4 + 0x88u, r->d[1]);                          /* 0x05B722 move.l d1,$88(a4) */
    r->d[1] = r->d[0];                                     /* 0x05B726 move.l d0,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x6Au); /* 0x05B728 move.b $6a(a4),d0 */
    push_long(m, r, 0x05B732u);                            /* 0x05B72C jsr $4b638.l */
    sGl_04B638(m, r);
    wr32(m, a4 + 0x80u, r->d[0]);                          /* 0x05B732 movem.l d0-d1,$80(a4) */
    wr32(m, a4 + 0x84u, r->d[1]);

    r->d[0] = rd32(m, a4 + 0x8Cu);                         /* 0x05B738 move.l $8c(a4),d0 */
    if (r->d[0] == 0u) goto L_5B75C;                       /* 0x05B73C beq.w $5b75c */
    w = (uint16_t)(rd16(m, a4 + 0x76u) - 1u);              /* 0x05B740 subq.w #$1,$76(a4) */
    wr16(m, a4 + 0x76u, w);
    if ((w & 0x8000u) == 0u) goto L_5B75C;                 /* 0x05B744 bpl.w $5b75c */
    wr16(m, a4 + 0x76u, 2u);                               /* 0x05B748 move.w #$2,$76(a4) */
    r->a[1] = r->d[0];                                     /* 0x05B74E movea.l d0,a1 */
    r->d[0] = rd32(m, a4 + 0x08u);                         /* 0x05B750 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x05B75Cu);                            /* 0x05B756 jsr $5c260.l */
    if (Gl_05C260(m, r) < 0) return -1;

  L_5B75C:
    r->d[0] = rd32(m, a4 + 0x80u);                         /* 0x05B75C movem.l $80(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x84u);
    r->d[2] = rd32(m, a4 + 0x88u);
    r->d[0] = r->d[0] - rd32(m, a4 + 0x18u);               /* 0x05B762 sub.l $18(a4),d0 */
    r->d[1] = r->d[1] - rd32(m, a4 + 0x1Cu);               /* 0x05B766 sub.l $1c(a4),d1 */
    r->d[2] = r->d[2] - rd32(m, a4 + 0x20u);               /* 0x05B76A sub.l $20(a4),d2 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 3);           /* 0x05B76E asr.l #$3,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 3);           /* 0x05B770 asr.l #$3,d1 */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 3);           /* 0x05B772 asr.l #$3,d2 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]);    /* 0x05B774 add.l d0,$18(a4) */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[1]);    /* 0x05B778 add.l d1,$1c(a4) */
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[2]);    /* 0x05B77C add.l d2,$20(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);                         /* 0x05B780 movem.l $18(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[2] = rd32(m, a4 + 0x20u);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);    /* 0x05B786 add.l d0,$8(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]);    /* 0x05B78A add.l d1,$c(a4) */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[2]);    /* 0x05B78E add.l d2,$10(a4) */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0) goto L_5BC3C;   /* 0x05B792 ; 0x05B796 bpl.w $5bc3c */
    wr32(m, a4 + 0x10u, 0u);                               /* 0x05B79A clr.l $10(a4) */
    wr32(m, a4 + 0x20u, 0u);                               /* 0x05B79E clr.l $20(a4) */

  L_5BC3C:
    if (rd8(m, a4 + 0x64u) != 0u) goto L_5BC88;            /* 0x05BC3C ; 0x05BC40 bne.w $5bc88 */
    if (rd32(m, a4 + 0x10u) != 0u) goto L_5BC6C;           /* 0x05BC44 ; 0x05BC48 bne.b $5bc6c */
    push_long(m, r, 0x05BC50u);                            /* 0x05BC4A jsr $25632.l */
    if (Gl_025632(m, r) < 0) return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x05BC50 move.w d1,d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_5BC6C;             /* 0x05BC52 beq.b $5bc6c */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)((uint16_t)r->d[0] & 0x3FFFu);     /* 0x05BC54 andi.w #$3fff,d0 */
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]); /* 0x05BC58 sub.w d0,$36(a4) */
    wr16(m, a4 + 0x36u, w);
    if ((w & 0x8000u) != 0u) return -1;                    /* 0x05BC5C bmi.w $5bece (death: no capture reaches it yet, not counted) */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u) goto L_5BC6C; /* 0x05BC60 bpl.b $5bc6c */
    wr16(m, a4 + 0x3Au, 1u);                               /* 0x05BC66 move.w #$1,$3a(a4) */

  L_5BC6C:
    push_long(m, r, 0x05BC72u);                            /* 0x05BC6C jsr $30798.l */
    if (Gl_030798(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] == 0u) goto L_5BC88;             /* 0x05BC72 beq.b $5bc88 */
    w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]); /* 0x05BC74 sub.w d1,$36(a4) */
    wr16(m, a4 + 0x36u, w);
    if ((w & 0x8000u) != 0u) return -1;                    /* 0x05BC78 bmi.w $5beb2 (death: no capture reaches it yet, not counted) */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u) goto L_5BC88; /* 0x05BC7C bpl.b $5bc88 */
    wr16(m, a4 + 0x3Au, 1u);                               /* 0x05BC82 move.w #$1,$3a(a4) */

  L_5BC88:
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x05BC88 move.w $46(a4),d3 */
    if ((rd16(m, a4 + 0x3Au) & 0x8000u) != 0u) goto L_5BC9A; /* 0x05BC8C ; 0x05BC90 bmi.b $5bc9a */
    w = (uint16_t)(rd16(m, a4 + 0x3Au) - 1u);              /* 0x05BC92 subq.w #$1,$3a(a4) */
    wr16(m, a4 + 0x3Au, w);
    if ((w & 0x8000u) != 0u) goto L_5BC9A;                 /* 0x05BC96 bmi.b $5bc9a */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 2u;                /* 0x05BC98 moveq #$2,d3 */

  L_5BC9A:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x62u); /* 0x05BC9A move.w $62(a4),d0 */
    switch ((uint16_t)r->d[0]) {                           /* 0x05BC9E jmp ([$5bca4,pc,d0.w*4]) */
    case 0: return sGl_5BCB4body(m, r);                    /* 0x05BCB4 */
    case 1: return sGl_5BCFAbody(m, r);                    /* 0x05BCFA */
    case 2: return -1;                                     /* 0x05BD78 (no capture reaches it yet, not counted) */
    case 3: return -1;                                     /* 0x05BDD4 (no capture reaches it yet, not counted) */
    default: return -1;
    }
}


/* ROM 0x05B4A0: timer decrement, angle step, else the next state 0x5B4D4. */
static int sGl_5B4A0body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);              /* 0x05B4A0 subq.w #$1,$60(a4) */
    wr16(m, a4 + 0x60u, w);
    if ((w & 0x8000u) != 0u) goto L_5B4C0;                 /* 0x05B4A4 bmi.b $5b4c0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Au); /* 0x05B4A6 move.w $6a(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu); /* 0x05B4AA move.w $6c(a4),d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u); /* 0x05B4AE move.b $42(a4),d2 */
    push_long(m, r, 0x05B4B8u);                            /* 0x05B4B2 jsr $4b6de.l */
    sGl_04B6DE(m, r);
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[0]);                /* 0x05B4B8 move.w d0,$6a(a4) */
    return sGl_5B712(m, r);                                /* 0x05B4BC bra.w $5b712 */
  L_5B4C0:
    wr32(m, a4 + 4u, 0x05B4D4u);                           /* 0x05B4C0 move.l #$5b4d4,$4(a4) */
    wr16(m, a4 + 0x62u, 1u);                               /* 0x05B4C8 move.w #$1,$62(a4) */
    wr16(m, a4 + 0x70u, 0x0500u);                          /* 0x05B4CE move.w #$500,$70(a4) */
    return sGl_5B4D4body(m, r);                            /* falls through to 0x5B4D4 */
}


/* ROM 0x05B4D4: while the object is still high, drift $68/$66 with 0x3A982. */
static int sGl_5B4D4body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if ((int32_t)rd32(m, a4 + 0x10u) <= 0x14000) goto L_5B520; /* 0x05B4D4 ; 0x05B4DC ble.b */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x68u); /* 0x05B4DE move.w $68(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0120u;           /* 0x05B4E2 move.w #$120,d1 */
    r->d[2] = 0x00000040u;                                 /* 0x05B4E6 moveq #$40,d2 */
    push_long(m, r, 0x05B4EEu);                            /* 0x05B4E8 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, a4 + 0x68u, (uint16_t)r->d[0]);                /* 0x05B4EE move.w d0,$68(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x66u); /* 0x05B4F2 move.w $66(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0140u;           /* 0x05B4F6 move.w #$140,d1 */
    r->d[2] = 0x00000040u;                                 /* 0x05B4FA moveq #$40,d2 */
    push_long(m, r, 0x05B502u);                            /* 0x05B4FC jsr $3a982.l */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, a4 + 0x66u, (uint16_t)r->d[0]);                /* 0x05B502 move.w d0,$66(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Au); /* 0x05B506 move.w $6a(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu); /* 0x05B50A move.w $6c(a4),d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u); /* 0x05B50E move.b $42(a4),d2 */
    push_long(m, r, 0x05B518u);                            /* 0x05B512 jsr $4b6de.l */
    sGl_04B6DE(m, r);
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[0]);                /* 0x05B518 move.w d0,$6a(a4) */
    return sGl_5B712(m, r);                                /* 0x05B51C bra.w $5b712 */
  L_5B520:
    wr32(m, a4 + 4u, 0x05B528u);                           /* 0x05B520 move.l #$5b528,$4(a4) */
    return sGl_5B528body(m, r);                            /* falls through to 0x5B528 */
}


/* ROM 0x05B528: slow drift of $68/$66 with 0x3A982, then 0x5B57C. */
static int sGl_5B528body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if ((int32_t)rd32(m, a4 + 0x10u) <= 0xA000) goto L_5B574; /* 0x05B528 ; 0x05B530 ble.b */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x68u); /* 0x05B532 move.w $68(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00A0u;           /* 0x05B536 move.w #$a0,d1 */
    r->d[2] = 0x00000058u;                                 /* 0x05B53A moveq #$58,d2 */
    push_long(m, r, 0x05B542u);                            /* 0x05B53C jsr $3a982.l */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, a4 + 0x68u, (uint16_t)r->d[0]);                /* 0x05B542 move.w d0,$68(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x66u); /* 0x05B546 move.w $66(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0180u;           /* 0x05B54A move.w #$180,d1 */
    r->d[2] = 0x00000040u;                                 /* 0x05B54E moveq #$40,d2 */
    push_long(m, r, 0x05B556u);                            /* 0x05B550 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, a4 + 0x66u, (uint16_t)r->d[0]);                /* 0x05B556 move.w d0,$66(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Au); /* 0x05B55A move.w $6a(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu); /* 0x05B55E move.w $6c(a4),d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u); /* 0x05B562 move.b $42(a4),d2 */
    push_long(m, r, 0x05B56Cu);                            /* 0x05B566 jsr $4b6de.l */
    sGl_04B6DE(m, r);
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[0]);                /* 0x05B56C move.w d0,$6a(a4) */
    return sGl_5B712(m, r);                                /* 0x05B570 bra.w $5b712 */
  L_5B574:
    wr32(m, a4 + 4u, 0x05B57Cu);                           /* 0x05B574 move.l #$5b57c,$4(a4) */
    return sGl_5B57Cbody(m, r);                            /* falls through to 0x5B57C */
}


/* ROM 0x05B57C: aim $68/$66 towards the landing and slow the vertical speed
 * (0x70 down by 0xC, floor 0x400). */
static int sGl_5B57Cbody(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t w;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00A0u;           /* 0x05B57C move.w #$a0,d1 */
    r->d[2] = 0x00000070u;                                 /* 0x05B580 moveq #$70,d2 */
    if (rd8(m, a4 + 0x68u) == 0x70u) goto L_5B5DC;         /* 0x05B582 cmp.b $68(a4),d2 ; 0x05B586 beq */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x68u); /* 0x05B588 move.w $68(a4),d0 */
    push_long(m, r, 0x05B592u);                            /* 0x05B58C jsr $3a982.l */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, a4 + 0x68u, (uint16_t)r->d[0]);                /* 0x05B592 move.w d0,$68(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x66u); /* 0x05B596 move.w $66(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0180u;           /* 0x05B59A move.w #$180,d1 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0080u;           /* 0x05B59E move.w #$80,d2 */
    push_long(m, r, 0x05B5A8u);                            /* 0x05B5A2 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, a4 + 0x66u, (uint16_t)r->d[0]);                /* 0x05B5A8 move.w d0,$66(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x6Au); /* 0x05B5AC move.w $6a(a4),d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x6Cu); /* 0x05B5B0 move.w $6c(a4),d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | 0x40u;             /* 0x05B5B4 move.b #$40,d2 */
    push_long(m, r, 0x05B5BEu);                            /* 0x05B5B8 jsr $4b6de.l */
    sGl_04B6DE(m, r);
    wr16(m, a4 + 0x6Au, (uint16_t)r->d[0]);                /* 0x05B5BE move.w d0,$6a(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x70u) - 0x000Cu);         /* 0x05B5C2 subi.w #$c,$70(a4) */
    wr16(m, a4 + 0x70u, w);
    if ((int16_t)w >= 0x0400) return sGl_5B712(m, r);      /* 0x05B5C8 ; 0x05B5CE bge.w $5b712 */
    wr16(m, a4 + 0x70u, 0x0400u);                          /* 0x05B5D2 move.w #$400,$70(a4) */
    return sGl_5B712(m, r);                                /* 0x05B5D8 bra.w $5b712 */

  L_5B5DC:
    wr32(m, a4 + 4u, 0x05B5E4u);                           /* 0x05B5DC move.l #$5b5e4,$4(a4) */
    if (rd32(m, a4 + 0x10u) != 0u) goto L_5B634;           /* 0x05B5E4 ; 0x05B5E8 bne.b $5b634 */
    wr32(m, a4 + 4u, 0x05B62Eu);                           /* 0x05B5EA move.l #$5b62e,$4(a4) */
    wr16(m, a4 + 0x60u, 6u);                               /* 0x05B5F2 move.w #$6,$60(a4) */
    wr16(m, a4 + 0x46u, 0x001Au);                          /* 0x05B5F8 move.w #$1a,$46(a4) */
    wr16(m, a4 + 0x68u, 0u);                               /* 0x05B5FE move.w #$0,$68(a4) */
    wr16(m, a4 + 0x6Au, (uint16_t)(rd16(m, a4 + 0x6Au) + 0x8000u)); /* 0x05B604 addi.w #$8000 */
    wr16(m, a4 + 0x38u, 0xC000u);                          /* 0x05B60A move.w #$c000,$38(a4) */
    wr16(m, a4 + 0x62u, 2u);                               /* 0x05B610 move.w #$2,$62(a4) */
    wr16(m, a4 + 0x6Eu, 0x0100u);                          /* 0x05B616 move.w #$100,$6e(a4) */
    r->d[0] = rd32(m, a4 + 0x8Cu);                         /* 0x05B61C move.l $8c(a4),d0 */
    if (r->d[0] == 0u) goto L_5B634;                       /* 0x05B620 beq.b $5b634 */
    r->a[1] = r->d[0];                                     /* 0x05B622 movea.l d0,a1 */
    wr8(m, r->a[1] + 0x36u, 0xFFu);                        /* 0x05B624 st.b $36(a1) */
    wr32(m, a4 + 0x8Cu, 0u);                               /* 0x05B628 clr.l $8c(a4) */
  L_5B634:
    w = (uint16_t)(rd16(m, a4 + 0x70u) - 0x0010u);         /* 0x05B634 subi.w #$10,$70(a4) */
    wr16(m, a4 + 0x70u, w);
    if ((int16_t)w >= 0x0300) return sGl_5B712(m, r);      /* 0x05B63A ; 0x05B640 bge.w $5b712 */
    wr16(m, a4 + 0x70u, 0x0300u);                          /* 0x05B644 move.w #$300,$70(a4) */
    return sGl_5B712(m, r);                                /* 0x05B64A bra.w $5b712 */

  /* 0x05B64E..0x05B6D0 is the separate continuation installed at $4(a4) =
   * 0x5B62E (landing table 0x5B6D2/0x5B6F2 and the $72 countdown); no capture
   * reaches it from these entries yet, so it is not translated here. */
}


int Gl_05B410(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint16_t w;

    wr32(m, a4 + 4u, 0x05B48Au);                           /* 0x05B410 move.l #$5b48a,$4(a4) */
    wr16(m, a4 + 0x38u, 0x4000u);                          /* 0x05B418 move.w #$4000,$38(a4) */
    wr16(m, a4 + 0x6Au, 0x4000u);                          /* 0x05B41E move.w #$4000,$6a(a4) */
    wr16(m, a4 + 0x70u, 0x0680u);                          /* 0x05B424 move.w #$680,$70(a4) */
    wr32(m, a4 + 0x1Cu, 0x00000680u);                      /* 0x05B42A move.l #$680,$1c(a4) */
    wr32(m, a4 + 0x84u, 0x00000680u);                      /* 0x05B432 move.l #$680,$84(a4) */
    wr32(m, a4 + 0x18u, 0u);                               /* 0x05B43A clr.l $18(a4) */
    wr32(m, a4 + 0x80u, 0u);                               /* 0x05B43E clr.l $80(a4) */
    wr32(m, a4 + 0x20u, 0u);                               /* 0x05B442 clr.l $20(a4) */
    wr32(m, a4 + 0x88u, 0u);                               /* 0x05B446 clr.l $88(a4) */
    wr16(m, a4 + 0x66u, 0u);                               /* 0x05B44A clr.w $66(a4) */
    wr16(m, a4 + 0x68u, 0u);                               /* 0x05B44E clr.w $68(a4) */
    r->d[0] = rd32(m, a4 + 0x10u);                         /* 0x05B452 move.l $10(a4),d0 */
    r->d[0] = r->d[0] + 0x00010000u;                       /* 0x05B456 addi.l #$10000,d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);           /* 0x05B45C asr.l #$8,d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)0xFF58u);     /* 0x05B45E muls.w #$ff58,d0 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                          /* 0x05B462 move.l d0,$c(a4) */
    wr16(m, a4 + 0x26u, 0xFF58u);                          /* 0x05B466 move.w #$ff58,$26(a4) */
    wr16(m, a4 + 0x60u, 0x0019u);                          /* 0x05B46C move.w #$19,$60(a4) */
    r->d[0] = 0u;                                          /* 0x05B472 moveq #$0,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x42u); /* 0x05B474 move.b $42(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
            | (uint32_t)(uint8_t)(((uint16_t)r->d[0] & 0xFFu) - 0x40u); /* 0x05B478 subi.b #$40,d0 */
    if ((int8_t)(r->d[0] & 0xFFu) < 0)                     /* 0x05B47C bpl.b $5b480 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u)
                | (uint32_t)(uint8_t)(0u - (uint16_t)(r->d[0] & 0xFFu)); /* 0x05B47E neg.b d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu); /* 0x05B480 move.w d0,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0]); /* 0x05B482 add.w d0,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
            | (uint32_t)(uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1]); /* 0x05B484 add.w d1,d0 */
    wr16(m, a4 + 0x6Cu, (uint16_t)r->d[0]);                /* 0x05B486 move.w d0,$6c(a4) */

    /* 0x05B48A */
    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);              /* 0x05B48A subq.w #$1,$60(a4) */
    wr16(m, a4 + 0x60u, w);
    if ((w & 0x8000u) == 0u) return sGl_5B712(m, r);       /* 0x05B48E bpl.w $5b712 */
    wr32(m, a4 + 4u, 0x05B4A0u);                           /* 0x05B492 move.l #$5b4a0,$4(a4) */
    wr16(m, a4 + 0x60u, 0x003Cu);                          /* 0x05B49A move.w #$3c,$60(a4) */
    return sGl_5B4A0body(m, r);                            /* falls through to 0x5B4A0 */
}
