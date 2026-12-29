/* ROM 0x003CC6: register voice/channel byte at A5-0x1B54[ch&0x7F] and emit 2 (or 3 if bit 7 set) packets to C00480 ring. */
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

int Pb_003CC6(const f3mem_t *m, f3regs_t *r)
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
