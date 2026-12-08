/* ROM 0x03EFB0: per-frame flight update for one object: ramps the height
 * byte A4+0x6E while A4+0x26 has bit 15 clear, picks a direction from the
 * table at 0x3EF52, integrates the X/Y velocity from the sin/cos tables and
 * then tail-jumps into 0x03F436 (the sprite/lock-on pass, replicated below as
 * a static helper because gl_auto.h does not declare it).
 *
 *   03EFB0  D2 = A4+0x10
 *   03EFB6  if (int16)A4+0x26 >= 0: A4+0x6E += 0x38 if it stays <= 0x2000
 *   03EFCE  D0 = 0x3EF52[(A4+0xD6 + A4+0x8A) & 7] ; D7 = it
 *   03EFE4  D0 = cos(D0) ; D0 = (D0 >> 7) ; if negative NEG.L D5
 *   03EFF0  A4+0x18 += (D0 - A4+0x18) >> 7 ; A4+0x08 += A4+0x18
 *   03F002  if the X add did not carry: A4+0x10 = 0, else falling velocity
 *           A4+0x20 = -(sin(A4+0x6E) >> 4), A4+0x10 += it
 *   03F024  A4+0x1C += (sin(D7) * 1.5 - A4+0x1C) >> 6 ; A4+0x0C += A4+0x1C
 *   03F052  jmp 0x03F436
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

/* ROM 0x025B6A: probe four 2x2 tilemap cells at 0x616000.  The caller tests
 * the Z flag left by the final `tst.w 2(a2,dX.w)`, which the accepted
 * translation does not export, so this copy tracks it. */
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

    d2w = (uint16_t)(d0w + d1w);
    z = rd16(m, r->a[2] + 2u + (uint32_t)(int32_t)(int16_t)d2w) == 0u;
    if (z) goto done;
    d1w = (uint16_t)((d1w + 4u) & 0x00FCu);
    d2w = (uint16_t)(d0w + d1w);
    z = rd16(m, r->a[2] + 2u + (uint32_t)(int32_t)(int16_t)d2w) == 0u;
    if (z) goto done;
    d0w = (uint16_t)((d0w + 0x100u) & 0x1F00u);
    d2w = (uint16_t)(d0w + d1w);
    z = rd16(m, r->a[2] + 2u + (uint32_t)(int32_t)(int16_t)d2w) == 0u;
    if (z) goto done;
    d1w = (uint16_t)((d1w - 4u) & 0x00FCu);
    d0w = (uint16_t)(d0w + d1w);
    z = rd16(m, r->a[2] + 2u + (uint32_t)(int32_t)(int16_t)d0w) == 0u;
done:
    r->d[0] = set_word(r->d[0], d0w);                      /* 0x025BDC rts */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;
    return z;
}

/* ROM 0x03F72E: pick the sprite primitive for the object at A4+0xE0:
 * D5 = width/height table 0x3F776, D4 = Y offset table 0x3F796, then
 * 0x47E32 advances the frame counter and tail-jumps through the per-frame
 * function pointer (0x29BD8 in every capture). */
