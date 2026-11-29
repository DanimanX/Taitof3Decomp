/* ROM 0x0C8142: arm the "ending" screen.  It raises the two ready flags at
 * A5-0x85E / A5+0x1BF2, clears A5+0x1C72, pushes the sound command 0x1CF (or
 * 0x1C1 when A5+0x1C38 is set) through 0x3136 when bit 0 of A5-0x7854 is set,
 * then blits the 0x5D0AA tile block into 0x616000 with 0x0C66BC, seeds the
 * A5+0x1C60..0x1C6C view/scroll block, queues the 0xC765C table record through
 * 0x0C58 and re-arms at 0x0C81F8. */
#include "ea_auto.h"

/* ROM 0x0C66BC: expand the 2D descriptor at the source: a word height, a long
 * holding the inner count in its low word and the row count in its high word,
 * then long pixels written to buffer + ((D1 & 0x1F) << 8 | (D0 & 0x3F) << 2)
 * xored with the mask taken from the frame's +0x10 word. */
static void sub_0C66BC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];                /* frame starts at sp+4 */
    uint32_t sv_d[7], sv_a[2], i;
    uint32_t a0, a1, d0, d1, d2, d3, d4, d5, d6;
    uint16_t inner, outer;

    for (i = 0; i < 7; i++)                     /* 0x0C66BC movem.l d0-d6/a0-a1 */
        sv_d[i] = r->d[i];
    sv_a[0] = r->a[0];
    sv_a[1] = r->a[1];

    a0 = rd32(m, sp + 4u);                      /* 0x0C66C0 movea.l 0x28(a7),a0 */
    a1 = rd32(m, sp + 8u);                      /* 0x0C66C4 movea.l 0x2C(a7),a1 */
    d1 = (r->d[1] & 0xFFFF0000u) | rd16(m, sp + 14u);   /* 0x0C66C8 */
    d6 = rd32(m, sp + 16u) & 0x03FF0000u;       /* 0x0C66CC move.l 0x34(a7),d6 ; andi.l */
    d3 = (r->d[3] & 0xFFFF0000u) | rd16(m, a0); /* 0x0C66D6 move.w (a0)+,d3 */
    a0 += 2u;
    d2 = rd32(m, a0);                           /* 0x0C66D8 move.l (a0),d2 */
    d2 = (d2 & 0xFFFF0000u) | rd16(m, a0);      /* 0x0C66DA move.w (a0)+,d2 */
    a0 += 2u;
    d2 = d2 - 0x00010001u;                      /* 0x0C66DC subi.l #0x10001,d2 */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 1u);   /* 0x0C66E2 subq.w #1,d3 */
    outer = (uint16_t)d3;

    for (;;) {                                  /* 0x0C66E4 */
        d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, sp + 12u);      /* 0x0C66E4 */
        d4 = 0u;                                /* 0x0C66E8 moveq #0,d4 */
        /* 0x0C66EA bfins d1,d4{19:5}: D1's low 5 bits into D4 bits 12..8 */
        d4 = (d4 & ~0x1F00u) | ((d1 & 0x1Fu) << 8);
        inner = (uint16_t)d2;
        for (;;) {                              /* 0x0C66EE */
            /* 0x0C66EE bfins d0,d4{24:6}: D0's low 6 bits into D4 bits 7..2 */
            d4 = (d4 & ~0x00FCu) | ((d0 & 0x3Fu) << 2);
            d5 = rd32(m, a0);                   /* 0x0C66F2 move.l (a0)+,d5 */
            a0 += 4u;
            d5 ^= d6;                           /* 0x0C66F4 eor.l d6,d5 */
            /* 0x0C66F6 move.l d5,(a1,d4.w) */
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4, d5);
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + 1u);   /* 0x0C66FA */
            inner = (uint16_t)(inner - 1u);     /* 0x0C66FC dbra d2 */
            if (inner == 0xFFFFu)
                break;
        }
        /* 0x0C6700 move.l d2,d0 ; 0x0C6702 swap d0 ; 0x0C6704 move.w d0,d2 */
        d2 = (d2 & 0xFFFF0000u) | ((d2 >> 16) & 0xFFFFu);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + 1u);  /* 0x0C6706 */
        outer = (uint16_t)(outer - 1u);         /* 0x0C6708 dbra d3 */
        if (outer == 0xFFFFu)
            break;
    }
    for (i = 0; i < 7; i++)                     /* 0x0C670C movem.l (a7)+ */
        r->d[i] = sv_d[i];
    r->a[0] = sv_a[0];
    r->a[1] = sv_a[1];
    r->a[7] = sp + 4u;                          /* 0x0C6710 rts */
}

