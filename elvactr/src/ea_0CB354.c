/* ROM 0x0CB354: the stage clock chime. While the word at A5+0x1C2E is above
 * 0x817 it derives the minute slot (A5+0x1BC6 + 0x350) >> 4 and queues sound
 * id 0x71 through 0x00342E on every change (latched in A5+0x1C66); the low ten
 * bits of the same word then queue 0x71 through 0x002F3A when they are exactly
 * 1 and through 0x003136 when they are 0 (start/stop the note). When bit 6 of
 * the A5+0x1C65 flag byte is set, bit 5 is latched and 0x0C76EA allocates a
 * record whose +0 word becomes 0xFFFF and whose +2 word becomes 0x71. */
#include "ea_auto.h"

static void snd_vol(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);           /* 0x0370C */
    uint16_t vol = rd16(m, a5 - 0x7E1Au);

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x03710 tst.w ; beq */
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03716 */
        if ((int16_t)d0 < 0) {                     /* 0x0371A bge */
            int16_t t = (int16_t)(d0 * vol);       /* 0x0371C muls.w */
            d0 = (uint16_t)(((uint16_t)(t >> 8)) + vol); /* 0x03720/0x03722 */
        } else {
            d0 = vol;                              /* 0x0373C */
        }
    } else {
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03728 */
        if ((int16_t)d0 > 0) {                     /* 0x0372C ble */
            int16_t t = (int16_t)(d0 * vol);
            d0 = (uint16_t)((uint16_t)(-(uint16_t)(t >> 8)) + vol); /* 0x03732 */
        } else {
            d0 = vol;
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)(d0 & 0x007Fu)); /* 0x03740/0x03744 */
}

/* One 0x2E8C command block: the first byte of the ROM's leading word is the
 * count, the rest is the payload. */
static void snd_blk(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                    uint8_t count, const uint8_t *bytes)
{
    uint32_t a2 = r->a[5] - 0x7E2Cu;
    unsigned i;

    wr8(m, a2, count);
    for (i = 0; i + 1u < (unsigned)count && i < 8u; i++)
        wr8(m, a2 + 1u + i, bytes[i]);
    push_long(m, r, ret);
    Ea_002E8C(m, r);
}

/* ROM 0x002F3A: queue sound id (word argument at 4(SP)) into the DPRAM ring;
 * the record's type byte selects one of the handlers at 0x2F84. */
