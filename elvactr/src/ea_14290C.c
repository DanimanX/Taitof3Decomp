/* ROM 0x14290C: the "swinging shadow" sibling of 0x142784. The 16-bit angle
 * at A4+0x32 advances by 0x200 per call; its high byte, sign-extended, picks a
 * long from the sine table at 0x1C54 (index *4), and that value, scaled by 4
 * and biased by 0xFFC98000, becomes the vertical position A4+0x22. The frame
 * timers, the two animation state machines and the four sprite queues that
 * follow are the same as in 0x142784.
 *
 *   14290C  d0 = $32(a4) ; addi.w #$200,$32(a4) ; lsr.w #8 ; ext.w ; x4
 *   14291E  a0 = $1c54 ; d0 = (a0,d0.w).l ; subi.l #$10000 ; lsl.l #2
 *   14292E  addi.l #$ffc98000 ; $22(a4) = d0
 *   142938  bsr 143e20 ; bsr 1429d2 ; bsr 1429ec ; bsr 142a16
 *   142948  bsr 142bcc ; bsr 142cdc ; bsr 142d48 ; rts */
#include "ea_auto.h"

/* ROM 0x1429D2: 3-frame counter at A4+0x2E and a 2-bit index at A4+0x30. */
static void Sub_1429D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v;

    v = (uint16_t)(rd16(m, a4 + 0x002Eu) - 1u);    /* 0x1429D2 subq.w #$1 */
    wr16(m, a4 + 0x002Eu, v);
    if ((int16_t)v > 0)                            /* 0x1429D6 bgt.w */
        goto done;
    wr16(m, a4 + 0x002Eu, 2u);                     /* 0x1429DA move.w #$2 */
    v = (uint16_t)(rd16(m, a4 + 0x0030u) + 1u);    /* 0x1429E0 addq.w #$1 */
    wr16(m, a4 + 0x0030u, (uint16_t)(v & 3u));     /* 0x1429E4 andi.w #$3 */
done:
    r->a[7] += 4u;                                 /* 0x1429EA rts */
}

/* ROM 0x1429EC: 4-phase frame timer at A4+0x36; the length of every phase
 * comes from the word table at 0x142A0E indexed by the phase A4+0x34. */
static void Sub_1429EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v;

    v = (uint16_t)(rd16(m, a4 + 0x0036u) - 1u);    /* 0x1429EC subq.w #$1 */
    wr16(m, a4 + 0x0036u, v);
    if ((int16_t)v > 0)                            /* 0x1429F0 bgt.w */
        goto done;
    v = (uint16_t)(rd16(m, a4 + 0x0034u) + 1u);    /* 0x1429F4 addq.w #$1 */
    v = (uint16_t)(v & 3u);                        /* 0x1429F8 andi.w #$3 */
    wr16(m, a4 + 0x0034u, v);
    r->d[0] = set_word(r->d[0], v);                /* 0x1429FE move.w $34(a4),d0 */
    wr16(m, a4 + 0x0036u,
         rd16(m, 0x00142A0Eu + (uint32_t)((int32_t)(int16_t)v * 2))); /* 0x142A02 */
done:
    r->a[7] += 4u;                                 /* 0x142A0C rts */
}

/* ROM 0x142B44: reload the frame length A1+0xC from the timing table of the
 * sprite kind A0+0x4E, at the frame index A1+0xA. */
static void Sub_142B44(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t a2;
    uint16_t d0;

    d0 = rd16(m, a0 + 0x004Eu);                    /* 0x142B44 move.w $4e(a0),d0 */
    a2 = rd32(m, 0x00142B5Cu + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x142B48 */
    d0 = rd16(m, a1 + 0x000Au);                    /* 0x142B50 move.w $a(a1),d0 */
    wr16(m, a1 + 0x000Cu,
         rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d0 * 2))); /* 0x142B54 */
    r->a[2] = a2;
    r->a[7] += 4u;                                 /* 0x142B5A rts */
}