/* ROM 0x000C58: queue a long record (A0 = table, D0 = id word, D1 = arg word)
 * in the 0x416000 ring whose count lives at 0x417240 (32 entries of 8 bytes);
 * returns 0, or -1 when the ring is full. */
static void sub_000C58(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a6 = r->a[7] - 4u;           /* 0x000C5C link.w a6,#0 */
    uint32_t d0, d1, d2, a0, a2;

    /* 0x000C58 ori.w #0x700,sr raises the interrupt mask only */
    /* 0x000C60 movem.l d1-d2/a0/a2,-(a7): A2 first, then A0, D2, D1 */
    wr32(m, a6 - 16u, r->a[2]);
    wr32(m, a6 - 12u, r->a[0]);
    wr32(m, a6 - 8u, r->d[2]);
    wr32(m, a6 - 4u, r->d[1]);

    a0 = rd32(m, a6 + 8u);                      /* 0x000C64 movea.l 8(a6),a0 */
    d0 = rd32(m, a6 + 0x0Cu);                   /* 0x000C68 move.l 0xC(a6),d0 */
    d1 = rd32(m, a6 + 0x10u);                   /* 0x000C6C move.l 0x10(a6),d1 */
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, 0x00417240u);   /* 0x000C70 */
    if ((int16_t)d2 >= 0x30)                    /* 0x000C76 cmpi.w #0x30 ; 0x000C7A bge */
        goto l00CAC;
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 << 3);   /* 0x000C7C lsl.w #3 */
    a2 = 0x00416000u;                           /* 0x000C7E lea 0x416000,a2 */
    a2 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2;            /* 0x000C84 adda.w d2,a2 */
    wr16(m, a2, (uint16_t)d1);                  /* 0x000C86 move.w d1,(a2) */
    wr32(m, a2 + 2u, a0);                       /* 0x000C88 move.l a0,2(a2) */
    wr16(m, a2 + 6u, (uint16_t)d0);             /* 0x000C8C move.w d0,6(a2) */
    wr16(m, 0x00417242u, 2u);                   /* 0x000C90 */
    wr16(m, 0x00417240u, (uint16_t)(rd16(m, 0x00417240u) + 1u));   /* 0x000C98 */
    d0 = 0u;                                    /* 0x000C9E moveq #0,d0 */
    goto l00CA0;

l00CAC:                                         /* 0x000CAC moveq #-1,d0 */
    d0 = 0xFFFFFFFFu;

l00CA0:                                         /* 0x000CA0 movem.l (a7)+ */
    r->a[2] = rd32(m, a6 - 16u);
    r->a[0] = rd32(m, a6 - 12u);
    r->d[2] = rd32(m, a6 - 8u);
    r->d[1] = rd32(m, a6 - 4u);
    r->d[0] = d0;
    r->a[7] = a6 + 4u;                          /* unlk + rts (andi.w sr only) */
}

/* ROM 0x003178: play the sound named by the record's first byte (masked to 7
 * bits) if A5-0x7EAC still holds it, clearing the slot and pumping two 0x2E8C
 * blocks of 4 bytes each. */
