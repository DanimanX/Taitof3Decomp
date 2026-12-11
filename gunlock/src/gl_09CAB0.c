/* ROM 0x09CAB0: clear +0x36(A4) and dispatch via jump table 0x09CAC0 indexed by +0x43(A4). */
#include "gl_auto.h"

/* ROM 0x02A0D4: project (D0, D1) by camera origin -0x4100(A5) and scale word -0x40FC(A5). */
static void s_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2w = rd16(m, a5 - 0x40FCu);           /* 0x02A0D4 move.w -$40fc(a5),d2 */
    int16_t den = (int16_t)d2w;
    int32_t num;

    r->d[2] = set_word(r->d[2], d2w);
    num = (int32_t)r->d[0];                         /* 0x02A0D8 divs.w d2,d0 */
    if (den != 0) {
        int32_t q = num / den;
        int32_t rem = num % den;
        if (q >= -32768 && q <= 32767) {
            r->d[0] = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
        }
    }

    r->d[1] -= rd32(m, a5 - 0x4100u);               /* 0x02A0DA sub.l -$4100(a5),d1 */
    num = (int32_t)r->d[1];                         /* 0x02A0DE divs.w d2,d1 */
    if (den != 0) {
        int32_t q = num / den;
        int32_t rem = num % den;
        if (q >= -32768 && q <= 32767) {
            r->d[1] = ((uint32_t)(uint16_t)(int16_t)rem << 16) | (uint16_t)(int16_t)q;
        }
    }
    r->a[7] += 4u;                                  /* 0x02A0E0 rts */
}

