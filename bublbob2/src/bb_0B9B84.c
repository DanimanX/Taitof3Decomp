/* ROM 0x0B9B84: spawn the "explosion" 4-effect burst: measure the distance
 * between two 16.16 positions (args pushed just above the entry SP), aim it,
 * then fill four 0x40-byte effects (0x0B035C allocator) with the angle table
 * values, this object's position and the shared angle/speed pair. The block is
 * entered by fall-through (its caller's movem frame is restored at 0x0B9C4C);
 * the capture's post state is taken at the rts 0x0B9C50. */
/* Stack fidelity: 0x0BDC16's d0-d4/a0-a2 save (a7-32..-4) and 0x0174FE's
 * d0-d2/a0 save inside 0x0B035C. */
#include "bb_auto.h"

/* 0x0B035C: take the first free 0x40-byte effect slot at A5-0x60B8 (stride
 * 0x40, 0x2B slots) through 0x0174FE and initialise its header; carry set
 * when no slot is free. (Not in bb_auto.h yet.) */
static int s_0B035C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3;

    push_long(m, r, r->a[5] - 0x60B8u);        /* 0x0B035C pea.l -$60b8(a5) */
    push_word(m, r, 0x0040u);                  /* 0x0B0360 move.w #$40,-(a7) */
    push_word(m, r, 0x002Bu);                  /* 0x0B0364 move.w #$2b,-(a7) */
    push_long(m, r, 0u);                       /* 0x0B0368 move.l #$0,-(a7) */
    push_long(m, r, 0x000B0374u);              /* 0x0B036E jsr 0x0174FE */
    wr32(m, r->a[7] - 16u, r->d[0]);           /* 0x0174FE movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] - 12u, r->d[1]);
    wr32(m, r->a[7] - 8u, r->d[2]);
    wr32(m, r->a[7] - 4u, r->a[0]);
    if (Bb_0174FE(m, r) < 0)
        return -1;
    a3 = rd32(m, r->a[7]);                     /* 0x0B0374 movea.l (a7),a3 */
    r->a[7] += 0xCu;                           /* 0x0B0376 lea $c(a7),a7 */
    r->a[3] = a3;
    if (a3 == 0u) {                            /* 0x0B037A cmpa.l #$0,a3 */
        r->sr |= 1u;                           /* 0x0B0382 ori.b #$1,ccr */
        r->a[7] += 4u;                         /* 0x0B0386 rts */
        return 0;
    }
    wr32(m, a3 + 0u, 0u);                      /* 0x0B0388 clr.l (a3) */
    wr8(m, a3 + 0u, 0x8Cu);                    /* 0x0B038A move.b #$8c,(a3) */
    wr16(m, a3 + 4u, 0u);                      /* 0x0B038E clr.w $4(a3) */
    wr32(m, a3 + 6u, 0u);                      /* 0x0B0392 clr.l $6(a3) */
    wr32(m, a3 + 0xAu, 0u);                    /* 0x0B0396 clr.l $a(a3) */
    wr8(m, a3 + 0xEu, 0u);                     /* 0x0B039A clr.b $e(a3) */
    wr16(m, a3 + 0x10u, 0u);                   /* 0x0B039E clr.w $10(a3) */
    wr16(m, a3 + 0x12u, 0xFE00u);              /* 0x0B03A2 move.w #$fe00,$12(a3) */
    wr8(m, a3 + 0x26u, 0u);                    /* 0x0B03A8 clr.b $26(a3) */
    r->sr &= ~1u;                              /* 0x0B03AC andi.b #$fe,ccr */
    r->a[7] += 4u;                             /* 0x0B03B0 rts */
    return 0;
}

