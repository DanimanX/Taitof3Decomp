/* ROM 0x01C5F6, 0x01C604, 0x01C612, 0x01C620, 0x01C62E: moves 51, 52, 53, 54, 55 of the fighter move table 0x01B8C6. */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_01C5F6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01C604u: goto L_01C604;
    case 0x01C612u: goto L_01C612;
    case 0x01C620u: goto L_01C620;
    case 0x01C62Eu: goto L_01C62E;
    case 0x01C732u: goto L_01C732;
    case 0x01C768u: goto L_01C768;
    default: goto L_01C5F6;
    }
L_01C5F6:
    wr16(m, a2 + 0x5Au, 0x004Eu);                                      /* 0x01C5F6 move.w #$4e, $5a(a2) */
    r->d[7] = 0x50000u;                                                /* 0x01C5FC..0x01C602 move.l #$50000, d7 ; bra.b $1c63a */
    goto L_01C63A;
L_01C604:
    wr16(m, a2 + 0x5Au, 0x004Fu);                                      /* 0x01C604 move.w #$4f, $5a(a2) */
    r->d[7] = 0x60000u;                                                /* 0x01C60A..0x01C610 move.l #$60000, d7 ; bra.b $1c63a */
    goto L_01C63A;
L_01C612:
    wr16(m, a2 + 0x5Au, 0x0050u);                                      /* 0x01C612 move.w #$50, $5a(a2) */
    r->d[7] = 0x70000u;                                                /* 0x01C618..0x01C61E move.l #$70000, d7 ; bra.b $1c63a */
    goto L_01C63A;
L_01C620:
    wr16(m, a2 + 0x5Au, 0x0051u);                                      /* 0x01C620 move.w #$51, $5a(a2) */
    r->d[7] = 0x70000u;                                                /* 0x01C626..0x01C62C move.l #$70000, d7 ; bra.b $1c63a */
    goto L_01C63A;
L_01C62E:
    wr16(m, a2 + 0x5Au, 0x0052u);                                      /* 0x01C62E move.w #$52, $5a(a2) */
    r->d[7] = 0x80000u;                                                /* 0x01C634 move.l #$80000, d7 */
L_01C63A:
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x04u));                  /* 0x01C63A move.w $4(a2), d0 */
    push_long(m, r, 0x01C644u);                                        /* 0x01C63E jsr $4f858.l */
    if (Kk_04F858(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_01C654;                         /* 0x01C644 beq.b $1c654 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0002u)); /* 0x01C646 subq.w #$2, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_01C654;                        /* 0x01C648 bne.b $1c654 */
    wr16(m, a2 + 0x5Au, (uint16_t)(rd16(m, a2 + 0x5Au) + 0x0013u));    /* 0x01C64A addi.w #$13, $5a(a2) */
    r->a[3] = 0x01C5E4u;                                               /* 0x01C650 lea.l $1c5e4(pc), a3 */
L_01C654:
    push_long(m, r, 0x01C658u);                                        /* 0x01C654 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) return -1;
    push_long(m, r, 0x01C65Cu);                                        /* 0x01C658 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) return -1;
    if (play_sound(m, r, 0x6Fu, 0x01C66Au) < 0) return -1;             /* 0x01C65C..0x01C66A jsr $7c16.l, sound 0x6F */
    wr32(m, a2 + 0x34u, 0u);                                           /* 0x01C66E clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01C672 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0x20000u);                                     /* 0x01C676 move.l #$20000, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFF000u);                                  /* 0x01C67E move.l #$fffff000, $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0008u);                                      /* 0x01C686 move.w #$8, $5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x01C68C clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x01C690 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x01C694 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                          /* 0x01C69A move.w $22(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                      /* 0x01C6A0 move.w #$30, $a8(a2) */
L_01C6A6:
    if (rd8(m, r->a[4] + 0x06u) == 0x02u) goto L_01C73A;               /* 0x01C6A6..0x01C6AC cmpi.b #$2, $6(a4) ; beq.w $1c73a */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_01C6EA;                      /* 0x01C6B0..0x01C6B4 tst.l $34(a2) ; bne.b $1c6ea */
    if (rd8(m, r->a[4] + 0x06u) == 0u) goto L_01C6EA;                  /* 0x01C6B6..0x01C6BA tst.b $6(a4) ; beq.b $1c6ea */
    if (play_sound(m, r, 0xAEu, 0x01C6CAu) < 0) return -1;             /* 0x01C6BC..0x01C6CA jsr $7c16.l, sound 0xAE */
    wr32(m, a2 + 0x34u, r->d[7]);                                      /* 0x01C6CE move.l d7, $34(a2) */
    wr32(m, a2 + 0x38u, 0xFFFFF000u);                                  /* 0x01C6D2 move.l #$fffff000, $38(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01C6EA;             /* 0x01C6DA..0x01C6E0 btst.b #$0, $c(a2) ; beq.b $1c6ea */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01C6E2 neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x01C6E6 neg.l $38(a2) */
L_01C6EA:
    if ((int16_t)rd16(m, a2 + 0x5Au) < 0x61) goto L_01C72A;            /* 0x01C6EA..0x01C6F0 cmpi.w #$61, $5a(a2) ; blt.b $1c72a */
    if ((int16_t)rd16(m, r->a[3]) < 0) goto L_01C72A;                  /* 0x01C6F2..0x01C6F4 tst.w (a3) ; bmi.b $1c72a */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4]));                     /* 0x01C6F6 move.w $0(a4), d0 */
    if ((uint16_t)r->d[0] != rd16(m, a2 + 0x62u)) goto L_01C702;       /* 0x01C6FA..0x01C6FE cmp.w $62(a2), d0 ; bne.b $1c702 */
    r->a[3] += 0x0002u;                                                /* 0x01C700 addq.w #$2, a3 */