int Gl_09CAB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t idx = rd8(m, a4 + 0x43u);

    wr16(m, a4 + 0x36u, 0u);                        /* 0x09CAB0 clr.w $36(a4) */
    r->d[0] = (uint32_t)idx;                        /* 0x09CAB4 moveq #$0,d0 ; 0x09CAB6 move.b $43(a4),d0 */

    switch (idx) {                                  /* 0x09CABA jmp ([$9cac0,pc,d0.w*4]) */
    case 2u: {
        /* 0x09CB9E */
        r->d[0] = rd32(m, a4 + 8u);                 /* 0x09CB9E move.l $8(a4),d0 */
        r->d[1] = rd32(m, a4 + 0x14u);              /* 0x09CBA2 move.l $14(a4),d1 */
        push_long(m, r, 0x0009CBACu);               /* 0x09CBA6 jsr $2a0d4.l */
        s_02A0D4(m, r);
        a4 = r->a[4];
        wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);     /* 0x09CBAC movem.w d0-d1,$48(a4) */
        wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
        wr32(m, a4 + 4u, 0x0009CBBAu);              /* 0x09CBB2 move.l #$9cbba,$4(a4) */
        if (Gl_09CBBA(m, r) < 0) {                  /* 0x09CBBA fallthrough */
            wr16(m, r->a[4], 0u);                   /* 0x09CB9A clr.w (a4) */
            r->a[7] += 4u;                          /* 0x09CB9C rts */
        }
        return 0;
    }

    case 3u: {
        /* 0x09D37C */
        uint32_t d0, d2, d3, d4, d5, d6;
        wr32(m, a4 + 0x60u, 0u);                    /* 0x09D37C clr.l $60(a4) */
        d0 = (uint32_t)rd16(m, a4 + 2u) & 7u;       /* 0x09D380 move.w $2(a4),d0 ; 0x09D384 andi.l #$7,d0 */
        d0 = (d0 << 8) + 0x2000u;                   /* 0x09D38A asl.l #$8,d0 ; 0x09D38C addi.l #$2000,d0 */
        r->d[0] = d0;
        wr32(m, a4 + 0x64u, d0);                    /* 0x09D392 move.l d0,$64(a4) */
        wr32(m, a4 + 4u, 0x0009D39Eu);              /* 0x09D396 move.l #$9d39e,$4(a4) */
        if (rd16(m, a5 - 0x7F62u) != 0u) {          /* 0x09D39E tst.w -$7f62(a5) ; 0x09D3A2 bne.b $9d410 */
            r->a[7] += 4u;                          /* 0x09D410 rts */
            return 0;
        }
        d5 = rd32(m, a4 + 0x60u) + rd32(m, a4 + 0x64u); /* 0x09D3A4 move.l $60(a4),d5 ; 0x09D3A8 add.l $64(a4),d5 */
        r->d[5] = d5;
        if (d5 >= 0x00080000u) {                    /* 0x09D3AC cmpi.l #$80000,d5 ; 0x09D3B2 bcc.b $9d412 */
            /* 0x09D412 (no capture reaches it yet, not counted) */
            wr16(m, a4, 0u);
            r->a[7] += 4u;
            return 0;
        }
        wr32(m, a4 + 0x60u, d5);                    /* 0x09D3B4 move.l d5,$60(a4) */
        r->d[5] = (d5 << 16) | (d5 >> 16);          /* 0x09D3B8 swap d5 */
        d0 = rd32(m, a4 + 8u);                      /* 0x09D3BA movem.l $8(a4),d0-d1 */
        r->d[1] = rd32(m, a4 + 0xCu);
        d2 = rd32(m, a4 + 0x18u);                   /* 0x09D3C0 move.l $18(a4),d2 */
        d3 = (uint32_t)((int32_t)d2 >> 6);          /* 0x09D3C4 move.l d2,d3 ; 0x09D3C6 asr.l #$6,d3 */
        d2 += d3;                                   /* 0x09D3C8 add.l d3,d2 */
        wr32(m, a4 + 0x18u, d2);                    /* 0x09D3CA move.l d2,$18(a4) */
        d0 += d2;                                   /* 0x09D3CE add.l d2,d0 */
        d2 = rd32(m, a4 + 0x1Cu);                   /* 0x09D3D0 move.l $1c(a4),d2 */
        d3 = (uint32_t)((int32_t)d2 >> 6);          /* 0x09D3D4 move.l d2,d3 ; 0x09D3D6 asr.l #$6,d3 */
        d2 += d3;                                   /* 0x09D3D8 add.l d3,d2 */
        wr32(m, a4 + 0x1Cu, d2);                    /* 0x09D3DA move.l d2,$1c(a4) */
        r->d[1] += d2;                              /* 0x09D3DE add.l d2,d1 */
        r->d[1] += rd32(m, a5 - 0x294Cu);           /* 0x09D3E0 add.l -$294c(a5),d1 */
        r->d[1] += rd32(m, a5 - 0x294Cu);           /* 0x09D3E4 add.l -$294c(a5),d1 */
        r->d[0] = d0;
        r->d[2] = d2;
        r->d[3] = d3;
        wr32(m, a4 + 8u, d0);                       /* 0x09D3E8 movem.l d0-d1,$8(a4) */
        wr32(m, a4 + 0xCu, r->d[1]);
        r->d[2] = rd32(m, a4 + 0x10u);              /* 0x09D3EE move.l $10(a4),d2 */
        r->d[3] = set_word(r->d[3], 0x00B2u);       /* 0x09D3F2 move.w #$b2,d3 */
        r->a[0] = 0x000C63CCu;                      /* 0x09D3F6 lea.l $c63cc.l,a0 */
        d4 = rd32(m, a4 + 0x60u);                   /* 0x09D3FC move.l $60(a4),d4 */
        d4 <<= 4;                                   /* 0x09D400 asl.l #$4,d4 */
        d6 = (uint32_t)((int32_t)d4 >> 1);          /* 0x09D402 move.l d4,d6 ; 0x09D404 asr.l #$1,d6 */
        d4 += d6;                                   /* 0x09D406 add.l d6,d4 */
        d4 = (d4 << 16) | (d4 >> 16);               /* 0x09D408 swap d4 */
        r->d[4] = d4;
        r->d[6] = d6;
        push_long(m, r, 0x0009D410u);               /* 0x09D40A jsr $29ff2.l */
        if (Gl_029FF2(m, r) < 0)
            return -1;
        r->a[7] += 4u;                              /* 0x09D410 rts */
        return 0;
    }

    case 4u: {
        /* 0x09D416 */
        uint32_t d3, d4, d5;
        wr32(m, a4 + 0x60u, 0u);                    /* 0x09D416 clr.l $60(a4) */
        wr32(m, a4 + 4u, 0x0009D422u);              /* 0x09D41A move.l #$9d422,$4(a4) */
        if (rd16(m, a5 - 0x7F62u) == 0u) {          /* 0x09D422 tst.w -$7f62(a5) ; 0x09D426 beq.b $9d46c */
            r->a[7] += 4u;                          /* 0x09D46C rts */
            return 0;
        }
        d5 = rd32(m, a4 + 0x60u) + 0x2000u;         /* 0x09D428 move.l $60(a4),d5 ; 0x09D42C addi.l #$2000,d5 */
        r->d[5] = d5;
        if (d5 >= 0x00080000u) {                    /* 0x09D432 cmpi.l #$80000,d5 ; 0x09D438 bcc.b $9d412 */
            /* 0x09D412 (no capture reaches it yet, not counted) */
            wr16(m, a4, 0u);
            r->a[7] += 4u;
            return 0;
        }
        wr32(m, a4 + 0x60u, d5);                    /* 0x09D43A move.l d5,$60(a4) */
        r->d[0] = rd32(m, a4 + 8u);                 /* 0x09D43E movem.l $8(a4),d0-d2 */
        r->d[1] = rd32(m, a4 + 0xCu);
        r->d[2] = rd32(m, a4 + 0x10u);
        d3 = rd32(m, a5 - 0x294Cu);                 /* 0x09D444 move.l -$294c(a5),d3 */
        d3 += d3;                                   /* 0x09D448 add.l d3,d3 */
        r->d[1] += d3;                              /* 0x09D44A add.l d3,d1 */
        wr32(m, a4 + 0xCu, r->d[1]);                /* 0x09D44C move.l d1,$c(a4) */
        r->d[3] = set_word(d3, 0x00B2u);            /* 0x09D450 move.w #$b2,d3 */
        r->a[0] = 0x000C49C4u;                      /* 0x09D454 lea.l $c49c4.l,a0 */
        d4 = rd32(m, a4 + 0x60u);                   /* 0x09D45A move.l $60(a4),d4 */
        d4 <<= 3;                                   /* 0x09D45E asl.l #$3,d4 */
        d4 = (d4 << 16) | (d4 >> 16);               /* 0x09D460 swap d4 */
        d4 = set_word(d4, (uint16_t)(d4 + 0x0060u)); /* 0x09D462 addi.w #$60,d4 */
        r->d[4] = d4;
        push_long(m, r, 0x0009D46Cu);               /* 0x09D466 jsr $29f3a.l */
        if (Gl_029F3A(m, r) < 0)
            return -1;
        r->a[7] += 4u;                              /* 0x09D46C rts */
        return 0;
    }

    default:
        /* 0x09CAD8 / 0x09CBD8 / 0x09D486 (no capture reaches it yet, not counted) */
        return -1;
    }
}
