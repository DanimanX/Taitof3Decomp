/* ROM 0x020666: Launch a moving effect and update its position and blinking sprite. */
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

int Kk_020666(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x000206CCu: goto L_0206CC;   /* other entry of this span */
    case 0x000206C0u: goto L_0206C0;
    case 0x000206C8u: goto L_0206C8;
    case 0x000206D8u: goto L_0206D8;
    default: goto L_020666;
    }

L_020666:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x020666 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    if (rd16(m, r->a[2] + 0x14u) != 6u) {                              /* 0x020668 cmpi.w #$6, $14(a2); 0x02066E beq.b $20686 */
        r->a[3] = r->a[5] + 0x3F6Eu;                                   /* 0x020670 lea.l $3f6e(a5), a3 */
        wr32(m, r->a[3] + 2u, 0x00100000u);                              /* 0x020674 move.l #$100000, $2(a3) */
        wr32(m, r->a[3] + 6u, 0xFFFF8000u);                            /* 0x02067C move.l #$ffff8000, $6(a3) */
        goto L_02069A;                                                 /* 0x020684 bra.b $2069a */
    }
    r->a[3] = r->a[5] + 0x3EEEu;                                       /* 0x020686 lea.l $3eee(a5), a3 */
    wr32(m, r->a[3] + 2u, 0xFFF00000u);                                /* 0x02068A move.l #$fff00000, $2(a3) */
    wr32(m, r->a[3] + 6u, 0x8000u);                                    /* 0x020692 move.l #$8000, $6(a3) */
L_02069A:
    wr32(m, r->a[3] + 0xAu, rd32(m, r->a[2] + 8u));                    /* 0x02069A move.l $8(a2), $a(a3) */
    wr32(m, r->a[3] + 0xAu, rd32(m, r->a[3] + 0xAu) + 0x00800000u);      /* 0x0206A0 addi.l #$800000, $a(a3) */
    wr32(m, r->a[3] + 0xEu, 0x10000u);                                 /* 0x0206A8 move.l #$10000, $e(a3) */
    wr32(m, r->a[3] + 0x12u, 0xFFFFF800u);                             /* 0x0206B0 move.l #$fffff800, $12(a3) */
    wr16(m, r->a[3] + 0x16u, 0u);                                      /* 0x0206B8 clr.w $16(a3) */
L_0206BC:
    push_long(m, r, 0x000206C0u);                                        /* 0x0206BC jsr $206cc(pc) */
    return leave(r, 0x000206CCu);
L_0206C0:
    push_word(m, r, 1u);                                               /* 0x0206C0 move.w #$1, -(a7) */
    push_long(m, r, 0x000206C8u);                                        /* 0x0206C4 jsr $a86.w */
    return leave(r, 0x00000A86u);
L_0206C8:
    r->a[7] += 2u;                                                     /* 0x0206C8 addq.l #$2, a7 */
    goto L_0206BC;                                                     /* 0x0206CA bra.b $206bc */
L_0206CC:
    if ((int8_t)rd8(m, r->a[3] + 0x17u) >= 0x78) {                     /* 0x0206CC cmpi.b #$78, $17(a3); 0x0206D2 blt.b $206d8 */
        push_long(m, r, 0x000206D8u);                                    /* 0x0206D4 jsr $cfe.w */
        return leave(r, 0x00000CFEu);
    }
L_0206D8:
    wr8(m, r->a[3] + 0x17u, (uint8_t)(rd8(m, r->a[3] + 0x17u) + 1u));  /* 0x0206D8 addq.b #$1, $17(a3) */
    r->d[0] = rd32(m, r->a[3] + 6u);                                   /* 0x0206DC move.l $6(a3), d0 */
    wr32(m, r->a[3] + 2u, rd32(m, r->a[3] + 2u) + r->d[0]);            /* 0x0206E0 add.l d0, $2(a3) */
    r->d[0] = rd32(m, r->a[3] + 0xEu);                                 /* 0x0206E4 move.l $e(a3), d0 */
    wr32(m, r->a[3] + 0xAu, rd32(m, r->a[3] + 0xAu) + r->d[0]);        /* 0x0206E8 add.l d0, $a(a3) */
    r->d[0] = rd32(m, r->a[3] + 0x12u);                                /* 0x0206EC move.l $12(a3), d0 */
    wr32(m, r->a[3] + 0xEu, rd32(m, r->a[3] + 0xEu) + r->d[0]);        /* 0x0206F0 add.l d0, $e(a3) */
    if ((int8_t)rd8(m, r->a[3] + 0x17u) >= 0x3C) {                     /* 0x0206F4 cmpi.b #$3c, $17(a3); 0x0206FA blt.b $20706 */
        if ((rd8(m, r->a[3] + 0x17u) & 0x1u) != 0u) {                  /* 0x0206FC btst.b #$0, $17(a3); 0x020702 beq.b $20706 */
            return rts(m, r);                                          /* 0x020704 rts */
        }
    }
    r->d[0] = set_word(r->d[0], 0x48Bu);                               /* 0x020706 move.w #$48b, d0 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[3] + 2u));                /* 0x02070A move.w $2(a3), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + rd16(m, r->a[2] + 4u))); /* 0x02070E add.w $4(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[3] + 0xAu));              /* 0x020712 move.w $a(a3), d3 */
    r->d[4] = 8u;                                                      /* 0x020716 moveq #$8, d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x12u));             /* 0x020718 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] | rd16(m, r->a[2] + 0xCu))); /* 0x02071C or.w $c(a2), d5 */
    return leave(r, 0x00003E34u);                                        /* 0x020720 jmp $3e34.w */
}
