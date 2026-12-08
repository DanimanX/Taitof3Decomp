/* ROM 0x048C6E: alternate entry into the shared "move + animate" body at
 * 0x048CCE (the one used while the object still has a live delay at A4+$60):
 * arm the next state 0x048CAA, clear A4+$3A, project the position at A4+8
 * into the screen coordinates at A4+$74, then jump into the common tail
 * (0x04B638 sin/cos, 0x295A8 sprite queue, 0x2D784 anim frames) that
 * 0x048CAA also ends with. */
#include "gl_auto.h"

static void tbl_9e4e(const f3mem_t *m, f3regs_t *r, uint32_t tbl, uint32_t rts_addr)
{
    push_long(m, r, rts_addr);
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, tbl + (r->d[0] & 0xFFu) * 2u);
    r->a[7] += 4u;
}

/* ROM 0x04B638: D1 = sin[D0.b]*D1.w fixed point, D0 = sin[D0.b+0x40]*D3.w */
static void rom_4b638(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    push_long(m, r, rts_addr);                      /* jsr $4b638 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x04B638 move.b d0, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);        /* 0x04B63A move.w d1, d3 */
    tbl_9e4e(m, r, 0x00009EF6u, 0x0004B642u);              /* 0x04B63C jsr $9e4e.l */
    /* 0x04B642 muls.w d0, d1 */
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu));
    r->d[1] = r->d[1] << 2;                                /* 0x04B644 asl.l #$2, d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);           /* 0x04B646 swap d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x04B648 ext.l d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu); /* 0x04B64A move.b d2, d0 */
    tbl_9e4e(m, r, 0x00009F76u, 0x0004B652u);              /* 0x04B64C jsr $9e5e.l */
    /* 0x04B652 muls.w d3, d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[3] & 0xFFFFu));
    r->d[0] = r->d[0] << 2;                                /* 0x04B654 asl.l #$2, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);           /* 0x04B656 swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x04B658 ext.l d0 */
    r->a[7] += 4u;                                         /* 0x04B65A rts */
}

