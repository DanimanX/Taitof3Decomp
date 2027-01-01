/* ROM 0x0667C0: validate 0x4001F0..0x400270 settings block against ROM 0x175318 and reset/prompt if mismatched (dead routine; mid-routine entries cover branches behind impossible tests / unrelocated calls). */
#include "pb_auto.h"

int Pb_0667C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t d0 = r->d[0];
    uint32_t d1;
    int rc;

    switch (r->pc) {
    case 0x00066822u: goto L_066822;
    case 0x00066848u: goto L_066848;
    case 0x0006684Cu: goto L_06684C;
    case 0x00066868u: goto L_066868;
    case 0x00066886u: goto L_066886;
    case 0x0006688Au: goto L_06688A;
    case 0x000668B2u: goto L_0668B2;
    case 0x000668B6u: goto L_0668B6;
    case 0x000668CCu: goto L_0668CC;
    case 0x000668FCu: goto L_0668FC;
    case 0x00066902u: goto L_066902;
    case 0x00066908u: goto L_066908;
    case 0x0006691Eu: goto L_06691E;
    case 0x00066934u: goto L_066934;
    default: break;
    }

    r->a[7] = save_sp;                              /* 0x0667C0 movem.l d2-d6/a2-a4, -(a7) */
    wr32(m, save_sp + 0u, d2);
    wr32(m, save_sp + 4u, d3);
    wr32(m, save_sp + 8u, d4);
    wr32(m, save_sp + 12u, d5);
    wr32(m, save_sp + 16u, d6);
    wr32(m, save_sp + 20u, a2);
    wr32(m, save_sp + 24u, a3);
    wr32(m, save_sp + 28u, a4);

    a2 = 0x004001F0u; r->a[2] = a2;                 /* 0x0667C4 movea.l #$4001f0, a2 */
    a3 = 0x00175318u; r->a[3] = a3;                 /* 0x0667CA movea.l #$175318, a3 */
    a4 = 0x00006624u; r->a[4] = a4;                 /* 0x0667D0 movea.l #$6624, a4 */
    d3 = 0x000064A4u; r->d[3] = d3;                 /* 0x0667D6 move.l #$64a4, d3 */
    d4 = 0x0040013Eu; r->d[4] = d4;                 /* 0x0667DC move.l #$40013e, d4 */
    d5 = 0x0000653Au; r->d[5] = d5;                 /* 0x0667E2 move.l #$653a, d5 */
    d6 = 0x00006714u; r->d[6] = d6;                 /* 0x0667E8 move.l #$6714, d6 */
    d2 = 0u; r->d[2] = d2;                          /* 0x0667EE moveq #$0, d2 */

    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a2 + 0u); /* 0x0667F0 move.b (a2), d0 */
    if ((uint8_t)d0 != rd8(m, a3 + 0u)) goto L_06681E;   /* 0x0667F2..0x0667F4 cmp.b (a3), d0 ; bne.b $6681e */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a2 + 1u); /* 0x0667F6 move.b $1(a2), d0 */
    if ((uint8_t)d0 != rd8(m, a3 + 1u)) goto L_06681E;   /* 0x0667FA..0x0667FE cmp.b $1(a3), d0 ; bne.b $6681e */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a2 + 2u); /* 0x066800 move.b $2(a2), d0 */
    if ((uint8_t)d0 != rd8(m, a3 + 2u)) goto L_06681E;   /* 0x066804..0x066808 cmp.b $2(a3), d0 ; bne.b $6681e */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a2 + 3u); /* 0x06680A move.b $3(a2), d0 */
    if ((uint8_t)d0 != rd8(m, a3 + 3u)) goto L_06681E;   /* 0x06680E..0x066812 cmp.b $3(a3), d0 ; bne.b $6681e */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a2 + 4u); /* 0x066814 move.b $4(a2), d0 */
    if ((uint8_t)d0 == rd8(m, a3 + 4u)) goto L_066828;   /* 0x066818..0x06681C cmp.b $4(a3), d0 ; beq.b $66828 */