/* 0x142A54: state 0 - wait for the first half of the block to go negative. */
static void Sub_142A54(const f3mem_t *m, f3regs_t *r)
{
    if ((int16_t)rd16(m, r->a[0]) < 0)             /* 0x142A54 tst.w (a0) ; bpl */
        wr16(m, r->a[1] + 0x0008u, 1u);            /* 0x142A5A move.w #$1,$8(a1) */
    r->a[7] += 4u;                                 /* 0x142A60 rts */
}

/* 0x142A62: state 1 - advance the animation frame every A1+0xC ticks. */
static void Sub_142A62(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a4 = r->a[4];
    uint16_t d0, d1, v;

    if (rd16(m, a4 + 0x001Cu) == 0x0004u) {        /* 0x142A62 cmpi.w #$4,$1c(a4) */
        wr16(m, a1 + 0x0008u, 2u);                 /* 0x142A6C move.w #$2,$8(a1) */
        d0 = rd16(m, a0 + 0x004Eu);                /* 0x142A72 */
        wr16(m, a1 + 0x000Au,
             rd16(m, 0x00142AB6u + (uint32_t)((int32_t)(int16_t)d0 * 2)));
        goto reload;                               /* 0x142A80 bra.w */
    }
    v = (uint16_t)(rd16(m, a1 + 0x000Cu) - 1u);    /* 0x142A84 subq.w #$1,$c(a1) */
    wr16(m, a1 + 0x000Cu, v);
    if ((int16_t)v > 0) {                          /* 0x142A88 bgt.w */
        r->a[7] += 4u;                             /* 0x142AAE rts */
        return;
    }
    d0 = rd16(m, a0 + 0x004Eu);                    /* 0x142A8C move.w $4e(a0),d0 */
    d1 = rd16(m, 0x00142AB0u + (uint32_t)((int32_t)(int16_t)d0 * 2)); /* 0x142A90 */
    r->d[1] = set_word(r->d[1], d1);
    v = (uint16_t)(rd16(m, a1 + 0x000Au) + 1u);    /* 0x142A98 addq.w #$1,$a(a1) */
    wr16(m, a1 + 0x000Au, v);
    if ((uint16_t)d1 < v)                          /* 0x142A9C cmp.w $a(a1),d1 ; bcc */
        wr16(m, a1 + 0x000Au, 0u);                 /* 0x142AA4 move.w #$0,$a(a1) */
reload:
    push_long(m, r, 0x00142AAEu);                  /* 0x142AAA bsr.w $142b44 */
    Sub_142B44(m, r);
    r->a[7] += 4u;                                 /* 0x142AAE rts */
}

/* ROM 0x002F3A (not accepted yet): queue sound id (the word argument at
 * 4(SP)) into the 1 KiB DPRAM ring at 0xC00000; returns -1 for a handler this
 * file does not have. (Verified bit-exact in ea_002F3A.c; snd_vol is ROM
 * 0x03706 and snd_blk the 0x002E8C command block.) */
/* ROM 0x03706: derive the "volume" byte A5-0x7E18 from the master volume
 * A5-0x7F2A and the ramp state A5-0x7E1C/A5-0x7E1A. Saves D0. */
static void snd_vol(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);           /* 0x0370C */
    uint16_t vol = rd16(m, a5 - 0x7E1Au);

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x03710 tst.w ; beq */
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03716 */
        if ((int16_t)d0 < 0) {                     /* 0x0371A bge */
            int16_t t = (int16_t)(d0 * vol);       /* 0x0371C muls.w */
            d0 = (uint16_t)(((uint16_t)(t >> 8)) + vol); /* 0x03720 asr.w #8 ; add.w */
        } else {
            d0 = vol;                              /* 0x0373C */
        }
    } else {
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03728 */
        if ((int16_t)d0 > 0) {                     /* 0x0372C ble */
            int16_t t = (int16_t)(d0 * vol);
            d0 = (uint16_t)((uint16_t)(-(uint16_t)(t >> 8)) + vol); /* 0x03732 neg.w */
        } else {
            d0 = vol;
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)(d0 & 0x007Fu)); /* 0x03740/0x03744 */
    r->a[7] += 4u;                                 /* 0x0374C rts pops the return address */
}

