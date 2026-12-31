/* ROM 0x08F61E: game-mode transition coroutine; clears buffers, spawns task 3 (0x08D742) via trap #1, waits on A5+0x2FE6, kills task bit 3 via trap #2, flushes sound queue, and resets palette/state. */
#include "pb_auto.h"

/* ROM 0x00593C: clear all text, sprite, and scroll/palette buffers via Pb_00580C..0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if (Pb_00580C(m, r) < 0) return -1;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if (Pb_00585C(m, r) < 0) return -1;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if (Pb_005886(m, r) < 0) return -1;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if (Pb_0058B0(m, r) < 0) return -1;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if (Pb_0058DA(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

/* ROM 0x001006: TRAP #1 handler; spawn task with ID at SP+0x1C and entry PC at SP+0x18 (returns slot ID or 0 in D0). */
static int trap1_001006(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t exc_sp = sp - 8u;
    uint32_t save_sp = exc_sp - 16u;
    uint32_t a1 = a5 - 0x29B8u;                     /* 0x00100E lea.l -$29b8(a5), a1 */
    uint32_t d6 = rd32(m, a1);                      /* 0x001012 move.l (a1), d6 */
    uint32_t d0;
    uint16_t d7w = (uint16_t)r->d[7];
    uint32_t a0 = r->a[0];
    int found = 0;

    wr16(m, sp - 2u, 0x0084u);                      /* trap #1 exception frame */
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, r->sr);
    r->sr |= 0x0700u;                               /* 0x001006 ori.w #$700, sr */

    r->a[7] = save_sp;                              /* 0x00100A movem.l d6-d7/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, d6);
    wr32(m, save_sp + 4u, r->d[7]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    /* Wait: save original d6 at save_sp + 0 before loading (a1) */
    wr32(m, save_sp + 0u, r->d[6]);

    d0 = rd32(m, save_sp + 0x1Cu);                  /* 0x001014 move.l $1c(a7), d0 */
    if (d0 == 0u) {                                 /* 0x001018 bne.b $102a */
        while ((uint16_t)d0 < 0x0010u) {            /* 0x00101A..0x001024 */
            if ((d6 & (1u << (d0 & 31u))) == 0u) {
                found = 1;
                break;
            }
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 1u));
        }
        if (!found) {
            d0 = 0u;                                /* 0x001026 moveq #$0, d0 */
        }
    } else if ((uint16_t)d0 < 0x0010u) {            /* 0x00102A..0x00102E */
        found = 1;
    } else {
        d0 = 0x0Fu;                                 /* 0x001030 moveq #$f, d0 */
        for (;;) {
            if ((d6 & (1u << (d0 & 31u))) == 0u) {  /* 0x001032..0x001034 */
                found = 1;
                break;
            }
            {
                uint16_t cnt = (uint16_t)((uint16_t)d0 - 1u); /* 0x001036 dbra d0, $1032 */
                d0 = set_word(d0, cnt);
                if (cnt == 0xFFFFu) {
                    break;
                }
            }
        }
        if (!found) {
            d0 = 0u;                                /* 0x00103A moveq #$0, d0 */
        }
    }

    if (found) {
        d7w = (uint16_t)d0;                         /* 0x00103E move.w d0, d7 */
        if ((d6 & (1u << (d7w & 31u))) != 0u) {     /* 0x001040..0x001042 bset d7, d6 ; beq $1048 */
            d0 = 0u;                                /* 0x001044 moveq #$0, d0 */
        } else {
            uint32_t task_sp;
            uint32_t d6_tmp;
            uint16_t off;

            d6 |= (1u << (d7w & 31u));
            wr32(m, a1, d6);                        /* 0x001048 move.l d6, (a1) */
            a0 = a5 - 0x292Cu;                      /* 0x00104A lea.l -$292c(a5), a0 */
            off = (uint16_t)(d7w + d7w);            /* 0x00104E add.w d7, d7 */
            if (off < 0x0020u) {                    /* 0x001050..0x001054 cmpi.w #$20, d7 ; bcc $105c */
                wr16(m, a0 + (uint32_t)(int32_t)(int16_t)off, 0xFFFFu); /* 0x001056 */
            }
            off = (uint16_t)(off + off);            /* 0x00105C add.w d7, d7 */
            d6_tmp = ((uint32_t)rd16(m, a5 - 0x29BAu) << 16); /* 0x00105E..0x001064 */
            d6 = d6_tmp;
            wr32(m, a1 + 0x0Cu + (uint32_t)(int32_t)(int16_t)off, d6_tmp); /* 0x001066 */
            a1 = rd32(m, 0x000014F2u + (uint32_t)(int32_t)(int16_t)off); /* 0x00106A..0x00106E */
            task_sp = a1;
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x20u)); /* 0x001072 */
            task_sp -= 4u; wr32(m, task_sp, 0x00000FD8u);              /* 0x001076 */
            task_sp -= 2u; wr16(m, task_sp, 0x0000u);                  /* 0x00107C */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x18u)); /* 0x00107E */
            task_sp -= 2u; wr16(m, task_sp, 0x2000u);                  /* 0x001082 */
            task_sp -= 20u;                                            /* 0x001086 movem.l a2-a6,-(a1) */
            wr32(m, task_sp + 0u, r->a[2]);
            wr32(m, task_sp + 4u, r->a[3]);
            wr32(m, task_sp + 8u, r->a[4]);
            wr32(m, task_sp + 12u, r->a[5]);
            wr32(m, task_sp + 16u, r->a[6]);
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x0Cu)); /* 0x00108A */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x08u)); /* 0x00108E */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x04u)); /* 0x001092 */
            task_sp -= 4u; wr32(m, task_sp, rd32(m, save_sp + 0x00u)); /* 0x001096 */
            task_sp -= 24u;                                            /* 0x001098 movem.l d0-d5,-(a1) */
            wr32(m, task_sp + 0u, d0);
            wr32(m, task_sp + 4u, r->d[1]);
            wr32(m, task_sp + 8u, r->d[2]);
            wr32(m, task_sp + 12u, r->d[3]);
            wr32(m, task_sp + 16u, r->d[4]);
            wr32(m, task_sp + 20u, r->d[5]);
            a0 = a5 - 0x29FCu;                                         /* 0x00109C */
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)off, task_sp);    /* 0x0010A0 */
        }
    }

    r->d[0] = d0;
    r->d[6] = rd32(m, save_sp + 0u);                /* 0x0010A4 movem.l (a7)+, d6-d7/a0-a1 */
    r->d[7] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->sr = rd16(m, exc_sp);                        /* 0x0010A8 rte */
    r->a[7] = sp;
    return 0;
}

