/* ROM 0x0C24D4: detect floor contact and play the corresponding tile sound. */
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

    push_movem(m, r, 0x0707u);                     /* 0x002F3A d0-d2/a0-a2 */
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
            tbl1 = a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)d0;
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
/* 0x0BDE8C (not translated yet): sample the 4-bit tile attribute of the cell at
 * (D0.w, D1.w) in the 8-pixel grid based at A5+0x9A0. D0 = the nibble, 0 when
 * the point is out of the grid. */
static void Sub_BDE8C(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                      uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, a0 = *pa0;

    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x09A6u)));
    d1 = set_word(d1, (uint16_t)((int16_t)(uint16_t)d1 >> 3));  /* asr.w #3 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x09AAu))       /* 0x0BDE92 bcc */
        goto zero;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x09A4u)));
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 3));
    if ((uint16_t)d0 >= rd16(m, a5 + 0x09A8u))       /* 0x0BDE9E bcc */
        goto zero;
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;   /* 0x0BDEA4 ext.l */
    d0 <<= 2;                                        /* 0x0BDEA6 lsl.l #2 */
    /* 0x0BDEA8 movea.l ([$9a0,a5],d1.w*4),a0: the row table is indirect */
    a0 = rd32(m, rd32(m, a5 + 0x09A0u) +
              4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d1);
    d0 = (uint32_t)((rd8(m, a0 + (d0 >> 3)) >> (4u - (d0 & 7u))) & 0x0Fu);      /* 0x0BDEAE bfextu {0:4} */
    *pd0 = d0;
    *pd1 = d1;
    *pa0 = a0;
    r->a[7] += 4u;                                   /* 0x0BDEB2 rts */
    return;
zero:                                                /* 0x0BDEB4 */
    *pd0 = 0u;
    *pd1 = d1;
    *pa0 = a0;
    r->a[7] += 4u;
}

/* 0x0034A0 (not translated yet): play sound `id` (the word argument at 4(SP))
 * with the pitch byte in the argument's second word at 6(SP), keyed by the
 * sound record's second/third bytes and the note table at A5-0x6171. The
 * command block is built at A5-0x7E2C and sent through 0x002E8C. D0, D1, A0,
 * A1 and A2 are saved and restored. */
static void Sub_34A0(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    const uint16_t id = rd16(m, r->a[7] + 4u);       /* 0x0034A4 move.w $18(a7),d0 */
    const uint8_t pitch = rd8(m, r->a[7] + 7u);      /* 0x0034EC move.b $1b(a7) */
    uint32_t d0s = r->d[0], d1s = r->d[1];
    uint32_t a0s = r->a[0], a1s = r->a[1], a2s = r->a[2];
    push_movem(m, r, 0x0703u);                     /* 0x0034A0 */
    uint32_t a0 = rd32(m, a5 - 0x7EB4u);             /* 0x0034A8 */
    uint32_t a1 = 0x00C00000u;                       /* 0x0034D0 lea.l $c00000 */
    uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0034D6/0x0034DA */
    uint16_t d0;

    a0 = rd32(m, a0 +
              4u * (uint32_t)(int32_t)(int16_t)id);  /* 0x0034AC (a0,d0.w*4) */
    a0 += 1u;                                        /* 0x0034B0 adda.w #$1 */
    d0 = (uint16_t)((uint16_t)rd8(m, a0) - 1u);      /* 0x0034B4/0x0034B8 */
    d0 = (uint16_t)(d0 << 3);                        /* 0x0034BC asl.w #3 */
    d0 = (uint16_t)((d0 & 0xFF00u) |
                    (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u))); /* add.b $2(a0) */
    d0 = (uint16_t)rd8(m, a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)d0); /* 0x0034C2 $9e8f(a5) */
    if (d0 == 0u)                                    /* 0x0034C8 beq 0x0034F8 */
        goto restore;
    if ((uint8_t)d0 != rd8(m, a0 + 5u))              /* 0x0034CA cmp.b $5(a0) */
        goto restore;
    wr16(m, a5 - 0x7E2Cu, 0x058Bu);                  /* 0x0034E0 move.w #$58b,(a2)+ */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));                /* 0x0034E4 */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));           /* 0x0034E6 */
    wr8(m, a5 - 0x7E28u, pitch);                     /* 0x0034EA */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, 0x0034F2u);                      /* 0x0034EE bsr.w $2e8c */
    Ea_002E8C(m, r);
    d1 = (uint16_t)(r->d[1] + r->d[1]);                        /* 0x0034F2 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1);                        /* 0x0034F4 */

restore:                                             /* 0x0034F8 movem.l (a7)+ */
    r->d[0] = d0s;
    r->d[1] = d1s;
    r->a[0] = a0s;
    r->a[1] = a1s;
    r->a[2] = a2s;
    r->a[7] += 24u;                                  /* 0x0034FC rts */
}

