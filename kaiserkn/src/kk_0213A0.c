/* ROM 0x0213A0: Two approach animations and their shared sprite drawing task. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_0213A0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002146Eu: goto L_02146E;   /* other entry of this span */
    case 0x00021536u: goto L_021536;   /* other entry of this span */
    case 0x00021434u: goto L_021434;
    case 0x0002146Cu: goto L_02146C;
    case 0x00021502u: goto L_021502;
    case 0x00021534u: goto L_021534;
    case 0x00021556u: goto L_021556;
    case 0x0002157Cu: goto L_02157C;
    case 0x00021584u: goto L_021584;
    default: goto L_0213A0;
    }

L_0213A0:
    wr32(m, r->a[2] + 4u, 0u);                                         /* 0x0213A0 clr.l $4(a2) */
    if (rd16(m, r->a[3] + 0x14u) == 6u) {                              /* 0x0213A4 cmpi.w #$6, $14(a3); 0x0213AA bne.b $213c4 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));       /* 0x0213AC move.w $615e(a5), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x150u));     /* 0x0213B0 addi.w #$150, d0 */
        wr32(m, r->a[2] + 0x34u, 0xFFFC8000u);                         /* 0x0213B4 move.l #$fffc8000, $34(a2) */
        wr16(m, r->a[2] + 0xCu, 0x300u);                               /* 0x0213BC move.w #$300, $c(a2) */
        goto L_0213DA;                                                 /* 0x0213C2 bra.b $213da */
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x0213C4 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x10u));          /* 0x0213C8 subi.w #$10, d0 */
    wr32(m, r->a[2] + 0x34u, 0x38000u);                                /* 0x0213CC move.l #$38000, $34(a2) */
    wr16(m, r->a[2] + 0xCu, 0x200u);                                   /* 0x0213D4 move.w #$200, $c(a2) */
L_0213DA:
    wr16(m, r->a[2] + 4u, (uint16_t)r->d[0]);                          /* 0x0213DA move.w d0, $4(a2) */
    wr16(m, r->a[2] + 0x18u, 0xF0u);                                   /* 0x0213DE move.w #$f0, $18(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x0213E4 clr.w $62(a2) */
L_0213E8:
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x0213E8 btst.b #$0, $c(a2); 0x0213EE beq.b $213fc */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));            /* 0x0213F0 move.w $4(a2), d0 */
        if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[3] + 4u)) goto L_021436; /* 0x0213F4 cmp.w $4(a3), d0; 0x0213F8 ble.b $21436 */
        goto L_021406;                                                 /* 0x0213FA bra.b $21406 */
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));                /* 0x0213FC move.w $4(a2), d0 */
    if ((int16_t)r->d[0] >= (int16_t)rd16(m, r->a[3] + 4u)) goto L_021436; /* 0x021400 cmp.w $4(a3), d0; 0x021404 bge.b $21436 */
L_021406:
    wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 1u)); /* 0x021406 addq.w #$1, $62(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x62u) > 6) {                       /* 0x02140A cmpi.w #$6, $62(a2); 0x021410 ble.b $21428 */
        wr16(m, r->a[2] + 0x62u, 0u);                                  /* 0x021412 clr.w $62(a2) */
        wr16(m, r->a[2] + 0x18u, (uint16_t)(rd16(m, r->a[2] + 0x18u) + 1u)); /* 0x021416 addq.w #$1, $18(a2) */
        if ((int16_t)rd16(m, r->a[2] + 0x18u) > 0xF7) {                /* 0x02141A cmpi.w #$f7, $18(a2); 0x021420 ble.b $21428 */
            wr16(m, r->a[2] + 0x18u, 0xF0u);                           /* 0x021422 move.w #$f0, $18(a2) */
        }
    }
    r->d[0] = rd32(m, r->a[2] + 0x34u);                                /* 0x021428 move.l $34(a2), d0 */
    wr32(m, r->a[2] + 4u, rd32(m, r->a[2] + 4u) + r->d[0]);            /* 0x02142C add.l d0, $4(a2) */
    push_long(m, r, 0x00021434u);                                        /* 0x021430 jsr $21536(pc) */
    return leave(r, 0x00021536u);
L_021434:
    goto L_0213E8;                                                     /* 0x021434 bra.b $213e8 */