/* One 0x2E8C command block: the first byte is the count, the rest is the
 * payload; 0x2E8C copies count bytes into the DPRAM ring at 0xC00000+D1. */
static void snd_blk(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                    uint8_t count, const uint8_t *bytes)
{
    uint32_t a2 = r->a[5] - 0x7E2Cu;
    unsigned i;

    wr8(m, a2, count);                             /* move.w #$ccNN,(a2)+ */
    for (i = 0; i + 1u < (unsigned)count && i < 8u; i++)
        wr8(m, a2 + 1u + i, bytes[i]);
    push_long(m, r, ret);
    Ea_002E8C(m, r);
}

static int Sub_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t id, off;
    int rc = 0;

    /* 0x002F3A movem.l d0-d2/a0-a2,-(a7), highest register first so that
     * D0 lands at SP+0 for the restore below. */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    if (rd8(m, a5 - 0x7EB0u) != 0u)                /* 0x002F3E tst.b */
        goto restore;
    id = rd16(m, r->a[7] + 0x1Cu);                 /* 0x002F44 move.w 0x1c(a7),d0 */
    if ((int16_t)id < 0)                           /* 0x002F48 bmi */
        goto restore;
    if ((int16_t)id > (int16_t)rd16(m, 0x00008334u)) /* 0x002F4A cmp.w $8334.l */
        goto restore;
    {
        uint32_t a0, a1 = 0x00C00000u;             /* 0x002F54 lea.l $c00000.l,a1 */
        uint16_t d0;
        uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x002F5A */

        a0 = rd32(m, rd32(m, a5 - 0x7EB4u)
                     + (uint32_t)((int32_t)(int16_t)id * 4)); /* 0x002F60/0x002F64 */
        d0 = (uint16_t)rd8(m, a0);                 /* 0x002F68 moveq/move.b (a0)+ */
        a0 += 1u;
        off = rd16(m, 0x00002F84u + (uint32_t)d0 * 2u); /* 0x002F6C */
        r->a[1] = a1;
        r->a[0] = a0;
        r->d[1] = set_word(r->d[1], d1);
        r->d[0] = set_word(r->d[0], off);

        switch (off) {
        case 0x000Au:                              /* 0x002F8E: voice on */
            d0 = (uint16_t)rd8(m, a0);
            if ((d0 & 0x0080u) == 0u) {            /* 0x002F92 bmi 0x2fd0 */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                wr8(m, a5 - 0x7EACu + d0, snd);    /* 0x002F98 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0012FA6Cu, 3u, b);   /* 0x002F9C */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FAA */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FAE */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FB2 */
                push_long(m, r, 0x002FBCu);           /* bsr.w $3706 */
                snd_vol(m, r);                /* 0x002FB8 bsr $3706 */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x0012FCA6u, 4u, b);   /* 0x002FBC */
            } else {                               /* 0x002FD0: voice off */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                d0 &= 0x007Fu;                     /* 0x002FD0 andi.b #$7f */
                wr8(m, a5 - 0x7EACu + d0, snd);    /* 0x002FD8 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0012FDE8u, 3u, b);   /* 0x002FDE */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FEC */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FF0 */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FF4 */
                push_long(m, r, 0x002FFEu);           /* bsr.w $3706 */
                snd_vol(m, r);                /* 0x002FFA */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x0013000Cu, 4u, b);   /* 0x002FFE */
                b[1] = (uint8_t)d0;                /* 0x003018 move.b d2,(a2)+ */
                snd_blk(m, r, 0x0013001Eu, 4u, b);   /* 0x003010 */
            }
            break;
        case 0x00A0u:                              /* 0x003024: voice on, cmd 0x88 */
        {
            uint8_t b[4];
            const uint8_t snd = (uint8_t)rd8(m, a0);
            d0 = (uint16_t)(snd & 0x7Fu);          /* 0x003028 */
            wr8(m, a5 - 0x7EACu + d0, snd);        /* 0x003030 */
            b[0] = 0x81u; b[1] = snd;
            snd_blk(m, r, 0x0013030Eu, 3u, b);       /* 0x003034 */
            wr16(m, a5 - 0x7E1Cu, 0u);             /* 0x003042 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x003046 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x00304A */
            push_long(m, r, 0x003054u);           /* bsr.w $3706 */
            snd_vol(m, r);            /* 0x003050 */
            b[0] = 0x86u; b[1] = snd;
            b[2] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x0013033Eu, 4u, b);       /* 0x003054 */
            b[0] = 0x88u; b[1] = rd8(m, a0 + 2u);
            snd_blk(m, r, 0x00130340u, 4u, b);       /* 0x003066 */
            break;
        }
        case 0x00F6u:                              /* 0x00307A: note on */
        {
            uint8_t b[6];
            uint32_t tbl2, tbl1;
            d0 = (uint16_t)(rd8(m, a0) - 1u);      /* 0x00307C subi.w #1 */
            d0 = (uint16_t)(d0 << 3);              /* 0x003082 asl.w #3 */
            d0 = (uint16_t)(d0 + rd8(m, a0 + 2u)); /* 0x003084 add.b $2(a0),d0 */
            tbl2 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)d0 * 2);
            tbl1 = a5 - 0x6171u + (uint32_t)d0;
            if (rd16(m, tbl2) != 0u) {             /* 0x003094 tst.w */
                uint8_t v = rd8(m, tbl1);
                if (v != 0u) {                     /* 0x00309C beq */
                    b[0] = 0x8Fu; b[1] = rd8(m, a0);
                    b[2] = rd8(m, a0 + 2u); b[3] = v;
                    snd_blk(m, r, 0x0013035Eu, 5u, b); /* 0x0030A4 */
                }
            }
            b[0] = 0x8Du; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 3u);
            b[4] = rd8(m, a0 + 4u);
            snd_blk(m, r, 0x00130374u, 6u, b);     /* 0x0030B8 */
            wr16(m, a5 - 0x7E1Cu, 0xFFFFu);        /* 0x0030D2 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x0030D8 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x0030DC */
            push_long(m, r, 0x0030E6u);           /* bsr.w $3706 */
            snd_vol(m, r);            /* 0x0030E2 */
            b[0] = 0x8Eu; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 5u);
            b[4] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x001303A6u, 6u, b);     /* 0x0030E6 */
            wr8(m, tbl1, rd8(m, a0 + 5u));         /* 0x003102 move.b $5(a0),(a2) */
            {
                int16_t v = (int16_t)(int8_t)rd8(m, a0 + 6u); /* 0x00310A ext.w */
                if (v == 0)                        /* 0x003112 bne / 0x003114 */
                    v = 1;
                if (v > 0)                         /* 0x003110 bmi */
                    v = (int16_t)(v * 0x003Cu);    /* 0x003116 muls.w #$3c */
                wr16(m, tbl2, (uint16_t)v);        /* 0x00311A */
            }
            break;
        }
        case 0x019Au:                              /* 0x00311E: raw byte stream */
        {
            uint16_t n = (uint16_t)rd8(m, a0);     /* 0x003120 move.b (a0)+,d0 */
            uint16_t d1v = d1;
            a0 += 1u;
            for (;;) {                             /* 0x003124..0x00312E dbra */
                wr8(m, a1 + d1v, rd8(m, a0));
                a0 += 1u;
                d1v = (uint16_t)((d1v + 1u) & 0x03FFu);
                n = (uint16_t)(n - 1u);
                if ((int16_t)n == -1)
                    break;
            }
            r->a[0] = a0;
            r->d[1] = set_word(r->d[1], d1v);
            break;
        }
        case 0x01B0u:                              /* 0x003134: bare rts */
            break;
        default:
            rc = -1;                               /* handler not decompiled */
            break;
        }

        /* 0x002F78 add.w d1,d1 ; move.w d1,$480(a1). The sound-side DPRAM is
         * 8 bits wide and drops A1, so this one word write also lands at
         * +0x482: the captured image holds the index twice. */
        {
            uint16_t v = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
            wr16(m, a1 + 0x480u, v);
            wr16(m, a1 + 0x482u, v);
        }
    }
