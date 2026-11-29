/* ROM 0x0BF87A: step the object's A0+0x52 line counter toward the target from
 * the speed table (0x0BF866 indexed by D0.w - 4, scale 4) and play the sound
 * the pointer at 0x0C4E6A names:
 *
 *   0BF87A  D0 = (D0 - 4) scale 4 from 0x0BF866
 *   0BF884  D1 = ext.l word A0+0x4E ; D2 = 0x0BEB5C + D1*4 ; D2 = (D2).l
 *   0BF898  cmp.l A0+0x52,D2 ; ble 0x0BF8D8
 *   0BF89E  A0+0x52 += D0, clamped to D2 keeping bit 0 of the old value,
 *           A0+0x56 = A0+0x52, then 0x002F3A(word (0x0C4E72)) and rts
 *   0BF8D8  D0 = 0x3E8 ; if 0x15039A(word A0+0xBE) is nonzero D0 = 0x7D0 ;
 *           A0+0x62 += D0 ; then the sound call above */
#include "ea_auto.h"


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
}

/* One 0x2E8C command block: the first byte of the ROM's leading word is the
 * count, the rest is the payload; 0x2E8C copies count bytes into the DPRAM
 * ring at 0xC00000+D1. */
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

/* ROM 0x002F3A: queue sound id (the word argument at 4(SP)) into the 1 KiB
 * DPRAM ring at 0xC00000. The record table at A5-0x7EB4 gives the sound
 * record; its first byte selects one of five handlers at 0x2F84 (+0x0A,
 * +0xA0, +0xF6, +0x19A, +0x1B0), which push command blocks through 0x2E8C
 * and write the per-voice shadow bytes at A5-0x7EAC/A5-0x6152. The ring index
 * at 0xC00480 becomes the new index doubled. Returns -1 for a handler this
 * file does not have. */
static int snd_2F3A(const f3mem_t *m, f3regs_t *r)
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
                snd_vol(m, r);               /* 0x002FB8 bsr $3706 */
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
                snd_vol(m, r);               /* 0x002FFA */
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
            snd_vol(m, r);                   /* 0x003050 */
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
            snd_blk(m, r, 0x00130374u, 6u, b);   /* 0x0030B8 */
            wr16(m, a5 - 0x7E1Cu, 0xFFFFu);        /* 0x0030D2 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x0030D8 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x0030DC */
            snd_vol(m, r);                   /* 0x0030E2 */
            b[0] = 0x8Eu; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 5u);
            b[4] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x001303A6u, 6u, b);   /* 0x0030E6 */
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

/* 0x15039A: is the map cell at A5+0x4A68 indexed by (D0.w - A5+0x1BC6)
 * one of the two special tiles 0xBBBB / 0x0B0B? Returns D0 = 0 (and Z) when it
 * is, D0 = -1 otherwise. Pops its own return address. */
static int sub_15039a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    int z;

    if (rd16(m, a5 + 0x3790u) == 0u) {                 /* 0x15039A bne 0x1503BE */
        uint32_t a0 = a5 + 0x4A68u;                    /* 0x1503A2 lea */
        uint16_t v;

        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC6u)));
        v = rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x1503AA */
        if (v == 0xBBBBu || v == 0x0B0Bu) {            /* 0x1503B0 / 0x1503BA */
            r->d[0] = 0u;                              /* 0x1503C2 moveq #0,d0 */
            z = 1;
            goto out;
        }
    }
    r->d[0] = 0xFFFFFFFFu;                             /* 0x1503BE moveq #$ff (=-1) */
    z = 0;
out:
    r->a[7] += 4u;                                     /* 0x1503C0/0x1503C4 rts */
    return z;
}

int Ea_0BF87A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    int z;

    r->a[7] -= 8u;                                     /* 0x0BF87A movem.l d1-d2 */
    wr32(m, r->a[7] + 0u, d1);
    wr32(m, r->a[7] + 4u, d2);

    /* 0x0BF87E subq.w #4,d0 ; 0x0BF880 move.l (0xBF866,PC,D0.w*4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 4u));
    d0 = rd32(m, 0x0BF866u + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0);

    /* 0x0BF884..0x0BF894: the target speed */
    d1 = set_word(d1, rd16(m, a0 + 0x004Eu));
    d2 = 0x000BEB5Cu;                                  /* 0x0BF888 */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;      /* 0x0BF88E ext.l d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 2));   /* 0x0BF890 lsl.w #2 */
    d1 += d2;                                          /* 0x0BF892 add.l d2,d1 */
    d2 = rd32(m, d1);                                  /* 0x0BF894 move.l (d1.l),d2 */

    if ((int32_t)d2 > (int32_t)rd32(m, a0 + 0x0052u)) { /* 0x0BF898 ble 0x0BF8D8 */
        d1 = rd32(m, a0 + 0x0052u);                    /* 0x0BF89E */
        wr32(m, a0 + 0x0052u, rd32(m, a0 + 0x0052u) + d0);  /* 0x0BF8A2 */
        d0 = rd32(m, a0 + 0x0052u);                    /* 0x0BF8A6 */
        if (d0 > d2) {                                 /* 0x0BF8AA bls 0x0BF8BC */
            d0 = d2;                                   /* 0x0BF8AE */
            d1 = d1 & 1u;                              /* 0x0BF8B0 andi.l #1 */
            d0 = d0 | d1;                              /* 0x0BF8B6 or.l d1,d0 */
            wr32(m, a0 + 0x0052u, d0);                 /* 0x0BF8B8 */
        }
        wr32(m, a0 + 0x0056u, rd32(m, a0 + 0x0052u));  /* 0x0BF8BC */
    } else {
        /* 0x0BF8D8..0x0BF8F8: the "hold" ramp */
        d0 = 0x000003E8u;                              /* 0x0BF8D8 move.l #$3e8,d0 */
        r->a[7] -= 8u;                                 /* 0x0BF8DE movem.l d0/a0 */
        wr32(m, r->a[7] + 0u, a0);
        wr32(m, r->a[7] + 4u, d0);
        d0 = set_word(d0, rd16(m, a0 + 0x00BEu));      /* 0x0BF8E2 move.w $be(a0),d0 */
        r->d[0] = d0;                                  /* the callee reads the register */
        push_long(m, r, 0x000BF8ECu);                  /* 0x0BF8E6 jsr 0x15039A */
        z = sub_15039a(m, r);
        d0 = rd32(m, r->a[7] + 4u);                    /* 0x0BF8EC movem.l (a7)+ */
        a0 = rd32(m, r->a[7] + 0u);
        r->a[7] += 8u;
        if (!z)                                        /* 0x0BF8F0 beq 0x0BF8F4 */
            d0 = d0 + d0;                              /* 0x0BF8F2 add.l d0,d0 */
        wr32(m, a0 + 0x0062u, rd32(m, a0 + 0x0062u) + d0); /* 0x0BF8F4 */
    }

    /* 0x0BF8C2..0x0BF8D6: play the queued sound and return */
    a0 = rd32(m, 0x000C4E6Au);                         /* 0x0BF8C2 movea.l */
    push_word(m, r, rd16(m, a0));                      /* 0x0BF8C8 move.w (a0),-(a7) */
    push_long(m, r, 0x000BF8D0u);                      /* 0x0BF8CA jsr 0x002F3A */
    (void)snd_2F3A(m, r);
    r->a[7] += 2u;                                     /* 0x0BF8D0 addq.l #$2,a7 */

    d1 = rd32(m, r->a[7] + 0u);                        /* 0x0BF8D2 movem.l (a7)+ */
    d2 = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                 /* 0x0BF8D6 rts */
    return 0;
}