static void sub_003178(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d2, a2;

    d0 = (r->d[0] & 0xFFFF0000u) | rd8(m, a0);         /* 0x003178 moveq #0,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint8_t)((uint8_t)d0 & 0x7Fu);   /* 0x00317C */
    a2 = a5 - 0x7EACu;                                  /* 0x003180 */
    d2 = (r->d[2] & 0xFFFF0000u) | rd8(m, a2 + (uint32_t)(uint16_t)d0);   /* 0x003184 */
    if ((uint8_t)d2 == 0u)                              /* 0x003188 beq 0x31AE */
        return;
    wr8(m, a2 + (uint32_t)(uint16_t)d0, 0u);            /* 0x00318A clr.b */
    a2 = a5 - 0x7E2Cu;                                  /* 0x00318E */
    wr16(m, a2, 0x0486u);                               /* 0x003192 */
    a2 += 2u;
    wr8(m, a2, (uint8_t)d2);                            /* 0x003196 */
    a2 += 1u;
    wr8(m, a2, 0u);                                     /* 0x003198 */
    push_long(m, r, 0x00319Cu);                         /* 0x00319C bsr 0x2E8C */
    Ea_002E8C(m, r);
    a2 = a5 - 0x7E2Cu;                                  /* 0x0031A0 */
    wr16(m, a2, 0x0382u);                               /* 0x0031A4 */
    a2 += 2u;
    wr8(m, a2, (uint8_t)d2);                            /* 0x0031A8 */
    push_long(m, r, 0x0031AAu);                         /* 0x0031AA bsr 0x2E8C */
    Ea_002E8C(m, r);
    r->d[0] = d0;
    r->d[2] = d2;
}

/* ROM 0x0031B0: play the entry named by the record's first two bytes
 * (index-1) << 3 | byte 2, once, when both A5+0x9EAE and A5+0x9E8F flag it. */
static void sub_0031B0(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, a2, a3;

    d0 = (r->d[0] & 0xFFFF0000u) | rd8(m, a0);         /* 0x0031B0 moveq #0,d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u);   /* 0x0031B4 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 3);   /* 0x0031B8 asl.w #3 */
    /* 0x0031BA add.b 2(a0),d0 keeps D0's bits 15..8 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u));
    /* 0x0031BE lea 0x9EAE(a5,d0.w*2),a3 */
    a3 = a5 + 0x9EAEu + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2);
    if (rd16(m, a3) == 0u)                              /* 0x0031C4 tst.w (a3) */
        return;
    a2 = a5 + 0x9E8Fu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;  /* 0x0031C8 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);               /* 0x0031CE move.b (a2),d0 */
    if ((uint8_t)d0 == 0u)                              /* 0x0031D0 beq 0x31EA */
        return;
    wr16(m, a3, 0u);                                    /* 0x0031D2 clr.w (a3) */
    wr8(m, a2, 0u);                                     /* 0x0031D4 clr.b (a2) */
    a2 = a5 - 0x7E2Cu;                                  /* 0x0031D6 */
    wr16(m, a2, 0x058Fu);                               /* 0x0031DA */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                             /* 0x0031DE move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                        /* 0x0031E0 */
    a2 += 1u;
    wr8(m, a2, (uint8_t)d0);                            /* 0x0031E4 move.b d0,(a2)+ */
    push_long(m, r, 0x0031E6u);                         /* 0x0031E6 bsr 0x2E8C */
    Ea_002E8C(m, r);
    r->d[0] = d0;
}

/* ROM 0x003136: run the sound command record A5-0x7EB4[arg] through the
 * 0x316E offset table; the handler may advance D1, which is then doubled back
 * into the 0xC00000 port at +0x480. */
static void sub_003136(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t sv_d[3], sv_a[4], i;
    uint32_t d0, d1, a0, a1, target;

    for (i = 0; i < 3; i++)                     /* 0x003136 movem.l d0-d2/a0-a3 */
        sv_d[i] = r->d[i];
    for (i = 0; i < 4; i++)
        sv_a[i] = r->a[i];

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, sp + 4u);   /* 0x00313A move.w 0x20(a7),d0 */
    a1 = 0x00C00000u;                           /* 0x00313E lea 0xC00000,a1 */
    d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, a1 + 0x480u) >> 1);   /* 0x003144 */
    a0 = rd32(m, a5 - 0x7EB4u);                 /* 0x00314A */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4));   /* 0x00314E */
    d0 = (r->d[0] & 0xFFFF0000u) | rd8(m, a0);  /* 0x003152 moveq #0,d0 ; 0x003154 */
    a0 += 1u;
    /* 0x003156 move.w 0x316E(pc,d0.w*2),d0 then 0x00315E jsr 0x316E(pc,d0.w) */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x0000316Eu + (uint32_t)((uint16_t)d0 * 2));
    target = 0x0000316Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    r->a[1] = a1;
    r->d[1] = d1;                               /* live D1 for the handler's 0x2E8C */
    if (target == 0x00003178u) {
        sub_003178(m, r, a0);
    } else if (target == 0x000031B0u) {
        sub_0031B0(m, r, a0);
    }
    /* 0x0031EC is a bare rts: entries 3 and 4 do nothing */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
    /* 0x003162 add.w d1,d1 ; 0x003164 move.w d1,0x480(a1) */
    wr16(m, a1 + 0x480u, (uint16_t)d1);
    for (i = 0; i < 3; i++)
        r->d[i] = sv_d[i];
    for (i = 0; i < 4; i++)
        r->a[i] = sv_a[i];
    r->a[7] = sp + 4u;                          /* 0x00316C rts */
}