L_06681E:
    r->d[0] = d0;
    push_long(m, r, 0x00066822u);                   /* 0x06681E jsr $66764(pc) */
    if ((rc = Pb_066764(m, r)) < 0) return rc;
    if (r->pc == 0x00005E14u) return 0;

L_066822:
    push_long(m, r, 0x00066828u);                   /* 0x066822 jsr $101aa.l */
    r->pc = 0x000101AAu;                            /* $101aa holds data table (064d 0000 04f7...) */
    return 0;

L_066828:
    d0 = (uint32_t)(int32_t)(int8_t)rd8(m, a2 + 5u); /* 0x066828..0x06682C move.b $5(a2), d0 ; extb.l d0 */
    r->a[0] = d0;                                   /* 0x06682E movea.l d0, a0 */
    d0 = set_word(d0, rd16(m, 0x00175CECu));        /* 0x066830 move.w $175cec.l, d0 */
    r->d[0] = d0;
    d1 = (uint32_t)(uint8_t)d0;                     /* 0x066836..0x066838 moveq #$0, d1 ; move.b d0, d1 */
    r->d[1] = d1;
    if (r->a[0] != d1) {                            /* 0x06683A..0x06683C cmpa.l d1, a0 ; beq.b $6684e (impossible: extb.l != 0xFF) */
        push_long(m, r, 0x00066842u);               /* 0x06683E jsr $664fc(pc) */
        if ((rc = Pb_0664FC(m, r)) < 0) return rc;
        r->a[0] = d5;                               /* 0x066842 movea.l d5, a0 */
        push_long(m, r, 0x00066846u);               /* 0x066844 jsr (a0) */
        if ((rc = Pb_00653A(m, r)) < 0) return rc;
        push_long(m, r, 0x00066848u);               /* 0x066846 jsr (a4) */
        r->pc = a4;                                 /* $6624 holds data ("CDEF", illegal insn) */
        return 0;
    }

L_066848:
    r->a[0] = d6;                                   /* 0x066848 movea.l d6, a0 */
    push_long(m, r, 0x0006684Cu);                   /* 0x06684A jsr (a0) */
    r->pc = r->a[0];                                /* $6714 is mid-insn */
    return 0;