/* ROM 0x000F9E: TRAP #2 handler; clear task mask bits in A5-0x29B8 (excluding task 0 and self). */
static int trap2_000F9E(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t exc_sp = sp - 8u;
    uint32_t save_sp = exc_sp - 8u;
    uint32_t d0, d1;

    wr16(m, sp - 2u, 0x0088u);                      /* trap #2 exception frame */
    wr32(m, sp - 6u, ret_pc);
    wr16(m, sp - 8u, r->sr);
    r->sr |= 0x0700u;                               /* 0x000F9E ori.w #$700, sr */

    r->a[7] = save_sp;                              /* 0x000FA2 movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    d0 = rd32(m, save_sp + 0x10u);                  /* 0x000FA6 move.l $10(a7), d0 */
    d1 = set_word(r->d[1], rd16(m, a5 - 0x29BAu));  /* 0x000FAA move.w -$29ba(a5), d1 */
    d0 &= ~(1u << (d1 & 31u));                      /* 0x000FAE bclr d1, d0 */
    d0 &= 0xFFFFFFFEu;                              /* 0x000FB0 andi.l #$fffffffe, d0 */
    d0 = ~d0;                                       /* 0x000FB6 not.l d0 */
    wr32(m, a5 - 0x29B8u, rd32(m, a5 - 0x29B8u) & d0); /* 0x000FB8 and.l d0, -$29b8(a5) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x000FBC movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->sr = rd16(m, exc_sp);                        /* 0x000FC0 rte */
    r->a[7] = sp;
    return 0;
}