int Gl_048C6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t w;
    uint8_t b;

    wr32(m, a4 + 0x04u, 0x00048CAAu);                   /* 0x048C6E move.l #$48caa,$4(a4) */
    wr16(m, a4 + 0x3Au, 0u);                            /* 0x048C76 clr.w $3a(a4) */
    a1 = rd32(m, a4 + 0x70u);                           /* 0x048C7A movea.l $70(a4),a0 */
    r->a[0] = a1;
    r->d[0] = rd32(m, a4 + 0x08u);                      /* 0x048C7E movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[0] -= rd32(m, a5 - 0x2968u);                    /* 0x048C84 sub.l -$2968(a5),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 8);        /* 0x048C88 asr.l #$8,d0 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 8);        /* 0x048C8A asr.l #$8,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
              | (uint16_t)((uint16_t)r->d[0] - rd16(m, a1)); /* 0x048C8C sub.w (a0)+,d0 */
    a1 += 2u;
    r->d[1] = (r->d[1] & 0xFFFF0000u)
              | (uint16_t)((uint16_t)r->d[1] - rd16(m, a1)); /* 0x048C8E sub.w (a0),d1 */
    r->a[0] = a1;
    wr16(m, a4 + 0x74u, (uint16_t)r->d[0]);              /* 0x048C90 movem.w d0-d1,$74(a4) */
    wr16(m, a4 + 0x76u, (uint16_t)r->d[1]);
    wr32(m, a4 + 0x78u, rd32(m, a4 + 0x10u));            /* 0x048C96 move.l $10(a4),$78(a4) */
    wr16(m, a4 + 0x7Cu, 0u);                             /* 0x048C9C clr.w $7c(a4) */
    w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);            /* 0x048CA0 subq.w #$1,$60(a4) */
    wr16(m, a4 + 0x60u, w);
    if ((int16_t)w < 0) {                                /* 0x048CA4 bmi.w $48d5a */
        goto l_48d5a;
    }
    /* 0x048CA8 bra.b $48cce */
    /* 0x048CCE move.b $62(a4), d0 ; 0x048CD2 move.w $66(a4), d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x62u);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x66u));
    /* 0x048CD6 jsr $4b638(pc) */
    rom_4b638(m, r, 0x00048CDAu);
    /* 0x048CDA movem.l d0-d1, $18(a4) */
    wr32(m, a4 + 0x18u, r->d[0]);
    wr32(m, a4 + 0x1Cu, r->d[1]);
    /* 0x048CE0 add.l d0, $8(a4) ; 0x048CE4 add.l d1, $c(a4) */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[1]);
    /* 0x048CE8 movem.l $8(a4), d0-d2 */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0xCu);
    r->d[2] = rd32(m, a4 + 0x10u);
    /* 0x048CEE moveq #$c, d3 */
    r->d[3] = 0x0000000Cu;
    /* 0x048CF0 tst.b $40(a4) ; 0x048CF4 bne.b $48d2c */
    if (rd8(m, a4 + 0x40u) != 0) {
        goto l_48d2c;
    }

    /* 0x048CF6 moveq #$0, d4 ; 0x048CF8 move.b $41(a4), d4 */
    r->d[4] = (uint32_t)rd8(m, a4 + 0x41u);
    /* 0x048CFC movea.l $15e(a16,d4.w*4), a0  (long table at 0x48E5C) */
    r->a[0] = rd32(m, 0x0048E5Cu + (uint32_t)(int32_t)(int16_t)(r->d[4] & 0xFFFFu) * 4u);
    /* 0x048D02 move.b $62(a4), d5 ; addq.b #$4 ; lsr.b #$3 ; 0x048D0A andi.w #$1f */
    b = (uint8_t)((uint8_t)(rd8(m, a4 + 0x62u) + 4u) >> 3);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(b & 0x1Fu);
    /* 0x048D0E btst.b #$1, $61(a4) ; bne.b $48d22 */
    if ((rd8(m, a4 + 0x61u) & 0x02u) == 0u) {
        /* 0x048D16 btst.b #$0, $61(a4) ; beq.b $48d22 */
        if ((rd8(m, a4 + 0x61u) & 0x01u) != 0u) {
            /* 0x048D1E addi.w #$20, d5 */
            r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + 0x20u);
        }
    }
    /* 0x048D22 jsr $295a8.l */
    push_long(m, r, 0x00048D28u);
    Gl_0295A8(m, r);
    goto l_48de4;

l_48d2c:
    /* 0x048D2C moveq #$0, d4 ; 0x048D2E move.b $41(a4), d4 */
    r->d[4] = (uint32_t)rd8(m, a4 + 0x41u);
    /* 0x048D32 lea.l $138(a16,d4.w*8), a1  (records of 8 bytes at 0x48E6C) */
    a1 = 0x0048E6Cu + (uint32_t)(int32_t)(int16_t)(r->d[4] & 0xFFFFu) * 8u;
    r->a[1] = a1;
    /* 0x048D38 movea.l (a1)+, a0 */
    r->a[0] = rd32(m, a1);
    a1 += 4u;
    r->a[1] = a1;
    /* 0x048D3A addq.w #$1, $7c(a4) ; 0x048D3E move.w $7c(a4), d5 */
    wr16(m, a4 + 0x7Cu, (uint16_t)(rd16(m, a4 + 0x7Cu) + 1u));
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x7Cu));
    /* 0x048D42 move.b ([a1],d5.w), d5 */
    b = rd8(m, rd32(m, a1) + (uint32_t)(int16_t)(r->d[5] & 0xFFFFu));
    r->d[5] = set_word(r->d[5], b);
    /* 0x048D46 bpl.b $48d50 */
    if ((int8_t)b < 0) {
        /* 0x048D48 move.b ([a1]), d5 ; 0x048D4C clr.w $7c(a4) */
        r->d[5] = set_word(r->d[5], rd8(m, rd32(m, a1)));
        wr16(m, a4 + 0x7Cu, 0u);
    }
    /* 0x048D50 jsr $295a8.l */
    push_long(m, r, 0x00048D56u);
    Gl_0295A8(m, r);
    goto l_48de4;

