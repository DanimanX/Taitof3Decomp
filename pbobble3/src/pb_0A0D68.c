/* ROM 0x0A0D68: run credits/ending sequence via 0x0916CC unless cancelled by P1/P2 start bit 4, then stop sound and transition to state 0x0B. */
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
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003EB6..0x003EBA move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;                                   /* 0x003EBC moveq #$0, d3 */
    r->d[0] = 0u;                                   /* 0x003EBE moveq #$0, d0 */
    d2w = 0x007Fu;                                  /* 0x003EC0 moveq #$7f, d2 */
    d3w = 0u;

    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003EC2 lea.l -$1b54(a5), a2 */
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d3w;
        uint8_t d4b = rd8(m, a2 + idx);             /* 0x003EC6 move.b (a2, d3.w), d4 */

        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        r->a[2] = a2;
        if (d4b != 0u) {                            /* 0x003ECA beq.b $3ef0 */
            wr8(m, a2 + idx, 0u);                   /* 0x003ECC clr.b (a2, d3.w) */

            a2 = a5 - 0x1AD4u;                      /* 0x003ED0 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0486u);                   /* 0x003ED4 move.w #$486, (a2)+ */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003ED8 move.b d4, (a2)+ */
            a2 += 1u;
            wr8(m, a2, 0u);                         /* 0x003EDA move.b #$0, (a2)+ */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EE2u);           /* 0x003EDE bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }

            a2 = a5 - 0x1AD4u;                      /* 0x003EE2 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0382u);                   /* 0x003EE6 move.w #$382, (a2)+ */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003EEA move.b d4, (a2)+ */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EF0u);           /* 0x003EEC bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) {
                return rc;
            }
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003EF0 addq.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3w);
        if (d2w-- == 0u) {                          /* 0x003EF2 dbra d2, $3ec2 */
            break;
        }
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003EF6 add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003EF8 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003EFC movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x003F00 rts */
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
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 movea.l (a0, d0.w * 4), a0 */
    d0w = rd8(m, a0);                               /* 0x003E1C..0x003E1E moveq #$0, d0 ; move.b (a0)+, d0 */
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 move.w $3e38(pc, d0.w*2), d0 */
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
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
        r->a[7] += 4u;                              /* 0x003EAA (no capture reaches it yet, not counted) rts */
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003E2C add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003E2E move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