int Ea_0C8142(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t sp0;

    wr8(m, a5 - 0x85Eu, 0xFFu);                 /* 0x0C8142 st.b -0x85E(a5) */
    wr8(m, a5 + 0x1BF2u, 0xFFu);                /* 0x0C8146 st.b 0x1BF2(a5) */
    wr16(m, a5 + 0x1C72u, 0xFFFFu);             /* 0x0C814A */

    /* 0x0C8150 btst.b #0,-0x7854(a5) ; 0x0C8156 beq 0x0C8178 */
    if ((rd8(m, a5 - 0x7854u) & 0x01u) != 0u) {
        if (rd16(m, a5 + 0x1C38u) == 0u) {      /* 0x0C8158 tst.w ; 0x0C815C bne */
            push_word(m, r, 0x01CFu);           /* 0x0C815E */
            push_long(m, r, 0x000C8168u);       /* 0x0C8162 jsr 0x3136 */
            sub_003136(m, r);
            r->a[7] += 2u;                      /* 0x0C8168 addq.l #2,a7 */
        } else {
            push_word(m, r, 0x01C1u);           /* 0x0C816C */
            push_long(m, r, 0x000C8176u);       /* 0x0C8170 jsr 0x3136 */
            sub_003136(m, r);
            r->a[7] += 2u;                      /* 0x0C8176 */
        }
    }

    /* 0x0C8178..0x0C818A: 0xF8, 0x1B, 0x1F, dest 0x616000, source 0x5D0AA */
    push_word(m, r, 0x00F8u);
    push_word(m, r, 0x001Bu);
    push_word(m, r, 0x001Fu);
    push_long(m, r, 0x00616000u);
    push_long(m, r, 0x0005D0AAu);
    push_long(m, r, 0x000C8194u);               /* 0x0C8190 bsr 0x0C66BC */
    sub_0C66BC(m, r);
    r->a[7] += 0x0Eu;                           /* 0x0C8194 lea 0xE(a7),a7 */

    wr16(m, a5 + 0x1C60u, 0x02A8u);             /* 0x0C8198 */
    wr32(m, a5 + 0x1C64u, 0xFFFC9000u);         /* 0x0C819E */
    wr32(m, a5 + 0x1C68u, 0x00000600u);         /* 0x0C81A6 */
    wr32(m, a5 + 0x1C6Cu, 0x00000600u);         /* 0x0C81AE */
    wr16(m, a5 + 0x1C5Eu, 0xFFFFu);             /* 0x0C81B6 */
    wr16(m, a5 + 0x1C52u, 0x0001u);             /* 0x0C81BC */
    wr16(m, a5 + 0x1C5Cu, 0x0001u);             /* 0x0C81C2 */
    wr16(m, a5 + 0x1C5Au, 0x0240u);             /* 0x0C81C8 */

    /* 0x0C81CE..0x0C81E0: queue 0xC765C with id 0x3E00 and arg 0x20 */
    sp0 = r->a[7];
    push_long(m, r, 0x00000020u);
    push_long(m, r, 0x00003E00u);
    push_long(m, r, 0x000C765Cu);
    push_long(m, r, 0x000C81E6u);               /* 0x0C81E0 jsr 0x0C58 */
    sub_000C58(m, r);
    r->a[7] = sp0;                              /* 0x0C81E6 lea 0xC(a7),a7 */

    /* 0x0C81EA addq.w #1,0x1C46(a5) ; 0x0C81EE move.l #0xC81F8,0x1C42(a5) */
    wr16(m, a5 + 0x1C46u, (uint16_t)(rd16(m, a5 + 0x1C46u) + 1u));
    wr32(m, a5 + 0x1C42u, 0x000C81F8u);
    r->a[7] += 4u;                              /* 0x0C81F6 rts */
    return 0;
}
