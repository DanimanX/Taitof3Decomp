/* ROM 0x003C72: dispatch a sound/command entry from table[arg0] (if enabled and in range) into the C00480 ring. */
#include "pb_auto.h"

/* ROM 0x003C32: copy a length-prefixed packet from A5-0x1AD4 into the 0x400-byte ring buffer at A1 indexed by D1.w. */
static int Pb_003C32_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 - 0x1AD4u;                   /* 0x003C32 lea.l -$1ad4(a5), a2 */
    uint32_t d1 = r->d[1];
    uint32_t d0 = rd8(m, a2);                     /* 0x003C36-0x003C38 moveq #$0, d0 ; move.b (a2)+, d0 */

    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, (uint8_t)d0); /* 0x003C3A move.b d0, (a1, d1.w) */

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x003C3E subq.w #$1, d0 */
    for (;;) {                                    /* 0x003C40 bra.b $3c46 */
        uint16_t cnt;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d1 + 1u) & 0x03FFu); /* 0x003C46-0x003C48 addq.w #$1, d1 ; andi.w #$3ff, d1 */
        cnt = (uint16_t)(d0 - 1u);                /* 0x003C4C dbra d0, $3c42 */
        d0 = (d0 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, rd8(m, a2)); /* 0x003C42 move.b (a2)+, (a1, d1.w) */
        a2 += 1u;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[2] = a2;
    r->a[7] += 4u;                                /* 0x003C50 rts */
    return 0;
}

/* 0x003CC6 (no capture reaches it yet, not counted): register voice/channel byte at A5-0x1B54[ch&0x7F] and emit 2 (or 3 if bit 7 set) packets to C00480 ring. */
static int Pb_003CC6_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint8_t b = rd8(m, a0);                       /* 0x003CC6-0x003CC8 moveq #$0, d0 ; move.b (a0), d0 */
    uint32_t d0 = b;

    if ((int8_t)b >= 0) {                         /* 0x003CCA bmi.b $3cf6 */
        a2 = a5 - 0x1B54u;                        /* 0x003CCC lea.l -$1b54(a5), a2 */
        wr8(m, a2 + d0, b);                       /* 0x003CD0 move.b (a0), (a2, d0.w) */

        a2 = a5 - 0x1AD4u;                        /* 0x003CD4 lea.l -$1ad4(a5), a2 */
        wr16(m, a2, 0x0381u);                     /* 0x003CD8 move.w #$381, (a2)+ */
        a2 += 2u;
        wr8(m, a2, rd8(m, a0));                   /* 0x003CDC move.b (a0), (a2)+ */
        a2 += 1u;
        r->d[0] = d0;
        r->a[2] = a2;
        push_long(m, r, 0x003CE2u);               /* 0x003CDE bsr.w $3c32 */
        Pb_003C32_helper(m, r);

        a2 = a5 - 0x1AD4u;                        /* 0x003CE2 lea.l -$1ad4(a5), a2 */
        wr16(m, a2, 0x0486u);                     /* 0x003CE6 move.w #$486, (a2)+ */
        a2 += 2u;
        wr8(m, a2, rd8(m, a0));                   /* 0x003CEA move.b (a0), (a2)+ */
        a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 1u));              /* 0x003CEC move.b $1(a0), (a2)+ */
        a2 += 1u;
        r->a[2] = a2;
        push_long(m, r, 0x003CF4u);               /* 0x003CF0 bsr.w $3c32 */
        Pb_003C32_helper(m, r);

        r->a[7] += 4u;                            /* 0x003CF4 rts */
        return 0;
    }

    d0 = b & 0x7Fu;                               /* 0x003CF6 andi.b #$7f, d0 */
    a2 = a5 - 0x1B54u;                            /* 0x003CFA lea.l -$1b54(a5), a2 */
    wr8(m, a2 + d0, b);                           /* 0x003CFE move.b (a0), (a2, d0.w) */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)d0; /* 0x003D02 move.b d0, d2 */

    a2 = a5 - 0x1AD4u;                            /* 0x003D04 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0381u);                         /* 0x003D08 move.w #$381, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                       /* 0x003D0C move.b (a0), (a2)+ */
    a2 += 1u;
    r->d[0] = d0;
    r->a[2] = a2;
    push_long(m, r, 0x003D12u);                   /* 0x003D0E bsr.w $3c32 */
    Pb_003C32_helper(m, r);

    a2 = a5 - 0x1AD4u;                            /* 0x003D12 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0486u);                         /* 0x003D16 move.w #$486, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                       /* 0x003D1A move.b (a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 1u));                  /* 0x003D1C move.b $1(a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x003D24u);                   /* 0x003D20 bsr.w $3c32 */
    Pb_003C32_helper(m, r);

    a2 = a5 - 0x1AD4u;                            /* 0x003D24 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0486u);                         /* 0x003D28 move.w #$486, (a2)+ */
    a2 += 2u;
    wr8(m, a2, (uint8_t)r->d[2]);                 /* 0x003D2C move.b d2, (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 1u));                  /* 0x003D2E move.b $1(a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x003D36u);                   /* 0x003D32 bsr.w $3c32 */
    Pb_003C32_helper(m, r);

    r->a[7] += 4u;                                /* 0x003D36 rts */
    return 0;
}