L_06684C:
    d2 = 0xFFFFFFFFu;                               /* 0x06684C moveq #$ff, d2 */
    r->d[2] = d2;

    push_long(m, r, 0x00000020u);                   /* 0x06684E pea.l $20.w */
    push_long(m, r, a2);                            /* 0x066852 move.l a2, -(a7) */
    push_long(m, r, 0x00066858u);                   /* 0x066854 jsr $66248(pc) */
    if ((rc = Pb_066248(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x066858 addq.l #$8, a7 */
    if (r->d[0] != 0u) {                            /* 0x06685A..0x06685C tst.l d0 ; beq.b $6686a */
        push_long(m, r, 0x00066862u);               /* 0x06685E jsr $664fc(pc) */
        if ((rc = Pb_0664FC(m, r)) < 0) return rc;
        r->a[0] = d5;                               /* 0x066862 movea.l d5, a0 */
        push_long(m, r, 0x00066866u);               /* 0x066864 jsr (a0) */
        if ((rc = Pb_00653A(m, r)) < 0) return rc;
        push_long(m, r, 0x00066868u);               /* 0x066866 jsr (a4) */
        r->pc = a4;                                 /* $6624 holds data ("CDEF", illegal insn) */
        return 0;
    }
    goto L_06686A;

L_066868:
    d2 = 0xFFFFFFFFu;                               /* 0x066868 moveq #$ff, d2 */
    r->d[2] = d2;

L_06686A:
    d0 = (uint32_t)rd16(m, a2 + 6u) << 16;          /* 0x06686A..0x066872 moveq #0, d0 ; move.w 6(a2), d0 ; swap d0 ; clr.w d0 */
    d0 |= (uint32_t)rd16(m, a2 + 8u);               /* 0x066874 or.w $8(a2), d0 */
    r->d[0] = d0;
    if (d0 != 0x00019276u) {                        /* 0x066878..0x06687E cmpi.l #$19276, d0 ; beq.b $6688c */
        r->a[0] = d5;                               /* 0x066880 movea.l d5, a0 */
        push_long(m, r, 0x00066884u);               /* 0x066882 jsr (a0) */
        if ((rc = Pb_00653A(m, r)) < 0) return rc;
        push_long(m, r, 0x00066886u);               /* 0x066884 jsr (a4) */
        r->pc = a4;                                 /* $6624 holds data ("CDEF", illegal insn) */
        return 0;
    }
    goto L_06688C;

L_066886:
    r->a[0] = d6;                                   /* 0x066886 movea.l d6, a0 */
    push_long(m, r, 0x0006688Au);                   /* 0x066888 jsr (a0) */
    r->pc = r->a[0];                                /* $6714 is mid-insn */
    return 0;

L_06688A:
    d2 = 0xFFFFFFFFu;                               /* 0x06688A moveq #$ff, d2 */
    r->d[2] = d2;

L_06688C:
    d0 = (uint32_t)rd8(m, a2 + 0x12u);              /* 0x06688C..0x06688E moveq #0, d0 ; move.b $12(a2), d0 */
    d1 = (uint32_t)(int32_t)(int8_t)rd8(m, 0x001753B4u); /* 0x066892..0x066898 move.b $1753b4.l, d1 ; extb.l d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != d1) {                                 /* 0x06689A..0x06689C cmp.l d1, d0 ; bne.b $668b0 */
        goto L_0668B0;
    }
    d0 = (uint32_t)rd8(m, a2 + 0x13u);              /* 0x06689E..0x0668A0 moveq #0, d0 ; move.b $13(a2), d0 */
    d1 = (uint32_t)(int32_t)(int8_t)rd8(m, 0x001753B5u); /* 0x0668A4..0x0668AA move.b $1753b5.l, d1 ; extb.l d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != d1) {                                 /* 0x0668AC..0x0668AE cmp.l d1, d0 ; beq.b $668b6 (impossible: uint8 != -1) */
    L_0668B0:
        push_long(m, r, 0x000668B2u);               /* 0x0668B0 jsr (a4) */
        r->pc = a4;                                 /* $6624 holds data ("CDEF", illegal insn) */
        return 0;
    }

L_0668B2:
    r->a[0] = d3;                                   /* 0x0668B2 movea.l d3, a0 */
    push_long(m, r, 0x000668B6u);                   /* 0x0668B4 jsr (a0) */
    r->pc = r->a[0];
    return Pb_0064A4(m, r);

L_0668B6:
    push_long(m, r, 0x00000060u);                   /* 0x0668B6 pea.l $60.w */
    push_long(m, r, a2 + 0x20u);                    /* 0x0668BA pea.l $20(a2) */
    push_long(m, r, 0x000668C2u);                   /* 0x0668BE jsr $66248(pc) */
    if ((rc = Pb_066248(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x0668C2 addq.l #$8, a7 */
    if (r->d[0] != 0u) {                            /* 0x0668C4..0x0668C6 tst.l d0 ; beq.b $668d0 */
        r->a[0] = d6;                               /* 0x0668C8 movea.l d6, a0 */
        push_long(m, r, 0x000668CCu);               /* 0x0668CA jsr (a0) */
        r->pc = r->a[0];                            /* $6714 is mid-insn */
        return 0;
    }
    goto L_0668D0;

L_0668CC:
    r->a[0] = d3;                                   /* 0x0668CC movea.l d3, a0 */
    push_long(m, r, 0x000668D0u);                   /* 0x0668CE jsr (a0) */
    r->pc = r->a[0];
    return Pb_0064A4(m, r);

L_0668D0:
    if (d2 != 0u) {                                 /* 0x0668D0..0x0668D2 tst.l d2 ; beq.w $6695c */
        d0 = ((rd8(m, a2 + 0x0Au) & 0x80u) != 0u) ? 0x0000FFFFu : 0u; /* 0x0668D6..0x0668E2 */
        r->a[0] = d4;                               /* 0x0668EA movea.l d4, a0 */
        wr16(m, r->a[0], (uint16_t)d0);             /* 0x0668EC move.w d0, (a0) */
        d0 = ~(uint32_t)rd16(m, r->a[0]);           /* 0x0668EE..0x0668F2 moveq #$0, d0 ; move.w (a0), d0 ; not.l d0 */
        r->d[0] = d0;
        wr16(m, r->a[0], (uint16_t)d0);             /* 0x0668F4 move.w d0, (a0) */

        push_long(m, r, 0x000668FCu);               /* 0x0668F6 jsr $4f34.l */
        return Pb_004F34(m, r);                    /* Pb_004F34 -> Pb_00504E exits to $49dc */
    }
    goto L_06695C;

L_0668FC:
    push_long(m, r, 0x00066902u);                   /* 0x0668FC jsr $11c8.l */
    return Pb_0011C8(m, r);

L_066902:
    push_long(m, r, 0x00066908u);                   /* 0x066902 jsr $6ef0.l */
    r->pc = 0x00006EF0u;                            /* $6ef0 is mid-insn ($000a) of $6eee bge.w */
    return 0;

L_066908:
    push_word(m, r, 0x0002u);                       /* 0x066908 move.w #$2, -(a7) */
    push_long(m, r, 0x0061C714u);                   /* 0x06690C pea.l $61c714.l */
    push_long(m, r, 0x00175382u);                   /* 0x066912 pea.l $175382.l */
    push_long(m, r, 0x0006691Eu);                   /* 0x066918 jsr $6b44.l */
    r->pc = 0x00006B44u;                            /* $6b44 is mid-insn ($01ce) of $6b42 */
    return 0;

L_06691E:
    push_word(m, r, 0x0008u);                       /* 0x06691E move.w #$8, -(a7) */
    push_long(m, r, 0x0061C816u);                   /* 0x066922 pea.l $61c816.l */
    push_long(m, r, 0x00175395u);                   /* 0x066928 pea.l $175395.l */
    push_long(m, r, 0x00066934u);                   /* 0x06692E jsr $6b44.l */
    r->pc = 0x00006B44u;                            /* $6b44 is mid-insn ($01ce) of $6b42 */
    return 0;

L_066934:
    r->a[7] += 20u;                                 /* 0x066934 lea.l $14(a7), a7 */
    /* 0x066938 bra.b $66940 */
    for (;;) {
        d0 = (r->d[0] & 0xFFFFFF00u) | (uint32_t)(rd8(m, 0x004000B1u) & 0x08u); /* 0x066940..0x066946 */
        r->d[0] = d0;
        if ((uint8_t)d0 != 0u) {                    /* 0x06694A bne.b $66958 */
            r->sr &= ~0x0004u;
            break;
        }
        d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(rd8(m, 0x004000B1u) & 0x10u); /* 0x06694C..0x066952 */
        r->d[0] = d0;
        if ((uint8_t)d0 != 0u) {                    /* 0x066956 beq.b $6693a */
            r->sr &= ~0x0004u;
            break;
        }
        push_long(m, r, 0x00066940u);               /* 0x06693A jsr $1502.l */
        r->pc = 0x00001502u;                        /* $1502 holds data table (0040 3c00 0040 3700...) */
        return 0;
    }
    r->a[0] = d3;                                   /* 0x066958 movea.l d3, a0 */
    push_long(m, r, 0x0006695Cu);                   /* 0x06695A jsr (a0) */
    r->pc = r->a[0];
    return Pb_0064A4(m, r);

L_06695C:
    r->d[0] = d2;                                   /* 0x06695C move.l d2, d0 */
    {
        uint32_t psp = r->a[7];
        r->d[2] = rd32(m, psp + 0u);                /* 0x06695E movem.l (a7)+, d2-d6/a2-a4 */
        r->d[3] = rd32(m, psp + 4u);
        r->d[4] = rd32(m, psp + 8u);
        r->d[5] = rd32(m, psp + 12u);
        r->d[6] = rd32(m, psp + 16u);
        r->a[2] = rd32(m, psp + 20u);
        r->a[3] = rd32(m, psp + 24u);
        r->a[4] = rd32(m, psp + 28u);
        r->pc = rd32(m, psp + 32u);                 /* 0x066962 rts */
        r->a[7] = psp + 36u;
    }
    return 0;
}
