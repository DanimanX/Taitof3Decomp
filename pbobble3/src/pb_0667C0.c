/* ROM 0x0667C0: UNVERIFIED (unreferenced in unver_ok.tsv; uses unrelocated addresses 0x006624/0x006714/0x006EF0/0x006B44 and data tables 0x0101AA/0x001502, inj.py gives 0 pairs): validate 0x4001F0..0x400270 settings block against ROM 0x175318 and reset/prompt if mismatched. */
#include "pb_auto.h"

/* partial 0x066764: re-initialize all 0x4001F0 settings blocks. */
static int sub_066764(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00066768u);                   /* 0x066764 jsr $664fc(pc) */
    if ((rc = Pb_0664FC(m, r)) < 0) return rc;
    push_long(m, r, 0x0006676Cu);                   /* 0x066768 jsr $6653a(pc) */
    if ((rc = Pb_06653A(m, r)) < 0) return rc;
    push_long(m, r, 0x00066770u);                   /* 0x06676C jsr $66624(pc) */
    if ((rc = Pb_066624(m, r)) < 0) return rc;
    push_long(m, r, 0x00066774u);                   /* 0x066770 jsr $66714(pc) */
    if ((rc = Pb_066714(m, r)) < 0) return rc;
    push_long(m, r, 0x00066778u);                   /* 0x066774 jsr $664a4(pc) */
    if ((rc = Pb_0664A4(m, r)) < 0) return rc;
    push_long(m, r, 0x0006677Cu);                   /* 0x066778 jsr $6637c(pc) */
    if ((rc = Pb_06637C(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x06677C rts */
    return 0;
}

static int call_unreloc(const f3mem_t *m, f3regs_t *r, uint32_t target, uint32_t ret_pc)
{
    push_long(m, r, ret_pc);
    r->a[0] = target;
    if (target == 0x0000653Au) {
        return Pb_00653A(m, r);
    }
    if (target == 0x000064A4u) {
        r->pc = target;
        return Pb_0064A4(m, r);
    }
    r->pc = target;                                 /* 0x006624 holds data ("CDEF"); 0x006714 is mid-insn */
    return 0;
}

int Pb_0667C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a2 = 0x004001F0u;
    uint32_t a3 = 0x00175318u;
    uint32_t a4 = 0x00006624u;
    uint32_t d2 = 0u;
    uint32_t d3 = 0x000064A4u;
    uint32_t d4 = 0x0040013Eu;
    uint32_t d5 = 0x0000653Au;
    uint32_t d6 = 0x00006714u;
    uint32_t d0, d1;
    int rc;

    r->a[7] = save_sp;                              /* 0x0667C0 movem.l d2-d6/a2-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[2]);
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 8u, r->d[4]);
    wr32(m, save_sp + 12u, r->d[5]);
    wr32(m, save_sp + 16u, r->d[6]);
    wr32(m, save_sp + 20u, r->a[2]);
    wr32(m, save_sp + 24u, r->a[3]);
    wr32(m, save_sp + 28u, r->a[4]);

    r->a[2] = a2;                                   /* 0x0667C4 movea.l #$4001f0, a2 */
    r->a[3] = a3;                                   /* 0x0667CA movea.l #$175318, a3 */
    r->a[4] = a4;                                   /* 0x0667D0 movea.l #$6624, a4 */
    r->d[3] = d3;                                   /* 0x0667D6 move.l #$64a4, d3 */
    r->d[4] = d4;                                   /* 0x0667DC move.l #$40013e, d4 */
    r->d[5] = d5;                                   /* 0x0667E2 move.l #$653a, d5 */
    r->d[6] = d6;                                   /* 0x0667E8 move.l #$6714, d6 */
    r->d[2] = d2;                                   /* 0x0667EE moveq #$0, d2 */

    if (rd8(m, a2 + 0u) != rd8(m, a3 + 0u) ||       /* 0x0667F0..0x0667F4 */
        rd8(m, a2 + 1u) != rd8(m, a3 + 1u) ||       /* 0x0667F6..0x0667FE */
        rd8(m, a2 + 2u) != rd8(m, a3 + 2u) ||       /* 0x066800..0x066808 */
        rd8(m, a2 + 3u) != rd8(m, a3 + 3u) ||       /* 0x06680A..0x066812 */
        rd8(m, a2 + 4u) != rd8(m, a3 + 4u)) {       /* 0x066814..0x06681C */
        push_long(m, r, 0x00066822u);               /* 0x06681E jsr $66764(pc) */
        if ((rc = sub_066764(m, r)) < 0) return rc;

        push_long(m, r, 0x00066828u);               /* 0x066822 jsr $101aa.l */
        r->pc = 0x000101AAu;                        /* 0x0101AA holds data table (064d 0000 04f7...) */
        return 0;
    }

    r->a[0] = (uint32_t)(int32_t)(int8_t)rd8(m, a2 + 5u); /* 0x066828..0x06682E move.b $5(a2), d0 ; extb.l d0 ; movea.l d0, a0 */
    d0 = rd16(m, 0x00175CECu);                      /* 0x066830 move.w $175cec.l, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    d1 = (uint32_t)(uint8_t)d0;                     /* 0x066836..0x066838 moveq #$0, d1 ; move.b d0, d1 */
    r->d[1] = d1;
    if (r->a[0] != d1) {                            /* 0x06683A..0x06683C cmpa.l d1, a0 ; beq.b $6684e */
        push_long(m, r, 0x00066842u);               /* 0x06683E jsr $664fc(pc) */
        if ((rc = Pb_0664FC(m, r)) < 0) return rc;
        if ((rc = call_unreloc(m, r, d5, 0x00066846u)) < 0) return rc; /* 0x066842..0x066844 movea.l d5, a0 ; jsr (a0) */
        if ((rc = call_unreloc(m, r, a4, 0x00066848u)) < 0) return rc; /* 0x066846 jsr (a4) */
        if ((rc = call_unreloc(m, r, d6, 0x0006684Cu)) < 0) return rc; /* 0x066848..0x06684A movea.l d6, a0 ; jsr (a0) */
        d2 = 0xFFFFFFFFu;                           /* 0x06684C moveq #$ff, d2 */
        r->d[2] = d2;
    }

    push_long(m, r, 0x00000020u);                   /* 0x06684E pea.l $20.w */
    push_long(m, r, a2);                            /* 0x066852 move.l a2, -(a7) */
    push_long(m, r, 0x00066858u);                   /* 0x066854 jsr $66248(pc) */
    if ((rc = Pb_066248(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x066858 addq.l #$8, a7 */
    if (r->d[0] != 0u) {                            /* 0x06685A..0x06685C tst.l d0 ; beq.b $6686a */
        push_long(m, r, 0x00066862u);               /* 0x06685E jsr $664fc(pc) */
        if ((rc = Pb_0664FC(m, r)) < 0) return rc;
        if ((rc = call_unreloc(m, r, d5, 0x00066866u)) < 0) return rc; /* 0x066862..0x066864 */
        if ((rc = call_unreloc(m, r, a4, 0x00066868u)) < 0) return rc; /* 0x066866 jsr (a4) */
        d2 = 0xFFFFFFFFu;                           /* 0x066868 moveq #$ff, d2 */
        r->d[2] = d2;
    }

    d0 = ((uint32_t)rd16(m, a2 + 6u) << 16) | (uint32_t)rd16(m, a2 + 8u); /* 0x06686A..0x066874 */
    r->d[0] = d0;
    if (d0 != 0x00019276u) {                        /* 0x066878..0x06687E cmpi.l #$19276, d0 ; beq.b $6688c */
        if ((rc = call_unreloc(m, r, d5, 0x00066884u)) < 0) return rc; /* 0x066880..0x066882 */
        if ((rc = call_unreloc(m, r, a4, 0x00066886u)) < 0) return rc; /* 0x066884 jsr (a4) */
        if ((rc = call_unreloc(m, r, d6, 0x0006688Au)) < 0) return rc; /* 0x066886..0x066888 */
        d2 = 0xFFFFFFFFu;                           /* 0x06688A moveq #$ff, d2 */
        r->d[2] = d2;
    }

    d0 = (uint32_t)rd8(m, a2 + 0x12u);              /* 0x06688C..0x06688E */
    d1 = (uint32_t)(int32_t)(int8_t)rd8(m, 0x001753B4u); /* 0x066892..0x066898 */
    r->d[0] = d0;
    r->d[1] = d1;
    if (d0 != d1 ||                                 /* 0x06689A..0x06689C cmp.l d1, d0 ; bne.b $668b0 */
        (uint32_t)rd8(m, a2 + 0x13u) != (uint32_t)(int32_t)(int8_t)rd8(m, 0x001753B5u)) { /* 0x06689E..0x0668AE */
        if ((rc = call_unreloc(m, r, a4, 0x000668B2u)) < 0) return rc; /* 0x0668B0 jsr (a4) */
        if ((rc = call_unreloc(m, r, d3, 0x000668B6u)) < 0) return rc; /* 0x0668B2..0x0668B4 */
    }

    push_long(m, r, 0x00000060u);                   /* 0x0668B6 pea.l $60.w */
    push_long(m, r, a2 + 0x20u);                    /* 0x0668BA pea.l $20(a2) */
    push_long(m, r, 0x000668C2u);                   /* 0x0668BE jsr $66248(pc) */
    if ((rc = Pb_066248(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x0668C2 addq.l #$8, a7 */
    if (r->d[0] != 0u) {                            /* 0x0668C4..0x0668C6 tst.l d0 ; beq.b $668d0 */
        if ((rc = call_unreloc(m, r, d6, 0x000668CCu)) < 0) return rc; /* 0x0668C8..0x0668CA */
        if ((rc = call_unreloc(m, r, d3, 0x000668D0u)) < 0) return rc; /* 0x0668CC..0x0668CE */
    }

    if (d2 != 0u) {                                 /* 0x0668D0..0x0668D2 tst.l d2 ; beq.w $6695c */
        d0 = ((rd8(m, a2 + 0x0Au) & 0x80u) != 0u) ? 0x0000FFFFu : 0u; /* 0x0668D6..0x0668E2 */
        r->a[0] = d4;                               /* 0x0668EA movea.l d4, a0 */
        wr16(m, r->a[0], (uint16_t)d0);             /* 0x0668EC move.w d0, (a0) */
        d0 = ~(uint32_t)rd16(m, r->a[0]);           /* 0x0668EE..0x0668F2 moveq #$0, d0 ; move.w (a0), d0 ; not.l d0 */
        r->d[0] = d0;
        wr16(m, r->a[0], (uint16_t)d0);             /* 0x0668F4 move.w d0, (a0) */

        push_long(m, r, 0x000668FCu);               /* 0x0668F6 jsr $4f34.l */
        if ((rc = Pb_004F34(m, r)) < 0) return rc;
        push_long(m, r, 0x00066902u);               /* 0x0668FC jsr $11c8.l */
        if ((rc = Pb_0011C8(m, r)) < 0) return rc;

        push_long(m, r, 0x00066908u);               /* 0x066902 jsr $6ef0.l */
        r->pc = 0x00006EF0u;                        /* 0x006EF0 is mid-insn ($000a) of 0x006EEE bge.w */
        return 0;

        push_word(m, r, 0x0002u);                   /* 0x066908 move.w #$2, -(a7) */
        push_long(m, r, 0x0061C714u);               /* 0x06690C pea.l $61c714.l */
        push_long(m, r, 0x00175382u);               /* 0x066912 pea.l $175382.l */
        push_long(m, r, 0x0006691Eu);               /* 0x066918 jsr $6b44.l */
        r->pc = 0x00006B44u;                        /* 0x006B44 is mid-insn ($01ce) of 0x006B42 move.w #$1ce, d2 */
        return 0;

        push_word(m, r, 0x0008u);                   /* 0x06691E move.w #$8, -(a7) */
        push_long(m, r, 0x0061C816u);               /* 0x066922 pea.l $61c816.l */
        push_long(m, r, 0x00175395u);               /* 0x066928 pea.l $175395.l */
        push_long(m, r, 0x00066934u);               /* 0x06692E jsr $6b44.l */
        r->pc = 0x00006B44u;                        /* 0x006B44 is mid-insn ($01ce) of 0x006B42 */
        return 0;

        r->a[7] += 20u;                             /* 0x066934 lea.l $14(a7), a7 */
        /* 0x066938 bra.b $66940 */
        while ((rd8(m, 0x004000B1u) & 0x08u) == 0u && /* 0x066940..0x06694A */
               (rd8(m, 0x004000B1u) & 0x10u) == 0u) { /* 0x06694C..0x066956 */
            push_long(m, r, 0x00066940u);           /* 0x06693A jsr $1502.l */
            r->pc = 0x00001502u;                    /* 0x001502 holds data table (0040 3c00 0040 3700...) */
            return 0;
        }
        if ((rc = call_unreloc(m, r, d3, 0x0006695Cu)) < 0) return rc; /* 0x066958..0x06695A */
    }

    r->d[0] = d2;                                   /* 0x06695C move.l d2, d0 */
    r->d[2] = rd32(m, save_sp + 0u);                /* 0x06695E movem.l (a7)+, d2-d6/a2-a4 */
    r->d[3] = rd32(m, save_sp + 4u);
    r->d[4] = rd32(m, save_sp + 8u);
    r->d[5] = rd32(m, save_sp + 12u);
    r->d[6] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[3] = rd32(m, save_sp + 24u);
    r->a[4] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x066962 rts */
    return 0;
}