/* cmp2.w (ea),Dn: 1 when the word is outside the signed {lo, hi} pair. */
static int OutsideBounds(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

static int Sub_BD516(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                     uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1;
    uint16_t x = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
    int z;

    x = (uint16_t)((int16_t)x >> 2);                 /* 0x0BD51A asr.w #2 */
    d0 = set_word(d0, x);
    if (x >= rd16(m, a5 + 0x099Cu)) {                /* 0x0BD51C bcc 0x0BD542 */
        d0 = 0u;                                     /* 0x0BD542 moveq #0,d0 */
        z = 1;
    } else {
        uint16_t y = (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au));

        y = (uint16_t)((int16_t)y >> 1);             /* 0x0BD526 asr.w #1 */
        d1 = set_word(d1, y);
        if (y >= rd16(m, a5 + 0x099Eu)) {            /* 0x0BD52C bcc 0x0BD542 */
            d0 = 0u;
            z = 1;
        } else {
            uint32_t a0 = rd32(m, a5 + 0x0994u);     /* 0x0BD530 */
            int32_t off = (int32_t)(int16_t)x;
            uint32_t bits;

            /* 0x0BD534 adda.w (a0, d1.w * 2), a0 */
            a0 += (uint32_t)(int32_t)(int16_t)
                  rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)y);
            /* 0x0BD538 bftst (a0){D0:1}: the extension word 0x0801 has DOFF
             * set (bit 11) with D0 as the offset and 1 as the width, so the
             * row's column is the bit offset. 0x0BD53C sne.b ; 0x0BD53E ext.w. */
            bits = (rd8(m, a0 + (uint32_t)(off >> 3)) >>
                    (7u - ((uint32_t)off & 7u))) & 1u;
            d0 = set_word((uint32_t)off, bits ? 0xFFFFu : 0u);
            *pa0 = a0;
            z = bits == 0u;
        }
    }
    *pd0 = d0;
    *pd1 = d1;
    r->a[7] += 4u;                                   /* 0x0BD540 rts */
    return z;
}

/* 0x0BD546: region lookup over the count at 0x41B818 and the record pointers
 * at 0x41B81C (each record: box 1 = +0x34..+0x3E, optional box 2 =
 * +0x24..+0x2E). D0 = 1 first box, 2 second box, 0 no hit; A0 = the record
 * (or the row pointer when 0x0BD516 short-circuits).
 * Returns the flags it leaves for the caller's bgt/bne:
 *   0 = no record (moveq #0,d0: Z set),
 *   1 = record found (moveq #1/#2,d0: Z clear, N clear),
 *   2 = grid bit set (0x0BD516's ext.w left 0xFFFF: Z clear, N set). */
static int Sub_BD546(const f3mem_t *m, f3regs_t *r, uint32_t a5,
                     uint32_t *pd0, uint32_t *pd1, uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1, d2 = r->d[2];
    uint32_t a0 = *pa0, a1 = r->a[1];
    uint16_t d2w;
    int z, res = 0;

    r->a[7] -= 4u;                                   /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 0u, (uint16_t)d0);
    wr16(m, r->a[7] + 2u, (uint16_t)d1);
    push_long(m, r, 0x0BD54Cu);                      /* 0x0BD54A bsr 0x0BD516 */
    z = Sub_BD516(m, r, a5, &d0, &d1, &a0);
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7]);        /* 0x0BD54C movem.w (a7)+ */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    *pd0 = d0;
    *pd1 = d1;
    if (!z) {                                        /* 0x0BD550 bne 0x0BD59C */
        *pa0 = a0;
        r->a[7] += 4u;                               /* rts */
        return 2;
    }
    *pa0 = a0;
    if ((int16_t)rd16(m, 0x41B818u) < 0) {           /* 0x0BD552 bmi 0x0BD59A */
        *pd0 = 0u;                                   /* moveq #0,d0 */
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, a1);                             /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, d2);
    d2 = set_word(d2, rd16(m, 0x41B818u));           /* 0x0BD55E */
    a1 = 0x41B81Cu;                                  /* 0x0BD564 lea */
    d2w = (uint16_t)d2;
    for (;;) {
        a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!OutsideBounds(m, a0 + 0x0034u, (uint16_t)d0) &&
            !OutsideBounds(m, a0 + 0x003Cu, (uint16_t)d1)) {
            res = 1;                                 /* 0x0BD574 bcc 0x0BD5A6 */
            break;
        }
        /* 0x0BD57C: the optional second box */
        if (rd32(m, a0 + 0x0024u) != 0u &&
            !OutsideBounds(m, a0 + 0x0024u, (uint16_t)d0) &&
            !OutsideBounds(m, a0 + 0x002Cu, (uint16_t)d1)) {
            res = 2;                                 /* 0x0BD58A bcc 0x0BD59E */
            break;
        }
        d2w = (uint16_t)(d2w - 1u);                  /* 0x0BD592 dbra d2 */
        if (d2w == 0xFFFFu)
            break;                                   /* 0x0BD596 */
    }
    a1 = rd32(m, r->a[7] + 4u);                      /* movem.l (a7)+,d2/a1 */
    d2 = rd32(m, r->a[7] + 0u);
    r->a[7] += 8u;
    r->d[2] = d2;
    r->a[1] = a1;
    *pa0 = a0;                                       /* the last record scanned */
    if (res == 0) {
        *pd0 = 0u;                                   /* 0x0BD59A moveq #0,d0 */
        r->a[7] += 4u;
        return 0;
    }
    *pd0 = (uint32_t)res;                            /* 0x0BD5A2/0x0BD5AA moveq */
    r->a[7] += 4u;
    return 1;
}
/* 0x0BFA46: write the selected frame's X and Y into the caller's argument. */
static void frame_offset(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x0107u);
    uint32_t sp = r->a[7];
    uint32_t frame = rd32(m, sp + 0x14u);
    int16_t side = (int16_t)rd16(m, sp + 0x18u);
    uint16_t flip = rd16(m, sp + 0x1Au);
    int x = 0, y = 0;

    if (side >= 0) {
        if (side <= 3 && flip)
            side ^= 1;
        uint16_t pair = rd16(m, frame + 0xAu + (uint32_t)side * 2u);
        x = (int8_t)(pair >> 8);
        y = (int8_t)pair;
    }
    if (flip)
        x = (rd16(m, rd32(m, frame) + 2u) + 1) * 16 - 1 - x;
    wr16(m, sp + 0x14u, (uint16_t)x);
    wr16(m, sp + 0x16u, (uint16_t)y);
    r->a[7] += 20u;
}