/* ROM 0x0A3122: stop sound RAM_41F7F2 if > 0 via 0x003E00, else stop all channels via 0x003EAC. */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t snd = (int16_t)rd16(m, 0x0041F7F2u);    /* 0x0A3122 tst.w $41f7f2.l */
    int rc;

    if (snd <= 0) {                                 /* 0x0A3128..0x0A312A bmi/beq $a311a */
        push_long(m, r, 0x000A3120u);               /* 0x0A311A jsr $3eac.l */
        if ((rc = sub_003EAC(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 4u;                              /* 0x0A3120 rts */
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

/* ROM 0x00593C: clear all 5 hardware video layers/scroll tables via Pb_00580C..Pb_0058DA. */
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

/* ROM 0x0055EE: select flip-mode traversal parameters (D1-D4) from D1.w & 3. */
static int sub_0055EE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[1] & 0xFFFFu);
    uint32_t target = rd32(m, (uint32_t)((int32_t)0x000055F8 + (int32_t)(int16_t)idx * 4)); /* 0x0055EE */

    r->a[1] = target;
    switch (target) {                               /* 0x0055F6 jmp (a1) */
    case 0x00005608u:                               /* 0x005608 normal */
        r->d[2] = 0u;
        r->d[3] = set_word(r->d[3], 0x0002u);
        r->d[4] = set_word(r->d[4], 0x0080u);
        break;
    case 0x00005614u:                               /* 0x005614 (no capture reaches it yet, not counted) */
        r->d[2] = (uint32_t)(int32_t)(int16_t)((uint16_t)(r->d[6] & 0xFFFFu) * 2u);
        r->d[1] = set_word(r->d[1], 0x0100u);
        r->d[3] = set_word(r->d[3], 0xFFFEu);
        r->d[4] = set_word(r->d[4], 0x0080u);
        break;
    case 0x00005628u:                               /* 0x005628 (no capture reaches it yet, not counted) */
        r->d[2] = (uint32_t)(uint16_t)(r->d[7] & 0xFFFFu) * 0x80u;
        r->d[1] = set_word(r->d[1], 0x8000u);
        r->d[3] = set_word(r->d[3], 0x0002u);
        r->d[4] = set_word(r->d[4], 0xFF80u);
        break;
    case 0x0000563Cu: {                             /* 0x00563C (no capture reaches it yet, not counted) */
        uint16_t d2w = (uint16_t)((uint16_t)(r->d[7] & 0xFFFFu) * 0x80u);
        uint16_t d6w = (uint16_t)(r->d[6] & 0xFFFFu);
        d2w = (uint16_t)(d2w + d6w + d6w);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        r->d[1] = set_word(r->d[1], 0x8100u);
        r->d[3] = set_word(r->d[3], 0xFFFEu);
        r->d[4] = set_word(r->d[4], 0xFF80u);
        break;
    }
    default:
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x005612..0x005652 rts */
    return 0;
}

/* ROM 0x00557E: stamp tilemap block arg0(src) to arg1(dst) with attr arg2 and flip arg3. */
static int sub_00557E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x00557E link.w a6,#$0 */
    uint32_t save_sp = a6_frame - 44u;
    uint32_t a0, a1, a2;
    uint16_t d0, d1, d2, d5, d6, d7;
    int16_t d3s, d4s;
    int rc;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x005582 movem.l d0-d7/a0-a2,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);
    wr32(m, save_sp + 40u, r->a[2]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x005586 movea.l $8(a6),a0 */
    d1 = rd16(m, a6_frame + 18u);                   /* 0x00558A move.w $12(a6),d1 */
    d7 = rd8(m, a0++);                              /* 0x00558E..0x005592 move.b (a0)+,d7 */
    d6 = rd8(m, a0++);                              /* 0x005590..0x005594 move.b (a0)+,d6 */

    r->d[1] = set_word(r->d[1], d1);
    r->d[6] = d6;
    r->d[7] = d7;
    push_long(m, r, 0x0000559Au);                   /* 0x005596 bsr.w $55ee */
    if ((rc = sub_0055EE(m, r)) < 0) {
        return rc;
    }

    d1 = (uint16_t)(r->d[1] & 0xFFFFu);
    d3s = (int16_t)(r->d[3] & 0xFFFFu);
    d4s = (int16_t)(r->d[4] & 0xFFFFu);
    a1 = rd32(m, a6_frame + 12u) + r->d[2];         /* 0x00559A..0x00559E */
    d0 = rd16(m, a6_frame + 16u);                   /* 0x0055A0 move.w $10(a6),d0 */

    if ((int16_t)d0 < 0) {                          /* 0x0055A4 bpl.w $55c6 */
        for (;;) {
            d5 = d6;
            a2 = a1;
            for (;;) {
                d2 = (uint16_t)(rd16(m, a0) ^ d1);
                a0 += 2u;
                wr16(m, a2, d2);
                a2 = (uint32_t)((int32_t)a2 + (int32_t)d3s);
                if (d5 == 0u) break;
                d5--;
            }
            a1 = (uint32_t)((int32_t)a1 + (int32_t)d4s);
            if (d7 == 0u) break;
            d7--;
        }
    } else {                                        /* 0x0055C6 (no capture reaches it yet, not counted) */
        d0 = (uint16_t)(d0 << 9);
        d1 |= d0;
        for (;;) {
            d5 = d6;
            a2 = a1;
            for (;;) {
                d2 = (uint16_t)((rd16(m, a0) & 0x81FFu) ^ d1);
                a0 += 2u;
                wr16(m, a2, d2);
                a2 = (uint32_t)((int32_t)a2 + (int32_t)d3s);
                if (d5 == 0u) break;
                d5--;
            }
            a1 = (uint32_t)((int32_t)a1 + (int32_t)d4s);
            if (d7 == 0u) break;
            d7--;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0055BE/0x0055E6 movem.l (a7)+,d0-d7/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[2] = rd32(m, save_sp + 40u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x0055C2/0x0055EA unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x0055C4/0x0055EC rts */
    return 0;
}

/* ROM 0x08C658: dispatch tilemap stamp helper indexed by D0 & 3 in table 0x08C66E. */
static int sub_08C658(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0_saved = r->d[0];
    uint16_t idx = (uint16_t)(d0_saved & 3u);
    uint32_t target = rd32(m, 0x0008C66Eu + (uint32_t)idx * 4u);
    int rc;

    r->a[7] -= 4u;                                  /* 0x08C658 movem.l d0, -(a7) */
    wr32(m, r->a[7], d0_saved);
    r->d[0] = set_word(d0_saved, idx);              /* 0x08C65C andi.w #$3, d0 */

    push_long(m, r, 0x0008C666u);                   /* 0x08C660 jsr ([$8c66e, pc, d0.w * 4]) */
    switch (target) {
    case 0x0008C67Eu:                               /* 0x08C67E (no capture reaches it yet, not counted) */
        rc = Pb_08C67E(m, r);
        break;
    case 0x0008C6C4u:                               /* 0x08C6C4 (no capture reaches it yet, not counted) */
        rc = Pb_08C6C4(m, r);
        break;
    case 0x0008C6E4u:                               /* 0x08C6E4 (no capture reaches it yet, not counted) */
        rc = Pb_08C6E4(m, r);
        break;
    case 0x0008C704u:
        push_word(m, r, 0x0000u);                   /* 0x08C704 move.w #$0, -(a7) */
        push_word(m, r, 0xFFFFu);                   /* 0x08C708 move.w #$ffff, -(a7) */
        push_long(m, r, 0x0061C000u);               /* 0x08C70C pea.l $61c000.l */
        push_long(m, r, 0x000B93ECu);               /* 0x08C712 move.l #$b93ec, -(a7) */
        push_long(m, r, 0x0008C71Eu);               /* 0x08C718 jsr $557e.l */
        rc = sub_00557E(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 12u;                             /* 0x08C71E lea.l $c(a7), a7 */
        r->a[7] += 4u;                              /* 0x08C722 rts */
        break;
    default:
        return -1;
    }
    if (rc < 0) {
        return rc;
    }

    r->d[0] = rd32(m, r->a[7]);                     /* 0x08C668 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08C66C rts */
    return 0;
}

/* 0x0931D4: draw NUL-terminated credits line A0 at (D2.w, D1.w) pal D0.w using glyph sprite table 0x0930D4 via Pb_002A70. */
static int sub_0931D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 28u;
    uint32_t a0 = r->a[0];
    uint32_t a1 = 0x000930D4u;
    uint32_t d0 = r->d[0];
    uint32_t d3 = r->d[3] & 0xFFFF0000u;
    uint32_t d4 = r->d[4];

    r->a[7] = save_sp;                              /* 0x0931D4 movem.l d0-d4/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, d0);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, d4);
    wr32(m, save_sp + 20u, a0);
    wr32(m, save_sp + 24u, r->a[1]);

    for (;;) {
        uint8_t ch = rd8(m, a0++);                  /* 0x0931E0 move.b (a0)+, d3 */
        uint8_t idx8;
        uint16_t idx;

        d3 = (d3 & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                             /* 0x0931E2 beq.b $9320e */
            break;
        }
        idx8 = (uint8_t)(ch - 0x20u);               /* 0x0931E4 subi.b #$20, d3 */
        idx = (uint16_t)((uint16_t)((d3 & 0xFF00u) | idx8) << 2); /* 0x0931E8 lsl.w #$2, d3 */
        d3 = set_word(d3, idx);
        d4 = rd32(m, a1 + (uint32_t)(int32_t)(int16_t)idx); /* 0x0931EA move.l (a1, d3.w), d4 */
        if (d4 != 0u) {                             /* 0x0931EE beq.b $9320a */
            push_word(m, r, 0u);                    /* 0x0931F0 move.w #$0, -(a7) */
            push_word(m, r, (uint16_t)r->d[2]);     /* 0x0931F4 move.w d2, -(a7) */
            push_word(m, r, (uint16_t)r->d[1]);     /* 0x0931F6 move.w d1, -(a7) */
            push_word(m, r, (uint16_t)d0);          /* 0x0931F8 move.w d0, -(a7) */
            push_word(m, r, 0u);                    /* 0x0931FA move.w #$0, -(a7) */
            push_long(m, r, d4);                    /* 0x0931FE move.l d4, -(a7) */
            r->d[0] = d0;
            r->d[3] = d3;
            r->d[4] = d4;
            r->a[0] = a0;
            r->a[1] = a1;
            push_long(m, r, 0x00093206u);           /* 0x093200 jsr $2a70.l */
            if (Pb_002A70(m, r) < 0) {
                return -1;
            }
            r->a[7] += 14u;                         /* 0x093206 lea.l $e(a7), a7 */
        }
        d0 = set_word(d0, (uint16_t)(d0 + 8u));     /* 0x09320A addq.w #$8, d0 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x09320E movem.l (a7)+, d0-d4/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[7] = sp + 4u;                              /* 0x093212 rts */
    return 0;
}

/* ROM 0x0916CC: dispatch staff-roll / credits state handler indexed by A5-0x3F6 in table 0x0916E2. */
static int sub_0916CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t state = rd16(m, a5 - 0x03F6u);         /* 0x0916CC move.w -$3f6(a5), d0 */
    uint32_t target = rd32(m, 0x000916E2u + (uint32_t)((int32_t)(int16_t)state * 4)); /* 0x0916D0 */
    int rc;

    r->d[0] = target;
    if (target == 0u) {                             /* 0x0916D8 beq.w $916e0 */
        r->a[7] += 4u;                              /* 0x0916E0 rts */
        return 0;
    }

    r->a[0] = target;                               /* 0x0916DC movea.l d0, a0 */
    push_long(m, r, 0x000916E0u);                   /* 0x0916DE jsr (a0) */
    switch (target) {
    case 0x00091702u:                               /* 0x091702..0x091724 */
        wr8(m, a5 + 0x3026u, 0u);
        wr8(m, a5 + 0x302Au, 0u);
        wr8(m, a5 + 0x3025u, 0u);
        wr8(m, a5 + 0x3024u, 0u);
        wr8(m, a5 + 0x3022u, 0u);
        push_long(m, r, 0x0009171Au);               /* 0x091716 bsr.w $918a0 */
        wr32(m, a5 + 0x301Au, 0x00100000u);         /* 0x0918A0..0x0918B4 */
        wr32(m, a5 + 0x301Eu, 0x00F80000u);
        wr8(m, a5 + 0x3027u, 0u);
        r->a[7] += 4u;
        push_long(m, r, 0x00091720u);               /* 0x09171A jsr $8a480.l */
        if ((rc = Pb_08A480(m, r)) < 0) return rc;
        wr16(m, a5 - 0x03F6u, (uint16_t)(rd16(m, a5 - 0x03F6u) + 1u)); /* 0x091720 */
        r->a[7] += 4u;                              /* 0x091724 rts */
        break;

    case 0x00091726u:                               /* 0x091726..0x091730 */
        push_long(m, r, 0x0009172Cu);               /* 0x091726 jsr $593c.l */
        if ((rc = sub_00593C(m, r)) < 0) return rc;
        wr16(m, a5 - 0x03F6u, (uint16_t)(rd16(m, a5 - 0x03F6u) + 1u)); /* 0x09172C */
        r->a[7] += 4u;                              /* 0x091730 rts */
        break;

    case 0x00091732u: {                             /* 0x091732..0x09175E */
        int i;
        for (i = 0; i < 8; i++) {
            wr32(m, a5 - 0x0670u + (uint32_t)(i * 8), 0u);
        }
        r->d[0] = 3u;                               /* 0x091752 moveq #$3, d0 */
        push_long(m, r, 0x0009175Au);               /* 0x091754 jsr $8c658.l */
        if ((rc = sub_08C658(m, r)) < 0) return rc;
        wr16(m, a5 - 0x03F6u, (uint16_t)(rd16(m, a5 - 0x03F6u) + 1u)); /* 0x09175A */
        r->a[7] += 4u;                              /* 0x09175E rts */
        break;
    }

    case 0x00091760u: {                             /* 0x091760..0x09185A */
        static const uint16_t pal_idx[10] = {
            0x01A0u, 0x01A1u, 0x01A2u, 0x01A3u, 0x01A4u,
            0x01A5u, 0x01A6u, 0x01A7u, 0x01ACu, 0x01ADu
        };
        static const uint32_t pal_ptr[10] = {
            0x00085FF4u, 0x000858B4u, 0x00085334u, 0x000853F4u, 0x00085C34u,
            0x00083434u, 0x00084F74u, 0x00085DF4u, 0x00085174u, 0x000851B4u
        };
        static const uint32_t pal_ret[10] = {
            0x00091774u, 0x0009178Cu, 0x000917A4u, 0x000917BCu, 0x000917D4u,
            0x000917ECu, 0x00091804u, 0x0009181Cu, 0x00091834u, 0x0009184Cu
        };
        int i;

        for (i = 0; i < 10; i++) {
            push_word(m, r, 0x0010u);
            push_word(m, r, pal_idx[i]);
            push_long(m, r, pal_ptr[i]);
            push_long(m, r, pal_ret[i]);
            if ((rc = Pb_002E0E(m, r)) < 0) return rc;
            r->a[7] += 8u;
        }
        push_long(m, r, 0x00091856u);               /* 0x091850 jsr $937f6.l */
        r->a[0] = 0x00094958u;                      /* 0x0937F6 lea.l $94958(pc), a0 */
        push_long(m, r, 0x00093800u);               /* 0x0937FA jsr $8ab8c.l */
        if ((rc = Pb_08AB8C(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x093800 rts */
        wr16(m, a5 - 0x03F6u, (uint16_t)(rd16(m, a5 - 0x03F6u) + 1u)); /* 0x091856 */
        r->a[7] += 4u;                              /* 0x09185A rts */
        break;
    }

    case 0x0009185Cu:                               /* 0x09185C (no capture reaches it yet, not counted) */
        push_long(m, r, 0x0009193Cu);               /* 0x09185C move.l #$9193c, -(a7) */
        push_long(m, r, 0x00091868u);               /* 0x091862 jsr $8a49c.l */
        if ((rc = Pb_08A49C(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x091868 addq.w #$4, a7 */

        push_long(m, r, 0x00091AA0u);               /* 0x09186A move.l #$91aa0, -(a7) */
        push_long(m, r, 0x00091876u);               /* 0x091870 jsr $8a49c.l */
        if ((rc = Pb_08A49C(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x091876 addq.w #$4, a7 */

        push_long(m, r, 0x0009187Eu);               /* 0x091878 jsr $9380e.l */
        push_long(m, r, 0x000938B0u);               /* 0x09380E move.l #$938b0, -(a7) */
        push_long(m, r, 0x0009381Au);               /* 0x093814 jsr $8a49c.l */
        if ((rc = Pb_08A49C(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x09381A addq.w #$4, a7 */
        r->a[7] += 4u;                              /* 0x09381C rts */

        wr16(m, a5 - 0x03F6u, (uint16_t)(rd16(m, a5 - 0x03F6u) + 1u)); /* 0x09187E */
        r->a[7] += 4u;                              /* 0x091882 rts */
        break;

    case 0x00091884u:                               /* 0x091884..0x091898 */
        push_long(m, r, 0x0009188Au);               /* 0x091884 jsr $8a4e2.l */
        if ((rc = Pb_08A4E2(m, r)) < 0) return rc;

        push_long(m, r, 0x0009188Eu);               /* 0x09188A bsr.w $918b6 */
        if (rd8(m, a5 + 0x3027u) == 0u) {           /* 0x0918B6 tst.b $3027(a5) */
            uint32_t x32, y32;
            uint32_t d2, d3, d4, d5;
            uint32_t a0 = 0x00093214u;

            y32 = rd32(m, a5 + 0x301Eu) + 0xFFFF7400u; /* 0x0918C0 addi.l #$ffff7400, $301e(a5) */
            wr32(m, a5 + 0x301Eu, y32);
            x32 = rd32(m, a5 + 0x301Au);
            d2 = (x32 >> 16) | (x32 << 16);         /* 0x0918C8..0x0918D0 swap d2 */
            d3 = (y32 >> 16) | (y32 << 16);         /* 0x0918CC..0x0918D2 swap d3 */
            d4 = set_word(r->d[4], 0x01A0u);        /* 0x0918D4 move.w #$1a0, d4 */
            d5 = r->d[5];

            for (;;) {                              /* 0x0918DC..0x091928 */
                uint8_t b = rd8(m, a0);
                if ((int8_t)b < 0) {                /* 0x0918DC..0x0918DE bmi.w $9192a */
                    break;
                }
                if (b == 0u) {                      /* 0x0918E2 beq.w $91920 */
                    d3 = set_word(d3, (uint16_t)(d3 + 0x0010u));
                    while (rd8(m, a0++) != 0u) {}
                    continue;
                }
                d5 = (d5 & 0xFFFFFF00u) | b;        /* 0x0918E6 move.b (a0), d5 */
                if ((int8_t)b < 0x20) {             /* 0x0918E8..0x0918EC cmpi.b #$20, d5 ; bge.w $918fa */
                    d4 = set_word(d4, (uint16_t)(d5 + 0x01A0u)); /* 0x0918F0..0x0918F2 */
                    a0 += 1u;                       /* 0x0918F6 addq.l #$1, a0 */
                    continue;
                }
                if ((int16_t)(uint16_t)d3 >= -16 && (int16_t)(uint16_t)d3 <= 0x00E8) { /* 0x0918FA cmp2.w $91938.l, d3 */
                    uint32_t save_sp = r->a[7] - 16u;
                    r->a[7] = save_sp;
                    wr32(m, save_sp + 0u, r->d[0]);
                    wr32(m, save_sp + 4u, r->d[1]);
                    wr32(m, save_sp + 8u, d2);
                    wr32(m, save_sp + 12u, a0);
                    push_word(m, r, (uint16_t)d2);
                    push_word(m, r, (uint16_t)d3);
                    push_word(m, r, (uint16_t)d4);
                    r->d[2] = set_word(d2, rd16(m, r->a[7] + 0u));
                    r->d[1] = set_word(r->d[1], rd16(m, r->a[7] + 2u));
                    r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u));
                    r->a[7] += 6u;
                    r->a[0] = a0;
                    r->d[3] = d3;
                    r->d[4] = d4;
                    r->d[5] = d5;
                    push_long(m, r, 0x0009191Cu);
                    if ((rc = sub_0931D4(m, r)) < 0) return rc;
                    r->d[0] = rd32(m, save_sp + 0u);
                    r->d[1] = rd32(m, save_sp + 4u);
                    d2 = rd32(m, save_sp + 8u);
                    a0 = rd32(m, save_sp + 12u);
                    r->a[7] = save_sp + 16u;
                }
                d3 = set_word(d3, (uint16_t)(d3 + 0x0010u)); /* 0x091920 */
                while (rd8(m, a0++) != 0u) {}       /* 0x091924..0x091926 */
            }
            if ((int16_t)(uint16_t)d3 <= -16) {     /* 0x09192A..0x09192E */
                /* 0x091932 (no capture reaches it yet, not counted) */
                wr8(m, a5 + 0x3027u, 0xFFu);
            }
            r->d[2] = d2;
            r->d[3] = d3;
            r->d[4] = d4;
            r->d[5] = d5;
            r->a[0] = a0;
        }
        r->a[7] += 4u;                              /* 0x0918BE / 0x091936 rts */
        if (rd8(m, a5 + 0x3024u) != 0u) {           /* 0x09188E tst.b $3024(a5) */
            wr16(m, a5 - 0x03F6u, (uint16_t)(rd16(m, a5 - 0x03F6u) + 1u));
        }
        r->a[7] += 4u;                              /* 0x091898 rts */
        break;

    case 0x0009189Au:                               /* 0x09189A..0x09189E */
        wr8(m, a5 + 0x3025u, 0xFFu);                /* 0x09189A st.b $3025(a5) */
        r->a[7] += 4u;                              /* 0x09189E rts */
        break;

    default:
        return -1;
    }

    r->a[7] += 4u;                                  /* 0x0916E0 rts */
    return 0;
}

int Pb_0A0D68(const f3mem_t *m, f3regs_t *r)
{
    uint8_t mode = rd8(m, 0x0041F85Eu);             /* 0x0A0D68 cmpi.b #$1, $41f85e.l */
    int skip_credits = 0;
    int rc;

    if (mode == 1u) {                               /* 0x0A0D70 bne.b $a0d7e */
        if ((rd8(m, 0x00407955u) & 0x10u) != 0u) {  /* 0x0A0D72..0x0A0D7A btst.b #$4, $407955.l ; bne.b $a0da0 */
            skip_credits = 1;
        }
    } else if (mode == 2u) {                        /* 0x0A0D7E..0x0A0D86 cmpi.b #$2, $41f85e.l ; bne.b $a0da0 */
        if ((rd8(m, 0x00407959u) & 0x10u) != 0u) {  /* 0x0A0D88..0x0A0D90 btst.b #$4, $407959.l ; bne.b $a0da0 */
            skip_credits = 1;
        }
    } else {
        skip_credits = 1;
    }

    if (!skip_credits) {
        push_long(m, r, 0x000A0D98u);               /* 0x0A0D92 jsr $916cc.l */
        if ((rc = sub_0916CC(m, r)) < 0) {
            return rc;
        }
        if (rd8(m, 0x0040B025u) == 0u) {            /* 0x0A0D98..0x0A0D9E tst.b $40b025.l ; beq.b $a0dc4 */
            r->a[7] += 4u;                          /* 0x0A0DC4 rts */
            return 0;
        }
    }

    push_long(m, r, 0x000A0DA6u);                   /* 0x0A0DA0 jsr $2ee4.l */
    if ((rc = Pb_002EE4(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, 0x000A0DAAu);                   /* 0x0A0DA6 bsr.w $a3122 */
    if ((rc = sub_0A3122(m, r)) < 0) {
        return rc;
    }

    wr16(m, 0x0041F7DAu, 0u);                       /* 0x0A0DAA clr.w $41f7da.l */
    wr16(m, 0x0041F774u, 0u);                       /* 0x0A0DB0 clr.w $41f774.l */
    wr16(m, 0x0041F772u, 0x000Bu);                  /* 0x0A0DB6 move.w #$b, $41f772.l */
    wr8(m, 0x00407B90u, 0u);                        /* 0x0A0DBE clr.b $407b90.l */
    r->a[7] += 4u;                                  /* 0x0A0DC4 rts */
    return 0;
}
