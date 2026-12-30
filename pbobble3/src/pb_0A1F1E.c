/* ROM 0x0A1F1E: increment timer 0x41F7DA; at 0x190 stop sound via 0x0A3122, latch character+8 at 0x41F80C, switch state to 0x22/0x20, and tail-branch to 0x0A2082. */
#include "pb_auto.h"

/* ROM 0x003EAC: stop all active sound channels in A5-0x1B54 by emitting 0x0486/0x0382 packets via Pb_003C32. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    uint16_t d2w = 0x007Fu;
    uint16_t d3w = 0u;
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
    r->d[1] = set_word(r->d[1], d1w);               /* 0x003EB6..0x003EBA */
    r->d[3] = 0u;                                   /* 0x003EBC moveq #$0, d3 */
    r->d[0] = 0u;                                   /* 0x003EBE moveq #$0, d0 */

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
            wr8(m, a2 + 2u, d4b);                   /* 0x003ED8 move.b d4, (a2)+ */
            wr8(m, a2 + 3u, 0u);                    /* 0x003EDA move.b #$0, (a2)+ */
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003EE2u);           /* 0x003EDE bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;                      /* 0x003EE2 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0382u);                   /* 0x003EE6 move.w #$382, (a2)+ */
            wr8(m, a2 + 2u, d4b);                   /* 0x003EEA move.b d4, (a2)+ */
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003EF0u);           /* 0x003EEC bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003EF0 addq.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3w);
        if (d2w-- == 0u) break;                     /* 0x003EF2 dbra d2, $3ec2 */
    }

    d1w = (uint16_t)r->d[1];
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
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 movea.l (a0, d0.w * 4), a0 */
    d0w = rd8(m, a0);                               /* 0x003E1C..0x003E1E moveq #$0, d0 ; move.b (a0)+, d0 */
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 move.w $3e38(pc, d0.w), d0 */
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {                            /* 0x003E42 (no capture reaches it yet, not counted) */
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu); /* 0x003E42..0x003E46 (no capture reaches it yet, not counted) */
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003E4A lea.l -$1b54(a5), a2 */
        uint8_t d2b = rd8(m, a2 + ch);              /* 0x003E4E move.b (a2, d0.w), d2 */

        r->d[0] = (uint32_t)ch;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {                            /* 0x003E52 beq.b $3e78 */
            wr8(m, a2 + ch, 0u);                    /* 0x003E54 clr.b (a2, d0.w) */

            a2 = a5 - 0x1AD4u;                      /* 0x003E58 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0486u);                   /* 0x003E5C move.w #$486, (a2)+ */
            wr8(m, a2 + 2u, d2b);                   /* 0x003E60 move.b d2, (a2)+ */
            wr8(m, a2 + 3u, 0u);                    /* 0x003E62 move.b #$0, (a2)+ */
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003E6Au);           /* 0x003E66 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;                      /* 0x003E6A lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0382u);                   /* 0x003E6E move.w #$382, (a2)+ */
            wr8(m, a2 + 2u, d2b);                   /* 0x003E72 move.b d2, (a2)+ */
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003E78u);           /* 0x003E74 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;                              /* 0x003E78 rts */
        break;
    }
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) return rc;
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;                              /* 0x003EAA (no capture reaches it yet, not counted) rts */
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)r->d[1];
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

