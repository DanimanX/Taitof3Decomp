/* ROM 0x04412C: task that animates both players' bars (two little state machines in a stack frame) until one value reaches 0xC8. */
#include "kk_auto.h"

/* ROM 0x0441B4: draw with attribute 0x410 via 0x003E3C (D4 high word keeps the old low word). */
static int sub_0441B4(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = set_word(r->d[4], 0u);                               /* 0x0441B4 clr.w d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x0441B6 swap d4 */
    r->d[4] = set_word(r->d[4], 0x0410u);                          /* 0x0441B8 move.w #$410,d4 */
    push_long(m, r, 0x000441C0u);                                  /* 0x0441BC jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0)
        return -1;
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x0441C0 swap d4 */
    r->a[7] += 4u;                                                 /* 0x0441C2 rts */
    return 0;
}

/* ROM 0x04419A: add value/10 to D0 and draw with attribute 0x400 via 0x003E3C. */
static int sub_04419A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t v = rd16(m, r->a[6] + 4u);                            /* 0x04419A moveq ; 0x04419C move.w $4(a6),d1 */
    r->d[1] = ((v % 10u) << 16) | (v / 10u);                       /* 0x0441A0 divu.w #$a,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[1]));    /* 0x0441A4 add.w d1,d0 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x0441A6 swap d4 */
    r->d[4] = set_word(r->d[4], 0x0400u);                          /* 0x0441A8 move.w #$400,d4 */
    push_long(m, r, 0x000441B0u);                                  /* 0x0441AC jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0)
        return -1;
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                   /* 0x0441B0 swap d4 */
    r->a[7] += 4u;                                                 /* 0x0441B2 rts */
    return 0;
}

/* ROM 0x0441C4: move the shown value $4(a6) toward the target $ec(a2) by 5, spawning a sound task once when it passes 0xC8. */
static int sub_0441C4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6, d1;

    d6 = rd16(m, r->a[2] + 0xECu);                                 /* 0x0441C4 move.w $ec(a2),d6 */
    d1 = rd16(m, r->a[6] + 4u);                                    /* 0x0441C8 move.w $4(a6),d1 */
    if (d6 > 0x00C8u) {                                            /* 0x0441CC cmpi.w ; bls */
        d6 = 0x00C8u;                                              /* 0x0441D2 move.w #$c8,d6 */
        wr16(m, r->a[2] + 0xECu, d6);                              /* 0x0441D6 */
        if (rd8(m, r->a[6] + 0x10u) == 0u) {                       /* 0x0441DA tst.b ; bne */
            wr8(m, r->a[6] + 0x10u, 0xFFu);                        /* 0x0441E0 st.b */
            push_long(m, r, rd32(m, 0x0004421Cu +
                      (uint32_t)((int32_t)(int16_t)r->d[7] * 4))); /* 0x0441E4 move.l $4421c(pc,d7.w*4),-(a7) */
            push_word(m, r, 3u);                                   /* 0x0441EC move.w #$3,-(a7) */
            r->d[6] = set_word(r->d[6], d6);
            r->d[1] = set_word(r->d[1], d1);
            push_long(m, r, 0x000441F4u);                          /* 0x0441F0 jsr $cdc.w */
            if (Kk_000CDC(m, r) < 0)
                return -1;
            r->a[7] += 6u;                                         /* 0x0441F4 addq.l #$6,a7 */
            d6 = (uint16_t)r->d[6];
            d1 = (uint16_t)r->d[1];
        }
    }
    r->d[6] = set_word(r->d[6], d6);
    if (d1 != d6) {                                                /* 0x0441F6 cmp.w d6,d1 ; beq */
        if ((int16_t)d1 < (int16_t)d6) {                           /* 0x0441FA blt */
            d1 = (uint16_t)(d1 + 5u);                              /* 0x04420E addq.w #$5,d1 */
            if (d1 > d6)                                           /* 0x044210 cmp.w ; bls */
                d1 = d6;                                           /* 0x044214 move.w d6,d1 */
        } else {
            wr8(m, r->a[6] + 0x10u, 0u);                           /* 0x0441FC sf.b */
            d1 = (uint16_t)(d1 - 5u);                              /* 0x044200 subq.w #$5,d1 */
            if ((int16_t)d1 < (int16_t)d6)                         /* 0x044202 cmp.w ; bge */
                d1 = d6;                                           /* 0x044206 move.w d6,d1 */
        }
        wr16(m, r->a[6] + 4u, d1);                                 /* 0x044208 / 0x044216 */
    }
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                                 /* rts */
    return 0;
}

