/* ROM 0x05BD78: draw shadow and projected sprite for object A4, then update playfield bounds and collision via 0x05BE3A. */
#include "gl_auto.h"

/* 0x0308A4 (no capture reaches it yet, not counted): set the byte at A1 + D1.b*0x1C0 for every set bit D1 of D0 below D2.b. */
static void sGl_0308A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint8_t d1 = 0;

    do {
        if (((r->d[0] >> (d1 & 31u)) & 1u) != 0u)      /* 0x0308A6 btst.l d1,d0 ; 0x0308A8 beq */
            wr8(m, a1, 0xFFu);                         /* 0x0308AA st.b (a1) */
        a1 += 0x1C0u;                                  /* 0x0308AC lea.l $1c0(a1),a1 */
        r->a[1] = a1;
        d1 = (uint8_t)(d1 + 1u);                       /* 0x0308B0 addq.w #$1,d1 */
        r->d[1] = set_word(r->d[1], d1);
    } while ((uint16_t)d1 < ((uint16_t)r->d[2] & 0xFFu)); /* 0x0308B4 bcs.b $308a6 */
    r->a[7] += 4u;                                     /* 0x0308B6 rts */
}

/* 0x030880 (no capture reaches it yet, not counted): release the object's collision layers in A5+0x464A and A5+0x544A. */
static int sGl_030880(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[4] + 0x3Cu;

    r->a[0] = a0;                                      /* 0x030880 lea.l $3c(a4),a0 */
    r->d[2] = 8u;                                      /* 0x030884 moveq #$8,d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);    /* 0x030886 move.b (a0),d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                     /* 0x030888 beq.b $30892 */
        r->a[1] = r->a[5] + 0x464Au;                   /* 0x03088A lea.l $464a(a5),a1 */
        push_long(m, r, 0x030892u);                    /* 0x03088E jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 2u); /* 0x030892 move.b $2(a0),d0 */
    if ((r->d[0] & 0xFFu) != 0u) {                     /* 0x030896 beq.b $308a0 */
        r->a[1] = r->a[5] + 0x544Au;                   /* 0x030898 lea.l $544a(a5),a1 */
        push_long(m, r, 0x0308A0u);                    /* 0x03089C jsr $308a4(pc) */
        sGl_0308A4(m, r);
    }
    wr32(m, a0, 0u);                                   /* 0x0308A0 clr.l (a0) */
    r->a[7] += 4u;                                     /* 0x0308A2 rts */
    return 0;
}

/* Shared tail 0x05BE3A */
static int sGl_5BE3A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0x41u) == 1u) goto L_5BE6E;        /* 0x05BE3A cmpi.b #$1,$41(a4) ; 0x05BE40 beq */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0x4000) goto L_5BE90; /* 0x05BE42 cmpi.l #$4000 ; 0x05BE4A bge */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x05BE4C movem.w $24(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x88u)); /* 0x05BE52 addi.w #$88,d0 */
    if ((uint16_t)r->d[0] > 0x0110u) goto L_5BE64;     /* 0x05BE56 cmpi.w #$110 ; 0x05BE5A bhi */
    if ((int16_t)r->d[1] > (int16_t)0xFF20u) {         /* 0x05BE5C cmpi.w #$ff20,d1 ; 0x05BE60 bgt */
        goto L_5BE90;
    }
  L_5BE64:
    push_long(m, r, 0x05BE6Au);                        /* 0x05BE64 jsr $30880 */
    if (sGl_030880(m, r) < 0) return -1;
    wr16(m, a4, 0u);                                   /* 0x05BE6A clr.w (a4) */
    r->a[7] += 4u;                                     /* 0x05BE6C rts */
    return 0;

  L_5BE6E:
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x05BE6E movem.w $24(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x00D0u)); /* 0x05BE74 addi.w #$d0,d0 */
    if ((uint16_t)r->d[0] > 0x01A0u) goto L_5BE86;     /* 0x05BE78 cmpi.w #$1a0 ; 0x05BE7C bhi */
    if ((int16_t)r->d[1] > 0x0110) goto L_5BE86;       /* 0x05BE7E cmpi.w #$110,d1 ; 0x05BE82 bgt */
    r->a[7] += 4u;                                     /* 0x05BE84 rts */
    return 0;
  L_5BE86:
    push_long(m, r, 0x05BE8Cu);                        /* 0x05BE86 jsr $30880 */
    if (sGl_030880(m, r) < 0) return -1;
    wr16(m, a4, 0u);                                   /* 0x05BE8C clr.w (a4) */
    r->a[7] += 4u;                                     /* 0x05BE8E rts */
    return 0;

  L_5BE90:
    if (rd8(m, a4 + 0x64u) != 0u) {                    /* 0x05BE90 tst.b $64(a4) ; 0x05BE94 bne */
        r->a[7] += 4u;                                 /* 0x05BEB0 rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)                     /* 0x05BE96 tst.l $10(a4) ; 0x05BE9A bne */
        return Gl_030738(m, r);                        /* 0x05BE9C jmp $30738.l */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x05BEA2 move.b $44(a4),d4 */
    r->d[2] = set_word(r->d[2], 4u);                   /* 0x05BEA6 move.w #$4,d2 */
    return Gl_03058A(m, r);                            /* 0x05BEAA jmp $3058a.l */
}

int Gl_05BD78(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    r->d[5] = (uint32_t)rd8(m, a4 + 0x6Fu);            /* 0x05BD78..05BD7A moveq #$0,d5 ; move.b $6f(a4),d5 */
    r->a[0] = 0x000C2842u;                             /* 0x05BD7E lea.l $c2842.l,a0 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[3]);    /* 0x05BD84 move.w d3,d6 */
    if (rd8(m, a4 + 0x6Eu) != 0u)                      /* 0x05BD86 tst.b $6e(a4) ; 0x05BD8A beq */
        r->a[0] = 0x000C28A2u;                         /* 0x05BD8C lea.l $c28a2.l,a0 */

    r->d[0] = rd32(m, a4 + 0x08u);                     /* 0x05BD92 movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x0005BD9Eu);                      /* 0x05BD98 jsr $2ace0.l */
    if (Gl_02ACE0(m, r) < 0)
        return -1;

    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);    /* 0x05BD9E move.w d6,d3 */
    r->d[0] = rd32(m, a4 + 0x08u);                     /* 0x05BDA0 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);                     /* 0x05BDA6 move.l $10(a4),d2 */
    if (r->d[2] == 0u) {                               /* 0x05BDAA bne.b $5bdc0 */
        push_long(m, r, 0x0005BDB2u);                  /* 0x05BDAC jsr $2db44.l */
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x0005BDC6u);                  /* 0x05BDC0 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);            /* 0x05BDB2/05BDC6 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);              /* 0x05BDB8/05BDCC move.b d4,$44(a4) */
    return sGl_5BE3A(m, r);                            /* 0x05BDBC/05BDD0 bra.w $5be3a */
}
