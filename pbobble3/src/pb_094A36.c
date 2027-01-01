/* ROM 0x094A36: 1P/VS character/mode setup screen task coroutine with fades, tilemap UI, BGM change, and trap #5 yields. */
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

/* ROM 0x002FF4: C-callable palette fade-in wrapper from 0x0031FA via Pb_002F00; returns slot pointer in D0. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;

    wr32(m, a6_frame, r->a[6]);                     /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[1] = rd32(m, a6_frame + 8u);               /* 0x002FFC movea.l $8(a6), a1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a6_frame + 0x0Cu) << 6)); /* 0x003000,0x003010 */
    r->d[1] = set_word(r->d[1], rd16(m, a6_frame + 0x0Eu)); /* 0x003004 move.w $e(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, a6_frame + 0x10u)); /* 0x003008 move.w $10(a6), d2 */
    r->a[0] = 0x000031FAu;                          /* 0x00300C lea.l $31fa(pc), a0 */

    push_long(m, r, 0x00003016u);                   /* 0x003012 jsr $2f00(pc) */
    if (Pb_002F00(m, r) < 0) return -1;

    r->d[0] = r->a[0];                              /* 0x003016 move.l a0, d0 */
    r->d[1] = rd32(m, save_sp + 0u);                /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x00301C unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x00301E rts */
    return 0;
}

/* partial 0x003E00: stop sound/BGM channel for word arg on stack. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint16_t id = rd16(m, sp + 4u);                 /* 0x003E04 move.w $1c(a7), d0 */
    uint32_t a1 = 0x00C00000u;                      /* 0x003E08 lea.l $c00000.l, a1 */
    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x003E0E..0x003E12 */
    uint32_t a0 = rd32(m, rd32(m, a5 - 0x1B5Cu) + (uint32_t)(int32_t)(int16_t)id * 4u); /* 0x003E14..0x003E18 */
    uint8_t cmd = rd8(m, a0++);                     /* 0x003E1C..0x003E1E */
    int16_t disp = (int16_t)rd16(m, 0x00003E38u + (uint32_t)cmd * 2u); /* 0x003E20 */
    uint32_t target = (uint32_t)(0x00003E38 + (int32_t)disp);

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    r->d[0] = (uint16_t)disp;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (target) {
    case 0x00003E42u:                               /* 0x003E42..0x003E78 */
        {
            uint8_t idx = rd8(m, a0) & 0x7Fu;
            uint32_t tbl = a5 - 0x1B54u;
            uint8_t v = rd8(m, tbl + idx);
            r->d[0] = idx;
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | v;
            r->a[2] = tbl;
            if (v != 0u) {
                uint32_t pkt = a5 - 0x1AD4u;
                wr8(m, tbl + idx, 0u);
                wr16(m, pkt, 0x0486u);
                wr8(m, pkt + 2u, v);
                wr8(m, pkt + 3u, 0u);
                r->a[2] = pkt + 4u;
                push_long(m, r, 0x00003E6Au);
                if (Pb_003C32(m, r) < 0) return -1;
                wr16(m, pkt, 0x0382u);
                wr8(m, pkt + 2u, v);
                r->a[2] = pkt + 3u;
                push_long(m, r, 0x00003E78u);
                if (Pb_003C32(m, r) < 0) return -1;
            }
            r->a[7] += 4u;
            break;
        }
    case 0x00003E7Au:
        if (Pb_003E7A(m, r) < 0) return -1;
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;                              /* 0x003EAA rts */
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)r->d[1];
    wr16(m, a1 + 0x480u, (uint16_t)(d1w + d1w));    /* 0x003E2C..0x003E2E */
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

