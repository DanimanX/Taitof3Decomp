/* ROM 0x09C84E: swing pendulum/arc object A4 around origin via sine/cosine table 0x00A65C and draw via 0x09C9AC; on completion stop sound 0x1D and advance to 0x09C8E8. */
#include "pb_auto.h"

/* ROM 0x003E00: stop/release sound entry arg0 using dispatch table at 0x003E38 and C00480 ring. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint16_t idx, d1w, disp;
    uint32_t a0, a1, target;

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    idx = rd16(m, save_sp + 0x1Cu);                 /* 0x003E04 move.w $1c(a7), d0 */
    a1 = 0x00C00000u;                               /* 0x003E08 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);   /* 0x003E0E..0x003E12 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x003E18 */
    idx = (uint16_t)rd8(m, a0);                     /* 0x003E1C..0x003E1E */
    a0 += 1u;
    disp = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)idx * 2)); /* 0x003E20 */
    target = (uint32_t)((int32_t)0x00003E38u + (int32_t)(int16_t)disp);

    r->d[0] = (uint32_t)disp;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    if (target == 0x00003E42u) {                    /* 0x003E42 (no capture reaches it yet, not counted) */
        uint8_t ch = rd8(m, a0) & 0x7Fu;
        uint32_t tab = a5 - 0x1B54u;
        uint8_t d2b = rd8(m, tab + ch);
        r->d[0] = (uint32_t)ch;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = tab;
        if (d2b != 0u) {
            uint32_t pkt = a5 - 0x1AD4u;
            wr8(m, tab + ch, 0u);
            wr16(m, pkt, 0x0486u);
            wr8(m, pkt + 2u, d2b);
            wr8(m, pkt + 3u, 0u);
            r->a[2] = pkt + 4u;
            push_long(m, r, 0x00003E6Au);
            if (Pb_003C32(m, r) < 0) return -1;

            wr16(m, pkt, 0x0382u);
            wr8(m, pkt + 2u, d2b);
            r->a[2] = pkt + 3u;
            push_long(m, r, 0x00003E78u);
            if (Pb_003C32(m, r) < 0) return -1;
        }
        r->a[7] += 4u;
    } else if (target == 0x00003E7Au) {             /* 0x003E7A */
        if (Pb_003E7A(m, r) < 0) return -1;
    } else {                                        /* 0x003EAA (no capture reaches it yet, not counted) */
        return -1;
    }

    d1w = (uint16_t)(r->d[1] + r->d[1]);            /* 0x003E2C add.w d1, d1 */
    wr16(m, a1 + 0x0480u, d1w);                     /* 0x003E2E move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

/* ROM 0x09A876: resolve anim frame for object A0 and enqueue sprite at (D1, D2) via Pb_08A5E2. */
static int sub_09A876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d5w;
    uint16_t w, h;

    r->a[7] = save_sp;                              /* 0x09A876 movem.l d0-d5/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    a0 = rd32(m, a0 + 4u);                          /* 0x09A87A movea.l $4(a0), a0 */
    a0 = rd32(m, a0 + 4u);                          /* 0x09A87E movea.l $4(a0), a0 */
    d5w = rd16(m, a0 + 8u);                         /* 0x09A882 move.w $8(a0), d5 */
    d0w &= 1u;                                      /* 0x09A886 andi.w #$1, d0 */
    d5w ^= d0w;                                     /* 0x09A88A eor.w d0, d5 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + rd16(m, a0 + 0x0Au))); /* 0x09A88C add.w $a(a0), d6 */
    if ((d5w & 1u) == 0u) {                         /* 0x09A890..0x09A894 */
        d1w = (uint16_t)(d1w + rd16(m, a0 + 4u));   /* 0x09A896 */
    } else {
        d1w = (uint16_t)(d1w - rd16(m, a0 + 4u));   /* 0x09A89C */
    }
    d2w = (uint16_t)(d2w + rd16(m, a0 + 6u));       /* 0x09A8A0 */

    a0 = rd32(m, a0);                               /* 0x09A8A4 movea.l (a0), a0 */
    w = (uint16_t)(((uint16_t)rd8(m, a0 + 1u) + 1u) << 3); /* 0x09A8A6..0x09A8B0 */
    d1w = (uint16_t)(d1w - w);                      /* 0x09A8B2 */
    h = (uint16_t)(((uint16_t)rd8(m, a0) + 1u) << 4);      /* 0x09A8B4..0x09A8BC */
    d2w = (uint16_t)(d2w - h);                      /* 0x09A8BE */

    r->d[0] = set_word(r->d[0], h);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[5] = set_word(r->d[5], d5w);
    r->a[0] = a0;

    push_word(m, r, d3w);                           /* 0x09A8C0 */
    push_word(m, r, d4w);                           /* 0x09A8C2 */
    push_word(m, r, d5w);                           /* 0x09A8C4 */
    push_word(m, r, 0u);                            /* 0x09A8C6 */
    push_word(m, r, d2w);                           /* 0x09A8CA */
    push_word(m, r, d1w);                           /* 0x09A8CC */
    push_long(m, r, a0);                            /* 0x09A8CE */
    push_long(m, r, 0x0009A8D6u);                   /* 0x09A8D0 jsr $8a5e2.l */
    if (Pb_08A5E2(m, r) < 0) return -1;
    r->a[7] += 16u;                                 /* 0x09A8D6 lea.l $10(a7), a7 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x09A8DA movem.l (a7)+, d0-d5/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x09A8DE rts */
    return 0;
}