l_48d5a:
    /* 0x048D5A move.l #$48d78, $4(a4) ; 0x048D62 clr.l $10(a4) */
    wr32(m, a4 + 4u, 0x00048D78u);
    wr32(m, a4 + 0x10u, 0u);
    /* 0x048D66 move.b $62(a4), d0 ; 0x048D6A move.w $64(a4), d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x62u);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x64u));
    /* 0x048D6E jsr $4b638(pc) */
    rom_4b638(m, r, 0x00048D72u);
    /* 0x048D72 movem.l d0-d1, $18(a4)  -- then falls into the state 0x48D78 body */

    /* --- ROM 0x048D78 (next state body, entered by fall-through) --- */
    /* 0x048D72 movem.l d0-d1, $18(a4) */
    wr32(m, a4 + 0x18u, r->d[0]);
    wr32(m, a4 + 0x1Cu, r->d[1]);
    /* 0x048D78 movem.l $18(a4), d0-d1 ; 0x048D7E add.l d0, $8(a4) ; 0x048D82 add.l d1, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x18u);
    r->d[1] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[0]);
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[1]);
    /* 0x048D86 movem.l $8(a4), d0-d1 ; 0x048D8C jsr $258d8.l */
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0xCu);
    push_long(m, r, 0x00048D92u);
    Gl_0258D8(m, r);
    /* 0x048D92 moveq #$c, d3 */
    r->d[3] = 0x0000000Cu;
    /* 0x048D94 tst.b $40(a4) ; 0x048D98 bne.b $48dba */
    if (rd8(m, a4 + 0x40u) != 0) {
        goto l_48dba;
    }
    /* 0x048D9A moveq #$0, d4 ; 0x048D9C move.b $41(a4), d4 */
    r->d[4] = (uint32_t)rd8(m, a4 + 0x41u);
    /* 0x048DA0 movea.l $ba(a16,d4.w*4), a0 (long table at 0x48E5C) */
    r->a[0] = rd32(m, 0x0048E5Cu + (uint32_t)(int32_t)(int16_t)(r->d[4] & 0xFFFFu) * 4u);
    /* 0x048DA6 move.b $62(a4), d5 ; addq.b #$4 ; lsr.b #$3 ; andi.w #$1f */
    b = (uint8_t)((uint8_t)(rd8(m, a4 + 0x62u) + 4u) >> 3);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(b & 0x1Fu);
    /* 0x048DB2 jsr $2d784.l */
    push_long(m, r, 0x00048DB8u);
    Gl_02D784(m, r);
    goto l_48de4;

l_48dba:
    /* 0x048DBA moveq #$0, d4 ; 0x048DBC move.b $41(a4), d4 */
    r->d[4] = (uint32_t)rd8(m, a4 + 0x41u);
    /* 0x048DC0 lea.l $aa(a16,d4.w*8), a1 (records of 8 bytes at 0x48E6C) */
    a1 = 0x0048E6Cu + (uint32_t)(int32_t)(int16_t)(r->d[4] & 0xFFFFu) * 8u;
    r->a[1] = a1;
    /* 0x048DC6 movea.l (a1)+, a0 */
    r->a[0] = rd32(m, a1);
    a1 += 4u;
    r->a[1] = a1;
    /* 0x048DC8 addq.w #$1, $7c(a4) ; 0x048DCC move.w $7c(a4), d5 */
    wr16(m, a4 + 0x7Cu, (uint16_t)(rd16(m, a4 + 0x7Cu) + 1u));
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x7Cu));
    /* 0x048DD0 move.b ([a1],d5.w), d5 */
    b = rd8(m, rd32(m, a1) + (uint32_t)(int16_t)(r->d[5] & 0xFFFFu));
    r->d[5] = set_word(r->d[5], b);
    /* 0x048DD4 bpl.b $48dde */
    if ((int8_t)b < 0) {
        /* 0x048DD6 move.b ([a1]), d5 ; 0x048DDA clr.w $7c(a4) */
        r->d[5] = set_word(r->d[5], rd8(m, rd32(m, a1)));
        wr16(m, a4 + 0x7Cu, 0u);
    }
    /* 0x048DDE jsr $2d784.l */
    push_long(m, r, 0x00048DE4u);
    Gl_02D784(m, r);