/* ROM 0x08CAE8: switch active BGM id at A5+0x2EDE to word arg, stopping previous BGM if active. */
static int sub_08CAE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 8u;
    uint16_t new_id, cur_id;

    wr32(m, a6_frame, r->a[6]);                     /* 0x08CAE8 link.w a6, #$0 */
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x08CAEC movem.l d0-d1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);

    new_id = rd16(m, a6_frame + 8u);                /* 0x08CAF0 move.w $8(a6), d0 */
    cur_id = rd16(m, a5 + 0x2EDEu);                 /* 0x08CAF4 move.w $2ede(a5), d1 */
    r->d[0] = set_word(r->d[0], new_id);
    r->d[1] = set_word(r->d[1], cur_id);

    if ((int16_t)cur_id >= 0) {                     /* 0x08CAF8 bmi.b $8cb0a */
        if (new_id == cur_id) {                     /* 0x08CAFA..0x08CAFC cmp.w d1, d0 ; beq.b $8cb1a */
            goto done;
        }
        push_word(m, r, cur_id);                    /* 0x08CAFE move.w d1, -(a7) */
        push_long(m, r, 0x0008CB06u);               /* 0x08CB00 jsr $3e00.l */
        if (sub_003E00(m, r) < 0) return -1;
        r->a[7] += 2u;                              /* 0x08CB06 lea.l $2(a7), a7 */
    }
    wr16(m, a5 + 0x2EDEu, new_id);                  /* 0x08CB0A move.w d0, $2ede(a5) */
    push_word(m, r, new_id);                        /* 0x08CB0E move.w d0, -(a7) */
    push_long(m, r, 0x0008CB16u);                   /* 0x08CB10 jsr $3c72.l */
    if (Pb_003C72(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x08CB16 lea.l $2(a7), a7 */

done:
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08CB1A movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x08CB1E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08CB20 rts */
    return 0;
}

/* partial 0x08CB22: stop active BGM if A5+0x2EDE >= 0 and reset A5+0x2EDE to 0xFFFF. */
static int sub_08CB22(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    int16_t d0w;
    int rc;

    push_long(m, r, r->d[0]);                       /* 0x08CB22 movem.l d0, -(a7) */
    d0w = (int16_t)rd16(m, a5 + 0x2EDEu);           /* 0x08CB26 move.w $2ede(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)d0w);
    if (d0w >= 0) {                                 /* 0x08CB2A bmi.b $8cb3e */
        push_word(m, r, (uint16_t)d0w);             /* 0x08CB2C move.w d0, -(a7) */
        push_long(m, r, 0x0008CB34u);               /* 0x08CB2E jsr $3e00.l */
        if ((rc = sub_003E00(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x08CB34 lea.l $2(a7), a7 */
        wr16(m, a5 + 0x2EDEu, 0xFFFFu);             /* 0x08CB38 move.w #$ffff, $2ede(a5) */
    }
    r->sr = (r->sr & ~0x000Fu) | 0x0008u;           /* move.w $2ede(a5) / move.w #$ffff leaves N=1, Z=V=C=0 */
    r->d[0] = rd32(m, sp - 4u);                     /* 0x08CB3E movem.l (a7)+, d0 */
    r->a[7] = sp + 4u;                              /* 0x08CB42 rts */
    return 0;
}

/* ROM 0x08ABB4: batch fade-in palette entries from null-terminated table A0 at speed D0.w via 0x002FF4. */
static int sub_08ABB4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint16_t d4w = (uint16_t)r->d[0];               /* 0x08ABB8 move.w d0, d4 */
    uint32_t a0 = r->a[0];

    r->a[7] = save_sp;                              /* 0x08ABB4 movem.l d0-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {
        uint32_t d3 = rd32(m, a0);                  /* 0x08ABBA move.l (a0)+, d3 */
        uint32_t d1, d2;
        a0 += 4u;
        r->d[3] = d3;
        r->a[0] = a0;
        if (d3 == 0u) {                             /* 0x08ABBC beq.b $8abda */
            break;
        }
        d1 = rd16(m, a0);                           /* 0x08ABBE..0x08ABC2 */
        a0 += 2u;
        d2 = rd16(m, a0);                           /* 0x08ABC0..0x08ABC4 */
        a0 += 2u;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        push_word(m, r, (uint16_t)d2);              /* 0x08ABC6 move.w d2, -(a7) */
        push_word(m, r, d4w);                       /* 0x08ABC8 move.w d4, -(a7) */
        push_word(m, r, (uint16_t)d1);              /* 0x08ABCA move.w d1, -(a7) */
        push_long(m, r, d3);                        /* 0x08ABCC move.l d3, -(a7) */
        push_long(m, r, 0x0008ABD4u);               /* 0x08ABCE jsr $2ff4.l */
        if (sub_002FF4(m, r) < 0) return -1;
        r->a[7] += 10u;                             /* 0x08ABD4 lea.l $a(a7), a7 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08ABDA movem.l (a7)+, d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x08ABDE rts */
    return 0;
}

/* ROM 0x08BCB4: reset all 4 playfield and 4 sprite layer clip/scroll slots to 0xE7. */
static int sub_08BCB4(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_bg[4] = { 0x0008BCC6u, 0x0008BCDCu, 0x0008BCF2u, 0x0008BD08u };
    static const uint32_t ret_sp[4] = { 0x0008BD1Eu, 0x0008BD34u, 0x0008BD4Au, 0x0008BD60u };
    uint16_t i;

    for (i = 0u; i < 4u; i++) {                     /* 0x08BCB4..0x08BD08 */
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0x0000u);
        push_word(m, r, i);
        push_long(m, r, ret_bg[i]);
        if (Pb_08BD66(m, r) < 0) return -1;
        r->a[7] += 6u;
    }
    for (i = 0u; i < 4u; i++) {                     /* 0x08BD0C..0x08BD60 */
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0x0000u);
        push_word(m, r, i);
        push_long(m, r, ret_sp[i]);
        if (Pb_08BDB8(m, r) < 0) return -1;
        r->a[7] += 6u;
    }

    r->a[7] += 4u;                                  /* 0x08BD64 rts */
    return 0;
}

