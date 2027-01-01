/* ROM 0x099382: poll player confirmations via Pb_098920 and dispatch continue/game-over state A5-0x3F8 via jump table 0x09939C. */
#include "pb_auto.h"

/* Local helper for Pb_08A49C supporting 099EDA/09971C/099B0A (not counted here). */
static int sub_08A49C_099(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    int rc;

    if (fn != 0x00099EDAu && fn != 0x0009971Cu && fn != 0x00099B0Au) {
        return Pb_08A49C(m, r);
    }

    wr32(m, a5 + 0x2410u, fn);
    push_word(m, r, rd16(m, a5 + 0x2414u));

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;
    r->a[4] = a5 + 0x0C10u;
    wr16(m, a5 + 0x2414u, 0u);

    while ((int16_t)rd16(m, a5 + 0x2414u) < 0x0080) {
        if (rd32(m, r->a[6]) == 0u) {
            wr32(m, r->a[6], fn);
            push_long(m, r, 0x0008A4C4u);
            if (fn == 0x00099EDAu) rc = Pb_099EDA(m, r);
            else if (fn == 0x0009971Cu) rc = Pb_09971C(m, r);
            else rc = Pb_099B0A(m, r);
            if (rc < 0) return rc;
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        wr16(m, a5 + 0x2414u, (uint16_t)(rd16(m, a5 + 0x2414u) + 1u));
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x002FF4: allocate sprite/tile object slot via Pb_002F00 using descriptor table at 0x0031FA. */
static int sub_002FF4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    int rc;

    push_long(m, r, r->a[6]);                       /* 0x002FF4 link.w a6, #$0 */
    r->a[6] = r->a[7];
    r->a[7] -= 16u;                                 /* 0x002FF8 movem.l d1-d2/a0-a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    r->a[1] = rd32(m, r->a[6] + 0x08u);             /* 0x002FFC movea.l $8(a6), a1 */
    d0w = rd16(m, r->a[6] + 0x0Cu);                 /* 0x003000 move.w $c(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[6] + 0x0Eu)); /* 0x003004 move.w $e(a6), d1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[6] + 0x10u)); /* 0x003008 move.w $10(a6), d2 */
    r->a[0] = 0x000031FAu;                          /* 0x00300C lea.l $31fa(pc), a0 */
    d0w = (uint16_t)(d0w << 6);                     /* 0x003010 lsl.w #$6, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_long(m, r, 0x00003016u);                   /* 0x003012 jsr $2f00(pc) */
    if ((rc = Pb_002F00(m, r)) < 0) return rc;
    r->d[0] = r->a[0];                              /* 0x003016 move.l a0, d0 */

    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x003018 movem.l (a7)+, d1-d2/a0-a1 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] = r->a[6];                              /* 0x00301C unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x00301E rts */
    return 0;
}

/* ROM 0x00593C: clear all tilemaps and sprite/playfield state via Pb_00580C..Pb_0058DA. */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

/* ROM 0x08A480: clear 128 longwords at A5+0xA10 and reset A5+0x2416. */
static int sub_08A480(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t a0 = a5 + 0x0A10u;
    uint16_t d7w;

    r->a[7] = save_sp;                              /* 0x08A480 movem.l d7/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[7]);
    wr32(m, save_sp + 4u, r->a[0]);

    for (d7w = 0x7Fu; ; d7w--) {                    /* 0x08A488..0x08A48E */
        wr32(m, a0, 0u);
        a0 += 4u;
        if (d7w == 0u) break;
    }
    wr16(m, a5 + 0x2416u, 0u);                      /* 0x08A492 clr.w $2416(a5) */

    r->d[7] = rd32(m, save_sp + 0u);                /* 0x08A496 movem.l (a7)+, d7/a0 */
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x08A49A rts */
    return 0;
}