static int snd_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t id, off;
    int rc = 0;

    push_long(m, r, r->a[2]);                      /* 0x002F3A movem.l d0-d2/a0-a2 */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    if (rd8(m, a5 - 0x7EB0u) != 0u)                /* 0x002F3E tst.b */
        goto restore;
    id = rd16(m, r->a[7] + 0x1Cu);                 /* 0x002F44 */
    if ((int16_t)id < 0)                           /* 0x002F48 bmi */
        goto restore;
    if ((int16_t)id > (int16_t)rd16(m, 0x00008334u)) /* 0x002F4A cmp.w $8334.l */
        goto restore;
    {
        uint32_t a0, a1 = 0x00C00000u;             /* 0x002F54 */
        uint16_t d0;
        uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x002F5A */

        a0 = rd32(m, rd32(m, a5 - 0x7EB4u)
                     + (uint32_t)((int32_t)(int16_t)id * 4)); /* 0x002F60/0x002F64 */
        d0 = (uint16_t)rd8(m, a0);                 /* 0x002F68/0x002F6A */
        a0 += 1u;
        off = rd16(m, 0x00002F84u + (uint32_t)d0 * 2u); /* 0x002F6C */
        r->a[1] = a1;
        r->a[0] = a0;
        r->d[1] = set_word(r->d[1], d1);
        r->d[0] = set_word(r->d[0], off);

        switch (off) {
        case 0x000Au:                              /* 0x002F8E: voice on */
            d0 = (uint16_t)rd8(m, a0);
            if ((d0 & 0x0080u) == 0u) {            /* 0x002F92 bmi */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                wr8(m, a5 - 0x7EACu + d0, snd);    /* 0x002F98 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0012FA6Cu, 3u, b); /* 0x002F9C */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FAA */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FAE */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FB2 */
                snd_vol(m, r);                     /* 0x002FB8 */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x0012FCA6u, 4u, b); /* 0x002FBC */
            } else {                               /* 0x002FD0: voice off */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                d0 &= 0x007Fu;                     /* 0x002FD0 andi.b #$7f */
                wr8(m, a5 - 0x7EACu + d0, snd);    /* 0x002FD8 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0012FDE8u, 3u, b); /* 0x002FDE */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FEC */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FF0 */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FF4 */
                snd_vol(m, r);                     /* 0x002FFA */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x0013000Cu, 4u, b); /* 0x002FFE */
                b[1] = (uint8_t)d0;                /* 0x003018 move.b d2,(a2)+ */
                snd_blk(m, r, 0x0013001Eu, 4u, b); /* 0x003010 */
            }
            break;
        case 0x00A0u:                              /* 0x003024: voice on, 0x88 */
        {
            uint8_t b[4];
            const uint8_t snd = (uint8_t)rd8(m, a0);
            d0 = (uint16_t)(snd & 0x7Fu);          /* 0x003028 */
            wr8(m, a5 - 0x7EACu + d0, snd);        /* 0x003030 */
            b[0] = 0x81u; b[1] = snd;
            snd_blk(m, r, 0x0013030Eu, 3u, b);     /* 0x003034 */
            wr16(m, a5 - 0x7E1Cu, 0u);             /* 0x003042 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x003046 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x00304A */
            snd_vol(m, r);                         /* 0x003050 */
            b[0] = 0x86u; b[1] = snd;
            b[2] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x0013033Eu, 4u, b);     /* 0x003054 */
            b[0] = 0x88u; b[1] = rd8(m, a0 + 2u);
            snd_blk(m, r, 0x00130340u, 4u, b);     /* 0x003066 */
            break;
        }
        case 0x00F6u:                              /* 0x00307A: note on */
        {
            uint8_t b[6];
            uint32_t tbl2, tbl1;
            d0 = (uint16_t)(rd8(m, a0) - 1u);      /* 0x00307C */
            d0 = (uint16_t)(d0 << 3);              /* 0x003082 */
            d0 = (uint16_t)(d0 + rd8(m, a0 + 2u)); /* 0x003084 */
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
            snd_vol(m, r);                         /* 0x0030E2 */
            b[0] = 0x8Eu; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 5u);
            b[4] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x001303A6u, 6u, b);     /* 0x0030E6 */
            wr8(m, tbl1, rd8(m, a0 + 5u));         /* 0x003102 */
            {
                int16_t v = (int16_t)(int8_t)rd8(m, a0 + 6u); /* 0x00310A ext.w */
                if (v == 0)                        /* 0x003112 bne */
                    v = 1;
                if (v > 0)                         /* 0x003110 bmi */
                    v = (int16_t)(v * 0x003Cu);    /* 0x003116 muls.w #$3c */
                wr16(m, tbl2, (uint16_t)v);        /* 0x00311A */
            }
            break;
        }
        case 0x019Au:                              /* 0x00311E: raw byte stream */
        {
            uint16_t n = (uint16_t)rd8(m, a0);     /* 0x003120 */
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

        {
            uint16_t v = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
            wr16(m, a1 + 0x480u, v);
            wr16(m, a1 + 0x482u, v);               /* 8-bit DPRAM drops A1 */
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

/* ROM 0x003136: queue sound id (word argument at 4(SP)); the record's type byte
 * selects a handler through the word table at 0x316E (0x0A voice off, 0x42 note
 * off, 0x7E nothing). D0-D2/A0-A3 are saved. */
static void s_3136(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];
    const uint16_t id = rd16(m, e + 4u);             /* 0x00313A move.w $20(a7),d0 */
    const uint32_t d0s = r->d[0], d1s = r->d[1], d2s = r->d[2];
    const uint32_t a0s = r->a[0], a1s = r->a[1], a2s = r->a[2], a3s = r->a[3];
    uint32_t a0, a1, a2, d0;
    uint16_t d1, idx, off;

    push_movem(m, r, 0x0F07u);                       /* 0x003136 movem.l d0-d2/a0-a3 */
    a1 = 0x00C00000u;                                /* 0x00313E lea.l $c00000.l,a1 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);      /* 0x003144/0x003148 */
    a0 = rd32(m, r->a[5] - 0x7EB4u);                 /* 0x00314A movea.l -$7eb4(a5),a0 */
    a0 = rd32(m, a0 + 4u * (uint32_t)(int32_t)(int16_t)id); /* 0x00314E */
    idx = rd8(m, a0);                                /* 0x003152/0x003154 moveq ; move.b (a0)+ */
    a0 += 1u;
    off = rd16(m, 0x0000316Eu + 2u * (uint32_t)idx); /* 0x003156 move.w $316e(pc,d0.w),d0 */
    d0 = set_word(r->d[0], off);
    r->d[0] = d0;
    r->a[0] = a0;

    switch (off) {
    case 0x000Au:                                    /* 0x003178: voice off */
        d0 = rd8(m, a0);                             /* 0x003178/0x00317A */
        d0 &= 0x007Fu;                               /* 0x00317C andi.b #$7f */
        a2 = r->a[5] - 0x7EACu;                      /* 0x003180 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a2 + d0); /* 0x003184 move.b (a2,d0.w),d2 */
        if ((uint8_t)r->d[2] == 0u)                  /* 0x003188 beq */
            break;
        wr8(m, a2 + d0, 0u);                         /* 0x00318A clr.b */
        a2 = r->a[5] - 0x7E2Cu;                      /* 0x00318E */
        wr16(m, a2, 0x0486u);                        /* 0x003192 */
        wr8(m, a2 + 2u, (uint8_t)r->d[2]);           /* 0x003196 */
        wr8(m, a2 + 3u, 0u);                         /* 0x003198 */
        push_long(m, r, 0x0031A0u);                  /* 0x00319C bsr.w $2e8c */
        Ea_002E8C(m, r);
        a2 = r->a[5] - 0x7E2Cu;                      /* 0x0031A0 */
        wr16(m, a2, 0x0382u);                        /* 0x0031A4 */
        wr8(m, a2 + 2u, (uint8_t)r->d[2]);           /* 0x0031A8 */
        push_long(m, r, 0x0031AEu);                  /* 0x0031AA bsr.w $2e8c */
        Ea_002E8C(m, r);
        break;
    case 0x0042u:                                    /* 0x0031B0: note off */
        d0 = rd8(m, a0);                             /* 0x0031B2 */
        d0 = (uint16_t)(d0 - 1u);                    /* 0x0031B4 subi.w #$1 */
        d0 = (uint16_t)(d0 << 3);                    /* 0x0031B8 asl.w #$3 */
        d0 = (uint16_t)((d0 & 0xFF00u)
                        | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u))); /* 0x0031BA */
        a2 = r->a[5] + 0x9EAEu + 2u * (uint32_t)(int16_t)d0; /* 0x0031BE */
        r->a[2] = a2;
        if (rd16(m, a2) == 0u)                       /* 0x0031C4 tst.w ; beq */
            break;
        a2 = r->a[5] + 0x9E8Fu + (uint32_t)(int16_t)d0; /* 0x0031C8 */
        r->a[2] = a2;
        d0 = rd8(m, a2);                             /* 0x0031CE move.b (a2),d0 */
        if ((uint8_t)d0 == 0u)                       /* 0x0031D0 beq */
            break;
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        wr16(m, r->a[2], 0u);                        /* 0x0031D2 clr.w (a3) */
        wr8(m, a2, 0u);                              /* 0x0031D4 clr.b (a2) */
        a2 = r->a[5] - 0x7E2Cu;                      /* 0x0031D6 */
        wr16(m, a2, 0x058Fu);                        /* 0x0031DA */
        wr8(m, a2 + 2u, rd8(m, a0));                 /* 0x0031DE */
        wr8(m, a2 + 3u, rd8(m, a0 + 2u));            /* 0x0031E0 */
        wr8(m, a2 + 4u, (uint8_t)d0);                /* 0x0031E4 */
        push_long(m, r, 0x0031EAu);                  /* 0x0031E6 bsr.w $2e8c */
        Ea_002E8C(m, r);
        break;
    default:                                         /* 0x0031EC: bare rts */
        break;
    }

    d1 = (uint16_t)(d1 + d1);                        /* 0x003162 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1);                        /* 0x003164 */
    r->d[0] = d0s;                                   /* 0x003168 movem.l (a7)+ */
    r->d[1] = d1s;
    r->d[2] = d2s;
    r->a[0] = a0s;
    r->a[1] = a1s;
    r->a[2] = a2s;
    r->a[3] = a3s;
    r->a[7] += 28u;                                  /* the seven saved + the rts */
}

