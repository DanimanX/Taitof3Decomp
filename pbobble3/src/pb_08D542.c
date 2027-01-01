/* ROM 0x08D542: sound/screen transition task body yielding with trap #5 between sound-stop, command 0, and mute steps. */
#include "pb_auto.h"

/* ROM 0x003F14: flush active sound channels in A5-0x1B54 and FM notes in A5-0x04A1 to C00480 ring. */
static int sub_003F14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;                      /* 0x003F18 lea.l $c00000.l, a1 */
    uint32_t d0 = 0u;
    uint32_t d4 = r->d[4];
    uint16_t d1w, d2w, d3w, d4w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003F14 movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003F1E..0x003F22 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    d3w = 0u;                                       /* 0x003F24 moveq #$0, d3 */
    d2w = 0x007Fu;                                  /* 0x003F28 moveq #$7f, d2 */
    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003F2A lea.l -$1b54(a5), a2 */
        uint8_t d4b = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w); /* 0x003F2E move.b (a2, d3.w), d4 */
        d4 = (d4 & 0xFFFFFF00u) | d4b;
        if (d4b != 0u) {                            /* 0x003F32 beq.b $3f58 */
            wr8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w, 0u); /* 0x003F34 clr.b (a2, d3.w) */
            a2 = a5 - 0x1AD4u;                      /* 0x003F38 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0486u);                   /* 0x003F3C move.w #$486, (a2)+ */
            a2 += 2u;
            wr8(m, a2++, d4b);                      /* 0x003F40 move.b d4, (a2)+ */
            wr8(m, a2++, 0u);                       /* 0x003F42 move.b #$0, (a2)+ */
            r->d[0] = d0;
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = d2w;
            r->d[3] = d3w;
            r->d[4] = d4;
            r->a[1] = a1;
            r->a[2] = a2;
            push_long(m, r, 0x00003F4Au);           /* 0x003F46 bsr.w $3c32 */
            rc = Pb_003C32(m, r);
            if (rc < 0) return rc;
            d0 = r->d[0];
            d1w = (uint16_t)r->d[1];

            a2 = a5 - 0x1AD4u;                      /* 0x003F4A lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0382u);                   /* 0x003F4E move.w #$382, (a2)+ */
            a2 += 2u;
            wr8(m, a2++, d4b);                      /* 0x003F52 move.b d4, (a2)+ */
            r->d[1] = set_word(r->d[1], d1w);
            r->a[1] = a1;
            r->a[2] = a2;
            push_long(m, r, 0x00003F58u);           /* 0x003F54 bsr.w $3c32 */
            rc = Pb_003C32(m, r);
            if (rc < 0) return rc;
            d0 = r->d[0];
            d1w = (uint16_t)r->d[1];
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003F58 addq.w #$1, d3 */
        if (d2w == 0u) {                            /* 0x003F5A dbra d2, $3f2a */
            d2w = 0xFFFFu;
            break;
        }
        d2w = (uint16_t)(d2w - 1u);
    }

    d2w = 1u;                                       /* 0x003F5E move.w #$1, d2 */
    d4w = 2u;                                       /* 0x003F62 move.w #$2, d4 */
    while ((uint16_t)(d4w - 1u) != 0xFFFFu) {       /* 0x003F66..0x003F9A bra.b $3f9a / dbra d4, $3f68 */
        d4w = (uint16_t)(d4w - 1u);
        d3w = 1u;                                   /* 0x003F68 moveq #$1, d3 */
        do {
            uint16_t d0w;
            uint32_t a2;
            uint8_t d0b;

            d0w = (uint16_t)((uint16_t)(d2w - 1u) << 3); /* 0x003F6A..0x003F70 */
            d0w = (uint16_t)((d0w & 0xFF00u) | (uint8_t)((uint8_t)d0w + (uint8_t)d3w)); /* 0x003F72 add.b d3, d0 */
            a2 = a5 - 0x04A1u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x003F74 lea.l -$4a1(a5, d0.w), a2 */
            d0b = rd8(m, a2);                       /* 0x003F7A move.b (a2), d0 */
            d0 = (d0 & 0xFFFFFF00u) | d0b;
            if (d0b != 0u) {                        /* 0x003F7C beq.b $3f90 */
                a2 = a5 - 0x1AD4u;                  /* 0x003F7E lea.l -$1ad4(a5), a2 */
                wr16(m, a2, 0x058Fu);               /* 0x003F82 move.w #$58f, (a2)+ */
                a2 += 2u;
                wr8(m, a2++, (uint8_t)d2w);         /* 0x003F86 move.b d2, (a2)+ */
                wr8(m, a2++, (uint8_t)d3w);         /* 0x003F88 move.b d3, (a2)+ */
                wr8(m, a2++, d0b);                  /* 0x003F8A move.b d0, (a2)+ */
                r->d[0] = d0;
                r->d[1] = set_word(r->d[1], d1w);
                r->d[2] = set_word(r->d[2], d2w);
                r->d[3] = d3w;
                r->d[4] = (d4 & 0xFFFF0000u) | d4w;
                r->a[1] = a1;
                r->a[2] = a2;
                push_long(m, r, 0x00003F90u);       /* 0x003F8C bsr.w $3c32 */
                rc = Pb_003C32(m, r);
                if (rc < 0) return rc;
                d0 = r->d[0];
                d1w = (uint16_t)r->d[1];
                d2w = (uint16_t)r->d[2];
                d3w = (uint16_t)r->d[3];
                d4 = r->d[4];
                d4w = (uint16_t)d4;
                a1 = r->a[1];
            }
            d3w = (uint16_t)(d3w + 1u);             /* 0x003F90 addq.w #$1, d3 */
        } while (d3w <= 8u);                        /* 0x003F92..0x003F96 cmpi.w #$8, d3 ; bls.b $3f6a */
        d2w = (uint16_t)(d2w + 1u);                 /* 0x003F98 addq.w #$1, d2 */
    }

    d1w = (uint16_t)(d1w + d1w);                    /* 0x003F9E add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003FA0 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003FA4 movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x003FA8 rts */
    return 0;
}

