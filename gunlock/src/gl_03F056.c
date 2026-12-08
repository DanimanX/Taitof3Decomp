/* ROM 0x03F056: pick this frame's roll angle from the 8-entry table at
 * 0x3F10E using (A4+0xD6 + A4+0x8A) & 7, store it in A4+0x60, arm the next
 * state (A4+0x04 = 0x03F074) and fall through into 0x03F074.
 *
 *  03F056  D0 = (A4+0xD6 + A4+0x8A) & 7 ; D0 = 0x3F10E[D0]
 *  03F068  A4+0x60 = D0.b ; A4+0x04 = 0x03F074
 */
#include "gl_auto.h"

static uint32_t s_tbl_cos(const f3mem_t *m, uint32_t v)
{
    uint16_t w = rd16(m, 0x009F76u + (uint32_t)(v & 0xFFu) * 2u);
    return (uint32_t)(int32_t)(int16_t)w;
}

static uint32_t s_tbl_sin(const f3mem_t *m, uint32_t v)
{
    uint16_t w = rd16(m, 0x009EF6u + (uint32_t)(v & 0xFFu) * 2u);
    return (uint32_t)(int32_t)(int16_t)w;
}

static int s_03F2B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint32_t d0, d2, d6;

    d2 = r->d[2];                               /* speed comes in D2 */
    d6 = r->d[6] & 0xFFFFu;                     /* heading word */

    /* ---- X velocity from cos ---- */
    push_long(m, r, 0x03F2BAu);                 /* 0x03F2B4 jsr $9E5E */
    d0 = s_tbl_cos(m, d6);                      /* 0x03F2B4..0x03F2B8 */
    r->a[7] += 4u;
    a0 = 0x009F76u;                             /* helper's lea.l $9f76(pc),a0 */
    d0 = d0 << 6;                               /* 0x03F2BA asl.l #6,d0 */
    d0 = (d0 << 16) | (d0 >> 16);               /* 0x03F2BC swap d0 */
    d0 = (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) *
                    (int32_t)(int16_t)(d2 & 0xFFFFu)); /* 0x03F2BE muls.w d2,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 4);          /* 0x03F2C0 asr.l #4,d0 */
    d0 = d0 - rd32(m, a4 + 0x18u);              /* 0x03F2C2 sub.l $18(a4),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 6);          /* 0x03F2C6 asr.l #6,d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + d0); /* 0x03F2C8 add.l d0,$18(a4) */

    /* ---- Y velocity from sin ---- */
    push_long(m, r, 0x03F2D4u);                 /* 0x03F2CC move.w d6,d0 ; 0x03F2CE jsr $9E4E */
    d0 = s_tbl_sin(m, d6);                      /* 0x03F2CE..0x03F2D2 */
    r->a[7] += 4u;
    a0 = 0x009EF6u;                             /* helper's lea.l $9ef6(pc),a0 */
    d0 = d0 << 6;                               /* 0x03F2D4 asl.l #6,d0 */
    d0 = (d0 << 16) | (d0 >> 16);               /* 0x03F2D6 swap d0 */
    d0 = (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) *
                    (int32_t)(int16_t)(d2 & 0xFFFFu)); /* 0x03F2D8 muls.w d2,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 4);          /* 0x03F2DA asr.l #4,d0 */
    d0 = d0 - rd32(m, a4 + 0x1Cu);              /* 0x03F2DC sub.l $1c(a4),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 6);          /* 0x03F2E0 asr.l #6,d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + d0); /* 0x03F2E2 add.l d0,$1c(a4) */

    /* ---- bra 0x3F2A0 shared tail ---- */
    d0 = rd32(m, a4 + 0x18u);                   /* 0x03F2A0 move.l $18(a4),d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + d0); /* 0x03F2A4 add.l d0,$8(a4) */
    d0 = rd32(m, a4 + 0x1Cu);                   /* 0x03F2A8 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0); /* 0x03F2AC add.l d0,$c(a4) */

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[2] = d2;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    r->a[7] += 4u;                              /* 0x03F2B0 rts */
    return 0;
}

/* ROM 0x025B6A: probe four 2x2 tilemap cells at 0x616000 for screen
 * coordinates (D0,D1).  The ROM's caller tests the Z flag left by the final
 * `tst.w 2(a2,dX.w)`, which the accepted translation does not export, so this
 * copy tracks it (registers and memory are identical to Gl_025B6A). */