/* ROM 0x0C76EA: claim the next of the 16 records of the A5+0x1B1C ring, 4 bytes
 * apart; returns 1 (Z set) when the ring is full, else 0 with A0 = the record
 * and A5+0x1AD8+A5+0x1CAE*4 pointing at it. D0-D1/A1 saved. */
static int s_c76ea(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t d0s = r->d[0], d1s = r->d[1], a1s = r->a[1];
    uint32_t a0, a1;
    uint16_t d0 = 0x000Fu, d1;
    int z;

    push_movem(m, r, 0x0203u);                       /* 0x0C76EA movem.l d0-d1/a1 */
    a0 = a5 + 0x1B1Cu;                               /* 0x0C76F0 lea.l $1b1c(a5),a0 */
    for (;;) {
        d1 = (uint16_t)(rd16(m, a5 + 0x1CACu) + 4u);  /* 0x0C76F4/0x0C76F8 */
        d1 &= 0x003Cu;                               /* 0x0C76FA andi.w #$3c */
        if (rd16(m, a0 + (uint32_t)(int16_t)d1) == 0u) /* 0x0C76FE tst.w ; beq */
            break;
        d0 = (uint16_t)(d0 - 1u);                    /* 0x0C7704 dbra d0 */
        if (d0 == 0xFFFFu) {                          /* 0x0C7708 movem.l (a7)+ */
            r->d[0] = d0s;
            r->d[1] = d1s;
            r->a[1] = a1s;
            r->a[7] += 12u;
            r->d[0] = 0u;                             /* 0x0C770C moveq #$0,d0 */
            r->a[7] += 4u;                            /* 0x0C770E rts */
            return 1;
        }
    }
    wr16(m, a5 + 0x1CACu, d1);                       /* 0x0C7710 */
    a0 += (uint32_t)(int16_t)d1;                     /* 0x0C7714 lea.l (a0,d1.w),a0 */
    wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u)); /* 0x0C7718 */
    d0 = rd16(m, a5 + 0x1CAEu);                      /* 0x0C771C */
    a1 = a5 + 0x1ADCu;                               /* 0x0C7720 lea.l $1adc(a5),a1 */
    wr32(m, a1 + 4u * (uint32_t)(int16_t)d0, a0);    /* 0x0C7724 */
    z = (a0 == 0u);                                  /* the Z left by the store */
    r->d[0] = d0s;                                   /* 0x0C7728 movem.l (a7)+ */
    r->d[1] = d1s;
    r->a[1] = a1s;
    r->a[7] += 12u;
    r->a[7] += 4u;                                   /* 0x0C772C rts */
    r->a[0] = a0;
    return z;
}