L_01C702:
    r->a[0] = rd32(m, a2 + 0xAAu);                                     /* 0x01C702 movea.l $aa(a2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)0x000Au;                    /* 0x01C706 adda.w #$a, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3]));                     /* 0x01C70A move.w (a3), d0 */
    if ((int16_t)(uint16_t)r->d[0] <= 0) goto L_01C72A;                /* 0x01C70C ble.b $1c72a */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a2 + 0x16u))); /* 0x01C70E add.w $16(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]); r->a[0] += 2u;                /* 0x01C712 move.w d0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x01C714 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x0000u); r->a[0] += 2u;                          /* 0x01C718 move.w #$0, (a0)+ */
    wr16(m, r->a[0], 0x000Bu); r->a[0] += 2u;                          /* 0x01C71C move.w #$b, (a0)+ */
    r->d[0] = set_word(r->d[0], 0x003Au);                              /* 0x01C720 move.w #$3a, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | rd16(m, a2 + 0x0Cu))); /* 0x01C724 or.w $c(a2), d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x01C728 move.w d0, (a0) */
L_01C72A:
    push_long(m, r, r->a[3]);                                          /* 0x01C72A movem.l a3, -(a7) */
    push_long(m, r, 0x01C732u);                                        /* 0x01C72E jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01C732:
    r->a[3] = rd32(m, r->a[7]);                                        /* 0x01C732 movem.l (a7)+, a3 */
    r->a[7] += 4u;
    goto L_01C6A6;                                                     /* 0x01C736 bra.w $1c6a6 */
L_01C73A:
    wr32(m, a2 + 0x34u, 0x10000u);                                     /* 0x01C73A move.l #$10000, $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                           /* 0x01C742 clr.l $38(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                                  /* 0x01C746 move.l #$ffffc000, $40(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 0x01u) == 0u) goto L_01C75E;             /* 0x01C74E..0x01C754 btst.b #$0, $c(a2) ; beq.b $1c75e */
    wr32(m, a2 + 0x34u, 0u - rd32(m, a2 + 0x34u));                     /* 0x01C756 neg.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u - rd32(m, a2 + 0x38u));                     /* 0x01C75A neg.l $38(a2) */
L_01C75E:
    if (rd32(m, a2 + 0x08u) == 0u) goto L_01C76A;                      /* 0x01C75E..0x01C762 tst.l $8(a2) ; beq.b $1c76a */
    push_long(m, r, 0x01C768u);                                        /* 0x01C764 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at the return address */
L_01C768:
    goto L_01C75E;                                                     /* 0x01C768 bra.b $1c75e */
L_01C76A:
    wr16(m, a2 + 0x5Cu, 0u);                                           /* 0x01C76A clr.w $5c(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x01C76E clr.w $5e(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                          /* 0x01C772..0x01C778 move.w $bc(a2), $1c(a2) ; jmp $5a74.w */
    r->pc = 0x005A74u; return 0;
}