static int yield_trap5(const f3mem_t *m, f3regs_t *r, uint32_t resume_pc)
{
    uint32_t sp = r->a[7];

    wr16(m, sp - 2u, 0x0094u);
    wr32(m, sp - 6u, resume_pc);
    wr16(m, sp - 8u, r->sr);
    r->a[7] = sp - 8u;
    r->sr = (r->sr & 0x3FFFu) | 0x2000u;
    r->pc = 0x00001108u;
    return 0;
}

int Pb_094A36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x094A36u: goto L_094A36;
    case 0x094A38u: goto L_094A38;
    case 0x094A54u: goto L_094A54;
    case 0x094A5Cu: goto L_094A5C;
    case 0x094A64u: goto L_094A64;
    case 0x094AB4u: goto L_094AB4;
    case 0x094AD2u: goto L_094AD2;
    case 0x094AD4u: goto L_094AD4;
    case 0x094AE0u: goto L_094AE0;
    case 0x094AE4u: goto L_094AE4;
    case 0x094B08u: goto L_094B08;
    case 0x094B6Cu: goto L_094B6C;
    case 0x094B74u: goto L_094B74;
    default: return -1;
    }

L_094A36:
    return yield_trap5(m, r, 0x00094A38u);          /* 0x094A36 trap #$5 */