/* 0x003E42 (no capture reaches it yet, not counted) */
static int sub_003E42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = (uint32_t)(rd8(m, a0) & 0x7Fu);   /* 0x003E42..0x003E46 moveq #$0, d0 ; move.b (a0), d0 ; andi.b #$7f, d0 */
    uint32_t a2 = a5 - 0x1B54u;                     /* 0x003E4A lea.l -$1b54(a5), a2 */
    uint8_t d2b = rd8(m, a2 + d0);                  /* 0x003E4E move.b (a2, d0.w), d2 */
    int rc;

    r->d[0] = d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
    r->a[2] = a2;
    if (d2b != 0u) {                                /* 0x003E52 beq.b $3e78 */
        wr8(m, a2 + d0, 0u);                        /* 0x003E54 clr.b (a2, d0.w) */
        a2 = a5 - 0x1AD4u;                          /* 0x003E58 lea.l -$1ad4(a5), a2 */
        wr16(m, a2, 0x0486u);                       /* 0x003E5C move.w #$486, (a2)+ */
        a2 += 2u;
        wr8(m, a2++, d2b);                          /* 0x003E60 move.b d2, (a2)+ */
        wr8(m, a2++, 0u);                           /* 0x003E62 move.b #$0, (a2)+ */
        r->a[2] = a2;
        push_long(m, r, 0x00003E6Au);               /* 0x003E66 bsr.w $3c32 */
        rc = Pb_003C32(m, r);
        if (rc < 0) return rc;

        a2 = a5 - 0x1AD4u;                          /* 0x003E6A lea.l -$1ad4(a5), a2 */
        wr16(m, a2, 0x0382u);                       /* 0x003E6E move.w #$382, (a2)+ */
        a2 += 2u;
        wr8(m, a2++, d2b);                          /* 0x003E72 move.b d2, (a2)+ */
        r->a[2] = a2;
        push_long(m, r, 0x00003E78u);               /* 0x003E74 bsr.w $3c32 */
        rc = Pb_003C32(m, r);
        if (rc < 0) return rc;
    }

    r->a[7] += 4u;                                  /* 0x003E78 rts */
    return 0;
}