/* ROM 0x0A3122: stop sound 0x41F7F2 if > 0 via 0x003E00, else stop all channels via 0x003EAC. */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t snd = (int16_t)rd16(m, 0x0041F7F2u);    /* 0x0A3122 tst.w $41f7f2.l */
    int rc;

    if (snd <= 0) {                                 /* 0x0A3128..0x0A312A bmi/beq $a311a */
        push_long(m, r, 0x000A3120u);               /* 0x0A311A jsr $3eac.l */
        if ((rc = sub_003EAC(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x0A3120 rts */
        return 0;
    }

    push_word(m, r, (uint16_t)snd);                 /* 0x0A312C move.w $41f7f2.l, -(a7) */
    push_long(m, r, 0x000A3138u);                   /* 0x0A3132 jsr $3e00.l */
    if ((rc = sub_003E00(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0A3138 lea.l $2(a7), a7 */
    r->a[7] += 4u;                                  /* 0x0A3120 rts */
    return 0;
}

/* partial 0x0ACFDA: P2 (0x41F83E bit 7 set) helper (workaround for pb_0ACFDA.c passing flip=1 on 0x0AD22A/0x0AD2BE). */
static int sub_0ACFDA_ae008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae0be(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    r->d[2] = (d2w == 0xFFFFu)
        ? (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u)
        : set_word(r->d[2], d2w);
    r->a[1] = rd32(m, a1 + 4u);
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    r->d[2] = (d2w == 0xFFFFu)
        ? (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u)
        : set_word(r->d[2], d2w);
    r->a[1] = rd32(m, a1 + 4u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4));
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_flip(const f3mem_t *m, f3regs_t *r, uint8_t flip, uint32_t ret_addr)
{
    push_long(m, r, r->d[3]);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | flip;
    push_long(m, r, ret_addr);
    if (sub_0ACFDA_ae008(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_p2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d2w;
    uint8_t d3b;
    uint32_t a2;

    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    /* 0x0ACFF4 */
    push_long(m, r, 0x000ACFE2u);
    r->d[0] = set_word(r->d[0], 0x0008u);
    r->d[1] = set_word(r->d[1], 0x009Du);
    r->d[2] = set_word(r->d[2], (rd16(m, 0x0041F76Eu) == 1u) ? 0x002Bu : 0x001Bu);
    push_long(m, r, 0x000AD014u);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD01Au);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD01C */
    push_long(m, r, 0x000ACFE6u);
    a2 = 0x000AD0BAu + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 3);
    r->a[2] = a2;
    d3b = (uint8_t)(rd8(m, a0 + 0x10u) + 0x40u);
    while (d3b >= 9u) d3b = (uint8_t)(d3b - 9u);
    r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)d3b);
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 6u) + 1u));
    push_long(m, r, 0x000AD09Cu);
    sub_0ACFDA_ae092(m, r);
    d0w = rd16(m, a2 + 2u);
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
    push_long(m, r, 0x000AD0B8u);
    if (sub_0ACFDA_flip(m, r, 1u, 0x000ADFFEu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD1AC */
    push_long(m, r, 0x000ACFEAu);
    a2 = 0x000AD232u + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 1);
    r->a[2] = a2;
    d0w = 0x0014u;
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00AEu);
    d2w = (uint16_t)(rd16(m, a2) + 1u);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD22Au);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD230u);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD240 */
    push_long(m, r, 0x000ACFEEu);
    a2 = 0x000AD2C6u + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 1);
    r->a[2] = a2;
    d0w = 0x0018u;
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00C6u);
    d2w = (uint16_t)(rd16(m, a2) + 1u);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD2BEu);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD2C4u);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0A9E06: update hurry-up / danger gauge counter at A0+0x9A/0x9C. */