static int s_3F72E(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint32_t a3, a0, d3, d4, d5l, d6l, tgt;
    uint16_t d6w, d3w, wh;
    uint8_t b;

    if (rd8(m, a4 + 0xF2u) == 0u) {             /* 0x03F72E tst.b $f2(a4) ; beq $3f774 */
        r->a[7] += 4u;                          /* 0x03F774 rts */
        return 0;
    }

    b = rd8(m, a4 + 0x6Eu);                     /* 0x03F734 move.b $6e(a4),d0 */
    b = (uint8_t)(b - 8u);                      /* 0x03F738 subq.b #8,d0 */
    if ((b & 0x80u) != 0u) {                    /* 0x03F73A bpl $3f744 */
        d5l = 0u;                               /* 0x03F73C moveq #0,d5 */
        d4 = 0xFFFFF800u;                       /* 0x03F73E move.w #$f800,d4 */
    } else {
        uint32_t idx = (uint32_t)((b >> 4) & 0x0Fu); /* 0x03F744 asr.b #4 ; andi.w #$f */
        d5l = (r->d[5] & 0xFFFF0000u) | rd16(m, 0x03F776u + idx * 2u); /* 0x03F74A */
        d4 = (uint32_t)(int32_t)(int16_t)rd16(m, 0x03F796u + idx * 2u); /* 0x03F750 ext.l */
    }

    r->d[5] = d5l;
    r->d[4] = d4;                               /* 0x03F73E / 0x03F750 (ext.l d4) */
    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x03F756 */
    r->d[1] = rd32(m, a4 + 0x0Cu) + d4;         /* 0x03F75E ext.l d4 ; add.l d4,d1 */
    r->d[2] = rd32(m, a4 + 0x10u);              /* 0x03F766 */
    wh = rd16(m, a4 + 0x46u);                   /* 0x03F75E move.w $46(a4),d3 */
    a3 = a4 + 0xE0u;                            /* 0x03F76A lea.l $e0(a4),a3 */
    r->a[3] = a3;
    push_long(m, r, 0x03F774u);                 /* 0x03F76E jsr $47e32 */

    r->d[2] += 0x100u;                          /* 0x047E32 addi.l #$100,d2 */
    a0 = rd32(m, a3 + 4u);                      /* 0x047E38 movea.l $4(a3),a0 */
    wr16(m, a3, (uint16_t)(rd16(m, a3) + 1u));  /* 0x047E3C addq.w #$1,(a3) */
    d6w = rd16(m, a3);                          /* 0x047E3E move.w (a3),d6 */
    d6w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d6w * 2u); /* 0x047E40 */
    if ((int16_t)d6w < 0) {                     /* 0x047E44 bpl */
        d6w = 0u;
        wr16(m, a3, 0u);                        /* 0x047E48 clr.w (a3) */
    }
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6w;
    d6l = r->d[6];

    /* 0x047E4A swap d3 ; move.w $2(a3),d3 : D3 = (width index << 16) | frame */
    d3 = ((uint32_t)wh << 16) | rd16(m, a3 + 2u);

    switch ((uint16_t)d3) {
    case 0:                                     /* 0x047E6A (no capture reaches it yet, not counted) */
        d6l = set_word(d6l, (uint16_t)((uint16_t)d6l << 5));
        d5l = (uint16_t)((uint16_t)d5l + 4u);
        d5l = (uint16_t)(((uint16_t)d5l & 0xFFu) >> 3);
        break;
    case 1:                                     /* 0x047E76 (no capture reaches it yet, not counted) */
        d6l = set_word(d6l, (uint16_t)((uint16_t)d6l << 4));
        d5l = (uint16_t)((uint16_t)d5l + 8u);
        d5l = (uint16_t)(((uint16_t)d5l & 0xFFu) >> 4);
        break;
    case 2:                                     /* 0x047E82 */
        d3 = set_word(d3, (uint16_t)d6l);
        d6l = set_word(d6l, (uint16_t)((uint16_t)d6l * 7u));
        break;
    case 3:                                     /* 0x047E8A (no capture reaches it yet, not counted) */
        d3 = set_word(d3, (uint16_t)d6l);
        d6l = set_word(d6l, (uint16_t)((uint16_t)d6l * 7u));
        {
            uint16_t w3 = (uint16_t)((uint16_t)d5l >> 8) & 0x00F0u;
            uint16_t w5 = (uint16_t)((uint16_t)d5l & 0x000Fu);
            uint16_t sw = (uint16_t)((w5 << 8) | (w5 >> 8));
            sw = w3;
            w3 = (uint16_t)(w3 >> 3);
            sw = (uint16_t)(sw - w3);
            d6l = set_word(d6l, (uint16_t)((uint16_t)d6l + sw));
            d5l = (uint32_t)(((uint32_t)(uint16_t)d5l << 16) | (uint32_t)((uint16_t)d5l >> 8));
        }
        break;
    default:                                    /* 0x047EAA (no capture reaches it yet, not counted) */
        if ((uint16_t)d3 == 4u) {
            uint32_t t = d5l;
            d5l = d6l;
            d6l = t;
            d6l = set_word(d6l, (uint16_t)((uint16_t)d6l << 1));
            break;
        }
        return -1;                              /* frame index outside the ROM's handler table */
    }
    r->d[5] = d5l;
    r->d[6] = d6l;

    /* 0x047EAE common: D6 = sprite byte offset, D3 = (D6*2 << 16) | attr */
    d3w = (uint16_t)d6l;
    d6l = set_word(d6l, (uint16_t)((uint16_t)d6l << 2));
    d3w = (uint16_t)(d3w + d3w);
    d6l = set_word(d6l, (uint16_t)((uint16_t)d6l + d3w));
    d3 = ((uint32_t)d3w << 16) | (uint32_t)(wh & 0xC0u);
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x12u));
    r->d[3] = d3;
    r->d[6] = d6l;
    a0 = rd32(m, a3 + 8u) + (uint32_t)(int32_t)(int16_t)(uint16_t)d6l; /* 0x047EC0 adda.w d6,a0 */
    r->a[0] = a0;
    tgt = rd32(m, a3 + 0xCu);                   /* 0x047EC6 movea.l $c(a3),a3 */
    r->a[3] = tgt;
    if (tgt == 0x00029BD8u) {                   /* 0x047ECA jmp (a3) */
        if (Gl_029BD8(m, r) < 0) return -1;      /* its rts pops 0x3F774 */
        r->a[7] += 4u;                          /* 0x03F774 rts of 0x3F72E */
        return 0;
    }
    return -1;                                  /* unknown per-frame routine */
}