int Ea_0CB354(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0, d2;

    if ((rd8(m, a5 + 0x1C65u) & 0x40u) != 0u)        /* 0x0CB354 btst.b #$6 ; bne */
        goto L_B3B4;
    if ((int16_t)rd16(m, a5 + 0x1C2Eu) > 0x817) {    /* 0x0CB35C cmpi.w ; ble */
        d2 = (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0x0350u); /* 0x0CB364/0x0CB368 */
        d2 = (uint16_t)((int16_t)d2 >> 4);           /* 0x0CB36C asr.w #$4 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if (rd16(m, a5 + 0x1C66u) != d2) {           /* 0x0CB36E cmp.w ; beq */
            wr16(m, a5 + 0x1C66u, d2);               /* 0x0CB374 */
            push_word(m, r, d2);                     /* 0x0CB378 move.w d2,-(a7) */
            push_word(m, r, 0x0071u);                /* 0x0CB37A move.w #$71,-(a7) */
            push_long(m, r, 0x0CB384u);              /* 0x0CB37E jsr $342e.l */
            Ea_00342E(m, r);
            r->a[7] += 4u;                           /* 0x0CB384 addq.l #$4,a7 */
        }
    }

    d0 = rd16(m, a5 + 0x1C2Eu);                      /* 0x0CB386 move.w $1c2e(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 <= 0x817)                        /* 0x0CB38A cmpi.w ; ble */
        goto L_B3B4;
    d0 = (uint16_t)(d0 & 0x03FFu);                   /* 0x0CB390 andi.w #$3ff */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == 0u) {                                  /* 0x0CB394 beq */
        push_word(m, r, 0x0071u);                    /* 0x0CB3A8 move.w #$71,-(a7) */
        push_long(m, r, 0x0CB3B2u);                  /* 0x0CB3AC jsr $3136.l */
        s_3136(m, r);
        r->a[7] += 2u;                               /* 0x0CB3B2 addq.l #$2,a7 */
        goto L_B3B4;
    }
    d0 = (uint16_t)(d0 - 1u);                        /* 0x0CB396 subq.w #$1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != 0u)                                    /* 0x0CB398 bne */
        goto L_B3B4;
    push_word(m, r, 0x0071u);                        /* 0x0CB39A move.w #$71,-(a7) */
    push_long(m, r, 0x0CB3A4u);                      /* 0x0CB39E jsr $2f3a.l */
    (void)snd_2F3A(m, r);
    r->a[7] += 2u;                                   /* 0x0CB3A4 addq.l #$2,a7 */

L_B3B4:
    if ((rd8(m, a5 + 0x1C65u) & 0x40u) == 0u)        /* 0x0CB3B4 btst.b #$6 ; beq */
        goto done;
    if ((rd8(m, a5 + 0x1C65u) & 0x20u) != 0u)        /* 0x0CB3BC btst.b #$5 ; bne */
        goto done;
    wr8(m, a5 + 0x1C65u, (uint8_t)(rd8(m, a5 + 0x1C65u) | 0x20u)); /* 0x0CB3C4 bset.b #$5 */
    push_long(m, r, 0x0CB3CEu);                      /* 0x0CB3CA bsr.w $c76ea */
    if (s_c76ea(m, r) != 0)                          /* 0x0CB3CE beq */
        goto done;
    wr16(m, r->a[0] + 0x2u, 0x0071u);                /* 0x0CB3D0 move.w #$71,$2(a0) */
    wr16(m, r->a[0], 0xFFFFu);                       /* 0x0CB3D6 move.w #$ffff,(a0) */

done:
    r->a[7] += 4u;                                   /* 0x0CB3DA rts */
    return 0;
}