static int sub_0A9E06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sum = (uint32_t)rd16(m, a0 + 0x80u) + (uint32_t)rd16(m, a0 + 0x82u);
    uint16_t d0w = (sum > 0xFFFFu) ? 0xFFFFu : (uint16_t)sum;
    uint16_t d1w = (uint16_t)r->d[1];
    int rc;

    if (d0w < rd16(m, a0 + 0x9Cu)) {
        wr16(m, a0 + 0x9Cu, d0w);
        wr16(m, a0 + 0x9Au, 0u);
    }
    d0w = (uint16_t)(d0w - rd16(m, a0 + 0x9Cu));
    wr16(m, a0 + 0x9Au, d0w);
    if (d0w != 0u) {
        wr16(m, a0 + 0x9Au, (uint16_t)(d0w - 1u));
        wr16(m, a0 + 0x9Cu, (uint16_t)(rd16(m, a0 + 0x9Cu) + 1u));
    }
    wr16(m, 0x0041F7CAu, 0u);

    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        d1w = 0x0094u;
        d0w = rd16(m, a0 + 0x9Cu);
        if (d0w != 0u) {
            /* 0x0A9E5C (no capture reaches it yet, not counted) */
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w >= 7u) {
                d0w = (uint16_t)(d0w - 7u);
                d1w = (uint16_t)(d1w - 8u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0152u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D798u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9E94u);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w != 0u) {
                d0w = (uint16_t)(d0w - 1u);
                d1w = (uint16_t)(d1w - 8u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0154u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D792u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9EDAu);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
        }
    } else {
        d1w = 0x00A4u;
        d0w = rd16(m, a0 + 0x9Cu);
        if (d0w != 0u) {
            /* 0x0A9EF4 (no capture reaches it yet, not counted) */
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w >= 7u) {
                d0w = (uint16_t)(d0w - 7u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0152u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D798u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9F28u);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                d1w = (uint16_t)(d1w + 8u);
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
            while (rd16(m, 0x0041F7CAu) < 0x10u && d0w != 0u) {
                d0w = (uint16_t)(d0w - 1u);
                push_word(m, r, rd16(m, 0u));
                push_word(m, r, 0x0154u);
                push_word(m, r, 0x00A3u);
                push_word(m, r, d1w);
                push_word(m, r, rd16(m, 0u));
                push_long(m, r, 0x0000D792u);
                r->d[0] = set_word(r->d[0], d0w);
                r->d[1] = set_word(r->d[1], d1w);
                push_long(m, r, 0x000A9F6Cu);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                d1w = (uint16_t)(d1w + 8u);
                wr16(m, 0x0041F7CAu, (uint16_t)(rd16(m, 0x0041F7CAu) + 1u));
            }
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0B497A: early-exit check when aim guide bit clear. */
static int sub_0B497A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t m72 = rd16(m, 0x0041F772u);

    if ((rd8(m, 0x0041F838u) & 0x80u) == 0u ||
        (rd8(m, 0x0040AFE4u) == 0u && m72 != 1u && m72 != 2u) ||
        (rd8(m, a0) & 0x80u) == 0u || (rd8(m, a0) & 0x08u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }
    return -1;                                      /* 0x0B49B4 (no capture reaches it yet, not counted) */
}

/* partial 0x0A8FC4: dispatch Pb_0ACFDA for P1, sub_0ACFDA_p2 for P2, and call Pb_0AFA34 directly. */
static int sub_0A8FC4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, 0x0041F772u);
    int is_p2 = (rd8(m, 0x0041F83Eu) & 0x80u) != 0u;
    int rc;

    if (st == 1u || st == 2u) {                     /* 0x0A8FC4..0x0A8FD6 */
        push_long(m, r, 0x000A9020u);
        if ((rc = sub_0A9E06(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9026u);
        if ((rc = is_p2 ? sub_0ACFDA_p2(m, r) : Pb_0ACFDA(m, r)) < 0) return rc;
        push_long(m, r, 0x000A902Cu);
        if ((rc = Pb_0ABBF2(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9030u);
        if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9036u);
        if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;
        push_long(m, r, 0x000A903Cu);
        if ((rc = sub_0B497A(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9042u);
        if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9048u);
        if ((rc = Pb_0ACD18(m, r)) < 0) return rc;
        push_long(m, r, 0x000A904Eu);
        if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;
        push_long(m, r, 0x000A9054u);
        if ((rc = Pb_0AFA34(m, r)) < 0) return rc;
        push_long(m, r, 0x000A905Au);
        if ((rc = Pb_0A9F80(m, r)) < 0) return rc;
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, 0x000A8FDEu);                   /* 0x0A8FD8 */
    if ((rc = sub_0A9E06(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FE4u);                   /* 0x0A8FDE */
    if ((rc = is_p2 ? sub_0ACFDA_p2(m, r) : Pb_0ACFDA(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FE8u);                   /* 0x0A8FE4 */
    if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FEEu);                   /* 0x0A8FE8 */
    if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FF4u);                   /* 0x0A8FEE */
    if ((rc = sub_0B497A(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8FFAu);                   /* 0x0A8FF4 */
    if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9000u);                   /* 0x0A8FFA */
    if ((rc = Pb_0ACD18(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9006u);                   /* 0x0A9000 */
    if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A900Cu);                   /* 0x0A9006 */
    if ((rc = Pb_0ABBF2(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9012u);                   /* 0x0A900C */
    if ((rc = Pb_0AFA34(m, r)) < 0) return rc;
    push_long(m, r, 0x000A9018u);                   /* 0x0A9012 */
    if ((rc = Pb_0A9F80(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0A9018 rts */
    return 0;
}

/* 0x0A2082: run per-frame player/HUD/field updates for both players and sync via Pb_0A2D66. */
static int sub_0A2082(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        int (*fn)(const f3mem_t *, f3regs_t *);
        uint32_t ret;
    } steps[] = {
        { Pb_0A905C, 0x000A2088u },                 /* 0x0A2082 */
        { Pb_0A81E8, 0x000A208Eu },                 /* 0x0A2088 */
        { Pb_0AFEA6, 0x000A2094u },                 /* 0x0A208E */
        { Pb_0B5072, 0x000A209Au },                 /* 0x0A2094 */
        { Pb_0B2362, 0x000A20A0u },                 /* 0x0A209A */
        { sub_0A8FC4, 0x000A20A6u },                /* 0x0A20A0 */
        { Pb_0B462E, 0x000A20ACu },                 /* 0x0A20A6 */
        { Pb_0A8436, 0x000A20B2u },                 /* 0x0A20AC */
        { Pb_0A829E, 0x000A20B8u },                 /* 0x0A20B2 */
        { Pb_0AFEA6, 0x000A20BEu },                 /* 0x0A20B8 */
        { Pb_0B5096, 0x000A20C4u },                 /* 0x0A20BE */
        { Pb_0B2362, 0x000A20CAu },                 /* 0x0A20C4 */
        { sub_0A8FC4, 0x000A20D0u },                /* 0x0A20CA */
        { Pb_0B462E, 0x000A20D6u },                 /* 0x0A20D0 */
        { Pb_0A8474, 0x000A20DCu },                 /* 0x0A20D6 */
        { Pb_0AA012, 0x000A20E2u },                 /* 0x0A20DC */
        { Pb_0AADEC, 0x000A20E8u },                 /* 0x0A20E2 */
        { Pb_0A2D66, 0x000A20ECu },                 /* 0x0A20E8 */
    };
    int i;

    for (i = 0; i < (int)(sizeof(steps) / sizeof(steps[0])); i++) {
        push_long(m, r, steps[i].ret);
        if (steps[i].fn(m, r) < 0) {
            return -1;
        }
    }
    r->a[7] += 4u;                                  /* 0x0A20EC rts */
    return 0;
}

int Pb_0A1F1E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u); /* 0x0A1F1E addi.w #$1, $41f7da.l */

    wr16(m, 0x0041F7DAu, cnt);
    if (cnt >= 0x0064u && cnt >= 0x0190u) {         /* 0x0A1F26..0x0A1F38 cmpi.w #$64 / #$190 ; bcs $a1f8a */
        uint32_t a0;
        uint32_t d0;

        push_long(m, r, 0x000A1F40u);               /* 0x0A1F3C bsr.w $a3122 */
        if (sub_0A3122(m, r) < 0) {
            return -1;
        }

        a0 = 0x00413410u;                           /* 0x0A1F40 lea.l $413410.l, a0 */
        if (rd8(m, 0x0041F85Eu) != 1u) {            /* 0x0A1F46..0x0A1F4E cmpi.b #$1, $41f85e.l ; beq $a1f56 */
            a0 = 0x00413510u;                       /* 0x0A1F50 lea.l $413510.l, a0 */
        }
        r->a[0] = a0;

        d0 = (uint32_t)rd8(m, a0 + 0x3Fu);          /* 0x0A1F56..0x0A1F58 moveq #0, d0 ; move.b $3f(a0), d0 */
        d0 = set_word(d0, (uint16_t)(d0 + 8u));     /* 0x0A1F5C addi.w #$8, d0 */
        r->d[0] = d0;
        wr16(m, 0x0041F80Cu, (uint16_t)d0);         /* 0x0A1F60 move.w d0, $41f80c.l */

        wr16(m, 0x0041F774u, 0u);                   /* 0x0A1F66 clr.w $41f774.l */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A1F6C clr.w $41f7da.l */
        wr16(m, 0x0041F772u, 0x0022u);              /* 0x0A1F72 move.w #$22, $41f772.l */
        if (rd16(m, 0x0040B05Cu) == 0u) {           /* 0x0A1F7A..0x0A1F80 tst.w $40b05c.l ; bne $a1f8a */
            wr16(m, 0x0041F772u, 0x0020u);          /* 0x0A1F82 move.w #$20, $41f772.l */
        }
    }

    return sub_0A2082(m, r);                        /* 0x0A1F8A bra.w $a2082 */
}