/* Common tail from 0x3F3D6 (normal) or 0x3F4AA (saturated frame).  Returns 0
 * after the routine's rts, -1 if an untranslated routine blocks it. */
static int s_tail(const f3mem_t *m, f3regs_t *r, uint32_t a4, int shadow)
{
    uint16_t w;

    if (rd8(m, a4 + 0xD2u) != 0u) {             /* 0x03F3D6 / 0x03F4AA */
        int z;
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x26u));
        push_long(m, r, shadow ? 0x03F4BEu : 0x03F3EAu);
        z = s_25B6A(m, r);
        if (!z) goto at_bounds;                 /* 0x03F3EA / 0x03F4BE bne */
        wr8(m, a4 + 0xD2u, 0u);                 /* sf.b $d2(a4) */
    }

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x03F3F0 / 0x03F4C4 */
    r->d[2] = set_word(r->d[2], 5u);            /* 0x03F3F4 move.w #$5,d2 */
    push_long(m, r, shadow ? 0x03F4D2u : 0x03F3FEu); /* 0x03F3F8 / 0x03F4CC jsr $3058a */
    Gl_03058A(m, r);
    r->d[2] = rd32(m, a4 + 0x3Cu);              /* 0x03F3FE / 0x03F4D2 */
    r->d[2] &= 0xFF00FF00u;                     /* 0x03F402 / 0x03F4D6 */
    wr8(m, a4 + 0xD0u, (r->d[2] != 0u) ? 0xFFu : 0x00u); /* 0x03F408 / 0x03F4DC sne.b */

at_bounds:
    if (rd8(m, a4 + 0xD4u) == 0u) {             /* 0x03F40C / 0x03F4E0 */
        r->a[7] += 4u;                          /* rts */
        return 0;
    }
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u)); /* 0x03F414 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x26u));
    w = (uint16_t)((uint16_t)r->d[1] + 0xB0u);  /* 0x03F41C addi.w #$b0,d1 */
    r->d[1] = set_word(r->d[1], w);
    if (w > 0x160u) goto retire;                /* 0x03F420 cmpi.w #$160 ; bhi */
    w = (uint16_t)((uint16_t)r->d[0] + 0xA0u);  /* 0x03F428 addi.w #$a0,d0 */
    r->d[0] = set_word(r->d[0], w);
    if (w > 0x140u) goto retire;                /* 0x03F42C cmpi.w #$140 ; bhi */
    r->a[7] += 4u;                              /* 0x03F434 rts */
    return 0;

retire:
    /* 0x03F6C6 jsr $30880 (lea A4+0x3C,A0 + fallthrough 0x030884) ;
     * clr.w (A4) ; rts */
    push_long(m, r, 0x03F6CCu);
    r->a[0] = a4 + 0x3Cu;
    Gl_030884(m, r);
    wr16(m, a4, 0u);
    r->a[7] += 4u;
    return 0;
}