static void call_frame_offset(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                              uint32_t frame, uint16_t side, uint16_t flip)
{
    push_word(m, r, flip);
    push_word(m, r, side);
    push_long(m, r, frame);
    push_long(m, r, ret);
    frame_offset(m, r);
}

/* 0x0C24D4: detect new floor contact and dispatch its sound. */
int Ea_0C24D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int airborne = (int16_t)rd16(m, a4 + 0x86u) < 0;

    if (rd8(m, a4 + 0x832u)) {                      /* 0x0C2598 */
        if (airborne)
            wr8(m, a4 + 0x832u, 0);
        goto done;
    }
    if (airborne)
        goto done;

    /* 0x0C24E4, 0x0C2512: try the two bottom corners. */
    int hit = 0;
    for (unsigned side = 2; side <= 3 && !hit; ++side) {
        uint32_t ret = 0x0C24F6u + 0x2Eu * (side - 2u);
        call_frame_offset(m, r, ret, rd32(m, a4 + 0x9Cu), side,
                          rd16(m, a4 + 0x6Au));
        r->d[2] = set_word(r->d[2], rd16(m, r->a[7]) + rd16(m, a4 + 0xA0u));
        r->d[3] = set_word(r->d[3], rd16(m, r->a[7] + 2u) + rd16(m, a4 + 0xA4u));
        r->a[7] += 8u;
        r->d[0] = set_word(r->d[0], r->d[2]);
        r->d[1] = set_word(r->d[1], r->d[3] - 1u);
        push_long(m, r, ret + 0x1Au);
        hit = Sub_BD546(m, r, a5, &r->d[0], &r->d[1], &r->a[0]) != 0;
    }
    if (!hit)
        goto done;

    /* 0x0C2542: latch contact, alternate the sound table, and sample the tile. */
    wr8(m, a4 + 0x832u, 0xFF);
    uint8_t phase = (uint8_t)~rd8(m, a4 + 0x833u);
    wr8(m, a4 + 0x833u, phase);
    uint32_t table = phase ? 0x0C4E9Eu : 0x0C4EDEu;
    int16_t index = (int16_t)(2u * rd16(m, a4 + 0x4Eu) + rd16(m, a4 + 4u));
    r->a[1] = rd32(m, table + (uint32_t)(4 * index));
    r->d[1] = set_word(r->d[1], r->d[3] - 4u);
    r->d[0] = set_word(r->d[0], r->d[2]);
    push_long(m, r, 0x0C2572u);
    Sub_BDE8C(m, r, a5, &r->d[0], &r->d[1], &r->a[0]);

    /* 0x0C2572: play the selected sound and its spatial adjustment. */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + 2u * (uint16_t)r->d[0]));
    int16_t pan = (int16_t)(r->d[2] - rd16(m, a5 + 0x1BC8u) - 0xA0u);
    r->d[2] = set_word(r->d[2], pan >> 1);
    push_word(m, r, r->d[3]);
    push_long(m, r, 0x0C2588u);
    if (snd_2F3A(m, r) < 0)
        return -1;
    r->a[7] += 2u;
    push_word(m, r, r->d[2]);
    push_word(m, r, r->d[3]);
    push_long(m, r, 0x0C2594u);
    Sub_34A0(m, r, a5);
    r->a[7] += 4u;

done:                                              /* 0x0C25A2 */
    r->a[7] += 4u;
    return 0;
}