L_094A38:
    wr16(m, a5 + 0x302Cu, rd16(m, a5 - 0x46Cu));    /* 0x094A38 move.w -$46c(a5), $302c(a5) */
    push_word(m, r, 0x00B5u);                       /* 0x094A3E move.w #$b5, -(a7) */
    push_long(m, r, 0x00094A48u);                   /* 0x094A42 jsr $8cae8.l */
    if (sub_08CAE8(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x094A48 lea.l $2(a7), a7 */
    wr8(m, 0x0041F868u, 0u);                        /* 0x094A4C clr.b $41f868.l */
    r->pc = 0x00094A52u;                            /* 0x094A52 trap #$5 */
    return 0;

L_094A54:
    push_long(m, r, 0x00094A5Au);                   /* 0x094A54 jsr $593c.l */
    if (sub_00593C(m, r) < 0) return -1;
    r->pc = 0x00094A5Au;                            /* 0x094A5A trap #$5 */
    return 0;

L_094A5C:
    push_long(m, r, 0x00094A62u);                   /* 0x094A5C jsr $8bcb4.l */
    if (sub_08BCB4(m, r) < 0) return -1;
    r->pc = 0x00094A62u;                            /* 0x094A62 trap #$5 */
    return 0;

L_094A64:
    wr16(m, a5 - 0x640u, 0u);                       /* 0x094A64 clr.w -$640(a5) */
    wr16(m, a5 - 0x638u, 0u);                       /* 0x094A68 clr.w -$638(a5) */
    wr16(m, a5 - 0x650u, 0u);                       /* 0x094A6C clr.w -$650(a5) */
    wr16(m, a5 - 0x648u, 0xFFF8u);                  /* 0x094A70 move.w #$fff8, -$648(a5) */
    wr16(m, a5 - 0x660u, 0xFFD8u);                  /* 0x094A76 move.w #$ffd8, -$660(a5) */
    wr16(m, a5 - 0x658u, 0xFFF8u);                  /* 0x094A7C move.w #$fff8, -$658(a5) */
    wr32(m, a5 + 0x3048u, 0u);                      /* 0x094A82 clr.l $3048(a5) */
    wr32(m, a5 + 0x304Cu, 0u);                      /* 0x094A86 clr.l $304c(a5) */
    wr32(m, a5 + 0x3050u, 0u);                      /* 0x094A8A clr.l $3050(a5) */
    wr32(m, a5 + 0x3054u, 0u);                      /* 0x094A8E clr.l $3054(a5) */
    wr16(m, a5 + 0x3048u, 0u);                      /* 0x094A92 move.w #$0, $3048(a5) */
    wr16(m, a5 + 0x304Cu, 0xFFF8u);                 /* 0x094A98 move.w #$fff8, $304c(a5) */
    wr16(m, a5 + 0x3050u, 0xFFD8u);                 /* 0x094A9E move.w #$ffd8, $3050(a5) */
    wr16(m, a5 + 0x3054u, 0xFFF8u);                 /* 0x094AA4 move.w #$fff8, $3054(a5) */
    wr32(m, a5 + 0x3040u, 0u);                      /* 0x094AAA clr.l $3040(a5) */
    wr32(m, a5 + 0x3044u, 0u);                      /* 0x094AAE clr.l $3044(a5) */
    r->pc = 0x00094AB2u;                            /* 0x094AB2 trap #$5 */
    return 0;

L_094AB4:
    r->a[0] = (rd16(m, 0x001FFFFEu) == 1u) ? 0x00096228u : 0x00096274u; /* 0x094AB4..0x094AC2 */
    r->d[0] = set_word(r->d[0], 5u);                /* 0x094AC6 move.w #$5, d0 */
    push_long(m, r, 0x00094AD0u);                   /* 0x094ACA jsr $8abb4.l */
    if (sub_08ABB4(m, r) < 0) return -1;
    r->pc = 0x00094AD0u;                            /* 0x094AD0 trap #$5 */
    return 0;

L_094AD2:
    return yield_trap5(m, r, 0x00094AD4u);          /* 0x094AD2 trap #$5 */

L_094AD4:
    push_long(m, r, 0x00094AD8u);                   /* 0x094AD4 bsr.w $956a8 */
    if (Pb_0956A8(m, r) < 0) return -1;
    push_long(m, r, 0x00094ADCu);                   /* 0x094AD8 bsr.w $95e26 */
    if (Pb_095E26(m, r) < 0) return -1;
    push_long(m, r, 0x00094AE0u);                   /* 0x094ADC bsr.w $958ea */
    wr16(m, a5 - 0x3F4u, 0x001Fu);                  /* 0x0958EA move.w #$1f, -$3f4(a5) */
    r->sr &= ~0x000Fu;                              /* move.w #$1f clears N/Z/V/C */
    return yield_trap5(m, r, 0x000958F2u);          /* 0x0958F0 trap #$5 */

L_094AE0:
    push_long(m, r, 0x00094AE4u);                   /* 0x094AE0 bsr.w $956f0 */
    r->pc = 0x000956F0u;
    if (Pb_0956F0(m, r) < 0) return -1;
    if (r->pc == 0x00001108u) {
        return 0;
    }

L_094AE4:
    push_long(m, r, 0x00094AE8u);                   /* 0x094AE4 bsr.w $94da8 */
    if (Pb_094DA8(m, r) < 0) return -1;
    r->a[0] = 0x00096228u;                          /* 0x094AE8 lea.l $96228(pc), a0 */
    if (rd16(m, 0x001FFFFEu) != 1u) {               /* 0x094AEC..0x094AF4 cmpi.w #$1, $1ffffe.l ; beq.b $94afa */
        r->a[0] = 0x00096274u;                      /* 0x094AF6 lea.l $96274(pc), a0 */
    }
    r->d[0] = set_word(r->d[0], 5u);                /* 0x094AFA move.w #$5, d0 */
    r->sr &= ~0x000Fu;
    push_long(m, r, 0x00094B04u);                   /* 0x094AFE jsr $8abe0.l */
    if (Pb_08ABE0(m, r) < 0) return -1;
    push_long(m, r, 0x00094B08u);                   /* 0x094B04 bsr.w $95918 */
    r->pc = 0x00095918u;
    if (Pb_095918(m, r) < 0) return -1;
    return 0;

L_094B08:
    {
        uint16_t mode = rd16(m, a5 + 0x305Au);      /* 0x094B08 cmpi.w #$2, $305a(a5) */
        if (mode == 2u) {                           /* 0x094B0E bne.b $94b22 */
            wr8(m, 0x0041F858u, 0u);                /* 0x094B10 move.b #$0, $41f858.l */
            wr8(m, 0x0041F859u, 7u);                /* 0x094B18 move.b #$7, $41f859.l */
            r->sr &= ~0x000Fu;                      /* 0x094B20 bra.b $94b6a */
        } else if (mode == 1u) {                    /* 0x094B22..0x094B28 cmpi.w #$1, $305a(a5) ; bne.b $94b46 */
            if (rd16(m, a5 + 0x302Cu) == 1u) {      /* 0x094B2A..0x094B30 cmpi.w #$1, $302c(a5) ; bne.b $94b3c */
                wr8(m, 0x0041F858u, 0u);            /* 0x094B32 move.b #$0, $41f858.l */
                r->sr = (r->sr & ~0x000Fu) | 0x0004u; /* 0x094B3A bra.b $94b6a */
            } else {
                wr8(m, 0x0041F859u, 7u);            /* 0x094B3C move.b #$7, $41f859.l */
                r->sr &= ~0x000Fu;                  /* 0x094B44 bra.b $94b6a */
            }
        } else if (mode == 0u) {                    /* 0x094B46..0x094B4C cmpi.w #$0, $305a(a5) ; bne.b $94b6a */
            uint16_t flag;
            wr8(m, 0x0041F858u, 0u);                /* 0x094B4E move.b #$0, $41f858.l */
            wr8(m, 0x0041F859u, 0u);                /* 0x094B56 move.b #$0, $41f859.l */
            flag = rd16(m, a5 + 0x305Cu);           /* 0x094B5E tst.w $305c(a5) */
            r->sr &= ~0x000Fu;
            if ((int16_t)flag < 0) r->sr |= 0x0008u;
            if (flag == 0u) {
                r->sr |= 0x0004u;                   /* 0x094B62 bne.b $94b6a */
                push_long(m, r, 0x00094B6Au);       /* 0x094B64 jsr $8cb22.l */
                if (sub_08CB22(m, r) < 0) return -1;
            }
        } else {
            r->sr &= ~0x000Fu;                      /* 0x094B46 cmpi.w #$0, $305a(a5) */
            if ((int16_t)mode < 0) r->sr |= 0x0008u;
        }
        return yield_trap5(m, r, 0x00094B6Cu);      /* 0x094B6A trap #$5 */
    }

L_094B6C:
    push_long(m, r, 0x00094B72u);                   /* 0x094B6C jsr $593c.l */
    if (sub_00593C(m, r) < 0) return -1;
    r->pc = 0x00094B72u;                            /* 0x094B72 trap #$5 */
    return 0;

L_094B74:
    {
        uint32_t ret = rd32(m, r->a[7]);            /* 0x094B74 rts */
        r->a[7] += 4u;
        if (ret == 0x0008D75Eu) {                   /* 0x08D75E bra.b $8d778 ; 0x08D778 trap #$5 */
            return yield_trap5(m, r, 0x0008D77Au);
        }
        r->pc = 0x00094B74u;
        return 0;
    }
}
