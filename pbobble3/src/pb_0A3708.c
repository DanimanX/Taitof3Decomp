/* ROM 0x0A3708: initialize ending sequence (or start 41F774=1 via Pb_00294C), clear palettes/VRAM/objects, and tail-jump to 0x0A45CC. */
#include "pb_auto.h"

/* ROM 0x003EAC: stop all active sound channels in A5-0x1B54 by emitting 0x0486/0x0382 packets via Pb_003C32. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003EAC movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->a[1] = a1;                                   /* 0x003EB0 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003EB6..0x003EBA */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;
    r->d[0] = 0u;
    d2w = 0x007Fu;
    d3w = 0u;

    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d3w;
        uint8_t d4b = rd8(m, a2 + idx);

        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        r->a[2] = a2;
        if (d4b != 0u) {
            wr8(m, a2 + idx, 0u);

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            a2 += 2u;
            wr8(m, a2, d4b);
            a2 += 1u;
            wr8(m, a2, 0u);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EE2u);
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            a2 += 2u;
            wr8(m, a2, d4b);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EF0u);
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }
        }
        d3w = (uint16_t)(d3w + 1u);
        r->d[3] = set_word(r->d[3], d3w);
        if (d2w-- == 0u) {
            break;
        }
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);
    wr16(m, a1 + 0x480u, d1w);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x003E00: stop/release sound entry arg0 via table A5-0x1B5C and C00480 ring. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a1 = 0x00C00000u;
    uint32_t a0;
    uint16_t d0w, d1w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);                 /* 0x003E04 move.w $1c(a7), d0 */
    r->a[1] = a1;                                   /* 0x003E08 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 */
    d0w = rd8(m, a0);                               /* 0x003E1C..0x003E1E */
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 */
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {
        /* 0x003E42 (no capture reaches it yet, not counted) */
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);
        uint32_t a2 = a5 - 0x1B54u;
        uint8_t d2b = rd8(m, a2 + ch);

        r->d[0] = (uint32_t)ch;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {
            wr8(m, a2 + ch, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            a2 += 2u;
            wr8(m, a2, d2b);
            a2 += 1u;
            wr8(m, a2, 0u);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E6Au);
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            a2 += 2u;
            wr8(m, a2, d2b);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E78u);
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }
        }
        r->a[7] += 4u;
        break;
    }
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) {
            return rc;
        }
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;                              /* 0x003EAA (no capture reaches it yet, not counted) */
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);
    wr16(m, a1 + 0x480u, d1w);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;
    return 0;
}

