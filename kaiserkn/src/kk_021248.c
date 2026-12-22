/* ROM 0x021248: Approach animations and next pair of task entry points. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_021248(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x000212C0u: goto L_0212C0;   /* other entry of this span */
    case 0x00021388u: goto L_021388;   /* other entry of this span */
    case 0x000212BEu: goto L_0212BE;
    case 0x00021354u: goto L_021354;
    case 0x00021386u: goto L_021386;
    default: goto L_021248;
    }

L_021248:
    wr32(m, r->a[2] + 4u, 0u);                                         /* 0x021248 clr.l $4(a2) */
    if ((rd8(m, r->a[3] + 0xCu) & 0x1u) == 0u) {                       /* 0x02124C btst.b #$0, $c(a3); 0x021252 bne.b $2126c */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));       /* 0x021254 move.w $615e(a5), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x150u));     /* 0x021258 addi.w #$150, d0 */
        wr32(m, r->a[2] + 0x34u, 0xFFFD0000u);                         /* 0x02125C move.l #$fffd0000, $34(a2) */
        wr16(m, r->a[2] + 0xCu, 0x300u);                               /* 0x021264 move.w #$300, $c(a2) */
        goto L_021282;                                                 /* 0x02126A bra.b $21282 */
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x02126C move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x10u));          /* 0x021270 subi.w #$10, d0 */
    wr32(m, r->a[2] + 0x34u, 0x30000u);                                /* 0x021274 move.l #$30000, $34(a2) */
    wr16(m, r->a[2] + 0xCu, 0x200u);                                   /* 0x02127C move.w #$200, $c(a2) */
L_021282:
    wr16(m, r->a[2] + 4u, (uint16_t)r->d[0]);                          /* 0x021282 move.w d0, $4(a2) */
    wr16(m, r->a[2] + 0x18u, 0xE8u);                                   /* 0x021286 move.w #$e8, $18(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x02128C clr.w $62(a2) */
L_021290:
    wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 1u)); /* 0x021290 addq.w #$1, $62(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x62u) > 6) {                       /* 0x021294 cmpi.w #$6, $62(a2); 0x02129A ble.b $212b2 */
        wr16(m, r->a[2] + 0x62u, 0u);                                  /* 0x02129C clr.w $62(a2) */
        wr16(m, r->a[2] + 0x18u, (uint16_t)(rd16(m, r->a[2] + 0x18u) + 1u)); /* 0x0212A0 addq.w #$1, $18(a2) */
        if ((int16_t)rd16(m, r->a[2] + 0x18u) > 0xEF) {                /* 0x0212A4 cmpi.w #$ef, $18(a2); 0x0212AA ble.b $212b2 */
            wr16(m, r->a[2] + 0x18u, 0xE8u);                           /* 0x0212AC move.w #$e8, $18(a2) */
        }
    }
    r->d[0] = rd32(m, r->a[2] + 0x34u);                                /* 0x0212B2 move.l $34(a2), d0 */
    wr32(m, r->a[2] + 4u, rd32(m, r->a[2] + 4u) + r->d[0]);            /* 0x0212B6 add.l d0, $4(a2) */
    push_long(m, r, 0x000212BEu);                                        /* 0x0212BA jsr $21536(pc) */
    return leave(r, 0x00021536u);
L_0212BE:
    goto L_021290;                                                     /* 0x0212BE bra.b $21290 */
L_0212C0:
    wr32(m, r->a[2] + 4u, 0u);                                         /* 0x0212C0 clr.l $4(a2) */
    if (rd16(m, r->a[3] + 0x14u) == 6u) {                              /* 0x0212C4 cmpi.w #$6, $14(a3); 0x0212CA bne.b $212e4 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));       /* 0x0212CC move.w $615e(a5), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x150u));     /* 0x0212D0 addi.w #$150, d0 */
        wr32(m, r->a[2] + 0x34u, 0xFFFD0000u);                         /* 0x0212D4 move.l #$fffd0000, $34(a2) */
        wr16(m, r->a[2] + 0xCu, 0x300u);                               /* 0x0212DC move.w #$300, $c(a2) */
        goto L_0212FA;                                                 /* 0x0212E2 bra.b $212fa */
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x0212E4 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x10u));          /* 0x0212E8 subi.w #$10, d0 */
    wr32(m, r->a[2] + 0x34u, 0x30000u);                                /* 0x0212EC move.l #$30000, $34(a2) */
    wr16(m, r->a[2] + 0xCu, 0x200u);                                   /* 0x0212F4 move.w #$200, $c(a2) */