int Bb_0B9B84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5], a3, v;
    uint16_t d0l, d1l;

    push_long(m, r, 0x000B9B8Au);              /* 0x0B9B84 jsr 0x0BDC16 */
    wr32(m, r->a[7] - 32u, r->d[0]);           /* 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) */
    wr32(m, r->a[7] - 28u, r->d[1]);
    wr32(m, r->a[7] - 24u, r->d[2]);
    wr32(m, r->a[7] - 20u, r->d[3]);
    wr32(m, r->a[7] - 16u, r->d[4]);
    wr32(m, r->a[7] - 12u, r->a[0]);
    wr32(m, r->a[7] - 8u, r->a[1]);
    wr32(m, r->a[7] - 4u, r->a[2]);
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + 4u); /* 0x0B9B8A move.w $4(a7),d0 */
    r->a[7] += 0x16u;                          /* 0x0B9B8E adda.w #$16,a7 */
    v = r->d[0] >> 8;                          /* 0x0B9B92 lsr.l #$8,d0 */
    r->d[0] = v & 0xFFu;                       /* 0x0B9B94 andi.w #$ff,d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu); /* 0x0B9B98 move.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | ((r->d[1] & 0xFFFFu) >> 3); /* 0x0B9B9A lsr.w #$3,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) |      /* 0x0B9B9C move.w $128(a16,d1.w*2),d1 */
              rd16(m, 0x0B9CC6u + (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu) * 2u);

    d0l = (uint16_t)(r->d[0] & 0xFFFFu);
    d1l = (uint16_t)(r->d[1] & 0xFFFFu);
    push_word(m, r, d0l);                      /* 0x0B9BA2 move.w d0,-(a7) */
    push_word(m, r, d1l);                      /* 0x0B9BA4 move.w d1,-(a7) */
    push_long(m, r, 0u);                       /* 0x0B9BA6 move.l #$0,-(a7) */
    push_long(m, r, 0u);                       /* 0x0B9BAC move.l #$0,-(a7) */
    push_long(m, r, 0x000B9BB8u);              /* 0x0B9BB2 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, a5 + 0x6E28u, rd32(m, r->a[7] + 4u)); /* 0x0B9BB8 move.l $4(a7),$6e28(a5) */
    r->d[2] = rd32(m, r->a[7]);                /* 0x0B9BBE move.l (a7),d2 */
    r->a[7] += 0xCu;                           /* 0x0B9BC0 adda.w #$c,a7 */
    if ((r->d[0] & 0xFFu) >= 0x80u)            /* 0x0B9BC4 cmpi.b #$80,d0 ; bcs */
        r->d[2] = 0u;                          /* 0x0B9BCA clr.l d2 */
    wr32(m, a5 + 0x6E2Cu, r->d[2]);            /* 0x0B9BCC move.l d2,$6e2c(a5) */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 3u;    /* 0x0B9BD0 move.w #$3,d7 */
    for (;;) {
        push_long(m, r, 0x000B9BDEu);          /* 0x0B9BD4 jsr 0x0B035C */
        if (s_0B035C(m, r) < 0)
            return -1;
        if (!(r->sr & 1u)) {                   /* 0x0B9BDA bcs */
            a3 = r->a[3];
            wr8(m, a3 + 2u, (uint8_t)(rd8(m, a3 + 2u) | 0x40u)); /* 0x0B9BDE bset.b #6 */
            wr8(m, a3 + 3u, (uint8_t)(rd8(m, a3 + 3u) | 0x40u)); /* 0x0B9BE4 bset.b #6 */
            wr16(m, a3 + 4u,                  /* 0x0B9BEA move.w $d2(a16,d7.w*2),$4(a3) */
                 rd16(m, 0x0B9CBEu + (uint32_t)(int32_t)(int16_t)(r->d[7] & 0xFFFFu) * 2u));
            wr8(m, a3 + 0x27u,                /* 0x0B9BF2 move.b $ff5a(a16,d7.w),$27(a3) */
                rd8(m, 0x0B9B4Eu + (uint32_t)(int32_t)(int16_t)(r->d[7] & 0xFFFFu)));
            wr8(m, a3 + 0x26u, 0u);            /* 0x0B9BFA move.b #$0,$26(a3) */
            wr16(m, a3 + 0x18u, 0x6C6Cu);      /* 0x0B9C00 move.w #$6c6c,$18(a3) */
            wr16(m, a3 + 0x16u, 0u);           /* 0x0B9C06 clr.w $16(a3) */
            wr32(m, a3 + 0x34u, rd32(m, r->a[7] + 0x22u)); /* 0x0B9C0A move.l $22(a7),$34(a3) */
            wr8(m, a3 + 0x14u, rd8(m, r->a[7] + 0x19u));   /* 0x0B9C10 move.b $19(a7),$14(a3) */
            wr8(m, a3 + 0x22u, 7u);            /* 0x0B9C16 move.b #$7,$22(a3) */
            wr8(m, a3 + 0xEu, 0u);             /* 0x0B9C1C clr.b $e(a3) */
            wr32(m, a3 + 6u, rd32(m, r->a[7] + 0x1Eu));    /* 0x0B9C20 move.l $1e(a7),$6(a3) */
            wr32(m, a3 + 0xAu, rd32(m, r->a[7] + 0x1Au));  /* 0x0B9C26 move.l $1a(a7),$a(a3) */
            wr16(m, a3 + 0xAu, (uint16_t)(rd16(m, a3 + 0xAu) - 8u)); /* 0x0B9C2C subq.w #$8,$a(a3) */
            wr32(m, a3 + 0x2Cu, rd32(m, a5 + 0x6E28u));    /* 0x0B9C30 */
            wr32(m, a3 + 0x28u, rd32(m, a5 + 0x6E2Cu));    /* 0x0B9C36 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7] + 0x1Au); /* 0x0B9C3C move.w $1a(a7),d1 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) |
                      (uint16_t)((r->d[1] & 0xFFFFu) - 0x10u);         /* 0x0B9C40 subi.w #$10,d1 */
            push_long(m, r, 0x000B9C48u);      /* 0x0B9C44 bsr.w 0x0B9C52 */
            if (Bb_0B9C52(m, r) < 0)
                return -1;
        }
        r->d[7] = (r->d[7] & 0xFFFF0000u) |      /* 0x0B9C48 dbra d7,$0B9BD4 */
                  (uint16_t)((r->d[7] & 0xFFFFu) - 1u);
        if ((r->d[7] & 0xFFFFu) == 0xFFFFu)
            break;
    }
    r->d[0] = rd32(m, sp + 0x16u);             /* 0x0B9C4C movem.l (a7)+,d0-d1/d7/a0/a3 */
    r->d[1] = rd32(m, sp + 0x1Au);
    r->d[7] = rd32(m, sp + 0x1Eu);
    r->a[0] = rd32(m, sp + 0x22u);
    r->a[3] = rd32(m, sp + 0x26u);
    r->a[7] = sp + 0x2Au;                      /* capture post is the rts 0x0B9C50 */
    return 0;
}
