/* ROM 0x062FF8: dispatch sound play/control command indexed by word arg via A5-0x7EB4 table into 0xC00000 ring buffer. */
#include "pb_auto.h"

/* ROM 0x0637C4: compute scaled volume/fade byte at A5-0x7E18 from A5-0x7F2A, A5-0x7E1C, and A5-0x7E1A. */
static int sub_0637C4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0_saved = r->d[0];
    int16_t d0w;
    int16_t fade;

    r->a[7] -= 4u;                                  /* 0x0637C4 movem.l d0, -(a7) */
    wr32(m, r->a[7], d0_saved);

    d0w = (int16_t)rd16(m, a5 - 0x7F2Au);           /* 0x0637C8..0x0637CA moveq #0, d0 ; move.w -$7f2a(a5), d0 */
    fade = (int16_t)rd16(m, a5 - 0x7E1Au);
    if (rd16(m, a5 - 0x7E1Cu) != 0u) {              /* 0x0637CE tst.w -$7e1c(a5) ; beq.b $637e6 */
        d0w = (int16_t)(d0w - 0x0020);              /* 0x0637D4 subi.w #$20, d0 */
        if (d0w >= 0) {                             /* 0x0637D8 bge.b $637fa */
            d0w = fade;                             /* 0x0637FA move.w -$7e1a(a5), d0 */
        } else {
            int32_t prod = (int32_t)d0w * (int32_t)fade; /* 0x0637DA muls.w -$7e1a(a5), d0 */
            d0w = (int16_t)((int16_t)prod >> 8);    /* 0x0637DE asr.w #$8, d0 */
            d0w = (int16_t)(d0w + fade);            /* 0x0637E0 add.w -$7e1a(a5), d0 */
        }
    } else {
        d0w = (int16_t)(d0w - 0x0020);              /* 0x0637E6 subi.w #$20, d0 */
        if (d0w <= 0) {                             /* 0x0637EA ble.b $637fa */
            d0w = fade;                             /* 0x0637FA move.w -$7e1a(a5), d0 */
        } else {
            int32_t prod = (int32_t)d0w * (int32_t)fade; /* 0x0637EC muls.w -$7e1a(a5), d0 */
            d0w = (int16_t)((int16_t)prod >> 8);    /* 0x0637F0 asr.w #$8, d0 */
            d0w = (int16_t)(-d0w);                  /* 0x0637F2 neg.w d0 */
            d0w = (int16_t)(d0w + fade);            /* 0x0637F4 add.w -$7e1a(a5), d0 */
        }
    }

    wr8(m, a5 - 0x7E18u, (uint8_t)((uint16_t)d0w & 0x007Fu)); /* 0x0637FE..0x063802 andi.b #$7f, d0 ; move.b d0, -$7e18(a5) */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x063806 movem.l (a7)+, d0 */
    r->a[7] += 8u;                                  /* 0x06380A rts */
    return 0;
}