/* ROM 0x003EAC: flush nonzero sound channel commands in A5-0x1B54..A5-0x1AD5 to C00480 ring via Pb_003C32. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;                      /* 0x003EB0 lea.l $c00000.l, a1 */
    uint16_t d1w;
    uint16_t d3w = 0u;
    uint16_t d2w = 0x007Fu;
    uint32_t d0 = 0u;
    uint32_t d4 = r->d[4];
    uint32_t a2 = r->a[2];
    int rc;

    r->a[7] = save_sp;                              /* 0x003EAC movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);   /* 0x003EB6..0x003EBA move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = a1;

    for (;;) {
        uint8_t cmd;
        a2 = a5 - 0x1B54u;                          /* 0x003EC2 lea.l -$1b54(a5), a2 */
        cmd = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w); /* 0x003EC6 move.b (a2, d3.w), d4 */
        d4 = (d4 & 0xFFFFFF00u) | cmd;
        if (cmd != 0u) {                            /* 0x003ECA beq.b $3ef0 */
            wr8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w, 0u); /* 0x003ECC clr.b (a2, d3.w) */
            a2 = a5 - 0x1AD4u;                      /* 0x003ED0 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0486u);                   /* 0x003ED4 move.w #$486, (a2)+ */
            wr8(m, a2 + 2u, cmd);                   /* 0x003ED8 move.b d4, (a2)+ */
            wr8(m, a2 + 3u, 0u);                    /* 0x003EDA move.b #$0, (a2)+ */
            r->d[0] = d0;
            r->d[2] = set_word(r->d[2], d2w);
            r->d[3] = d3w;
            r->d[4] = d4;
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003EE2u);           /* 0x003EDE bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;                      /* 0x003EE2 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0382u);                   /* 0x003EE6 move.w #$382, (a2)+ */
            wr8(m, a2 + 2u, cmd);                   /* 0x003EEA move.b d4, (a2)+ */
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003EF0u);           /* 0x003EEC bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
            d0 = r->d[0];
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003EF0 addq.w #$1, d3 */
        d2w = (uint16_t)(d2w - 1u);                 /* 0x003EF2 dbra d2, $3ec2 */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    d1w = (uint16_t)r->d[1];
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003EF6 add.w d1, d1 */
    wr16(m, a1 + 0x0480u, d1w);                    /* 0x003EF8 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003EFC movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x003F00 rts */
    return 0;
}

/* ROM 0x08C84A: clear bit 6 of A5+0x2EDC and clear sprite slots 0 and 1 of bank 0xE7 via Pb_08BDB8. */
static int sub_08C84A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp = r->a[7] - 12u;
    int rc;

    r->a[7] = save_sp;                              /* 0x08C84A movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    push_word(m, r, 0x0006u);                       /* 0x08C84E..0x08C862 clear bit 6 of A5+0x2EDC */
    r->a[7] += 2u;
    wr8(m, a5 + 0x2EDCu, rd8(m, a5 + 0x2EDCu) & (uint8_t)~(1u << 6));

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C864 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u;

    push_word(m, r, 0x00E7u);                       /* 0x08C868 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08C86C move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08C870 move.w #$0, -(a7) */
    push_long(m, r, 0x0008C87Au);                   /* 0x08C874 jsr $8bdb8.l */
    if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* 0x08C87A lea.l $6(a7), a7 */

    push_word(m, r, 0x00E7u);                       /* 0x08C87E move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x08C882 move.w #$0, -(a7) */
    push_word(m, r, 0x0001u);                       /* 0x08C886 move.w #$1, -(a7) */
    push_long(m, r, 0x0008C890u);                   /* 0x08C88A jsr $8bdb8.l */
    if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* 0x08C890 lea.l $6(a7), a7 */

    r->a[7] += 4u;                                  /* 0x08C894 rts */
    return 0;
}

int Pb_08F61E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x08F61Eu: goto L_08F61E;
    case 0x08F634u: goto L_08F634;
    case 0x08F63Cu: goto L_08F63C;
    case 0x08F664u: goto L_08F664;
    case 0x08F66Eu: goto L_08F66E;
    case 0x08F684u: goto L_08F684;
    case 0x08F698u: goto L_08F698;
    default: return -1;
    }