/* ROM 0x0A3122: stop sound RAM_41F7F2 if > 0 via 0x003E00, else stop all channels via 0x003EAC. */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t snd = (int16_t)rd16(m, 0x0041F7F2u);    /* 0x0A3122 tst.w $41f7f2.l */
    int rc;

    if (snd <= 0) {                                 /* 0x0A3128..0x0A312A */
        /* 0x0A311A (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000A3120u);
        if ((rc = sub_003EAC(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 4u;
        return 0;
    }

    push_word(m, r, (uint16_t)snd);                 /* 0x0A312C move.w $41f7f2.l, -(a7) */
    push_long(m, r, 0x000A3138u);                   /* 0x0A3132 jsr $3e00.l */
    if ((rc = sub_003E00(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x0A3138 lea.l $2(a7), a7 */
    r->a[7] += 4u;                                  /* 0x0A3120 rts */
    return 0;
}

/* ROM 0x08BCB4: fill tilemap layers 0..3 via Pb_08BD66 and Pb_08BDB8 with tile 0xE7. */
static int sub_08BCB4(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t ret_d66[4] = { 0x0008BCC6u, 0x0008BCDCu, 0x0008BCF2u, 0x0008BD08u };
    static const uint32_t ret_db8[4] = { 0x0008BD1Eu, 0x0008BD34u, 0x0008BD4Au, 0x0008BD60u };
    uint16_t i;
    int rc;

    for (i = 0u; i < 4u; i++) {                     /* 0x08BCB4..0x08BD08 */
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0u);
        push_word(m, r, i);
        push_long(m, r, ret_d66[i]);
        if ((rc = Pb_08BD66(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 6u;
    }
    for (i = 0u; i < 4u; i++) {                     /* 0x08BD0C..0x08BD60 */
        push_word(m, r, 0x00E7u);
        push_word(m, r, 0u);
        push_word(m, r, i);
        push_long(m, r, ret_db8[i]);
        if ((rc = Pb_08BDB8(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 6u;
    }
    r->a[7] += 4u;                                  /* 0x08BD64 rts */
    return 0;
}

/* partial 0x0A3D24: execute ending script bytecode at A1 (handles 0xFF end-of-script). */
static int sub_0A3D24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 40u;
    uint32_t a1 = r->a[1];
    uint8_t op;
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d2w;
    uint8_t d1b;

    r->a[7] = save_sp;                              /* 0x0A3D24 movem.l d0-d4/a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);
    wr32(m, save_sp + 32u, r->a[3]);
    wr32(m, save_sp + 36u, r->a[4]);

    op = rd8(m, a1);                                /* 0x0A3D28..0x0A3D2A moveq #0, d1 ; move.b (a1)+, d1 */
    a1 += 1u;
    r->a[1] = a1;
    r->d[1] = (uint32_t)op;
    if (op != 0xFFu) {                              /* 0x0A3D2C..0x0A3D30 cmpi.b #$ff, d1 ; beq.w $a430a */
        return -1;
    }

    d1b = rd8(m, 0x0041F87Au);                      /* 0x0A430A move.b $41f87a.l, d1 */
    d2w = (uint16_t)(d0w + 4u);                     /* 0x0A4310..0x0A4312 move.w d0, d2 ; addi.w #$4, d2 */
    d1b = (uint8_t)(d1b | (1u << (d2w & 7u)));      /* 0x0A4316 bset.b d2, d1 */
    wr8(m, 0x0041F87Au, d1b);                       /* 0x0A4318 move.b d1, $41f87a.l */
    d1b = rd8(m, 0x0041F87Au);                      /* 0x0A431E move.b $41f87a.l, d1 */
    d1b = (uint8_t)(d1b | (1u << (d0w & 7u)));      /* 0x0A4324 bset.b d0, d1 */
    wr8(m, 0x0041F87Au, d1b);                       /* 0x0A4326 move.b d1, $41f87a.l */
    if (rd16(m, 0x0041F80Cu) < 8u && rd16(m, 0x0041F774u) >= 7u) { /* 0x0A432C..0x0A433E */
        /* 0x0A4340 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0A4390 movem.l (a7)+, d0-d4/a0-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[3] = rd32(m, save_sp + 32u);
    r->a[4] = rd32(m, save_sp + 36u);
    r->a[7] = sp + 4u;                              /* 0x0A4394 rts */
    return 0;
}

/* ROM 0x0A45CC: advance ending script tracks, handle start-button skip, and transition to state 0x24 or 0x0B. */
static int sub_0A45CC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t a1, a2;
    uint8_t d0b;
    int rc;

    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A45CC cmpi.b #$1, $41f85e.l ; 0x0A45D4 bne.b $a45e2 */
        if ((rd8(m, 0x00407955u) & 0x10u) != 0u) {  /* 0x0A45D6 btst.b #$4, $407955.l ; 0x0A45DE bne.b $a45f6 */
            goto L_0A45F6;
        }
        goto L_0A4618;                              /* 0x0A45E0 bra.b $a4618 */
    }
    if (rd8(m, 0x0041F85Eu) == 2u) {                /* 0x0A45E2 cmpi.b #$2, $41f85e.l ; 0x0A45EA bne.b $a4618 */
        if ((rd8(m, 0x00407959u) & 0x10u) != 0u) {  /* 0x0A45EC btst.b #$4, $407959.l ; 0x0A45F4 beq.b $a4618 */
L_0A45F6:
            push_long(m, r, 0x000A45FCu);           /* 0x0A45F6 jsr $2ee4.l */
            if ((rc = Pb_002EE4(m, r)) < 0) {
                return rc;
            }
            push_long(m, r, 0x000A4602u);           /* 0x0A45FC jsr $a3122.l */
            if ((rc = sub_0A3122(m, r)) < 0) {
                return rc;
            }
            wr16(m, 0x0041F7DAu, 0u);               /* 0x0A4602 clr.w $41f7da.l */
            wr16(m, 0x0041F774u, 0u);               /* 0x0A4608 clr.w $41f774.l */
            wr16(m, 0x0041F772u, 0x000Bu);          /* 0x0A460E move.w #$b, $41f772.l */
            r->pc = rd32(m, r->a[7]);               /* 0x0A4616 rts */
            r->a[7] += 4u;
            return 0;
        }
    }

L_0A4618:
    d0b = (uint8_t)(rd8(m, 0x0041F87Au) & 0x0Fu);   /* 0x0A4618..0x0A461E */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0x0Fu) {                             /* 0x0A4622..0x0A4626 */
        wr8(m, 0x0041F87Au, (uint8_t)(rd8(m, 0x0041F87Au) & 0xF0u)); /* 0x0A4628 andi.b #$f0, $41f87a.l */
        wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A4630 addi.w #$1, $41f774.l */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A4638 clr.w $41f7da.l */
    }

    d0w = rd16(m, 0x0041F80Cu);                     /* 0x0A463E move.w $41f80c.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 7u) {                                /* 0x0A4644 cmpi.w #$7, d0 ; 0x0A4648 bne.b $a4652 */
        push_long(m, r, 0x000A464Eu);               /* 0x0A464A bsr.w $a37b0 */
        if ((rc = Pb_0A37B0(m, r)) < 0) {
            return rc;
        }
        goto L_0A46AC;                              /* 0x0A464E bra.w $a46ac */
    }

    a1 = rd32(m, 0x000A46D2u + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x0A4652..0x0A4658 */
    a2 = 0x0041CDF0u;                               /* 0x0A465C lea.l $41cdf0.l, a2 */
    d0w = 0u;                                       /* 0x0A4662 clr.w d0 */
    r->d[0] = set_word(r->d[0], 0u);
    r->a[1] = a1;
    r->a[2] = a2;

    do {
        uint32_t loop_sp = r->a[7] - 12u;
        uint8_t d1b;
        uint16_t d2w;

        r->a[7] = loop_sp;                          /* 0x0A4664 movem.l d0/a1-a2, -(a7) */
        wr32(m, loop_sp + 0u, r->d[0]);
        wr32(m, loop_sp + 4u, r->a[1]);
        wr32(m, loop_sp + 8u, r->a[2]);

        d1b = rd8(m, 0x0041F87Au);                  /* 0x0A4668 move.b $41f87a.l, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        d2w = (uint16_t)(d0w + 4u);                 /* 0x0A466E..0x0A4670 */
        r->d[2] = set_word(r->d[2], d2w);
        if ((r->d[1] & (1u << (d2w & 31u))) != 0u) { /* 0x0A4674 btst.l d2, d1 ; 0x0A4676 beq.b $a4682 */
            d1b = (uint8_t)(d1b | (1u << (d0w & 7u))); /* 0x0A4678 bset.b d0, d1 */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            wr8(m, 0x0041F87Au, d1b);               /* 0x0A467A move.b d1, $41f87a.l */
            goto L_0A4698;                          /* 0x0A4680 bra.b $a4698 */
        }
        if ((r->d[1] & (1u << (d0w & 31u))) == 0u) { /* 0x0A4682 btst.l d0, d1 ; 0x0A4684 bne.b $a4698 */
            uint32_t sub_tbl = rd32(m, a1 + (uint32_t)d0w * 4u); /* 0x0A4686 */
            uint16_t st = rd16(m, 0x0041F774u);     /* 0x0A468A */
            uint32_t scr = rd32(m, sub_tbl + (uint32_t)(int32_t)(int16_t)st * 4u); /* 0x0A4690 */

            r->d[1] = set_word(r->d[1], st);
            r->a[1] = scr;
            push_long(m, r, 0x000A4698u);           /* 0x0A4694 bsr.w $a3d24 */
            if ((rc = sub_0A3D24(m, r)) < 0) {
                return rc;
            }
        }

L_0A4698:
        r->d[0] = rd32(m, loop_sp + 0u);            /* 0x0A4698 movem.l (a7)+, d0/a1-a2 */
        r->a[1] = rd32(m, loop_sp + 4u);
        r->a[2] = rd32(m, loop_sp + 8u);
        r->a[7] = loop_sp + 12u;

        a2 = r->a[2] + 0x10u;                       /* 0x0A469C adda.l #$10, a2 */
        r->a[2] = a2;
        d0w = (uint16_t)((uint16_t)r->d[0] + 1u);   /* 0x0A46A2 addi.w #$1, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        a1 = r->a[1];
    } while (d0w < 4u);                             /* 0x0A46A6..0x0A46AA cmpi.w #$4, d0 ; bcs.b $a4664 */

L_0A46AC:
    d0b = (uint8_t)(rd8(m, 0x0041F87Au) & 0xF0u);   /* 0x0A46AC..0x0A46B2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b == 0xF0u) {                             /* 0x0A46B6..0x0A46BA */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A46BC clr.w $41f7da.l */
        wr16(m, 0x0041F774u, 0u);                   /* 0x0A46C2 clr.w $41f774.l */
        wr16(m, 0x0041F772u, 0x0024u);              /* 0x0A46C8 move.w #$24, $41f772.l */
    }
    r->pc = rd32(m, r->a[7]);                       /* 0x0A46D0 rts */
    r->a[7] += 4u;
    return 0;
}

int Pb_0A3708(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint16_t d0w;
    int rc;

    switch (r->pc) {
    case 0x000A45CCu: return sub_0A45CC(m, r);
    default: break;
    }

    if (rd16(m, 0x0041F774u) == 0u) {               /* 0x0A3708..0x0A370E tst.w $41f774.l ; bne.b $a3720 */
        push_long(m, r, 0x000A3716u);               /* 0x0A3710 jsr $294c.l */
        if ((rc = Pb_00294C(m, r)) < 0) {
            return rc;
        }
        wr16(m, 0x0041F774u, 1u);                   /* 0x0A3716 move.w #$1, $41f774.l */
        r->a[7] += 4u;                              /* 0x0A371E rts */
        return 0;
    }

    wr16(m, 0x0041F7F2u, 0x00BCu);                  /* 0x0A3720 move.w #$bc, $41f7f2.l */
    push_long(m, r, 0x000A372Eu);                   /* 0x0A3728 jsr $580c.l */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A3734u);                   /* 0x0A372E jsr $585c.l */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x000A373Au);                   /* 0x0A3734 jsr $5886.l */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x000A3740u);                   /* 0x0A373A jsr $58b0.l */
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x000A3746u);                   /* 0x0A3740 jsr $58da.l */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;
    push_long(m, r, 0x000A374Cu);                   /* 0x0A3746 jsr $8bcb4.l */
    if ((rc = sub_08BCB4(m, r)) < 0) return rc;

    wr16(m, 0x00407990u, 0u);                       /* 0x0A374C..0x0A3776 */
    wr16(m, 0x00407998u, 0u);
    wr16(m, 0x004079A0u, 0u);
    wr16(m, 0x004079A8u, 0u);
    wr16(m, 0x004079B0u, 0u);
    wr16(m, 0x004079B8u, 0u);
    wr16(m, 0x004079C0u, 0u);
    wr16(m, 0x004079C8u, 0u);
    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A377C */
    wr16(m, 0x0041F774u, 0u);                       /* 0x0A3782 */
    wr8(m, 0x0041F87Au, 0u);                        /* 0x0A3788 */

    a0 = 0x0041CDF0u;                               /* 0x0A378E lea.l $41cdf0.l, a0 */
    d0w = 0x001Fu;                                  /* 0x0A3794 move.w #$1f, d0 */
    do {
        wr32(m, a0, 0u);                            /* 0x0A3798..0x0A379E clr.l (a0)+ x4 */
        wr32(m, a0 + 4u, 0u);
        wr32(m, a0 + 8u, 0u);
        wr32(m, a0 + 12u, 0u);
        a0 += 16u;
    } while (d0w-- != 0u);                          /* 0x0A37A0 dbra d0, $a3798 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0xFFFFu);

    wr16(m, 0x0041F772u, 0x0023u);                  /* 0x0A37A4 move.w #$23, $41f772.l */
    return sub_0A45CC(m, r);                        /* 0x0A37AC bra.w $a45cc */
}