L_021436:
    wr16(m, r->a[2] + 4u, rd16(m, r->a[3] + 4u));                      /* 0x021436 move.w $4(a3), $4(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x02143C clr.w $62(a2) */
    wr16(m, r->a[2] + 0x18u, 0x103u);                                  /* 0x021440 move.w #$103, $18(a2) */
L_021446:
    wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 1u)); /* 0x021446 addq.w #$1, $62(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x62u) > 6) {                       /* 0x02144A cmpi.w #$6, $62(a2); 0x021450 ble.b $21468 */
        wr16(m, r->a[2] + 0x18u, (uint16_t)(rd16(m, r->a[2] + 0x18u) + 1u)); /* 0x021452 addq.w #$1, $18(a2) */
        wr16(m, r->a[2] + 0x62u, 0u);                                  /* 0x021456 clr.w $62(a2) */
        if (rd16(m, r->a[2] + 0x18u) != 0x106u) {                      /* 0x02145A cmpi.w #$106, $18(a2); 0x021460 beq.b $21468 */
            wr16(m, r->a[2] + 0x18u, 0x105u);                          /* 0x021462 move.w #$105, $18(a2) */
        }
    }
    push_long(m, r, 0x0002146Cu);                                        /* 0x021468 jsr $21536(pc) */
    return leave(r, 0x00021536u);
L_02146C:
    goto L_021446;                                                     /* 0x02146C bra.b $21446 */
L_02146E:
    wr32(m, r->a[2] + 4u, 0u);                                         /* 0x02146E clr.l $4(a2) */
    if (rd16(m, r->a[3] + 0x14u) == 6u) {                              /* 0x021472 cmpi.w #$6, $14(a3); 0x021478 bne.b $21492 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));       /* 0x02147A move.w $615e(a5), d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x150u));     /* 0x02147E addi.w #$150, d0 */
        wr32(m, r->a[2] + 0x34u, 0xFFFC8000u);                         /* 0x021482 move.l #$fffc8000, $34(a2) */
        wr16(m, r->a[2] + 0xCu, 0x300u);                               /* 0x02148A move.w #$300, $c(a2) */
        goto L_0214A8;                                                 /* 0x021490 bra.b $214a8 */
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x615Eu));           /* 0x021492 move.w $615e(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x10u));          /* 0x021496 subi.w #$10, d0 */
    wr32(m, r->a[2] + 0x34u, 0x38000u);                                /* 0x02149A move.l #$38000, $34(a2) */
    wr16(m, r->a[2] + 0xCu, 0x200u);                                   /* 0x0214A2 move.w #$200, $c(a2) */
L_0214A8:
    wr16(m, r->a[2] + 4u, (uint16_t)r->d[0]);                          /* 0x0214A8 move.w d0, $4(a2) */
    wr16(m, r->a[2] + 0x18u, 0xF0u);                                   /* 0x0214AC move.w #$f0, $18(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x0214B2 clr.w $62(a2) */
L_0214B6:
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x0214B6 btst.b #$0, $c(a2); 0x0214BC beq.b $214ca */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));            /* 0x0214BE move.w $4(a2), d0 */
        if ((int16_t)r->d[0] <= (int16_t)rd16(m, r->a[3] + 4u)) goto L_021504; /* 0x0214C2 cmp.w $4(a3), d0; 0x0214C6 ble.b $21504 */
        goto L_0214D4;                                                 /* 0x0214C8 bra.b $214d4 */
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 4u));                /* 0x0214CA move.w $4(a2), d0 */
    if ((int16_t)r->d[0] >= (int16_t)rd16(m, r->a[3] + 4u)) goto L_021504; /* 0x0214CE cmp.w $4(a3), d0; 0x0214D2 bge.b $21504 */
L_0214D4:
    wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 1u)); /* 0x0214D4 addq.w #$1, $62(a2) */
    if ((int16_t)rd16(m, r->a[2] + 0x62u) > 6) {                       /* 0x0214D8 cmpi.w #$6, $62(a2); 0x0214DE ble.b $214f6 */
        wr16(m, r->a[2] + 0x62u, 0u);                                  /* 0x0214E0 clr.w $62(a2) */
        wr16(m, r->a[2] + 0x18u, (uint16_t)(rd16(m, r->a[2] + 0x18u) + 1u)); /* 0x0214E4 addq.w #$1, $18(a2) */
        if ((int16_t)rd16(m, r->a[2] + 0x18u) > 0xF7) {                /* 0x0214E8 cmpi.w #$f7, $18(a2); 0x0214EE ble.b $214f6 */
            wr16(m, r->a[2] + 0x18u, 0xF0u);                           /* 0x0214F0 move.w #$f0, $18(a2) */
        }
    }
    r->d[0] = rd32(m, r->a[2] + 0x34u);                                /* 0x0214F6 move.l $34(a2), d0 */
    wr32(m, r->a[2] + 4u, rd32(m, r->a[2] + 4u) + r->d[0]);            /* 0x0214FA add.l d0, $4(a2) */
    push_long(m, r, 0x00021502u);                                        /* 0x0214FE jsr $21536(pc) */
    return leave(r, 0x00021536u);