static void load_regs(const f3mem_t *m, f3regs_t *r)               /* movem.w $6(a6),d0/d2-d3/d5 */
{
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] + 6u);
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] + 8u);
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] + 10u);
    r->d[5] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[6] + 12u);
}

/* One step of the per-player state machine called through (a6). */
static int state_step(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t fn = rd32(m, a6);
    uint16_t w;

    if (fn == 0x000442B0u) {
        uint32_t d7x = (uint32_t)((int32_t)(int16_t)r->d[7] * 2);
        wr32(m, a6, 0x000442E6u);                                  /* 0x0442B0 */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);            /* 0x0442B6 move.w d7,d0 */
        if (rd16(m, 0x001FFFFEu) != 1u)                            /* 0x0442B8 cmpi.w ; beq */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 2u)); /* 0x0442C2 addq.w #$2,d0 */
        r->d[0] = set_word(r->d[0], rd16(m, 0x0004429Cu +
                  (uint32_t)((int32_t)(int16_t)r->d[0] * 2)));     /* 0x0442C4 */
        r->d[2] = set_word(r->d[2], rd16(m, 0x000442A4u + d7x));   /* 0x0442C8 */
        r->d[3] = set_word(r->d[3], rd16(m, 0x000442A8u + d7x));   /* 0x0442CC */
        r->d[5] = set_word(r->d[5], rd16(m, 0x000442ACu + d7x));   /* 0x0442D0 */
        wr16(m, a6 + 6u, (uint16_t)r->d[0]);                       /* 0x0442D4 movem.w */
        wr16(m, a6 + 8u, (uint16_t)r->d[2]);
        wr16(m, a6 + 10u, (uint16_t)r->d[3]);
        wr16(m, a6 + 12u, (uint16_t)r->d[5]);
        wr16(m, a6 + 4u, 0u);                                      /* 0x0442DA clr.w */
        wr8(m, a6 + 0x10u, 0u);                                    /* 0x0442DE sf.b */
        r->a[7] += 4u;                                             /* 0x0442E2 rts */
        return 0;
    }
    if (fn == 0x000442E6u) {
        wr32(m, a6, 0x000442F2u);                                  /* 0x0442E6 */
        wr16(m, a6 + 0xEu, 0x0072u);                               /* 0x0442EC */
        fn = 0x000442F2u;
    }
    if (fn == 0x000442F2u) {
        w = rd16(m, a6 + 0xEu);
        wr16(m, a6 + 0xEu, (uint16_t)(w - 1u));                    /* 0x0442F2 subq.w #$1 */
        if (w >= 1u) {                                             /* 0x0442F6 bcc */
            r->a[7] += 4u;                                         /* 0x0442E4 rts */
            return 0;
        }
        wr32(m, a6, 0x00044304u);                                  /* 0x0442F8 */
        wr16(m, a6 + 0xEu, 0x00F0u);                               /* 0x0442FE */
        fn = 0x00044304u;
    }
    if (fn == 0x00044304u) {
        load_regs(m, r);                                           /* 0x044304 */
        r->d[4] = set_word(r->d[4], rd16(m, a6 + 0xEu));           /* 0x04430A move.w $e(a6),d4 */
        push_long(m, r, 0x00044312u);                              /* 0x04430E jsr $4419a(pc) */
        if (sub_04419A(m, r) < 0)
            return -1;
        w = rd16(m, a6 + 0xEu);
        wr16(m, a6 + 0xEu, (uint16_t)(w - 0x10u));                 /* 0x044312 subi.w #$10 */
        if (w >= 0x10u) {                                          /* 0x044318 bcc */
            r->a[7] += 4u;                                         /* 0x0442E4 rts */
            return 0;
        }
        wr32(m, a6, 0x00044324u);                                  /* 0x04431A */
        wr16(m, a6 + 0xEu, 0u);                                    /* 0x044320 clr.w */
        fn = 0x00044324u;
    }
    if (fn == 0x00044324u) {
        wr16(m, a6 + 0xEu, (uint16_t)(rd16(m, a6 + 0xEu) + 1u));   /* 0x044324 addq.w #$1 */
        push_long(m, r, 0x0004432Cu);                              /* 0x044328 jsr $441c4(pc) */
        if (sub_0441C4(m, r) < 0)
            return -1;
        load_regs(m, r);                                           /* 0x04432C */
        if ((uint16_t)r->d[6] != 0x00C8u) {                        /* 0x044332 cmpi.w ; bne.w $44198 */
            r->d[4] = set_word(r->d[4], 0u);                       /* 0x044198 clr.w d4 */
            return sub_04419A(m, r);
        }
        r->d[5] = set_word(r->d[5], 0x0356u);                      /* 0x04433A move.w #$356,d5 */
        push_long(m, r, 0x00044342u);                              /* 0x04433E jsr $44198(pc) */
        r->d[4] = set_word(r->d[4], 0u);                           /* 0x044198 clr.w d4 */
        if (sub_04419A(m, r) < 0)
            return -1;
        r->d[1] = set_word(r->d[1],
                  (uint16_t)(rd16(m, a6 + 0xEu) & 0x1Fu));         /* 0x044342 ; 0x044346 andi.w #$1f */
        if ((uint16_t)r->d[1] < 8u) {                              /* 0x04434A cmpi.w ; bcs */
            r->a[7] += 4u;                                         /* 0x04435A rts */
            return 0;
        }
        r->d[0] = set_word(r->d[0],
                  (uint16_t)(rd16(m, a6 + 6u) - 1u));              /* 0x044350 ; 0x044354 subq.w */
        return sub_0441B4(m, r);                                   /* 0x044356 bra.w $441b4 */
    }
    return -1; /* not counted: impossible, the object steps are only the ones above */
}