l_48de4:
    /* 0x048DE4 tst.b -$5ce4(a5) ; 0x048DE8 bne.b $48e58 */
    if (rd8(m, a5 - 0x5CE4u) != 0) {
        goto l_48e58;
    }
    /* 0x048DEA cmpi.w #$7, $3a(a4) ; 0x048DF0 bcc.b $48e42 */
    if (rd16(m, a4 + 0x3Au) >= 0x0007u) {
        goto l_48e42;
    }
    /* 0x048DF2 moveq #$0, d0 ; 0x048DF4 move.b $41(a4), d0 */
    r->d[0] = (uint32_t)rd8(m, a4 + 0x41u);
    /* 0x048DF8 tst.b $40(a4) ; 0x048DFC bne.b $48e06 */
    if (rd8(m, a4 + 0x40u) != 0) {
        /* 0x048E06 movea.l $13a(a16,d0.w*4), a0 (long table at 0x48F42) */
        r->a[0] = rd32(m, 0x0048F42u + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u);
    } else {
        /* 0x048DFE movea.l $132(a16,d0.w*4), a0 (long table at 0x48F32) */
        r->a[0] = rd32(m, 0x0048F32u + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4u);
    }
    /* 0x048E0C movea.l $70(a4), a1 */
    a1 = rd32(m, a4 + 0x70u);
    r->a[1] = a1;
    /* 0x048E10 movem.w $74(a4), d0-d1 (movem.w sign-extends into Dn) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x74u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x76u);
    /* 0x048E16 add.w (a1)+, d0 ; 0x048E18 add.w (a1), d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a1)));
    a1 += 2u;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a1)));
    r->a[1] = a1;
    /* 0x048E1A ext.l d0 ; 0x048E1C asl.l #$8, d0 ; 0x048E1E add.l -$2968(a5), d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) << 8);
    r->d[0] += rd32(m, a5 - 0x2968u);
    /* 0x048E22 ext.l d1 ; 0x048E24 asl.l #$8, d1 */
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu) << 8);
    /* 0x048E26 move.l $78.w, d2 */
    r->d[2] = rd32(m, 0x00000078u);
    /* 0x048E2A moveq #$c, d3 */
    r->d[3] = 0x0000000Cu;
    /* 0x048E2C move.w $3a(a4), d5 ; 0x048E30 move.w $160(a16,d5.w*2), d5 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x3Au));
    w = rd16(m, 0x0048F92u + (uint32_t)(int32_t)(int16_t)(r->d[5] & 0xFFFFu) * 2u);
    r->d[5] = set_word(r->d[5], w);
    /* 0x048E36 jsr $295a8.l */
    push_long(m, r, 0x00048E3Cu);
    Gl_0295A8(m, r);
    /* 0x048E3C addq.w #$1, $3a(a4) ; 0x048E40 bra.b $48e56 */
    wr16(m, a4 + 0x3Au, (uint16_t)(rd16(m, a4 + 0x3Au) + 1u));
    /* 0x048E56 rts */
    r->a[7] += 4u;
    return 0;

l_48e42:
    /* 0x048E42 addi.w #$b0, d1 ; 0x048E46 cmpi.w #$160, d1 ; 0x048E4A bhi.b $48e58 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x00B0u));
    if ((uint16_t)r->d[1] > 0x0160u) {
        goto l_48e58;
    }
    /* 0x048E4C addi.w #$90, d0 ; 0x048E50 cmpi.w #$120, d0 ; 0x048E54 bhi.b $48e58 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0090u));
    if ((uint16_t)r->d[0] > 0x0120u) {
        goto l_48e58;
    }
    /* 0x048E56 rts */
    r->a[7] += 4u;
    return 0;

l_48e58:
    /* 0x048E58 clr.w (a4) ; 0x048E5A rts */
    wr16(m, a4, 0u);
    r->a[7] += 4u;
    return 0;
}