/* ROM 0x09C9AC: draw object A4 sprite at ($8(A4), $C(A4)) via sub_09A876. */
static int sub_09C9AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    r->a[0] = a4;                                   /* 0x09C9AC movea.l a4, a0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09C9AE */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 8u));  /* 0x09C9B2 */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x0Cu)); /* 0x09C9B6 */
    r->d[3] = set_word(r->d[3], 2u);                /* 0x09C9BA */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x22u)); /* 0x09C9BE */

    push_long(m, r, 0x0009C9C8u);                   /* 0x09C9C2 jsr $9a876.l */
    if (sub_09A876(m, r) < 0) return -1;

    r->a[7] += 4u;                                  /* 0x09C9C8 rts */
    return 0;
}

int Pb_09C84E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w, ang_off, cos_off;
    int32_t sinv, cosv;
    uint32_t d0l, d1l;
    uint8_t done;

    d0w = (uint16_t)(rd16(m, a4 + 0x26u) + rd16(m, a4 + 0x2Au)); /* 0x09C84E..0x09C852 */
    wr16(m, a4 + 0x26u, d0w);                       /* 0x09C856 move.w d0, $26(a4) */
    d0w = (uint16_t)(int16_t)(int8_t)d0w;           /* 0x09C85A ext.w d0 */
    ang_off = (uint16_t)(d0w << 2);                 /* 0x09C85C..0x09C85E */
    cos_off = (uint16_t)(ang_off - 0x0100u);        /* 0x09C860..0x09C862 */

    r->a[0] = 0x0000A65Cu;                          /* 0x09C866 lea.l $a65c.l, a0 */
    cosv = (int32_t)rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)(int16_t)cos_off); /* 0x09C86C */
    sinv = (int32_t)rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)(int16_t)ang_off); /* 0x09C870 */

    d0l = (uint32_t)(sinv * 0x0140);                /* 0x09C874 muls.l #$140, d0 */
    d1l = (uint32_t)(cosv * 0x00D0);                /* 0x09C87C muls.l #$d0, d1 */
    d0l = (d0l >> 16) | (d0l << 16);                /* 0x09C884 swap d0 */
    d1l = (d1l >> 16) | (d1l << 16);                /* 0x09C886 swap d1 */

    d0w = (uint16_t)((uint16_t)d0l + rd16(m, a4 + 8u)); /* 0x09C888 add.w $8(a4), d0 */
    d0l = (d0l & 0xFFFF0000u) | d0w;
    d1w = (uint16_t)d1l;

    push_word(m, r, rd16(m, a4 + 8u));              /* 0x09C88C move.w $8(a4), -(a7) */
    push_word(m, r, rd16(m, a4 + 0x0Cu));           /* 0x09C890 move.w $c(a4), -(a7) */
    wr16(m, a4 + 8u, d0w);                          /* 0x09C894 */
    wr16(m, a4 + 0x0Cu, d1w);                       /* 0x09C898 */
    wr16(m, a5 + 0x3100u, d0w);                     /* 0x09C89C */
    wr16(m, a5 + 0x3102u, d1w);                     /* 0x09C8A0 */

    r->d[0] = d0l;
    r->d[1] = d1l;
    push_long(m, r, 0x0009C8A8u);                   /* 0x09C8A4 bsr.w $9c9ac */
    if (sub_09C9AC(m, r) < 0) return -1;

    wr16(m, a4 + 0x0Cu, rd16(m, r->a[7]));          /* 0x09C8A8 move.w (a7)+, $c(a4) */
    r->a[7] += 2u;
    wr16(m, a4 + 8u, rd16(m, r->a[7]));             /* 0x09C8AC move.w (a7)+, $8(a4) */
    r->a[7] += 2u;

    d0w = rd16(m, a4 + 0x26u);                      /* 0x09C8B6 / 0x09C8C2 */
    if ((int16_t)rd16(m, a4 + 0x2Au) < 0) {         /* 0x09C8B0..0x09C8B4 */
        done = ((int16_t)d0w < (int16_t)rd16(m, a4 + 0x28u)) ? 0xFFu : 0x00u; /* 0x09C8BE slt.b d0 */
    } else {
        done = ((int16_t)d0w > (int16_t)rd16(m, a4 + 0x28u)) ? 0xFFu : 0x00u; /* 0x09C8CA sgt.b d0 */
    }
    r->d[0] = (set_word(r->d[0], d0w) & 0xFFFFFF00u) | done;

    if (done == 0u) {                               /* 0x09C8CC..0x09C8CE */
        wr32(m, r->a[6], 0x0009C84Eu);              /* 0x09C846 move.l #$9c84e, (a6) */
        r->a[7] += 4u;                              /* 0x09C84C rts */
        return 0;
    }

    push_word(m, r, 0x001Du);                       /* 0x09C8D2 move.w #$1d, -(a7) */
    push_long(m, r, 0x0009C8DCu);                   /* 0x09C8D6 jsr $3e00.l */
    if (sub_003E00(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x09C8DC lea.l $2(a7), a7 */
    wr32(m, r->a[6], 0x0009C8E8u);                  /* 0x09C8E0 move.l #$9c8e8, (a6) */
    r->a[7] += 4u;                                  /* 0x09C8E6 rts */
    return 0;
}