L_021502:
    goto L_0214B6;                                                     /* 0x021502 bra.b $214b6 */
L_021504:
    wr16(m, r->a[2] + 4u, rd16(m, r->a[3] + 4u));                      /* 0x021504 move.w $4(a3), $4(a2) */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x02150A clr.w $62(a2) */
    wr16(m, r->a[2] + 0x18u, 0x107u);                                  /* 0x02150E move.w #$107, $18(a2) */
L_021514:
    if (rd16(m, r->a[2] + 0x18u) != 0x10Au) {                          /* 0x021514 cmpi.w #$10a, $18(a2); 0x02151A beq.b $21530 */
        wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 1u)); /* 0x02151C addq.w #$1, $62(a2) */
        if ((int16_t)rd16(m, r->a[2] + 0x62u) > 6) {                   /* 0x021520 cmpi.w #$6, $62(a2); 0x021526 ble.b $21530 */
            wr16(m, r->a[2] + 0x18u, (uint16_t)(rd16(m, r->a[2] + 0x18u) + 1u)); /* 0x021528 addq.w #$1, $18(a2) */
            wr16(m, r->a[2] + 0x62u, 0u);                              /* 0x02152C clr.w $62(a2) */
        }
    }
    push_long(m, r, 0x00021534u);                                        /* 0x021530 jsr $21536(pc) */
    return leave(r, 0x00021536u);
L_021534:
    goto L_021514;                                                     /* 0x021534 bra.b $21514 */
L_021536:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x18u));             /* 0x021536 move.w $18(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, r->a[3] + 0x16u))); /* 0x02153A add.w $16(a3), d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 4u));                /* 0x02153E move.w $4(a2), d2 */
    r->d[3] = 0u;                                                      /* 0x021542 moveq #$0, d3 */
    r->d[4] = 0u;                                                      /* 0x021544 moveq #$0, d4 */
    r->d[4] = set_word(r->d[4], 0xDu);                                 /* 0x021546 move.w #$d, d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[3] + 0x12u));             /* 0x02154A move.w $12(a3), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] | rd16(m, r->a[2] + 0xCu))); /* 0x02154E or.w $c(a2), d5 */
    push_long(m, r, 0x00021556u);                                        /* 0x021552 jsr $3e34.w */
    return leave(r, 0x00003E34u);
L_021556:
    r->d[2] = set_word(r->d[2], 0x28u);                                /* 0x021556 move.w #$28, d2 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) {                       /* 0x02155A btst.b #$0, $c(a2); 0x021560 bne.b $21564 */
        r->d[2] = set_word(r->d[2], (uint16_t)-(uint16_t)r->d[2]);     /* 0x021562 neg.w d2 */
    }
    r->d[0] = set_word(r->d[0], 0x12AEu);                              /* 0x021564 move.w #$12ae, d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + rd16(m, r->a[2] + 4u))); /* 0x021568 add.w $4(a2), d2 */
    r->d[3] = 0xFFFFFFF8u;                                             /* 0x02156C moveq #$f8, d3 */
    r->d[4] = 0x80800008u;                                             /* 0x02156E move.l #$80800008, d4 */
    r->d[5] = set_word(r->d[5], 0xAu);                                 /* 0x021574 move.w #$a, d5 */
    push_long(m, r, 0x0002157Cu);                                        /* 0x021578 jsr $3e34.w */
    return leave(r, 0x00003E34u);
L_02157C:
    push_word(m, r, 1u);                                               /* 0x02157C move.w #$1, -(a7) */
    push_long(m, r, 0x00021584u);                                        /* 0x021580 jsr $a86.w */
    return leave(r, 0x00000A86u);
L_021584:
    r->a[7] += 2u;                                                     /* 0x021584 addq.l #$2, a7 */
    return rts(m, r);                                                  /* 0x021586 rts */
}