L_08F61E:
    wr8(m, a5 + 0x2FE5u, 0x02u);                    /* 0x08F61E move.b #$2, $2fe5(a5) */
    wr16(m, 0x0041F76Cu, 0x0002u);                  /* 0x08F624 move.w #$2, $41f76c.l */
    wr16(m, 0x0041F772u, 0x0000u);                  /* 0x08F62C clr.w $41f772.l */
    r->pc = 0x0008F632u;                            /* 0x08F632 trap #$5 */
    return 0;

L_08F634:
    push_long(m, r, 0x0008F63Au);                   /* 0x08F634 jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    r->pc = 0x0008F63Au;                            /* 0x08F63A trap #$5 */
    return 0;

L_08F63C:
    push_long(m, r, 0x0008F642u);                   /* 0x08F63C jsr $8c5ec.l */
    if ((rc = Pb_08C5EC(m, r)) < 0) return rc;
    r->sr &= 0xFFE0u;                               /* 0x08C5EC ends with sub.w #0,#0xDF (X=0) and bfins #3 (N=Z=V=C=0) */

    push_long(m, r, 0x00000003u);                   /* 0x08F642 move.l #$3, -(a7) */
    push_long(m, r, 0x0008D742u);                   /* 0x08F648 pea.l $8d742.l */
    trap1_001006(m, r, 0x0008F650u);                /* 0x08F64E trap #$1 */
    r->a[7] += 8u;                                  /* 0x08F650 addq.l #$8, a7 */

    wr8(m, a5 - 0x0466u, 0xFFu);                    /* 0x08F652 st.b -$466(a5) */
    wr8(m, a5 + 0x2FE6u, 0x00u);                    /* 0x08F656 sf.b $2fe6(a5) */
    wr16(m, a5 + 0x2FDEu, 0x0000u);                 /* 0x08F65A clr.w $2fde(a5) */
    r->d[7] = set_word(r->d[7], 0x0707u);           /* 0x08F65E move.w #$707, d7 */
    r->pc = 0x0008F662u;                            /* 0x08F662 trap #$5 */
    return 0;

L_08F664:
    if (rd8(m, a5 + 0x2FE6u) == 0u) {               /* 0x08F664..0x08F668 tst.b $2fe6(a5) ; dbne d7, $8f662 */
        uint16_t d7w = (uint16_t)((uint16_t)r->d[7] - 1u);
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w != 0xFFFFu) {
            r->pc = 0x0008F662u;                    /* loop to 0x08F662 trap #$5 */
            return 0;
        }
    }
    r->pc = 0x0008F66Cu;                            /* 0x08F66C trap #$5 */
    return 0;

L_08F66E:
    push_long(m, r, 0x00000008u);                   /* 0x08F66E move.l #$8, -(a7) */
    trap2_000F9E(m, r, 0x0008F676u);                /* 0x08F674 trap #$2 */
    r->a[7] += 4u;                                  /* 0x08F676 addq.l #$4, a7 */
    wr8(m, a5 - 0x0466u, 0x00u);                    /* 0x08F678 sf.b -$466(a5) */
    push_long(m, r, 0x0008F682u);                   /* 0x08F67C jsr $3eac.l */
    if ((rc = sub_003EAC(m, r)) < 0) return rc;
    r->pc = 0x0008F682u;                            /* 0x08F682 trap #$5 */
    return 0;

L_08F684:
    push_long(m, r, 0x0008F68Au);                   /* 0x08F684 jsr $8c622.l */
    if ((rc = Pb_08C622(m, r)) < 0) return rc;
    push_long(m, r, 0x0008F690u);                   /* 0x08F68A jsr $8c84a.l */
    if ((rc = sub_08C84A(m, r)) < 0) return rc;
    push_long(m, r, 0x0008F696u);                   /* 0x08F690 jsr $8c896.l */
    if ((rc = Pb_08C896(m, r)) < 0) return rc;
    r->pc = 0x0008F696u;                            /* 0x08F696 trap #$5 */
    return 0;

L_08F698:
    wr8(m, a5 + 0x2FE5u, 0x00u);                    /* 0x08F698 sf.b $2fe5(a5) */
    r->pc = 0x0008F69Cu;                            /* 0x08F69C rts */
    return 0;
}
