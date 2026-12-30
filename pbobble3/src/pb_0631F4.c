/* ROM 0x0631F4: dispatch sound stop/release command indexed by word arg via A5-0x7EB4 table into 0xC00000 ring buffer. */
#include "pb_auto.h"

int Pb_0631F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 28u;
    uint16_t d0w, d1w;
    uint32_t a0, a1, a2, a3;
    uint8_t cmd;
    int16_t disp;
    uint32_t target;
    int rc;

    r->a[7] = save_sp;                                  /* 0x0631F4 movem.l d0-d2/a0-a3, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);
    wr32(m, save_sp + 24u, r->a[3]);

    d0w = rd16(m, save_sp + 0x20u);                     /* 0x0631F8 move.w $20(a7), d0 */
    a1 = 0x00C00000u;                                   /* 0x0631FC lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);       /* 0x063202..0x063206 move.w $480(a1), d1 ; lsr.w #1, d1 */
    a0 = rd32(m, a5 - 0x7EB4u);                         /* 0x063208 movea.l -$7eb4(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x06320C movea.l (a0, d0.w*4), a0 */
    cmd = rd8(m, a0++);                                 /* 0x063210..0x063212 moveq #0, d0 ; move.b (a0)+, d0 */
    disp = (int16_t)rd16(m, 0x0006322Cu + (uint32_t)cmd * 2u); /* 0x063214 move.w $6322c(pc, d0.w*2), d0 */
    target = 0x0006322Cu + (uint32_t)(int32_t)disp;

    r->d[0] = set_word(0u, (uint16_t)disp);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00063220u);                       /* 0x06321C jsr $6322c(pc, d0.w) */
    switch (target) {
    case 0x00063236u: {                                 /* 0x063236..0x06326C */
        uint8_t slot = rd8(m, a0) & 0x7Fu;              /* 0x063236..0x06323A */
        uint8_t d2b;
        a2 = a5 - 0x7EACu;                              /* 0x06323E lea.l -$7eac(a5), a2 */
        d2b = rd8(m, a2 + (uint32_t)slot);              /* 0x063242 move.b (a2, d0.w), d2 */
        if (d2b != 0u) {                                /* 0x063246 beq.b $6326c */
            wr8(m, a2 + (uint32_t)slot, 0u);            /* 0x063248 clr.b (a2, d0.w) */
            a2 = a5 - 0x7E2Cu;                          /* 0x06324C lea.l -$7e2c(a5), a2 */
            wr16(m, a2, 0x0486u);                       /* 0x063250 move.w #$486, (a2)+ */
            wr8(m, a2 + 2u, d2b);                       /* 0x063254 move.b d2, (a2)+ */
            wr8(m, a2 + 3u, 0u);                        /* 0x063256 move.b #0, (a2)+ */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x0006325Eu);               /* 0x06325A bsr.w $62f4a */
            if ((rc = Pb_062F4A(m, r)) < 0) return rc;

            a2 = a5 - 0x7E2Cu;                          /* 0x06325E lea.l -$7e2c(a5), a2 */
            wr16(m, a2, 0x0382u);                       /* 0x063262 move.w #$382, (a2)+ */
            wr8(m, a2 + 2u, d2b);                       /* 0x063266 move.b d2, (a2)+ */
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x0006326Cu);               /* 0x063268 bsr.w $62f4a */
            if ((rc = Pb_062F4A(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;                                  /* 0x06326C rts */
        break;
    }
    case 0x0006326Eu: {                                 /* 0x06326E..0x0632A8 */
        uint16_t idx_w = (uint16_t)((uint16_t)(rd8(m, a0) - 1u) << 3); /* 0x06326E..0x063276 */
        uint8_t idx_lo = (uint8_t)((uint8_t)idx_w + rd8(m, a0 + 2u)); /* 0x063278 add.b $2(a0), d0 */
        idx_w = (uint16_t)((idx_w & 0xFF00u) | idx_lo);
        a3 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)idx_w * 2); /* 0x06327C lea.l $9eae(a5, d0.w*2), a3 */
        if (rd16(m, a3) != 0u) {                        /* 0x063282..0x063284 tst.w (a3) ; beq.b $632a8 */
            uint8_t b;
            a2 = a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)idx_w; /* 0x063286 lea.l $9e8f(a5, d0.w), a2 */
            b = rd8(m, a2);                             /* 0x06328C move.b (a2), d0 */
            if (b != 0u) {                              /* 0x06328E beq.b $632a8 */
                wr16(m, a3, 0u);                        /* 0x063290 clr.w (a3) */
                wr8(m, a2, 0u);                         /* 0x063292 clr.b (a2) */
                a2 = a5 - 0x7E2Cu;                      /* 0x063294 lea.l -$7e2c(a5), a2 */
                wr16(m, a2, 0x058Fu);                   /* 0x063298 move.w #$58f, (a2)+ */
                wr8(m, a2 + 2u, rd8(m, a0));            /* 0x06329C move.b (a0), (a2)+ */
                wr8(m, a2 + 3u, rd8(m, a0 + 2u));       /* 0x06329E move.b $2(a0), (a2)+ */
                wr8(m, a2 + 4u, b);                     /* 0x0632A2 move.b d0, (a2)+ */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
                r->a[2] = a2 + 5u;
                push_long(m, r, 0x000632A8u);           /* 0x0632A4 bsr.w $62f4a */
                if ((rc = Pb_062F4A(m, r)) < 0) return rc;
            }
        }
        r->a[7] += 4u;                                  /* 0x0632A8 rts */
        break;
    }
    case 0x000632AAu:                                   /* 0x0632AA rts */
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x063220 add.w d1, d1 */
    wr16(m, a1 + 0x0480u, d1w);                         /* 0x063222 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x063226 movem.l (a7)+, d0-d2/a0-a3 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[3] = rd32(m, save_sp + 24u);
    r->a[7] = sp + 4u;                                  /* 0x06322A rts */
    return 0;
}