/* 0x003D38 (no capture reaches it yet, not counted): register channel byte at A5-0x1B54[ch&0x7F] and emit 0x381, 0x486, 0x488 packets. */
static int Pb_003D38_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint32_t d0 = rd8(m, a0) & 0x7Fu;             /* 0x003D38-0x003D3C moveq #$0, d0 ; move.b (a0), d0 ; andi.w #$7f, d0 */

    a2 = a5 - 0x1B54u;                            /* 0x003D40 lea.l -$1b54(a5), a2 */
    wr8(m, a2 + d0, rd8(m, a0));                  /* 0x003D44 move.b (a0), (a2, d0.w) */

    a2 = a5 - 0x1AD4u;                            /* 0x003D48 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0381u);                         /* 0x003D4C move.w #$381, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                       /* 0x003D50 move.b (a0), (a2)+ */
    a2 += 1u;
    r->d[0] = d0;
    r->a[2] = a2;
    push_long(m, r, 0x003D56u);                   /* 0x003D52 bsr.w $3c32 */
    Pb_003C32_helper(m, r);

    a2 = a5 - 0x1AD4u;                            /* 0x003D56 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0486u);                         /* 0x003D5A move.w #$486, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                       /* 0x003D5E move.b (a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 1u));                  /* 0x003D60 move.b $1(a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x003D68u);                   /* 0x003D64 bsr.w $3c32 */
    Pb_003C32_helper(m, r);

    a2 = a5 - 0x1AD4u;                            /* 0x003D68 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x0488u);                         /* 0x003D6C move.w #$488, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                       /* 0x003D70 move.b (a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                  /* 0x003D72 move.b $2(a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x003D7Au);                   /* 0x003D76 bsr.w $3c32 */
    Pb_003C32_helper(m, r);

    r->a[7] += 4u;                                /* 0x003D7A rts */
    return 0;
}

/* ROM 0x003D7C: emit sound/FM note packets (0x58F if cached byte nonzero, 0x68D, 0x68E) and update cache at A5-0x4A1. */
static int Pb_003D7C_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2, ea;
    uint32_t d0;
    uint8_t v;

    d0 = rd8(m, a0);                              /* 0x003D7C-0x003D7E moveq #$0, d0 ; move.b (a0), d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 - 1u); /* 0x003D80 subi.w #$1, d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 3); /* 0x003D84 asl.w #$3, d0 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u)); /* 0x003D86 add.b $2(a0), d0 */

    ea = a5 + (uint32_t)(int32_t)(int16_t)0xFB5Fu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    push_long(m, r, ea);                          /* 0x003D8A pea.l $fb5f(a5, d0.w) */

    v = rd8(m, ea);                               /* 0x003D90 move.b $fb5f(a5, d0.w), d0 */
    d0 = (d0 & 0xFFFFFF00u) | v;
    r->d[0] = d0;

    if (v != 0u) {                                /* 0x003D96 beq.b $3dac */
        a2 = a5 - 0x1AD4u;                        /* 0x003D98 lea.l -$1ad4(a5), a2 */
        wr16(m, a2, 0x058Fu);                     /* 0x003D9C move.w #$58f, (a2)+ */
        a2 += 2u;
        wr8(m, a2, rd8(m, a0));                   /* 0x003DA0 move.b (a0), (a2)+ */
        a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 2u));              /* 0x003DA2 move.b $2(a0), (a2)+ */
        a2 += 1u;
        wr8(m, a2, v);                            /* 0x003DA6 move.b d0, (a2)+ */
        a2 += 1u;
        r->a[2] = a2;
        push_long(m, r, 0x003DACu);               /* 0x003DA8 bsr.w $3c32 */
        Pb_003C32_helper(m, r);
    }

    a2 = a5 - 0x1AD4u;                            /* 0x003DAC lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x068Du);                         /* 0x003DB0 move.w #$68d, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                       /* 0x003DB4 move.b (a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                  /* 0x003DB6 move.b $2(a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 3u));                  /* 0x003DBA move.b $3(a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 4u));                  /* 0x003DBE move.b $4(a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x003DC6u);                   /* 0x003DC2 bsr.w $3c32 */
    Pb_003C32_helper(m, r);

    a2 = a5 - 0x1AD4u;                            /* 0x003DC6 lea.l -$1ad4(a5), a2 */
    wr16(m, a2, 0x068Eu);                         /* 0x003DCA move.w #$68e, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                       /* 0x003DCE move.b (a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                  /* 0x003DD0 move.b $2(a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 5u));                  /* 0x003DD4 move.b $5(a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 1u));                  /* 0x003DD8 move.b $1(a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;
    push_long(m, r, 0x003DE0u);                   /* 0x003DDC bsr.w $3c32 */
    Pb_003C32_helper(m, r);

    a2 = rd32(m, r->a[7]);                        /* 0x003DE0 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));                  /* 0x003DE2 move.b $5(a0), (a2) */

    r->a[7] += 4u;                                /* 0x003DE6 rts */
    return 0;
}