restore:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x002F7E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                /* the 24 saved + the word arg */
    return rc;
}

/* 0x142ABC: state 2 - fall with the gravity of A1+0x16/+0x1A until
 * A1+0x12 reaches 0x4A0000, then switch to state 3 and queue a sound. */
static void Sub_142ABC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0, d1;
    uint16_t v;

    d0 = rd32(m, a1 + 0x0016u);                    /* 0x142ABC move.l $16(a1),d0 */
    d1 = rd32(m, a1 + 0x001Au);                    /* 0x142AC0 move.l $1a(a1),d1 */
    wr32(m, a1 + 0x000Eu, rd32(m, a1 + 0x000Eu) + d0); /* 0x142AC4 add.l d0,$e(a1) */
    wr32(m, a1 + 0x0012u, rd32(m, a1 + 0x0012u) + d1); /* 0x142AC8 add.l d1,$12(a1) */
    d1 = rd32(m, a1 + 0x001Au) + 0x2000u;          /* 0x142ACC addi.l #$2000,$1a(a1) */
    wr32(m, a1 + 0x001Au, d1);
    d0 = rd32(m, a1 + 0x0012u);                    /* 0x142AD4 cmpi.l #$4a0000,$12(a1) */
    if ((int32_t)d0 < 0x004A0000)                  /* 0x142ADC blt.w */
        goto tick;
    wr16(m, a1 + 0x0008u, 3u);                     /* 0x142AE0 move.w #$3,$8(a1) */
    wr32(m, a1 + 0x0012u, 0x004A0000u);            /* 0x142AE6 move.l #$4a0000 */
    v = rd16(m, a0 + 0x004Eu);                     /* 0x142AEE move.w $4e(a0),d0 */
    wr16(m, a1 + 0x000Au,
         rd16(m, 0x00142B24u + (uint32_t)((int32_t)(int16_t)v * 2))); /* 0x142AF2 */
    v = rd16(m, 0x00142B2Au + (uint32_t)((int32_t)(int16_t)v * 2));  /* 0x142AFC */
    push_word(m, r, v);                            /* 0x142B04 move.w d1,-(a7) */
    push_long(m, r, 0x00142B0Cu);                  /* 0x142B06 jsr $2f3a.l */
    (void)Sub_2F3A(m, r);
    r->a[7] += 2u;                                 /* 0x142B0C addq.l #$2,a7 */
    goto reload;                                   /* 0x142B0E bra.w */