/* partial 0x003E00: dispatch sound-table entry (SP+4).w via jump table 0x003E38. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint16_t idx = rd16(m, sp + 4u);                /* 0x003E04 move.w $1c(a7), d0 */
    uint32_t a1 = 0x00C00000u;                      /* 0x003E08 lea.l $c00000.l, a1 */
    uint16_t d1w;
    uint32_t a0;
    uint8_t kind;
    int16_t off;
    int rc;

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x003E18 movea.l (a0, d0.w * 4), a0 */
    kind = rd8(m, a0);                              /* 0x003E1C..0x003E1E moveq #$0, d0 ; move.b (a0)+, d0 */
    a0 += 1u;
    off = (int16_t)rd16(m, 0x00003E38u + (uint32_t)kind * 2u); /* 0x003E20 move.w $3e38(pc, d0.w*2), d0 */

    r->d[0] = (uint32_t)(uint16_t)off;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch ((uint32_t)(0x00003E38 + off)) {
    case 0x00003E42u:
        rc = sub_003E42(m, r);
        break;
    case 0x00003E7Au:
        rc = Pb_003E7A(m, r);
        break;
    case 0x00003EAAu:
        rc = Pb_003EAA(m, r);
        break;
    default:
        return -1;
    }
    if (rc < 0) return rc;

    d1w = (uint16_t)r->d[1];
    a1 = r->a[1];
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003E2C add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003E2E move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

/* ROM 0x0043F4: write 0xFF to sound DPRAM register 0xC00488. */
static int sub_0043F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;

    r->a[7] = save_sp;                              /* 0x0043F4 movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);
    wr8(m, 0x00C00488u, 0xFFu);                     /* 0x0043F8..0x0043FE lea $c00000.l, a0 ; move.b #$ff, $488(a0) */
    r->a[0] = rd32(m, save_sp);                     /* 0x004404 movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                              /* 0x004408 rts */
    return 0;
}

int Pb_08D542(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    switch (r->pc) {
    case 0x08D542u: goto L_08D542;
    case 0x08D54Au: goto L_08D54A;
    case 0x08D55Eu: goto L_08D55E;
    case 0x08D566u: goto L_08D566;
    default: return -1;
    }

L_08D542:
    push_long(m, r, 0x0008D548u);                   /* 0x08D542 jsr $3f14.l */
    rc = sub_003F14(m, r);
    if (rc < 0) return rc;
    r->pc = 0x08D548u;                              /* 0x08D548 trap #$5 */
    return 0;

L_08D54A:
    wr8(m, a5 - 0x1B58u, 0u);                       /* 0x08D54A sf.b -$1b58(a5) */
    push_word(m, r, 0u);                            /* 0x08D54E move.w #$0, -(a7) */
    push_long(m, r, 0x0008D558u);                   /* 0x08D552 jsr $3e00.l */
    rc = sub_003E00(m, r);
    if (rc < 0) return rc;
    r->a[7] += 2u;                                  /* 0x08D558 lea.l $2(a7), a7 */
    r->pc = 0x08D55Cu;                              /* 0x08D55C trap #$5 */
    return 0;

L_08D55E:
    push_long(m, r, 0x0008D564u);                   /* 0x08D55E jsr $43f4.l */
    rc = sub_0043F4(m, r);
    if (rc < 0) return rc;
    r->pc = 0x08D564u;                              /* 0x08D564 trap #$5 */
    return 0;

L_08D566:
    push_word(m, r, 0u);                            /* 0x08D566 move.w #$0, -(a7) */
    push_long(m, r, 0x0008D570u);                   /* 0x08D56A jsr $3c72.l */
    rc = Pb_003C72(m, r);
    if (rc < 0) return rc;
    r->a[7] += 2u;                                  /* 0x08D570 lea.l $2(a7), a7 */
    wr8(m, a5 - 0x1B58u, rd8(m, a5 - 0x0695u));     /* 0x08D574 move.b -$695(a5), -$1b58(a5) */
    r->pc = 0x08D57Au;                              /* 0x08D57A rts */
    return 0;
}