static int s_03F436(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint8_t b;
    int16_t v;

    push_long(m, r, 0x03F43Cu);                 /* 0x03F436 jsr $30798 */
    r->a[0] = a4 + 0x3Cu;
    Gl_03079C(m, r);
    if ((uint16_t)r->d[1] != 0u) {              /* 0x03F43C tst.w d1 ; 0x03F43E bne.w $3f6d0 */
        return -1;                              /* 0x03F6D0 not translated */
    }

    /* 0x03F442: D5 = ((byte A4+0x6E - 8) >> 4) & 7, or 0 when the byte is < 8 */
    b = rd8(m, a4 + 0x6Eu);
    /* 0x03F442 move.b $6e(a4),d5: the capture shows D5[31:16] surviving this
     * byte move (every frame keeps the entry high word), so keep it. */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | b;
    b = (uint8_t)(b - 8u);                      /* 0x03F446 subq.b #8,d5 */
    if ((b & 0x80u) != 0u) {                    /* 0x03F448 bpl */
        r->d[5] = 0u;                           /* 0x03F44A moveq #0,d5 */
        v = 0;
    } else {
        v = (int16_t)((int16_t)(int16_t)(uint8_t)b >> 4); /* 0x03F44C asr.w #4,d5 */
        r->d[5] = set_word(r->d[5], (uint16_t)v);
    }
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 7u)); /* 0x03F44E */
    if ((int16_t)(uint16_t)r->d[5] >= 7) {      /* 0x03F452 cmpi.w #7 ; 0x03F456 bmi */
        r->d[5] = 0x0000000Cu;                  /* 0x03F458 moveq #$c,d5 ; 0x03F45A jmp $3f35a */
    } else {
        /* 0x03F45E: project with 0x029B76 / 0x02B28C */
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        r->a[0] = 0x000C0D90u;                  /* 0x03F46E lea.l $c0d90,a0 */
        push_long(m, r, 0x03F47Au);             /* 0x03F474 jsr $29b76 */
        Gl_029B76(m, r);
        wr16(m, a4 + 0x24u, (uint16_t)r->d[0]); /* 0x03F47A */
        wr16(m, a4 + 0x26u, (uint16_t)r->d[1]); /* 0x03F47E */
        wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);   /* 0x03F482 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[5] & 0xFFu)); /* 0x03F486 move.b d5,d0 */

        push_movem(m, r, 0x0178u);              /* 0x03F488 movem.l d3-d6/a0,-(a7) */
        push_long(m, r, 0x03F490u);             /* 0x03F48C jsr $3f72e */
        if (s_3F72E(m, r, a4) < 0) return -1;
        r->d[3] = rd32(m, r->a[7] + 0u); r->a[7] += 4u; /* 0x03F490 movem.l (a7)+ */
        r->d[4] = rd32(m, r->a[7] + 0u); r->a[7] += 4u;
        r->d[5] = rd32(m, r->a[7] + 0u); r->a[7] += 4u;
        r->d[6] = rd32(m, r->a[7] + 0u); r->a[7] += 4u;
        r->a[0] = rd32(m, r->a[7] + 0u); r->a[7] += 4u;

        r->d[0] = rd32(m, a4 + 0x08u);          /* 0x03F494 */
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        push_long(m, r, 0x03F4AAu);             /* 0x03F4A4 jsr $2b28c */
        Gl_02B28C(m, r);
        return s_tail(m, r, a4, 1);             /* 0x03F4AA .. rts */
    }

    /* 0x3F35A tail of 0x03F344 (D5 = 0x0C when the frame saturates) */
    r->d[0] = rd32(m, a4 + 0x08u);              /* 0x03F35A */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->a[0] = 0x000C0C10u;                      /* 0x03F36A lea.l $c0c10,a0 */
    push_long(m, r, 0x03F376u);                 /* 0x03F370 jsr $29bd8 */
    Gl_029BD8(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);     /* 0x03F376 */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);     /* 0x03F37A */
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);       /* 0x03F37E */

    push_movem(m, r, 0x0178u);                  /* 0x03F382 movem.l d3-d6/a0,-(a7) */
    push_long(m, r, 0x03F38Au);                 /* 0x03F386 jsr $3f72e */
    if (s_3F72E(m, r, a4) < 0) return -1;
    r->d[3] = rd32(m, r->a[7] + 0u); r->a[7] += 4u; /* 0x03F38A movem.l (a7)+ */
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
    return s_tail(m, r, a4, 0);                 /* 0x03F3D6 .. rts */
}