tick:
    v = (uint16_t)(rd16(m, a1 + 0x000Cu) - 1u);    /* 0x142B12 subq.w #$1,$c(a1) */
    wr16(m, a1 + 0x000Cu, v);
    if ((int16_t)v > 0) {                          /* 0x142B16 bgt.w */
        r->a[7] += 4u;                             /* 0x142B22 rts */
        return;
    }
    wr16(m, a1 + 0x000Au, (uint16_t)(rd16(m, a1 + 0x000Au) + 1u)); /* 0x142B1A */
reload:
    push_long(m, r, 0x00142B1Eu);                  /* 0x142B1E bsr.w $142b44 */
    Sub_142B44(m, r);
    r->a[7] += 4u;                                 /* 0x142B22 rts */
}

/* 0x142B32: state 3 - hold on the last frame of the sequence. */
static void Sub_142B32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t v;

    v = (uint16_t)(rd16(m, a1 + 0x000Cu) - 1u);    /* 0x142B32 subq.w #$1,$c(a1) */
    wr16(m, a1 + 0x000Cu, v);
    if ((int16_t)v > 0) {                          /* 0x142B36 bgt.w */
        r->a[7] += 4u;                             /* 0x142B42 rts */
        return;
    }
    wr16(m, a1 + 0x000Au, (uint16_t)(rd16(m, a1 + 0x000Au) + 1u)); /* 0x142B3A */
    push_long(m, r, 0x00142B42u);                  /* 0x142B3E bsr.w $142b44 */
    Sub_142B44(m, r);
    r->a[7] += 4u;                                 /* 0x142B42 rts */
}