/* ROM 0x08BCB4: set up fade-out to black on all 4 playfield and 4 sprite layers. */
static int sub_08BCB4(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_bd66[4] = { 0x0008BCC6u, 0x0008BCDCu, 0x0008BCF2u, 0x0008BD08u };
    static const uint32_t ret_bdb8[4] = { 0x0008BD1Eu, 0x0008BD34u, 0x0008BD4Au, 0x0008BD60u };
    uint16_t i;
    int rc;

    for (i = 0u; i < 4u; i++) {
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0u);
        push_word(m, r, i);
        push_long(m, r, ret_bd66[i]);               /* 0x08BCC0..0x08BD02 jsr $8bd66.l */
        if ((rc = Pb_08BD66(m, r)) < 0) return rc;
        r->a[7] += 6u;
    }
    for (i = 0u; i < 4u; i++) {
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0u);
        push_word(m, r, i);
        push_long(m, r, ret_bdb8[i]);               /* 0x08BD18..0x08BD5A jsr $8bdb8.l */
        if ((rc = Pb_08BDB8(m, r)) < 0) return rc;
        r->a[7] += 6u;
    }
    r->a[7] += 4u;                                  /* 0x08BD64 rts */
    return 0;
}

/* ROM 0x09948E: enqueue palette transfer (0x000852F4, slot 0x20, count 0x05, prio 0x10) via sub_002FF4. */
static int sub_09948E(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_word(m, r, 0x0010u);                       /* 0x09948E move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x099492 move.w #$5, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x099496 move.w #$20, -(a7) */
    push_long(m, r, 0x000852F4u);                   /* 0x09949A move.l #$852f4, -(a7) */
    push_long(m, r, 0x000994A6u);                   /* 0x0994A0 jsr $2ff4.l */
    if ((rc = sub_002FF4(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x0994A6 lea.l $a(a7), a7 */
    r->a[7] += 4u;                                  /* 0x0994AA rts */
    return 0;
}

/* ROM 0x099518: initialize sub-state handler A5+0x30D6 to 0x00099534. */
static int sub_099518(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[5] + 0x30D6u, 0x00099534u);        /* 0x099518 move.l #$99534, $30d6(a5) */
    r->a[7] += 4u;                                  /* 0x099520 rts */
    return 0;
}

/* ROM 0x099534: start continue countdown fade-in and advance sub-state handler A5+0x30D6 to 0x00099548. */
static int sub_099534(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x00099538u);                   /* 0x099534 bsr.w $9948e */
    if ((rc = sub_09948E(m, r)) < 0) return rc;
    wr16(m, a5 - 0x03F4u, 0x001Fu);                 /* 0x099538 move.w #$1f, -$3f4(a5) */
    wr32(m, a5 + 0x30D6u, 0x00099548u);             /* 0x09953E move.l #$99548, $30d6(a5) */
    r->a[7] += 4u;                                  /* 0x099546 rts */
    return 0;
}

/* ROM 0x099522: execute sub-state handler at A5+0x30D6 if non-zero (D0.b = 0), else return D0.b = 0xFF. */
static int sub_099522(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd32(m, r->a[5] + 0x30D6u);       /* 0x099522 move.l $30d6(a5), d0 */

    r->d[0] = d0;
    if (d0 == 0u) {                                 /* 0x099526 beq.b $99530 */
        r->d[0] = 0x000000FFu;                      /* 0x099530 st.b d0 */
        r->a[7] += 4u;                              /* 0x099532 rts */
        return 0;
    }

    r->a[0] = d0;                                   /* 0x099528 movea.l d0, a0 */
    push_long(m, r, 0x0009952Cu);                   /* 0x09952A jsr (a0) */
    if (d0 == 0x00099534u) {
        int rc = sub_099534(m, r);
        if (rc < 0) return rc;
    } else {
        return -1;
    }
    r->d[0] &= 0xFFFFFF00u;                         /* 0x09952C sf.b d0 */
    r->a[7] += 4u;                                  /* 0x09952E rts */
    return 0;
}

/* ROM 0x099D2C: register character-specific animation descriptors for both player slots via Pb_08A49C. */
static int sub_099D2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1w = rd16(m, a5 + 0x30DEu);           /* 0x099D2C move.w $30de(a5), d1 */
    uint32_t d1 = set_word(r->d[1], d1w);
    uint32_t d7 = 0u;                               /* 0x099D30 moveq #$0, d7 */
    int rc;

    do {
        uint32_t a0 = rd32(m, (uint32_t)(0x00099D66 + (int32_t)(int16_t)d7 * 4)); /* 0x099D32..0x099D38 */
        uint32_t d0 = (uint32_t)rd8(m, a0);         /* 0x099D3A..0x099D3C */

        d1w = (uint16_t)((uint16_t)(d1 + 1u) & 1u); /* 0x099D3E..0x099D40 */
        d1 = set_word(d1, d1w);
        r->a[0] = a0;
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[7] = d7;

        push_long(m, r, d1);                        /* 0x099D44 movem.l d1, -(a7) */
        push_long(m, r, rd32(m, (uint32_t)(0x00099D6E + (int32_t)(int16_t)d0 * 4))); /* 0x099D48..0x099D4E */
        push_long(m, r, 0x00099D56u);               /* 0x099D50 jsr $8a49c.l */
        if ((rc = sub_08A49C_099(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x099D56 addq.w #$4, a7 */
        d1 = rd32(m, r->a[7]);                      /* 0x099D58 movem.l (a7)+, d1 */
        r->a[7] += 4u;
        r->d[1] = d1;
        d7 = set_word(d7, (uint16_t)(d7 + 1u));     /* 0x099D5C addq.w #$1, d7 */
    } while ((int16_t)d7 < 2);                      /* 0x099D5E..0x099D62 */

    r->d[7] = d7;
    r->a[7] += 4u;                                  /* 0x099D64 rts */
    return 0;
}

/* ROM 0x0993B8: state 0 — select active continue side, init sub-state and anims, advance A5-0x3F8. */
static int sub_0993B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t d0w;
    int rc;

    if (rd16(m, a5 + 0x305Au) == 2u) {              /* 0x0993B8..0x0993BE */
        d0w = (uint16_t)(rd16(m, a5 + 0x3058u) - 1u); /* 0x0993D0..0x0993D4 */
        d0 = set_word(r->d[0], d0w);
    } else {
        d0 = (rd8(m, 0x0041F868u) & 1u) != 0u ? 0u : 1u; /* 0x0993C0..0x0993CE */
        d0w = (uint16_t)d0;
    }
    wr16(m, a5 + 0x30DCu, d0w);                     /* 0x0993D6 */
    d0w = (uint16_t)((d0w + 1u) & 1u);              /* 0x0993DA..0x0993DC */
    d0 = set_word(d0, d0w);
    wr16(m, a5 + 0x30DEu, d0w);                     /* 0x0993E0 */
    r->d[0] = d0;
    wr32(m, a5 - 0x03EEu, 0u);                      /* 0x0993E4 */

    push_long(m, r, 0x000993ECu);                   /* 0x0993E8 bsr.w $99518 */
    if ((rc = sub_099518(m, r)) < 0) return rc;
    push_long(m, r, 0x000993F2u);                   /* 0x0993EC jsr $8a480.l */
    if ((rc = sub_08A480(m, r)) < 0) return rc;
    push_long(m, r, 0x000993F6u);                   /* 0x0993F2 bsr.w $99d2c */
    if ((rc = sub_099D2C(m, r)) < 0) return rc;

    push_long(m, r, 0x0009971Cu);                   /* 0x0993F6 */
    push_long(m, r, 0x00099402u);                   /* 0x0993FC jsr $8a49c.l */
    if ((rc = sub_08A49C_099(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x099402 */

    push_long(m, r, 0x00099B0Au);                   /* 0x099404 */
    push_long(m, r, 0x00099410u);                   /* 0x09940A jsr $8a49c.l */
    if ((rc = sub_08A49C_099(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x099410 */

    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x099412 */
    r->a[7] += 4u;                                  /* 0x099416 rts */
    return 0;
}

/* ROM 0x099418: state 1 — clear all tilemaps and advance A5-0x3F8. */
static int sub_099418(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009941Eu);                   /* 0x099418 jsr $593c.l */
    if ((rc = sub_00593C(m, r)) < 0) return rc;
    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x09941E */
    r->a[7] += 4u;                                  /* 0x099422 rts */
    return 0;
}

/* ROM 0x099424: state 2 — fade out all layers, clear scroll offsets, advance A5-0x3F8. */
static int sub_099424(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009942Au);                   /* 0x099424 jsr $8bcb4.l */
    if ((rc = sub_08BCB4(m, r)) < 0) return rc;
    wr16(m, a5 - 0x0640u, 0u);                      /* 0x09942A */
    wr16(m, a5 - 0x0638u, 0u);                      /* 0x09942E */
    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x099432 */
    r->a[7] += 4u;                                  /* 0x099436 rts */
    return 0;
}

/* ROM 0x099438: state 3 — load continue scene tile/palette animation list 0x09A56C and advance A5-0x3F8. */
static int sub_099438(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    r->a[0] = 0x0009A56Cu;                          /* 0x099438 lea.l $9a56c(pc), a0 */
    push_long(m, r, 0x00099442u);                   /* 0x09943C jsr $8ab8c.l */
    if ((rc = Pb_08AB8C(m, r)) < 0) return rc;
    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x099442 */
    r->a[7] += 4u;                                  /* 0x099446 rts */
    return 0;
}

/* ROM 0x099448: state 4 — run sub-state handler A5+0x30D6 and tick anims; advance A5-0x3F8 when done. */
static int sub_099448(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    wr8(m, a5 + 0x30E2u, 0u);                       /* 0x099448 sf.b $30e2(a5) */
    push_long(m, r, 0x00099450u);                   /* 0x09944C bsr.w $99522 */
    if ((rc = sub_099522(m, r)) < 0) return rc;

    push_long(m, r, r->d[0]);                       /* 0x099450 movem.l d0, -(a7) */
    push_long(m, r, 0x0009945Au);                   /* 0x099454 jsr $8a4e2.l */
    if ((rc = Pb_08A4E2(m, r)) < 0) return rc;
    r->d[0] = rd32(m, r->a[7]);                     /* 0x09945A movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if ((uint8_t)r->d[0] != 0u) {                   /* 0x09945E..0x099460 */
        wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x099462 */
    }
    r->a[7] += 4u;                                  /* 0x099466 rts */
    return 0;
}

/* ROM 0x099468: state 5 — set A5+0x30E3 completion flag and advance A5-0x3F8. */
static int sub_099468(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x30E3u, 0xFFu);                    /* 0x099468 st.b $30e3(a5) */
    wr16(m, a5 - 0x03F8u, (uint16_t)(rd16(m, a5 - 0x03F8u) + 1u)); /* 0x09946C */
    r->a[7] += 4u;                                  /* 0x099470 rts */
    return 0;
}

int Pb_099382(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t st;
    uint32_t target;
    int rc;

    push_long(m, r, 0x00099388u);                   /* 0x099382 jsr $98920.l */
    if ((rc = Pb_098920(m, r)) < 0) return rc;

    st = rd16(m, a5 - 0x03F8u);                     /* 0x099388 move.w -$3f8(a5), d0 */
    target = rd32(m, (uint32_t)(0x0009939C + (int32_t)(int16_t)st * 4)); /* 0x09938C..0x099392 */
    r->d[0] = target;
    if (target != 0u) {                             /* 0x099394 beq.b $9939a */
        r->a[0] = target;                           /* 0x099396 movea.l d0, a0 */
        push_long(m, r, 0x0009939Au);               /* 0x099398 jsr (a0) */
        switch (target) {
        case 0x000993B8u:
            if ((rc = sub_0993B8(m, r)) < 0) return rc;
            break;
        case 0x00099418u:
            if ((rc = sub_099418(m, r)) < 0) return rc;
            break;
        case 0x00099424u:
            if ((rc = sub_099424(m, r)) < 0) return rc;
            break;
        case 0x00099438u:
            if ((rc = sub_099438(m, r)) < 0) return rc;
            break;
        case 0x00099448u:
            if ((rc = sub_099448(m, r)) < 0) return rc;
            break;
        case 0x00099468u:
            if ((rc = sub_099468(m, r)) < 0) return rc;
            break;
        default:
            return -1;
        }
    }

    r->a[7] += 4u;                                  /* 0x09939A rts */
    return 0;
}