static int s_25B6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t scale_b;
    uint16_t d0w, d1w, d2w;
    int z;

    scale_b = rd8(m, a5 - 0x7F2Eu);                        /* 0x025B6A */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | scale_b;
    if (scale_b != 0u) {
        int16_t f = (int16_t)(0x100 - (int16_t)scale_b);
        r->d[2] = set_word(r->d[2], (uint16_t)f);
        r->d[0] = (uint32_t)(((int32_t)(int16_t)r->d[0] * (int32_t)f) >> 8);
        r->d[1] = (uint32_t)(((int32_t)(int16_t)r->d[1] * (int32_t)f) >> 8);
    }

    d0w = (uint16_t)r->d[0] + 0x68u;                       /* 0x025B82 */
    d1w = (uint16_t)r->d[1] + 0x98u;
    d0w = (uint16_t)(((d0w + rd16(m, a5 - 0x40F2u)) << 4) & 0x1F00u);
    d1w = (uint16_t)((((int16_t)(d1w + rd16(m, a5 - 0x40F0u))) >> 2) & 0x00FCu);
    r->a[2] = 0x616000u;                                   /* 0x025B9E */

    d2w = (uint16_t)(d0w + d1w);                           /* 0x025BA4 */
    z = rd16(m, r->a[2] + 2u + (uint32_t)(int32_t)(int16_t)d2w) == 0u;
    if (z) goto done;                                      /* 0x025BAC */
    d1w = (uint16_t)((d1w + 4u) & 0x00FCu);                /* 0x025BAE */
    d2w = (uint16_t)(d0w + d1w);
    z = rd16(m, r->a[2] + 2u + (uint32_t)(int32_t)(int16_t)d2w) == 0u;
    if (z) goto done;                                      /* 0x025BBC */
    d0w = (uint16_t)((d0w + 0x100u) & 0x1F00u);            /* 0x025BBE */
    d2w = (uint16_t)(d0w + d1w);
    z = rd16(m, r->a[2] + 2u + (uint32_t)(int32_t)(int16_t)d2w) == 0u;
    if (z) goto done;                                      /* 0x025BCE */
    d1w = (uint16_t)((d1w - 4u) & 0x00FCu);                /* 0x025BD0 */
    d0w = (uint16_t)(d0w + d1w);
    z = rd16(m, r->a[2] + 2u + (uint32_t)(int32_t)(int16_t)d0w) == 0u;
done:
    r->d[0] = set_word(r->d[0], d0w);                      /* 0x025BDC rts */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;
    return z;
}