int Pb_062FF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint16_t d0w, d1w, d2w;
    uint32_t a0, a1, a2;
    uint8_t cmd;
    int16_t disp;
    uint32_t target;
    int rc;

    r->a[7] = save_sp;                              /* 0x062FF8 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    if (rd8(m, a5 - 0x7EB0u) != 0u) {               /* 0x062FFC tst.b -$7eb0(a5) ; bne.b $6303c */
        goto done;
    }
    d0w = rd16(m, save_sp + 0x1Cu);                 /* 0x063002 move.w $1c(a7), d0 */
    if ((int16_t)d0w < 0) {                         /* 0x063006 bmi.b $6303c */
        goto done;
    }
    d2w = rd16(m, 0x0000810Eu);                     /* 0x063008 move.w $810e.l, d2 */
    if ((int16_t)d0w > (int16_t)d2w) {              /* 0x06300E..0x063010 cmp.w d2, d0 ; bgt.b $6303c */
        goto done;
    }

    a1 = 0x00C00000u;                               /* 0x063012 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);   /* 0x063018..0x06301C move.w $480(a1), d1 ; lsr.w #1, d1 */
    a0 = rd32(m, a5 - 0x7EB4u);                     /* 0x06301E movea.l -$7eb4(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x063022 movea.l (a0, d0.w*4), a0 */
    cmd = rd8(m, a0++);                             /* 0x063026..0x063028 moveq #0, d0 ; move.b (a0)+, d0 */
    disp = (int16_t)rd16(m, 0x00063042u + (uint32_t)cmd * 2u); /* 0x06302A move.w $63042(pc, d0.w*2), d0 */
    target = 0x00063042u + (uint32_t)(int32_t)disp;

    r->d[0] = set_word(0u, (uint16_t)disp);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00063036u);                   /* 0x063032 jsr $63042(pc, d0.w) */
    switch (target) {
    case 0x0006304Cu: {                             /* 0x06304C..0x0630E0 */
        uint8_t b0 = rd8(m, a0);
        if ((int8_t)b0 >= 0) {                      /* 0x06304C..0x063050 */
            wr8(m, a5 - 0x7EACu + (uint32_t)b0, b0); /* 0x063052..0x063056 */
            a2 = a5 - 0x7E2Cu;                      /* 0x06305A */
            wr16(m, a2, 0x0381u);                   /* 0x06305E */
            wr8(m, a2 + 2u, b0);                    /* 0x063062 */
            r->d[0] = b0;
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00063068u);           /* 0x063064 bsr.w $62f4a */
            if ((rc = Pb_062F4A(m, r)) < 0) return rc;

            wr16(m, a5 - 0x7E1Cu, 0u);              /* 0x063068 */
            wr16(m, a5 - 0x7E1Au, 0u);              /* 0x06306C */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));  /* 0x063070 */
            push_long(m, r, 0x0006307Au);           /* 0x063076 bsr.w $637c4 */
            sub_0637C4(m, r);

            a2 = a5 - 0x7E2Cu;                      /* 0x06307A */
            wr16(m, a2, 0x0486u);                   /* 0x06307E */
            wr8(m, a2 + 2u, b0);                    /* 0x063082 */
            wr8(m, a2 + 3u, rd8(m, a5 - 0x7E18u));  /* 0x063084 */
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x0006308Cu);           /* 0x063088 bsr.w $62f4a */
            if ((rc = Pb_062F4A(m, r)) < 0) return rc;
        } else {                                    /* 0x06308E..0x0630E0 */
            uint8_t slot = b0 & 0x7Fu;
            wr8(m, a5 - 0x7EACu + (uint32_t)slot, b0); /* 0x063092..0x063096 */
            a2 = a5 - 0x7E2Cu;                      /* 0x06309C */
            wr16(m, a2, 0x0381u);                   /* 0x0630A0 */
            wr8(m, a2 + 2u, b0);                    /* 0x0630A4 */
            r->d[0] = b0;
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | slot;
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x000630AAu);           /* 0x0630A6 bsr.w $62f4a */
            if ((rc = Pb_062F4A(m, r)) < 0) return rc;

            wr16(m, a5 - 0x7E1Cu, 0u);              /* 0x0630AA */
            wr16(m, a5 - 0x7E1Au, 0u);              /* 0x0630AE */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));  /* 0x0630B2 */
            push_long(m, r, 0x000630BCu);           /* 0x0630B8 bsr.w $637c4 */
            sub_0637C4(m, r);

            a2 = a5 - 0x7E2Cu;                      /* 0x0630BC */
            wr16(m, a2, 0x0486u);                   /* 0x0630C0 */
            wr8(m, a2 + 2u, b0);                    /* 0x0630C4 */
            wr8(m, a2 + 3u, rd8(m, a5 - 0x7E18u));  /* 0x0630C6 */
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x000630CEu);           /* 0x0630CA bsr.w $62f4a */
            if ((rc = Pb_062F4A(m, r)) < 0) return rc;

            a2 = a5 - 0x7E2Cu;                      /* 0x0630CE */
            wr16(m, a2, 0x0486u);                   /* 0x0630D2 */
            wr8(m, a2 + 2u, slot);                  /* 0x0630D6 */
            wr8(m, a2 + 3u, rd8(m, a5 - 0x7E18u));  /* 0x0630D8 */
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x000630E0u);           /* 0x0630DC bsr.w $62f4a */
            if ((rc = Pb_062F4A(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;                              /* 0x06308C / 0x0630E0 rts */
        break;
    }
    case 0x000630E2u: {                             /* 0x0630E2..0x063136 */
        uint8_t b0 = rd8(m, a0);
        uint16_t slot = (uint16_t)(b0 & 0x7Fu);
        wr8(m, a5 - 0x7EACu + (uint32_t)slot, b0);  /* 0x0630EA..0x0630EE */
        a2 = a5 - 0x7E2Cu;                          /* 0x0630F2 */
        wr16(m, a2, 0x0381u);                       /* 0x0630F6 */
        wr8(m, a2 + 2u, b0);                        /* 0x0630FA */
        r->d[0] = slot;
        r->a[2] = a2 + 3u;
        push_long(m, r, 0x00063100u);               /* 0x0630FC bsr.w $62f4a */
        if ((rc = Pb_062F4A(m, r)) < 0) return rc;

        wr16(m, a5 - 0x7E1Cu, 0u);                  /* 0x063100 */
        wr16(m, a5 - 0x7E1Au, 0u);                  /* 0x063104 */
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));      /* 0x063108 */
        push_long(m, r, 0x00063112u);               /* 0x06310E bsr.w $637c4 */
        sub_0637C4(m, r);

        a2 = a5 - 0x7E2Cu;                          /* 0x063112 */
        wr16(m, a2, 0x0486u);                       /* 0x063116 */
        wr8(m, a2 + 2u, b0);                        /* 0x06311A */
        wr8(m, a2 + 3u, rd8(m, a5 - 0x7E18u));      /* 0x06311C */
        r->a[2] = a2 + 4u;
        push_long(m, r, 0x00063124u);               /* 0x063120 bsr.w $62f4a */
        if ((rc = Pb_062F4A(m, r)) < 0) return rc;

        a2 = a5 - 0x7E2Cu;                          /* 0x063124 */
        wr16(m, a2, 0x0488u);                       /* 0x063128 */
        wr8(m, a2 + 2u, b0);                        /* 0x06312C */
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));           /* 0x06312E */
        r->a[2] = a2 + 4u;
        push_long(m, r, 0x00063136u);               /* 0x063132 bsr.w $62f4a */
        if ((rc = Pb_062F4A(m, r)) < 0) return rc;

        r->a[7] += 4u;                              /* 0x063136 rts */
        break;
    }
    case 0x00063138u: {                             /* 0x063138..0x0631DA */
        uint16_t idx_w = (uint16_t)((uint16_t)(rd8(m, a0) - 1u) << 3);
        uint8_t idx_lo = (uint8_t)((uint8_t)idx_w + rd8(m, a0 + 2u));
        uint32_t p1, p2;
        int16_t dur;

        idx_w = (uint16_t)((idx_w & 0xFF00u) | idx_lo);
        p1 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)idx_w * 2);
        p2 = a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)idx_w;
        push_long(m, r, p1);                        /* 0x063146 pea.l $9eae(a5, d0.w*2) */
        push_long(m, r, p2);                        /* 0x06314C pea.l $9e8f(a5, d0.w) */

        r->d[0] = set_word(0u, idx_w);
        if (rd16(m, p1) != 0u) {                    /* 0x063152..0x063158 */
            uint8_t b = rd8(m, p2);                 /* 0x06315A move.b $9e8f(a5, d0.w), d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
            if (b != 0u) {                          /* 0x063160 beq.b $63176 */
                a2 = a5 - 0x7E2Cu;                  /* 0x063162 */
                wr16(m, a2, 0x058Fu);               /* 0x063166 */
                wr8(m, a2 + 2u, rd8(m, a0));        /* 0x06316A */
                wr8(m, a2 + 3u, rd8(m, a0 + 2u));   /* 0x06316C */
                wr8(m, a2 + 4u, b);                 /* 0x063170 */
                r->a[2] = a2 + 5u;
                push_long(m, r, 0x00063176u);       /* 0x063172 bsr.w $62f4a */
                if ((rc = Pb_062F4A(m, r)) < 0) return rc;
            }
        }

        a2 = a5 - 0x7E2Cu;                          /* 0x063176 */
        wr16(m, a2, 0x068Du);                       /* 0x06317A */
        wr8(m, a2 + 2u, rd8(m, a0));                /* 0x06317E */
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));           /* 0x063180 */
        wr8(m, a2 + 4u, rd8(m, a0 + 3u));           /* 0x063184 */
        wr8(m, a2 + 5u, rd8(m, a0 + 4u));           /* 0x063188 */
        r->a[2] = a2 + 6u;
        push_long(m, r, 0x00063190u);               /* 0x06318C bsr.w $62f4a */
        if ((rc = Pb_062F4A(m, r)) < 0) return rc;

        wr16(m, a5 - 0x7E1Cu, 0xFFFFu);             /* 0x063190 */
        wr16(m, a5 - 0x7E1Au, 0u);                  /* 0x063196 */
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));      /* 0x06319A */
        push_long(m, r, 0x000631A4u);               /* 0x0631A0 bsr.w $637c4 */
        sub_0637C4(m, r);

        a2 = a5 - 0x7E2Cu;                          /* 0x0631A4 */
        wr16(m, a2, 0x068Eu);                       /* 0x0631A8 */
        wr8(m, a2 + 2u, rd8(m, a0));                /* 0x0631AC */
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));           /* 0x0631AE */
        wr8(m, a2 + 4u, rd8(m, a0 + 5u));           /* 0x0631B2 */
        wr8(m, a2 + 5u, rd8(m, a5 - 0x7E18u));      /* 0x0631B6 */
        r->a[2] = a2 + 6u;
        push_long(m, r, 0x000631BEu);               /* 0x0631BA bsr.w $62f4a */
        if ((rc = Pb_062F4A(m, r)) < 0) return rc;

        a2 = rd32(m, r->a[7]);                      /* 0x0631BE movea.l (a7)+, a2 */
        r->a[7] += 4u;
        wr8(m, a2, rd8(m, a0 + 5u));                /* 0x0631C0 move.b $5(a0), (a2) */
        a2 = rd32(m, r->a[7]);                      /* 0x0631C4 movea.l (a7)+, a2 */
        r->a[7] += 4u;

        dur = (int16_t)(int8_t)rd8(m, a0 + 6u);     /* 0x0631C6..0x0631CC move.b $6(a0), d0 ; ext.w d0 */
        if (dur >= 0) {                             /* 0x0631CE bmi.b $631d8 */
            if (dur == 0) {                         /* 0x0631D0 bne.b $631d4 */
                dur = 1;                            /* 0x0631D2 moveq #1, d0 */
            }
            dur = (int16_t)(dur * 0x003C);          /* 0x0631D4 muls.w #$3c, d0 */
        }
        wr16(m, a2, (uint16_t)dur);                 /* 0x0631D8 move.w d0, (a2) */
        r->a[7] += 4u;                              /* 0x0631DA rts */
        break;
    }
    case 0x000631DCu: {                             /* 0x0631DC..0x0631F0 */
        uint32_t cnt = rd8(m, a0++);
        uint16_t idx = (uint16_t)r->d[1];
        for (;;) {
            uint16_t c = (uint16_t)(cnt - 1u);
            cnt = set_word(cnt, c);
            if (c == 0xFFFFu) {
                break;
            }
            wr8(m, a1 + (uint32_t)(int32_t)(int16_t)idx, rd8(m, a0++));
            idx = (uint16_t)((uint16_t)(idx + 1u) & 0x03FFu);
        }
        r->d[1] = set_word(r->d[1], idx);
        r->a[7] += 4u;                              /* 0x0631F0 rts */
        break;
    }
    case 0x000631F2u:                               /* 0x0631F2 rts */
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x063036 add.w d1, d1 */
    wr16(m, a1 + 0x0480u, d1w);                     /* 0x063038 move.w d1, $480(a1) */

done:
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x06303C movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x063040 rts */
    return 0;
}