static void exg_swap(f3regs_t *r)
{
    uint32_t t = r->a[2];
    r->a[2] = r->a[3];                                             /* exg.l a2,a3 */
    r->a[3] = t;
    r->d[7] = (r->d[7] << 16) | (r->d[7] >> 16);                   /* swap d7 */
}

int Kk_04412C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int i;

    switch (r->pc) {
    case 0x04412Cu:
        goto L_04412C;
    case 0x04417Cu:
        goto L_04417C;
    default:
        return -1;
    }

L_04412C:
    r->a[7] -= 0x24u;                                              /* 0x04412C lea.l -$24(a7),a7 */
    r->a[6] = r->a[7];                                             /* 0x044130 movea.l a7,a6 */
    r->a[2] = a5 + 0x31CCu;                                        /* 0x044132 lea */
    r->a[3] = a5 + 0x33CCu;                                        /* 0x044136 lea */
    r->d[7] = 0x00010000u;                                         /* 0x04413A moveq ; 0x04413C swap */
    wr32(m, r->a[6], 0x000442B0u);                                 /* 0x04413E */
    wr32(m, r->a[6] + 0x12u, 0x000442B0u);                         /* 0x044144 */

L_04414C:
    push_long(m, r, 0x00044150u);                                  /* 0x04414C jsr ([a6]) */
    if (state_step(m, r) < 0)
        return -1;
    r->a[6] += 0x12u;                                              /* 0x044150 lea */
    exg_swap(r);                                                   /* 0x044154, 0x044156 */
    for (i = 0; i < 1; i++) {
        push_long(m, r, 0x0004415Cu);                              /* 0x044158 jsr ([a6]) */
        if (state_step(m, r) < 0)
            return -1;
    }
    r->a[6] -= 0x12u;                                              /* 0x04415C lea */
    exg_swap(r);                                                   /* 0x044160, 0x044162 */
    if (rd16(m, r->a[2] + 0xECu) == 0x00C8u ||                     /* 0x044164 cmpi.w ; 0x04416A beq */
        rd16(m, r->a[3] + 0xECu) == 0x00C8u) {                     /* 0x04416C cmpi.w ; 0x044172 beq */
        r->d[0] = set_word(r->d[0],
                  (uint16_t)(rd16(m, a5 - 0x7EF2u) & 1u));         /* 0x044180 ; 0x044184 andi.w */
        if ((uint16_t)r->d[0] == 0u) {                             /* 0x044188 bne */
            r->a[1] = 0x00445584u;                                 /* 0x04418A movea.l */
            r->d[0] = 0x12u;                                       /* 0x044190 moveq */
            push_long(m, r, 0x00044196u);                          /* 0x044192 jsr $2d50.w */
            if (Kk_002D50(m, r) < 0)                               /* then 0x044196 bra.b $44174 */
                return -1;
        }
    }
    push_word(m, r, 1u);                                           /* 0x044174 move.w #$1,-(a7) */
    push_long(m, r, 0x0004417Cu);                                  /* 0x044178 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04417C:
    r->a[7] += 2u;                                                 /* 0x04417C addq.l ; 0x04417E bra */
    goto L_04414C;
}