/* Dispatch one animation handler. The jsr (a2) pushes its return address and
 * the handler pops it. Returns -1 for a state the table points outside the
 * four handlers. */
static int call_anim(const f3mem_t *m, f3regs_t *r, uint32_t target, uint32_t ret)
{
    push_long(m, r, ret);
    switch (target) {
    case 0x00142A54u: Sub_142A54(m, r); return 0;
    case 0x00142A62u: Sub_142A62(m, r); return 0;
    case 0x00142ABCu: Sub_142ABC(m, r); return 0;
    case 0x00142B32u: Sub_142B32(m, r); return 0;
    default: return -1;
    }
}

/* ROM 0x142A16: run the state machine of the block A5-0x842/A4+0x38, then the
 * one of A5+0x9A/A4+0x56. The state word at A1+8 indexes the pointer table at
 * 0x142A44. */
static int Sub_142A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int rc = 0, t;
    uint32_t a2;

    r->a[0] = a5 - 0x0842u;                        /* 0x142A16 lea.l -$842(a5),a0 */
    r->a[1] = a4 + 0x0038u;                        /* 0x142A1A lea.l $38(a4),a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x0008u)); /* 0x142A1E */
    a2 = rd32(m, 0x00142A44u
              + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4)); /* 0x142A22 */
    r->a[2] = a2;
    t = call_anim(m, r, a2, 0x00142A2Cu);          /* 0x142A2A jsr (a2) */
    if (t < 0)
        rc = t;

    r->a[0] = a5 + 0x009Au;                        /* 0x142A2C lea.l $9a(a5),a0 */
    r->a[1] = a4 + 0x0056u;                        /* 0x142A30 lea.l $56(a4),a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x0008u)); /* 0x142A34 */
    a2 = rd32(m, 0x00142A44u
              + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4)); /* 0x142A38 */
    r->a[2] = a2;
    t = call_anim(m, r, a2, 0x00142A42u);          /* 0x142A40 jsr (a2) */
    if (t < 0)
        rc = t;

    r->a[7] += 4u;                                 /* 0x142A42 rts */
    return rc;
}

/* One 16-word sprite record taken from the head pointer of a sprite queue:
 * the 7 words and the pointer are written in this order (each -(a0) step). */
static void sprite_push(const f3mem_t *m, f3regs_t *r, uint32_t cnt_addr,
                        uint32_t head_addr, uint32_t ptr, uint16_t d2,
                        uint16_t d3, uint16_t size)
{
    uint32_t a0;

    if (rd16(m, cnt_addr) == 0u)                   /* tst.w $1cfX(a5) ; beq */
        return;
    a0 = rd32(m, head_addr);                       /* movea.l $1d0X(a5),a0 */
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 1u);                     /* move.w #$1,-(a0) */
    a0 -= 2u; wr16(m, a0, size);
    a0 -= 2u; wr16(m, a0, d3);
    a0 -= 2u; wr16(m, a0, d2);
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 4u; wr32(m, a0, ptr);                    /* move.l <ptr>,-(a0) */
    wr16(m, cnt_addr, (uint16_t)(rd16(m, cnt_addr) - 1u)); /* subq.w #$1 */
    wr32(m, head_addr, a0);                        /* move.l a0,$1d0X(a5) */
    r->a[0] = a0;
}

/* ROM 0x142BCC: the four "shadow" sprite records (body, feet, tag, tail)
 * when A5+0x34FE is clear. A4+0x30 picks the frame pair. */