/* 0x003DE8 (no capture reaches it yet, not counted): copy N raw bytes from (A0)+ directly into the 0x400-byte ring buffer at A1 indexed by D1.w. */
static int Pb_003DE8_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d1 = r->d[1];
    uint32_t d0 = rd8(m, a0);                     /* 0x003DE8-0x003DEA moveq #$0, d0 ; move.b (a0)+, d0 */

    a0 += 1u;
    for (;;) {                                    /* 0x003DEC bra.b $3df8 */
        uint16_t cnt = (uint16_t)(d0 - 1u);       /* 0x003DF8 dbra d0, $3dee */
        d0 = (d0 & 0xFFFF0000u) | cnt;
        if (cnt == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, rd8(m, a0)); /* 0x003DEE move.b (a0)+, (a1, d1.w) */
        a0 += 1u;
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)(d1 + 1u) & 0x03FFu); /* 0x003DF2-0x003DF4 addq.w #$1, d1 ; andi.w #$3ff, d1 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                /* 0x003DFC rts */
    return 0;
}

int Pb_003C72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint32_t d0, d1, d2;
    uint16_t idx, max_idx;
    int16_t disp;
    uint32_t target;

    /* 0x003C72 movem.l d0-d3/a0-a2, -(a7) */
    r->a[7] = sp - 28u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->a[0]);
    wr32(m, r->a[7] + 20u, r->a[1]);
    wr32(m, r->a[7] + 24u, r->a[2]);

    if (rd8(m, a5 - 0x1B58u) == 0u) {             /* 0x003C76-0x003C7A tst.b -$1b58(a5) ; bne.b $3cb6 */
        idx = rd16(m, r->a[7] + 0x20u);           /* 0x003C7C move.w $20(a7), d0 */
        d0 = (r->d[0] & 0xFFFF0000u) | idx;
        if ((int16_t)idx >= 0) {                  /* 0x003C80 bmi.b $3cb6 */
            max_idx = rd16(m, 0x00032372u);       /* 0x003C82 move.w $32372.l, d2 */
            d2 = (r->d[2] & 0xFFFF0000u) | max_idx;
            if ((int16_t)idx <= (int16_t)max_idx) { /* 0x003C88-0x003C8A cmp.w d2, d0 ; bgt.b $3cb6 */
                a1 = 0x00C00000u;                 /* 0x003C8C lea.l $c00000.l, a1 */
                d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x003C92-0x003C96 */
                a0 = rd32(m, a5 - 0x1B5Cu);       /* 0x003C98 movea.l -$1b5c(a5), a0 */
                a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x003C9C movea.l (a0, d0.w*4), a0 */
                d0 = rd8(m, a0);                  /* 0x003CA0-0x003CA2 moveq #$0, d0 ; move.b (a0)+, d0 */
                a0 += 1u;
                disp = (int16_t)rd16(m, 0x003CBCu + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)); /* 0x003CA4 */
                d0 = (uint16_t)disp;
                target = (uint32_t)((int32_t)0x003CBCu + (int32_t)disp);

                r->d[0] = d0;
                r->d[1] = d1;
                r->d[2] = d2;
                r->a[0] = a0;
                r->a[1] = a1;
                push_long(m, r, 0x003CB0u);       /* 0x003CAC jsr $3cbc(pc, d0.w) */
                switch (target) {
                case 0x003CC6u:
                    Pb_003CC6_helper(m, r);
                    break;
                case 0x003D38u:
                    Pb_003D38_helper(m, r);
                    break;
                case 0x003D7Cu:
                    Pb_003D7C_helper(m, r);
                    break;
                case 0x003DE8u:
                    Pb_003DE8_helper(m, r);
                    break;
                case 0x003DFEu:
                    r->a[7] += 4u;                /* 0x003DFE rts */
                    break;
                default:
                    return -1;
                }

                wr16(m, a1 + 0x480u, (uint16_t)(r->d[1] + r->d[1])); /* 0x003CB0-0x003CB2 add.w d1, d1 ; move.w d1, $480(a1) */
            }
        }
    }

    /* 0x003CB6 movem.l (a7)+, d0-d3/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[0] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[7] = sp + 4u;                            /* 0x003CBA rts */
    return 0;
}
