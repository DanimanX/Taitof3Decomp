/* ROM 0x003D7C: emit sound/FM note packets (0x58F if cached byte nonzero, 0x68D, 0x68E) and update cache at A5-0x4A1. */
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

int Pb_003D7C(const f3mem_t *m, f3regs_t *r)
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