static void Sub_142BCC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0, d1, d2, d3, d4;

    if (rd16(m, a5 + 0x34FEu) != 0u)               /* 0x142BCC tst.w ; beq */
        goto done;                                 /* 0x142BD4 rts */

    d0 = rd16(m, a4 + 0x001Eu);                    /* 0x142BD6 move.w $1e(a4),d0 */
    r->d[0] = set_word(r->d[0], d0);
    d1 = rd16(m, a4 + 0x0022u);                    /* 0x142BDA move.w $22(a4),d1 */
    r->d[1] = set_word(r->d[1], d1);
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));   /* 0x142BDE */
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u));   /* 0x142BE2 */
    r->d[1] = set_word(r->d[1], d1);

    d2 = (uint16_t)(d0 + 0x0020u);                 /* 0x142BEA */
    r->d[2] = set_word(r->d[2], d2);
    d3 = (uint16_t)(d1 + 0x0000u);                 /* 0x142BEE */
    r->d[3] = set_word(r->d[3], d3);
    d4 = (uint16_t)(rd16(m, a4 + 0x0030u) & 1u);   /* 0x142BF2/0x142BF6 */
    r->d[4] = set_word(r->d[4], d4);
    sprite_push(m, r, a5 + 0x1CF0u, a5 + 0x1D00u,
                rd32(m, 0x00142CCCu + (uint32_t)d4 * 4u), d2, d3, 0x0024u);

    d2 = (uint16_t)(d0 + 0x0000u);                 /* 0x142C2A */
    r->d[2] = set_word(r->d[2], d2);
    d3 = (uint16_t)(d1 + 0x0008u);                 /* 0x142C2E */
    r->d[3] = set_word(r->d[3], d3);
    d4 = (uint16_t)(rd16(m, a4 + 0x0030u) & 1u);   /* 0x142C32/0x142C36 */
    r->d[4] = set_word(r->d[4], d4);
    sprite_push(m, r, a5 + 0x1CF0u, a5 + 0x1D00u,
                rd32(m, 0x00142CD4u + (uint32_t)d4 * 4u), d2, d3, 0x0024u);

    d2 = (uint16_t)(d0 + 0x0090u);                 /* 0x142C6A */
    r->d[2] = set_word(r->d[2], d2);
    d3 = (uint16_t)(d1 + 0x0020u);                 /* 0x142C6E */
    r->d[3] = set_word(r->d[3], d3);
    sprite_push(m, r, a5 + 0x1CF0u, a5 + 0x1D00u, 0x0004366Eu, d2, d3, 0x002Au);

    d2 = d0;                                       /* 0x142C9C/0x142C9E */
    r->d[2] = set_word(r->d[2], d2);
    d3 = d1;
    r->d[3] = set_word(r->d[3], d3);
    sprite_push(m, r, a5 + 0x1CF4u, a5 + 0x1D08u, 0x00041EAAu, d2, d3, 0x0024u);
done:
    r->a[7] += 4u;                                 /* 0x142CCA rts */
}

/* ROM 0x142CDC: the "dust" sprite record at A4+0x1E/+0x22 + (0xA0,0x38) when
 * A5+0x34FE is clear; A4+0x30 & 3 picks the frame. */
static void Sub_142CDC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0, d1, d2, d3, d4;

    if (rd16(m, a5 + 0x34FEu) != 0u)               /* 0x142CDC tst.w ; beq */
        goto done;                                 /* 0x142CE4 rts */

    d0 = rd16(m, a4 + 0x001Eu);                    /* 0x142CE6 move.w $1e(a4),d0 */
    d1 = rd16(m, a4 + 0x0022u);                    /* 0x142CEA */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));   /* 0x142CEE */
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u));   /* 0x142CF2 */
    d2 = (uint16_t)(d0 + 0x00A0u);                 /* 0x142CFA */
    r->d[2] = set_word(r->d[2], d2);
    d3 = (uint16_t)(d1 + 0x0038u);                 /* 0x142CFE */
    r->d[3] = set_word(r->d[3], d3);
    d4 = (uint16_t)(rd16(m, a4 + 0x0030u) & 3u);   /* 0x142D02/0x142D06 */
    r->d[4] = set_word(r->d[4], d4);
    sprite_push(m, r, a5 + 0x1CF2u, a5 + 0x1D04u,
                rd32(m, 0x00142D38u + (uint32_t)d4 * 4u), d2, d3, 0x0028u);