static int s_03F344(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    /* 0x03F344: 0x03079C with A0 = A4+0x3C (0x30798 is that lea + fallthrough) */
    push_long(m, r, 0x03F34Au);
    r->a[0] = a4 + 0x3Cu;
    Gl_03079C(m, r);

    if ((uint16_t)r->d[1] != 0u) {              /* 0x03F34A tst.w d1 ; 0x03F34C bne.w $3f6d0 */
        return -1;                              /* 0x03F6D0 not translated yet */
    }

    {   /* 0x03F350..0x03F358: D5 = ((byte A4+0x38 + 8) >> 4) & 0x0F */
        uint8_t b = rd8(m, a4 + 0x38u);
        r->d[5] = 0u;                           /* 0x03F350 moveq #0,d5 */
        r->d[5] = (uint32_t)(uint8_t)((uint8_t)(b + 8u) >> 4); /* 0x03F352..0x03F358 */
    }

    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x03F35A */
    r->d[1] = rd32(m, a4 + 0x0Cu);              /* 0x03F35E */
    r->d[2] = rd32(m, a4 + 0x10u);              /* 0x03F362 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u)); /* 0x03F366 move.w $46(a4),d3 */
    r->a[0] = 0x000C0C10u;                      /* 0x03F36A lea.l $c0c10,a0 */
    push_long(m, r, 0x03F376u);                 /* 0x03F370 jsr $29bd8 */
    Gl_029BD8(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);     /* 0x03F376 move.w d0,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);     /* 0x03F37A move.w d1,$26(a4) */
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);       /* 0x03F37E move.b d4,$44(a4) */

    push_movem(m, r, 0x0178u);                  /* 0x03F382 movem.l d3-d6/a0,-(a7) */
    push_long(m, r, 0x03F38Au);                 /* 0x03F386 jsr $3f72e(pc) */
    if (rd8(m, a4 + 0xF2u) != 0u) {
        return -1;                              /* 0x03F72E body needs 0x47E32 (indirect jmp) */
    }
    r->a[7] += 4u;                              /* 0x03F774 rts of 0x3F72E */

    /* 0x03F38A movem.l (a7)+,d3-d6/a0: lowest register at the lowest address */
    r->d[3] = rd32(m, r->a[7] + 0u); r->a[7] += 4u;
    r->d[4] = rd32(m, r->a[7] + 0u); r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7] + 0u); r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7] + 0u); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7] + 0u); r->a[7] += 4u;

    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x03F38E */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    push_long(m, r, 0x03F3A4u);                 /* 0x03F39E jsr $2b310 */
    Gl_02B310(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x03F3A4 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->a[0] = 0x000C0C70u;                      /* 0x03F3B4 lea.l $c0c70,a0 */
    push_long(m, r, 0x03F3C0u);                 /* 0x03F3BA jsr $29bd8 */
    Gl_029BD8(m, r);

    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x03F3C0 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    push_long(m, r, 0x03F3D6u);                 /* 0x03F3D0 jsr $2b310 */
    Gl_02B310(m, r);

    if (rd8(m, a4 + 0xD2u) != 0u) {             /* 0x03F3D6 tst.b $d2(a4) ; 0x03F3DA beq $3f3f0 */
        int z;
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u)); /* 0x03F3DC move.w $24(a4),d0 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x26u)); /* 0x03F3E0 move.w $26(a4),d1 */
        push_long(m, r, 0x03F3EAu);             /* 0x03F3E4 jsr $25b6a */
        z = s_25B6A(m, r);
        if (!z) goto at_3f40c;                  /* 0x03F3EA bne.b $3f40c */
        wr8(m, a4 + 0xD2u, 0u);                 /* 0x03F3EC sf.b $d2(a4) */
    }

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x03F3F0 move.b $44(a4),d4 */
    r->d[2] = set_word(r->d[2], 5u);            /* 0x03F3F4 move.w #$5,d2 */
    push_long(m, r, 0x03F3FEu);                 /* 0x03F3F8 jsr $3058a */
    Gl_03058A(m, r);

    r->d[2] = rd32(m, a4 + 0x3Cu);              /* 0x03F3FE move.l $3c(a4),d2 */
    r->d[2] &= 0xFF00FF00u;                     /* 0x03F402 andi.l #$ff00ff00,d2 */
    wr8(m, a4 + 0xD0u, (r->d[2] != 0u) ? 0xFFu : 0x00u); /* 0x03F408 sne.b $d0(a4) */

at_3f40c:
    if (rd8(m, a4 + 0xD4u) == 0u) {             /* 0x03F40C tst.b $d4(a4) ; 0x03F410 bne $3f414 */
        r->a[7] += 4u;                          /* 0x03F412 rts */
        return 0;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u)); /* 0x03F414 move.w $24(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x26u)); /* 0x03F418 move.w $26(a4),d1 */
    w = (uint16_t)((uint16_t)r->d[1] + 0xB0u); /* 0x03F41C addi.w #$b0,d1 */
    r->d[1] = set_word(r->d[1], w);
    if (w > 0x160u) goto tail_3f6c6;            /* 0x03F420 cmpi.w #$160,d1 ; 0x03F424 bhi */
    w = (uint16_t)((uint16_t)r->d[0] + 0xA0u); /* 0x03F428 addi.w #$a0,d0 */
    r->d[0] = set_word(r->d[0], w);
    if (w > 0x140u) goto tail_3f6c6;            /* 0x03F42C cmpi.w #$140,d0 ; 0x03F430 bhi */

    r->a[7] += 4u;                              /* 0x03F434 rts */
    return 0;

tail_3f6c6:
    /* 0x03F6C6 jsr $30880 (lea A4+0x3C,A0 + fallthrough into 0x030884) ;
     * clr.w (A4) ; rts */
    push_long(m, r, 0x03F6CCu);
    r->a[0] = a4 + 0x3Cu;
    Gl_030884(m, r);
    wr16(m, a4, 0u);
    r->a[7] += 4u;
    return 0;
}