L_0212FA:
    wr16(m, r->a[2] + 4u, (uint16_t)r->d[0]);                          /* 0x0212FA move.w d0, $4(a2) */
    wr16(m, r->a[2] + 0x18u, 0xE8u);                                   /* 0x0212FE move.w #$e8, $18(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x021304 clr.w $62(a2) */
L_021308:
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x021308 btst.b #$0, $c(a2); 0x02130E beq.b $2131c */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));            /* 0x021310 move.w $4(a2), d0 */
        if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[3] + 4u)) goto L_021356; /* 0x021314 cmp.w $4(a3), d0; 0x021318 ble.b $21356 */
        goto L_021326;                                                 /* 0x02131A bra.b $21326 */
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));                /* 0x02131C move.w $4(a2), d0 */
    if ((int16_t)r->d[0] >= (int16_t)rd16(m, r->a[3] + 4u)) goto L_021356; /* 0x021320 cmp.w $4(a3), d0; 0x021324 bge.b $21356 */
L_021326:
    wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 1u)); /* 0x021326 addq.w #$1, $62(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x62u) > 6) {                       /* 0x02132A cmpi.w #$6, $62(a2); 0x021330 ble.b $21348 */
        wr16(m, r->a[2] + 0x62u, 0u);                                  /* 0x021332 clr.w $62(a2) */
        wr16(m, r->a[2] + 0x18u, (uint16_t)(rd16(m, r->a[2] + 0x18u) + 1u)); /* 0x021336 addq.w #$1, $18(a2) */
        if ((int16_t)rd16(m, r->a[2] + 0x18u) > 0xEF) {                /* 0x02133A cmpi.w #$ef, $18(a2); 0x021340 ble.b $21348 */
            wr16(m, r->a[2] + 0x18u, 0xE8u);                           /* 0x021342 move.w #$e8, $18(a2) */
        }
    }
    r->d[0] = rd32(m, r->a[2] + 0x34u);                                /* 0x021348 move.l $34(a2), d0 */
    wr32(m, r->a[2] + 4u, rd32(m, r->a[2] + 4u) + r->d[0]);            /* 0x02134C add.l d0, $4(a2) */
    push_long(m, r, 0x00021354u);                                        /* 0x021350 jsr $21536(pc) */
    return leave(r, 0x00021536u);
L_021354:
    goto L_021308;                                                     /* 0x021354 bra.b $21308 */
L_021356:
    wr16(m, r->a[2] + 4u, rd16(m, r->a[3] + 4u));                      /* 0x021356 move.w $4(a3), $4(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x02135C clr.w $62(a2) */
    wr16(m, r->a[2] + 0x18u, 0xF8u);                                   /* 0x021360 move.w #$f8, $18(a2) */
L_021366:
    if (rd16(m, r->a[2] + 0x18u) != 0xFAu) {                           /* 0x021366 cmpi.w #$fa, $18(a2); 0x02136C beq.b $21382 */
        wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 1u)); /* 0x02136E addq.w #$1, $62(a2) */
        if ((int16_t)rd16(m, r->a[2] + 0x62u) > 6) {                   /* 0x021372 cmpi.w #$6, $62(a2); 0x021378 ble.b $21382 */
            wr16(m, r->a[2] + 0x18u, (uint16_t)(rd16(m, r->a[2] + 0x18u) + 1u)); /* 0x02137A addq.w #$1, $18(a2) */
            wr16(m, r->a[2] + 0x62u, 0u);                              /* 0x02137E clr.w $62(a2) */
        }
    }
    push_long(m, r, 0x00021386u);                                        /* 0x021382 jsr $21536(pc) */
    return leave(r, 0x00021536u);
L_021386:
    goto L_021366;                                                     /* 0x021386 bra.b $21366 */
L_021388:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x021388 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[3] = rd32(m, r->a[2] + 0x2Cu);                                /* 0x02138A movea.l $2c(a2), a3 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));             /* 0x02138E move.w $56(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x021392 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0002139Cu + (uint32_t)(int16_t)r->d[0])); /* 0x021394 move.w $2139c(pc, d0.w), d0 */
    return leave(r, 0x0002139Cu + (uint32_t)(int16_t)r->d[0]);           /* 0x021398 jmp $2139c(pc, d0.w) */
}