done:
    r->a[7] += 4u;                                 /* 0x142D36 rts */
}

/* ROM 0x142D48: the two 3D-model records of 0x142D74 when A5+0x34FE is clear.
 * 0x142D74 dispatches on A0+0x4E into a table at 0x142DFE and reads
 * A16+0x80, so this chain is not translated here. */
static int Sub_142D48(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] + 0x34FEu) != 0u) {        /* 0x142D48 tst.w ; beq */
        r->a[7] += 4u;                             /* 0x142D50 rts */
        return 0;
    }
    return -1;                                     /* 0x142D52..0x142D72 not translated */
}

/* ROM 0x143E20: spawns two 0x12C348 effects (callbacks 0x143F74/0x143F7E)
 * when A5+0x34FE is clear; not translated. */
static int Sub_143E20(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] + 0x34FEu) != 0u) {        /* 0x143E20 tst.w ; beq */
        r->a[7] += 4u;                             /* 0x143E28 rts */
        return 0;
    }
    return -1;                                     /* 0x143E2A..0x143E7E not translated */
}

int Ea_14290C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc = 0, t;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0032u)); /* 0x14290C move.w $32(a4),d0 */
    wr16(m, a4 + 0x0032u,
         (uint16_t)(rd16(m, a4 + 0x0032u) + 0x0200u)); /* 0x142910 addi.w #$200 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 8)); /* 0x142916 lsr.w #8 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)(uint8_t)r->d[0]); /* 0x142918 ext.w */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] * 2u)); /* 0x14291A add.w d0,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] * 2u)); /* 0x14291C */
    r->a[0] = 0x00001C54u;                         /* 0x14291E lea.l $1c54.w,a0 */
    r->d[0] = rd32(m, 0x00001C54u
                   + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0]); /* 0x142922 */
    r->d[0] = r->d[0] - 0x00010000u;               /* 0x142926 subi.l #$10000,d0 */
    r->d[0] = r->d[0] << 2;                        /* 0x14292C lsl.l #$2,d0 */
    r->d[0] = r->d[0] + 0xFFC98000u;               /* 0x14292E addi.l #$ffc98000,d0 */
    wr32(m, a4 + 0x0022u, r->d[0]);                /* 0x142934 move.l d0,$22(a4) */

    push_long(m, r, 0x0014293Cu);                  /* 0x142938 bsr.w $143e20 */
    t = Sub_143E20(m, r);
    if (t < 0) rc = t;
    push_long(m, r, 0x00142940u);                  /* 0x14293C bsr.w $1429d2 */
    Sub_1429D2(m, r);
    push_long(m, r, 0x00142944u);                  /* 0x142940 bsr.w $1429ec */
    Sub_1429EC(m, r);
    push_long(m, r, 0x00142948u);                  /* 0x142944 bsr.w $142a16 */
    t = Sub_142A16(m, r);
    if (t < 0) rc = t;
    push_long(m, r, 0x0014294Cu);                  /* 0x142948 bsr.w $142bcc */
    Sub_142BCC(m, r);
    push_long(m, r, 0x00142950u);                  /* 0x14294C bsr.w $142cdc */
    Sub_142CDC(m, r);
    push_long(m, r, 0x00142954u);                  /* 0x142950 bsr.w $142d48 */
    t = Sub_142D48(m, r);
    if (t < 0) rc = t;

    r->a[7] += 4u;                                 /* 0x142954 rts */
    return rc;
}