static int s_03F0C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int32_t)rd32(m, a4 + 0x10u) < 0x7000) {     /* 0x03F0C8 cmpi.l #$7000 ; 0x03F0D0 bpl */
        if ((int32_t)rd32(m, a4 + 0x20u) < 0x200) {  /* 0x03F0D2 cmpi.l #$200 ; 0x03F0DA bpl */
            wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + 0x40u); /* 0x03F0DC addi.l #$40 */
        }
    } else {                                         /* 0x03F0E6 move.l $20(a4),d0 ; 0x03F0EA ble $3f0fc */
        if ((int32_t)rd32(m, a4 + 0x20u) > 0) {
            wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) - 0x40u); /* 0x03F0EC subi.l #$40 */
        }
    }
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + rd32(m, a4 + 0x20u)); /* 0x03F0F4/0x03F0F8 */

    r->d[2] = rd32(m, a4 + 0x64u);                   /* 0x03F0FC move.l $64(a4),d2 */
    r->d[6] = 0u;                                    /* 0x03F100 moveq #0,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u); /* 0x03F102 move.b $60(a4),d6 */
    push_long(m, r, 0x03F10Au);                      /* 0x03F106 jsr $3f2b2(pc) */
    if (s_03F2B2(m, r) < 0) return -1;               /* its rts pops 0x3F10A */
    return s_03F344(m, r);                           /* 0x03F10A jmp $3f344(pc) */
}


static int s_03F074(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd32(m, a4 + 0x10u) <= 0x6000u) {            /* 0x03F074 cmpi.l #$6000 ; 0x03F07C bhi */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + 0x80u); /* 0x03F07E addi.l #$80 */
    }
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x38u)); /* 0x03F086 move.w $38(a4),d0 */
    r->d[1] = set_word(r->d[1], 0x0600u);            /* 0x03F08A move.w #$600,d1 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u); /* 0x03F08E move.b $60(a4),d2 */
    push_long(m, r, 0x03F098u);                      /* 0x03F092 jsr $3a982 */
    Gl_03A982(m, r);
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);          /* 0x03F098 move.w d0,$38(a4) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((int16_t)(uint16_t)r->d[0] >> 8); /* 0x03F09C asr.w #8,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)((uint8_t)r->d[0] - rd8(m, a4 + 0x60u)); /* 0x03F09E sub.b $60(a4),d0 */
    if ((uint8_t)r->d[0] != 0u) {                    /* 0x03F0A2 beq $3f0ac */
        push_long(m, r, 0x03F0A8u);                  /* 0x03F0A4 jsr $3ef06(pc) */
        if (Gl_03EF06(m, r) < 0) return -1;
        return s_03F344(m, r);                       /* 0x03F0A8 jmp $3f344(pc) */
    }

    /* 0x03F0AC */
    wr32(m, a4 + 0x04u, 0x0003F0C8u);                /* 0x03F0AC move.l #$3f0c8,$4(a4) */
    r->d[0] = rd32(m, a4 + 0x64u);                   /* 0x03F0B4 move.l $64(a4),d0 */
    wr32(m, a4 + 0x20u, 0u);                         /* 0x03F0B8 clr.l $20(a4) */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 1);     /* 0x03F0BC asr.l #1,d0 */
    r->d[1] = r->d[0];                               /* 0x03F0BE move.l d0,d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1);     /* 0x03F0C0 asr.l #1,d1 */
    r->d[0] = r->d[0] + r->d[1];                     /* 0x03F0C2 add.l d1,d0 */
    wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) + r->d[0]); /* 0x03F0C4 add.l d0,$64(a4) */
    return s_03F0C8(m, r);                           /* falls through into 0x03F0C8 */
}


int Gl_03F056(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0xD6u) + rd16(m, a4 + 0x8Au)); /* 0x03F056/0x03F05A */
    r->d[0] = set_word(r->d[0], w);
    w &= 7u;                                        /* 0x03F05E andi.w #$7,d0 */
    r->d[0] = set_word(r->d[0], w);
    r->d[0] = set_word(r->d[0], rd16(m, 0x03F10Eu + (uint32_t)w * 2u)); /* 0x03F062 */
    wr8(m, a4 + 0x60u, (uint8_t)r->d[0]);           /* 0x03F068 move.b d0,$60(a4) */
    wr32(m, a4 + 0x04u, 0x0003F074u);               /* 0x03F06C move.l #$3f074,$4(a4) */
    return s_03F074(m, r);                          /* falls through into 0x03F074 */
}