int Gl_03EFB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    uint32_t sum;

    r->d[2] = rd32(m, a4 + 0x10u);              /* 0x03EFB0 move.l $10(a4),d2 */
    r->d[0] = 0u;                               /* 0x03EFB4 moveq #0,d0 */
    if ((int16_t)rd16(m, a4 + 0x26u) >= 0) {    /* 0x03EFB6 tst.w $26(a4) ; 0x03EFBA bmi $3efce */
        w = (uint16_t)((uint16_t)rd16(m, a4 + 0x6Eu) + 0x38u); /* 0x03EFBC..0x03EFC0 */
        if (w <= 0x2000u) {                     /* 0x03EFC4 cmpi.w #$2000,d0 ; 0x03EFC8 bhi */
            wr16(m, a4 + 0x6Eu, w);             /* 0x03EFCA move.w d0,$6e(a4) */
        }
        r->d[0] = set_word(r->d[0], w);
    }

    w = (uint16_t)(rd16(m, a4 + 0xD6u) + rd16(m, a4 + 0x8Au)); /* 0x03EFCE..0x03EFD2 */
    w &= 7u;                                    /* 0x03EFD6 andi.w #$7,d0 */
    r->d[0] = set_word(r->d[0], w);
    r->d[7] = set_word(r->d[7],
                       rd16(m, 0x03EF52u + (uint32_t)w * 2u)); /* 0x03EFDA move.w $ff76(a16,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]); /* 0x03EFE0 move.w d0,d7 ; 0x03EFE2 move.w d7,d0 */

    push_long(m, r, 0x03EFEAu);                 /* 0x03EFE4 jsr $9e5e */
    r->d[0] = s_tbl_cos(m, (uint16_t)r->d[0]);
    r->a[7] += 4u;
    r->a[0] = 0x009F76u;                        /* helper's lea.l $9f76(pc),a0 */

    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7); /* 0x03EFEA asr.l #7,d0 */
    if ((int32_t)r->d[0] < 0) {                 /* 0x03EFEC bpl $3eff0 */
        r->d[5] = (uint32_t)(-(int32_t)r->d[5]); /* 0x03EFEE neg.l d5 */
    }
    r->d[0] = r->d[0] - rd32(m, a4 + 0x18u);    /* 0x03EFF0 sub.l $18(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7); /* 0x03EFF4 asr.l #7,d0 */
    wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + r->d[0]); /* 0x03EFF6 */
    r->d[1] = rd32(m, a4 + 0x18u);              /* 0x03EFFA move.l $18(a4),d1 */
    sum = rd32(m, a4 + 0x08u) + r->d[1];        /* 0x03EFFE add.l d1,$8(a4) */
    wr32(m, a4 + 0x08u, sum);
    r->d[2] = rd32(m, a4 + 0x10u);              /* 0x03F002 move.l $10(a4),d2 (sets Z/N, clears C/V) */

    /* 0x03F006 bhi $3f00e: the MOVE above overwrote the add's flags, so this
     * tests D2 (A4+0x10) != 0, not the carry. */
    if (r->d[2] != 0u) {
        push_long(m, r, 0x03F018u);             /* 0x03F012 jsr $9e4e */
        r->d[0] = s_tbl_sin(m, rd8(m, a4 + 0x6Eu)); /* 0x03F00E move.b $6e(a4),d0 */
        r->a[7] += 4u;
        r->a[0] = 0x009EF6u;
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4); /* 0x03F018 asr.l #4,d0 */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);     /* 0x03F01A neg.l d0 */
        wr32(m, a4 + 0x20u, r->d[0]);           /* 0x03F01C */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]); /* 0x03F020 */
    } else {
        wr32(m, a4 + 0x10u, 0u);                /* 0x03F008 clr.l $10(a4) */
    }

    /* 0x03F024: vertical velocity from sin(D7) */
    push_long(m, r, 0x03F02Cu);                 /* 0x03F026 jsr $9e4e */
    r->d[0] = s_tbl_sin(m, (uint16_t)r->d[7]);
    r->a[7] += 4u;
    r->a[0] = 0x009EF6u;
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7); /* 0x03F02C asr.l #7,d0 */
    r->d[1] = r->d[0];                          /* 0x03F02E */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1); /* 0x03F030 asr.l #1,d1 */
    r->d[0] = r->d[0] + r->d[1];                /* 0x03F032 add.l d1,d0 */
    r->d[0] = r->d[0] - rd32(m, a4 + 0x1Cu);    /* 0x03F034 sub.l $1c(a4),d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6); /* 0x03F038 asr.l #6,d0 */
    r->d[1] = r->d[0];                          /* 0x03F03A */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1); /* 0x03F03C */
    r->d[2] = r->d[1];                          /* 0x03F03E */
    r->d[2] = (uint32_t)((int32_t)r->d[2] >> 1); /* 0x03F040 */
    r->d[1] = r->d[1] + r->d[2];                /* 0x03F042 */
    r->d[0] = r->d[0] + r->d[1];                /* 0x03F044 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]); /* 0x03F046 */
    r->d[1] = rd32(m, a4 + 0x1Cu);              /* 0x03F04A */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[1]); /* 0x03F04E */

    return s_03F436(m, r);                      /* 0x03F052 jmp $3f436(pc) */
}
