/* ROM 0x0C371C: update the player animation, transition score, HUD, and floor contact. */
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
static int floor_contact(const f3mem_t *m, f3regs_t *r)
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
/* bftst (addr){off:1}: bit off counted from the MSB of the byte at addr. */
static uint32_t BitTest(const f3mem_t *m, uint32_t addr, unsigned off)
{
    return (uint32_t)((rd8(m, addr + (off >> 3)) >> (7u - (off & 7u))) & 1u);
}

static uint32_t Sub_C2A0C(const f3mem_t *m, uint32_t a4);
static uint32_t Sub_C2A16(const f3mem_t *m, uint32_t a4);
static uint32_t Sub_C2A68(const f3mem_t *m, uint32_t a4);

/* 0x0C0068: the "on a lift" hook -- 0x0C2A68 when A4+0x106 is positive. */
static uint32_t Sub_C0068(const f3mem_t *m, uint32_t a4)
{
    return (int16_t)rd16(m, a4 + 0x0106u) > 0 ? Sub_C2A68(m, a4) : 0u;
}

/* 0x0C0074: the same 0x0C2A68 body behind two extra bit tests at A4+0x9C+0x20. */
static uint32_t Sub_C0074(const f3mem_t *m, uint32_t a4)
{
    if ((int16_t)rd16(m, a4 + 0x0106u) <= 0)         /* 0x0C0074 bgt 0x0C2A48 */
        return 0u;                                   /* 0x0C007C moveq #0,d0 */
    if (rd16(m, a4 + 0x0080u) != 0u &&               /* 0x0C2A48 beq 0x0C2A68 */
        BitTest(m, rd32(m, a4 + 0x009Cu) + 0x20u, 9u) != 0u) { /* 0x0C2A4E */
        if (BitTest(m, rd32(m, a4 + 0x009Cu) + 0x20u, 12u) != 0u) /* 0x0C2A5A */
            return 0u;                               /* 0x0C2A64 bne 0x0C28E4 */
    }
    return Sub_C2A68(m, a4);                         /* 0x0C2A68 */
}

/* 0x0BFED0: A4+0x846 armed -> "A4+0x38 is zero", else 0. */
static uint32_t Sub_BFED0(const f3mem_t *m, uint32_t a4)
{
    return rd16(m, a4 + 0x0846u) != 0u ? Sub_C2A0C(m, a4) : 0u; /* 0x0BFED4 beq */
}

/* 0x0C0080: 0xFF when the A4+0x3A word is zero. */
static uint32_t Sub_C0080(const f3mem_t *m, uint32_t a4)
{
    return rd16(m, a4 + 0x003Au) == 0u ? 0xFFu : 0u; /* seq.b ; ext.w */
}

/* 0x0C76EA: take a slot in the A5+0x1B1C ring (index at A5+0x1CAC) and store
 * the pointer in the A5+0x1ADC list. D0 = the new count, 0 when full. */
static uint32_t Sub_C76EA(const f3mem_t *m, uint32_t a5)
{
    const uint32_t base = a5 + 0x1B1Cu;              /* 0x0C76F0 */
    uint16_t d0 = 0x0Fu;
    uint16_t d1;

    for (;;) {
        d1 = (uint16_t)((uint16_t)(rd16(m, a5 + 0x1CACu) + 4u) & 0x003Cu); /* 0x0C76F4 */
        if (rd16(m, base + (uint32_t)d1) == 0u)      /* 0x0C76FE beq 0x0C7710 */
            break;
        d0 = (uint16_t)(d0 - 1u);                    /* 0x0C7704 dbra d0 */
        if (d0 == 0xFFFFu)
            return 0u;                               /* 0x0C770C moveq #0,d0 */
    }
    wr16(m, a5 + 0x1CACu, d1);                       /* 0x0C7710 */
    wr16(m, a5 + 0x1CAEu,                            /* 0x0C7718 */
         (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u));
    d0 = rd16(m, a5 + 0x1CAEu);                      /* 0x0C771C */
    wr32(m, a5 + 0x1ADCu + 4u * (uint32_t)d0,        /* 0x0C7724 */
         base + (uint32_t)d1);                       /* 0x0C7714 lea (a0,d1.w) */
    return d0;
}

/* 0x0C2904: 0xFFFF when the A4+0x30 word is positive, 0 otherwise. */
static uint32_t Sub_C2904(const f3mem_t *m, uint32_t a4)
{
    return (int16_t)rd16(m, a4 + 0x0030u) >= 0 ? 0xFFFFu : 0u; /* spl.b ; ext.w */
}

/* 0x0C1D48: publish the hit offset (D0) into the A5 scroll shadow words. */
static void Sub_C1D48(const f3mem_t *m, uint32_t a5, uint32_t *pd0)
{
    uint32_t d0 = *pd0, d1;

    d0 -= rd32(m, a5 + 0x1BACu);                     /* 0x0C1D48 sub.l */
    d1 = d0 & 0x0001FFFFu;                           /* 0x0C1D4E */
    wr32(m, a5 + 0x1BB0u, d1);                       /* 0x0C1D54 */
    d0 &= 0xFFFE0000u;                               /* 0x0C1D58 */
    wr32(m, a5 + 0x1BDCu, d0);                       /* 0x0C1D5E */
    wr32(m, a5 + 0x1BE0u, 0x00020000u);              /* 0x0C1D62 */
    *pd0 = d0;
}

/* 0x0C2A68: the shared "on a lift" body -- scan the A4+0xE tile flags around
 * the player cell. D0 = 0xFF when the cell is a lift tile, 0 otherwise. */
static uint32_t Sub_C2A68(const f3mem_t *m, uint32_t a4)
{
    uint32_t d0, d1;

    d0 = rd32(m, a4 + 0x0038u);                      /* 0x0C2A68 */
    if (d0 == 0u)                                    /* 0x0C2A6C beq 0x0C28E8 */
        return 0xFFu;                                /* 0x0C28E8 moveq #$ff,d0 */
    if ((uint16_t)d0 == 0u) {                        /* 0x0C2A70 beq 0x0C2A9E */
        d1 = 0xFFFCu;                                /* 0x0C2A9E moveq #$fc,d1 */
        for (;;) {
            uint16_t x = rd16(m, a4 + 0x000Cu);      /* 0x0C2AA0 */

            x = (uint16_t)(x + (uint16_t)d1);        /* 0x0C2AA4 */
            x = (uint16_t)(x & 0x001Eu);             /* 0x0C2AA6 */
            if ((rd8(m, a4 + 0x000Eu + x) & 0x10u) != 0u) /* 0x0C2AAA btst #4 */
                return 0xFFu;                        /* 0x0C2AAE bne 0x0C28E8 */
            d1 = (uint16_t)(d1 + 2u);                /* 0x0C2AB4 */
            if ((int16_t)d1 > 0)                     /* 0x0C2AB8 ble 0x0C2AA6 */
                return 0u;                           /* 0x0C2ABA moveq #0,d0 */
        }
    }
    d0 = (d0 << 16) | (d0 >> 16);                    /* 0x0C2A76 swap d0 */
    if ((uint16_t)d0 != 0u)                          /* 0x0C2A7A bne 0x0C28E4 */
        return 0u;                                   /* 0x0C28E4 moveq #0,d0 */
    d1 = 0xFFFCu;                                    /* 0x0C2A7E moveq #$fc,d1 */
    for (;;) {
        uint16_t x = rd16(m, a4 + 0x000Cu);          /* 0x0C2A80 */

        x = (uint16_t)(x + (uint16_t)d1);            /* 0x0C2A84 */
        x = (uint16_t)(x & 0x001Eu);                 /* 0x0C2A86 */
        if ((rd8(m, a4 + 0x000Eu + x) & 0x20u) != 0u) /* 0x0C2A8A btst #5 */
            return 0xFFu;                            /* 0x0C2A90 bne 0x0C28E8 */
        d1 = (uint16_t)(d1 + 2u);                    /* 0x0C2A94 */
        if ((int16_t)d1 > 0)                         /* 0x0C2A98 ble 0x0C2A86 */
            return 0u;                               /* 0x0C2A9A moveq #0,d0 */
    }
}

/* 0x0C2904..0x0C292C: the small A4 state predicates the frame hooks test. */
static uint32_t Sub_C29xx(const f3mem_t *m, uint32_t a4, uint32_t tgt)
{
    uint16_t w = rd16(m, a4 + (tgt >= 0x0C2918u ? 0x0032u : 0x0030u));

    switch (tgt) {
    case 0x0C2904u: return (int16_t)w >= 0 ? 0xFFFFu : 0u;       /* spl.b */
    case 0x0C2912u: return (int16_t)w < 0 ? 0xFFFFu : 0u;        /* smi.b */
    case 0x0C2918u: return w == 0u ? 0xFFFFu : 0u;               /* seq.b */
    case 0x0C2922u: return (int16_t)w >= 0 ? 0xFFFFu : 0u;       /* spl.b */
    case 0x0C292Cu: return (int16_t)w < 0 ? 0xFFFFu : 0u;        /* smi.b */
    default: return 0xFFFFFFFFu;
    }
}

/* 0x0C29D8: scan the A4+0xE tile flags around the player cell. D0 = 0xFF when
 * one of the tested bits is set, else the last cell index it computed. */
static uint32_t Sub_C29D8(const f3mem_t *m, uint32_t a4)
{
    uint32_t d0, d1 = 0xFFFFFFE8u, d2;

    d0 = rd16(m, a4 + 0x006Au) != 0u ? 0x00FFu : 0u; /* 0x0C29D8 sne.b ; ext.w */
    if (rd16(m, a4 + 0x0036u + 2u * d0) != 0u)      /* 0x0C29E0 bne 0x0C28E4 */
        return 0u;                                   /* 0x0C28E4 moveq #0,d0 */
    d2 = 3u + d0;                                    /* 0x0C29E8/0x0C29EA */
    for (;;) {
        uint32_t cell = ((uint32_t)(uint16_t)rd16(m, a4 + 0x000Cu) +
                         (uint32_t)(uint16_t)d1) & 0x001Eu; /* 0x0C29F2/0x0C29F4 */

        if (((rd8(m, a4 + 0x000Eu + cell) >> (d2 & 7u)) & 1u) != 0u) /* 0x0C29F8 */
            return 0xFFu;                            /* 0x0C29FC bne 0x0C28E8 */
        cell = (uint16_t)(cell + 2u);                /* 0x0C2A00 addq.w #2,d0 */
        d0 = set_word(0u, (uint16_t)cell);
        d1 = (uint32_t)((uint16_t)d1 + 2u);          /* 0x0C2A02 */
        if ((int16_t)(uint16_t)d1 >= 0)              /* 0x0C2A04 bmi 0x0C29F4 */
            return d0;                               /* 0x0C2A06 rts */
    }
}

/* 0x0C1BDC: the "step onto the lift" hook -- locate the lift cell under the
 * player, then publish the ride state into A4 and the A5 object lists. D0 =
 * 0xFF when it engages. Runs on the register file directly, as the ROM does. */
static uint32_t Sub_C1BDC(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)          /* 0x0C1BDC bmi 0x0C1C4C */
        return 0u;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x00F4u)); /* 0x0C1BE2 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] +
                                           rd16(m, a4 + 0x00A4u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* 0x0C1BEA */
    if ((uint16_t)r->d[0] != rd16(m, a4 + 0x0066u))  /* 0x0C1BEC bne 0x0C1C4C */
        return 0u;
    r->d[0] = Sub_C2904(m, a4);                      /* 0x0C1BF4 jsr 0x0C2904 */
    if (r->d[0] == 0u)                               /* 0x0C1BFA beq 0x0C1C4C */
        return 0u;
    if ((int16_t)rd16(m, 0x41D920u) < 0)             /* 0x0C1BFC bmi 0x0C1C4C */
        return 0u;
    r->a[1] = 0x41D924u;                             /* 0x0C1C04 lea */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x00A4u)); /* 0x0C1C0A */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] +
                                           rd16(m, a4 + 0x00DCu)));
    r->d[0] = set_word(r->d[0], rd16(m, 0x41D920u)); /* the record count */
    for (;;) {
        r->a[0] = rd32(m, r->a[1]);                  /* 0x0C1C12 movea.l (a1)+,a0 */
        r->a[1] += 4u;
        if ((int8_t)rd8(m, r->a[0]) < 0) {           /* 0x0C1C14 bpl 0x0C1C48 */
            r->d[1] = set_word(r->d[1],             /* 0x0C1C18 */
                               rd16(m, rd32(m, r->a[0] + 0x0012u) - 6u));
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] +
                                                   rd16(m, r->a[0] + 0x000Cu)));
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] -
                                                   (uint16_t)r->d[2]));
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 2u));
            if ((uint16_t)r->d[1] == 0u) {           /* 0x0C1C28 bne 0x0C1C48 */
                r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x00A0u)); /* 0x0C1C2C */
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] +
                                                       rd16(m, a4 + 0x00E2u)));
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] -
                                    rd16(m, rd32(m, r->a[0] + 0x0012u) - 0x0Cu)));
                r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] -
                                                       rd16(m, r->a[0] + 0x000Au)));
                if (!OutsideBounds(m, 0x0C1BD6u, (uint16_t)r->d[1])) /* 0x0C1C40 */
                    break;                           /* 0x0C1C50: lift found */
            }
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* dbra */
        if ((uint16_t)r->d[0] == 0xFFFFu)
            return 0u;                               /* 0x0C1C4C moveq #0,d0 */
    }
    /* 0x0C1C50 */
    wr8(m, r->a[0], (uint8_t)(rd8(m, r->a[0]) & 0x03u)); /* 0x0C1C50 andi.b #3 */
    if ((int16_t)rd16(m, r->a[0] + 0x0008u) < 2)     /* 0x0C1C54 blt 0x0C1C9C */
        goto engage;
    wr16(m, a5 + 0x1C22u, 0u);                       /* 0x0C1C5C */
    wr16(m, a5 + 0x1C14u, 0u);                       /* 0x0C1C60 */
    if (rd16(m, r->a[0] + 0x0008u) == 3u)            /* 0x0C1C64 bne 0x0C1C70 */
        wr8(m, a5 + 0x1BC2u, 0xFFu);                 /* 0x0C1C6C st.b */
    {
        uint16_t idx = rd16(m, a5 - 0x6104u);        /* 0x0C1C70 move.w -$6104(a5) */
        uint32_t p = rd32(m, 0x0C1CF0u + 4u * (uint32_t)idx); /* 0x0C1C78 */

        if (p == 0u)                                 /* 0x0C1C7C beq 0x0C1C9C */
            goto engage;
        r->a[1] = p;                                 /* 0x0C1C7E */
        for (;;) {
            r->d[0] = rd32(m, r->a[1]);              /* 0x0C1C98 move.l (a1)+,d0 */
            r->a[1] += 4u;
            if ((int32_t)r->d[0] < 0)                /* 0x0C1C9A bge 0x0C1C84 */
                break;
            if ((uint16_t)r->d[0] != rd16(m, a5 + 0x1C02u)) /* 0x0C1C84 bne */
                continue;
            r->d[0] = set_word(r->d[0], 0u);         /* 0x0C1C8A clr.w d0 */
            if ((int32_t)r->d[0] < (int32_t)rd32(m, a5 + 0x1BACu)) /* 0x0C1C8C */
                continue;
            Sub_C1D48(m, a5, &r->d[0]);              /* 0x0C1C92 bsr 0x0C1D48 */
            break;
        }
    }
engage:                                              /* 0x0C1C9C */
    if (rd16(m, r->a[0] + 0x0008u) == 3u)            /* 0x0C1CA2 beq 0x0C1C4C */
        return 0u;
    wr32(m, a4 + 0x003Eu, r->a[0]);                  /* 0x0C1CA4 */
    wr32(m, a4 + 0x0042u, 0u);                       /* 0x0C1CA8 */
    wr16(m, a4 + 0x0046u, 0u);                       /* 0x0C1CAC */
    wr16(m, a4 + 0x0048u, 0u);                       /* 0x0C1CB0 */
    wr16(m, a4 + 0x004Au, 0u);                       /* 0x0C1CB4 */
    wr32(m, a4 + 0x00C2u, 0u);                       /* 0x0C1CB8 */
    wr32(m, a4 + 0x00C6u, 0u);                       /* 0x0C1CBC */
    if (rd16(m, a4 + 0x0004u) != 0u) {               /* 0x0C1CC0 bne 0x0C1CDA */
        if (Sub_C76EA(m, a5) != 0u) {                /* 0x0C1CDA beq 0x0C1CEC */
            wr16(m, r->a[0] + 0x0002u, 0x00C8u);     /* 0x0C1CE2 */
            wr16(m, r->a[0], 0x0001u);               /* 0x0C1CE8 */
        }
    } else if (Sub_C76EA(m, a5) != 0u) {             /* 0x0C1CC6 beq 0x0C1CD8 */
        wr16(m, r->a[0] + 0x0002u, 0x0072u);         /* 0x0C1CCE */
        wr16(m, r->a[0], 0x0001u);                   /* 0x0C1CD4 */
    }
    return 0xFFu;                                    /* 0x0C1CEC moveq #$ff,d0 */
}

/* 0x0C2A0C / 0x0C2A16: "A4+0x38 is zero" / "A4+0x38 is positive" probes. */
static uint32_t Sub_C2A0C(const f3mem_t *m, uint32_t a4)
{
    return rd16(m, a4 + 0x0038u) == 0u ? 0xFFu : 0u;  /* seq.b ; ext.w */
}
static uint32_t Sub_C2A16(const f3mem_t *m, uint32_t a4)
{
    return (int16_t)rd16(m, a4 + 0x0038u) >= 0 ? 0xFFu : 0u; /* spl.b ; ext.w */
}

/* 0x0C2936 / 0x0C2948 / 0x0C295A / 0x0C29AE: test the A4+0x36/+0x38 word
 * the A4+0x6A flag selects (equal 0 / positive / negative) and return 0xFFFF
 * when it holds. */
static uint32_t Sub_C29xA(const f3mem_t *m, uint32_t a4, uint32_t tgt)
{
    uint32_t d0 = rd16(m, a4 + 0x006Au) != 0u ? 0x00FFu : 0u; /* sne.b ; ext.w */
    uint16_t w = rd16(m, a4 + 0x0036u + 2u * d0);
    int test;

    if (tgt == 0x0C2936u)
        test = w == 0u;                              /* seq.b */
    else if (tgt == 0x0C2948u || tgt == 0x0C29AEu)
        test = (int16_t)w >= 0;                      /* spl.b */
    else
        test = (int16_t)w < 0;                       /* smi.b */
    return test ? 0xFFFFu : 0u;
}

/* 0x0C29AE: 0xFF when the selected A4+0x36/+0x38 word is positive. */
static uint32_t Sub_C29AE(const f3mem_t *m, uint32_t a4)
{
    return Sub_C29xA(m, a4, 0x0C29AEu);
}

/* 0x0BD516: probe the floor grid at D0.w/D1.w. Both coordinates are biased
 * and shifted, range checked against the A5 grid limits, then used to walk the
 * per-row offset table at A5+0x994; the row is a bit map whose column is the
 * bit offset (0x0BD538 bftst (a0){D0:2}). Returns 1 when the Z flag it leaves
 * makes the caller's 0x0BD550 bne fall through (grid cell free). */
/* 0x0C2776: three region probes around the lift cell the A4 fields describe.
 * D0 = 0xFF when any of them reports a record. */
static uint32_t Sub_C2776(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    uint32_t d0, d1, d2, d3, a0 = r->a[0];

    d2 = set_word(0u, rd16(m, a4 + 0x00E2u));        /* 0x0C2776 */
    d3 = set_word(0u, rd16(m, a4 + 0x004Eu));        /* 0x0C277A */
    /* 0x0C277E move.w $c2770(pc,d3.w),d3 */
    d3 = set_word(d3, rd16(m, 0x0C2770u +
                              2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d3));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d3)); /* 0x0C2782 */
    if (rd16(m, a4 + 0x006Au) != 0u) {               /* 0x0C2784 beq 0x0C278E */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d3)); /* 0x0C278A */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - (uint16_t)d3)); /* 0x0C278C */
    }
    d3 = set_word(0u, rd16(m, a4 + 0x00DCu));        /* 0x0C278E */
    if ((int16_t)(uint16_t)d3 < (int16_t)rd16(m, a4 + 0x00E0u)) /* 0x0C2792 bge */
        d3 = set_word(d3, rd16(m, a4 + 0x00E0u));    /* 0x0C2798 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a4 + 0x00A0u))); /* 0x0C279C */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a4 + 0x00A4u))); /* 0x0C27A0 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x0C27A4 */
    d1 = set_word(0u, (uint16_t)d3);                 /* 0x0C27A6 */
    d0 = set_word(0u, (uint16_t)d2);                 /* 0x0C27A8 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x0C27AA */
    push_long(m, r, 0x0C27B2u);                      /* 0x0C27AC jsr 0x0BD546 */
    if (Sub_BD546(m, r, a5, &d0, &d1, &a0) != 0)
        return 0xFFu;                                /* 0x0C27B2 bne 0x0C27C4 */
    d1 = set_word(0u, (uint16_t)d3);                 /* 0x0C27B4 */
    d0 = set_word(0u, (uint16_t)d2);                 /* 0x0C27B6 */
    push_long(m, r, 0x0C27BEu);                      /* 0x0C27B8 jsr 0x0BD546 */
    if (Sub_BD546(m, r, a5, &d0, &d1, &a0) != 0)
        return 0xFFu;                                /* 0x0C27C0 moveq #$ff,d0 */
    d1 = set_word(0u, (uint16_t)d3);                 /* 0x0C27C8 */
    d0 = set_word(0u, (uint16_t)d2);                 /* 0x0C27CA */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 2u)); /* 0x0C27CC addq.w #2,d1 */
    push_long(m, r, 0x0C27D4u);                      /* 0x0C27CE jsr 0x0BD546 */
    if (Sub_BD546(m, r, a5, &d0, &d1, &a0) != 0)
        return 0xFFu;                                /* 0x0C27D8 moveq #$ff,d0 */
    return 0u;                                       /* 0x0C27DC moveq #0,d0 */
}

/* 0x0C273C: the "can step here" hook -- 0xFF when 0x0C2776 reports a record
 * and the A4+0x36 cell word is positive, else 0. */
static uint32_t Sub_C273C(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a5)
{
    if (Sub_C29AE(m, a4) == 0u)                      /* 0x0C273C beq 0x0C274C */
        return 0u;                                   /* 0x0C274C moveq #0,d0 */
    return Sub_C2776(m, r, a4, a5);                  /* 0x0C2744 jsr 0x0C2776 */
}

/* The frame-entry hooks at 0x0BFF10..0x0BFF86, selected by the long the caller
 * finds at A3. Each reads the object in A4 and the entry table around A3 and
 * returns 1 (keep this entry) or 0 (try the next one). None writes memory. */
static uint32_t Sub_BFF(const f3mem_t *m, uint32_t a4, uint32_t a3, uint32_t tgt)
{
    uint32_t d0;

    switch (tgt) {
    case 0x000BFF10u:                                /* 0x0BFF10 */
        if (Sub_C2904(m, a4) == 0u)                  /* 0x0BFF16 beq 0x0BFF9A */
            return 0u;
        /* falls through to 0x0BFF1A */
        if (rd16(m, a4 + 0x00B2u) != 1u)             /* 0x0BFF1A bne 0x0BFF9A */
            return 0u;
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)  /* 0x0BFF22 bge 0x0BFF9A */
            return 0u;
        return Sub_C2A16(m, a4);                     /* 0x0BFF2A jmp 0x0C2A16 */
    case 0x000BFF1Au:                                /* 0x0BFF1A */
        if (rd16(m, a4 + 0x00B2u) != 1u)
            return 0u;
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)
            return 0u;
        return Sub_C2A16(m, a4);
    case 0x000BFF30u:                                /* 0x0BFF30 */
        if (rd16(m, a4 + 0x00B2u) != 0u)             /* 0x0BFF34 bne 0x0BFF46 */
            return 0u;
        d0 = rd32(m, a4 + 0x0076u);                  /* 0x0BFF36 */
        if (d0 == rd32(m, a3 + 0x0018u) ||           /* 0x0BFF3A beq 0x0BFF4A */
            d0 == rd32(m, a3 + 0x002Cu))             /* 0x0BFF40 beq 0x0BFF4A */
            return 0xFFu;                            /* 0x0BFF4A moveq #$ff,d0 */
        return 0u;
    case 0x000BFF4Eu:                                /* 0x0BFF4E */
        if (rd16(m, a4 + 0x00B2u) != 0u)
            return 0u;
        d0 = rd32(m, a4 + 0x0076u);                  /* 0x0BFF54 */
        if (d0 == rd32(m, a3 + 0x000Eu) ||           /* 0x0BFF58 beq 0x0BFF68 */
            d0 == rd32(m, a3 + 0x0018u))             /* 0x0BFF5E beq 0x0BFF68 */
            return 0xFFu;
        return 0u;
    case 0x000BFF6Cu:                                /* 0x0BFF6C */
        if (rd16(m, a4 + 0x00B2u) != 2u)             /* 0x0BFF72 bne 0x0BFF9A */
            return 0u;
        /* falls through to 0x0BFF74 */
        if (Sub_C2904(m, a4) == 0u)                  /* 0x0BFF7A beq 0x0BFF9A */
            return 0u;
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)  /* 0x0BFF8C bge 0x0BFF9A */
            return 0u;
        return Sub_C2A0C(m, a4) != 0u ? 0xFFu : 0u;  /* 0x0BFF8E..0x0BFF96 */
    case 0x000BFF74u:                                /* 0x0BFF74 */
        if (Sub_C2904(m, a4) == 0u)
            return 0u;
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)
            return 0u;
        return Sub_C2A0C(m, a4) != 0u ? 0xFFu : 0u;
    case 0x000BFF86u:                                /* 0x0BFF86 */
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)  /* 0x0BFF8C bge 0x0BFF9A */
            return 0u;
        return Sub_C2A0C(m, a4) != 0u ? 0xFFu : 0u;  /* 0x0BFF8E..0x0BFF96 */
    case 0x000BFF7Eu:                                /* 0x0BFF7E */
        if (rd16(m, a4 + 0x00B2u) != 2u)             /* 0x0BFF84 bne 0x0BFF9A */
            return 0u;
        if ((int16_t)rd16(m, a4 + 0x0108u) >= 0x0B)  /* 0x0BFF8C bge 0x0BFF9A */
            return 0u;
        return Sub_C2A0C(m, a4) != 0u ? 0xFFu : 0u;  /* 0x0BFF8E..0x0BFF96 */
    default:
        return 0xFFFFFFFFu;                          /* hook not decompiled */
    }
}
/* 0x0C03F6: move the cell origin by the frame record's +0x22/+0x26 words. */
static uint32_t h_C03F6(const f3mem_t *m, uint32_t a4, uint32_t d0)
{
    uint32_t base = rd32(m, a4 + 0x09Cu);

    d0 = set_word(d0, rd16(m, base + 0x22u));          /* 0x0C03F6 */
    if (rd16(m, a4 + 0x06Au) != 0u)                    /* 0x0C03FE beq */
        d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0)); /* 0x0C0404 neg.w */
    wr16(m, a4 + 0x0A0u,                               /* 0x0C0406 */
         (uint16_t)(rd16(m, a4 + 0x0A0u) + (uint16_t)d0));
    wr16(m, a4 + 0x0A4u,                               /* 0x0C0410 */
         (uint16_t)(rd16(m, a4 + 0x0A4u) + rd16(m, base + 0x26u)));
    return d0;
}

/* 0x0C0416: while the object has no vertical velocity, drop the pending
 * velocity pair. */
static void h_C0416(const f3mem_t *m, uint32_t a4)
{
    if ((int16_t)rd16(m, a4 + 0x086u) < 0)             /* 0x0C0416 bmi 0x0C0424 */
        return;
    wr32(m, a4 + 0x0C2u, 0u);                          /* 0x0C041C */
    wr32(m, a4 + 0x0C6u, 0u);                          /* 0x0C0420 */
}

/* 0x0C0488: fold the velocity pair into the cell origin (both fields are longs:
 * 0xA0..0xA3 and 0xA4..0xA7) after a 0x2000 gravity bias. */
static void h_C0488(const f3mem_t *m, uint32_t a4, uint32_t *d0p, uint32_t *d1p)
{
    uint32_t d0, d1;

    wr32(m, a4 + 0x0C6u, rd32(m, a4 + 0x0C6u) + 0x2000u); /* 0x0C0488 addi.l */
    d0 = rd32(m, a4 + 0x0C2u);                          /* 0x0C0490 */
    wr32(m, a4 + 0x0A0u, rd32(m, a4 + 0x0A0u) + d0);    /* 0x0C0494 add.l */
    d1 = rd32(m, a4 + 0x0C6u);                          /* 0x0C0498 */
    wr32(m, a4 + 0x0A4u, rd32(m, a4 + 0x0A4u) + d1);    /* 0x0C049C add.l */
    *d0p = d0; *d1p = d1;
}

/* 0x0C0426: latch the frame record's velocity pair, then fall into 0x0C0488. */
static void h_C0426(const f3mem_t *m, uint32_t a4, uint32_t *d0p, uint32_t *d1p)
{
    uint32_t base, d0;

    if (rd16(m, a4 + 0x080u) != 0u &&                  /* 0x0C0426 beq 0x0C0488 */
        (int16_t)rd16(m, a4 + 0x086u) >= 0) {          /* 0x0C042C bmi 0x0C0488 */
        wr16(m, a4 + 0x0A2u, 0u);                      /* 0x0C0432 */
        wr16(m, a4 + 0x0A6u, 0u);                      /* 0x0C0436 */
        base = rd32(m, a4 + 0x09Cu);
        wr32(m, a4 + 0x0C2u, rd32(m, base + 0x22u));   /* 0x0C043A */
        wr32(m, a4 + 0x0C6u, rd32(m, base + 0x26u));   /* 0x0C0444 */
        if (rd16(m, a4 + 0x06Au) != 0u)                /* 0x0C044E beq */
            wr32(m, a4 + 0x0C2u, 0u - rd32(m, a4 + 0x0C2u)); /* 0x0C0454 neg.l */
        d0 = rd32(m, rd32(m, a4 + 0x0AEu) + 0x00Cu);   /* 0x0C0458 */
        if ((d0 & 0x0400u) != 0u) {                    /* 0x0C0466 beq */
            uint32_t x = rd32(m, a4 + 0x048u) & 0xFFFF0000u;
            uint32_t y = rd32(m, a4 + 0x04Au) & 0xFFFF0000u;

            wr32(m, a4 + 0x0C2u, rd32(m, a4 + 0x0C2u) + x); /* 0x0C0474 */
            wr32(m, a4 + 0x0C6u, rd32(m, a4 + 0x0C6u) + y); /* 0x0C0478 */
            wr32(m, a4 + 0x042u, 0u);                  /* 0x0C047C */
            wr16(m, a4 + 0x048u, 0u);                  /* 0x0C0480 */
            wr16(m, a4 + 0x04Au, 0u);                  /* 0x0C0484 */
        }
    }
    h_C0488(m, a4, d0p, d1p);                          /* falls into 0x0C0488 */
}

/* 0x0C03CC: dispatch on bits 14..15 of the frame record's +0x20 long (the
 * four table entries at 0x0C03E0: 0x0C03F0, 0x0C0488, 0x0C03F6, 0x0C0426). */
static void h_C03CC(const f3mem_t *m, uint32_t a4, uint32_t *d0p, uint32_t *d1p)
{
    uint32_t d0;
    uint32_t sel = (uint32_t)(rd8(m, rd32(m, a4 + 0x09Cu) + 0x21u) & 0x03u);

    d0 = sel;                                    /* 0x0C03CC bfextu */
    switch (sel) {
    case 0u:                                           /* 0x0C03F0 */
        if (rd16(m, a4 + 0x080u) != 0u)                /* 0x0C03F4 beq */
            d0 = h_C03F6(m, a4, d0);
        h_C0416(m, a4);
        break;
    case 2u:                                           /* 0x0C03F6 */
        d0 = h_C03F6(m, a4, d0);
        h_C0416(m, a4);
        break;
    case 3u:                                           /* 0x0C0426 */
        h_C0426(m, a4, &d0, d1p);
        break;
    default:                                           /* 0x0C0488 */
        h_C0488(m, a4, &d0, d1p);
        break;
    }
    *d0p = d0;
}
/* 0x0BFA96: decode all five frame anchors into the object. */
static void frame_anchors(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    if (rd16(m, a4 + 0x80u)) {
        r->d[3] = rd32(m, a4 + 0x9Cu);
        r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x6Au));
        for (unsigned i = 0; i < 5; ++i) {
            call_frame_offset(m, r, 0x0BFAB4u + 0x18u * i,
                              r->d[3], i, r->d[4]);
            wr16(m, a4 + 0xD2u + 4u * i, rd16(m, r->a[7]));
            wr16(m, a4 + 0xD4u + 4u * i, rd16(m, r->a[7] + 2u));
            r->a[7] += 8u;
        }
    }
    r->a[7] += 4u;
}

/* 0x0C04F0: obtain a frame anchor and clamp X to the animation box. */
static void clamp_anchor(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint16_t side)
{
    uint32_t a4 = r->a[4];
    call_frame_offset(m, r, ret, rd32(m, a4 + 0x9Cu), side, rd16(m, a4 + 0x6Au));
    int16_t x = (int16_t)rd16(m, r->a[7]);
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7] + 2u));
    r->a[7] += 8u;
    int16_t lo = (int16_t)rd16(m, a4 + 0xE6u), lo2 = (int16_t)rd16(m, a4 + 0xEEu);
    int16_t hi = (int16_t)rd16(m, a4 + 0xE8u), hi2 = (int16_t)rd16(m, a4 + 0xF0u);
    if (lo2 < lo)
        lo = lo2;
    if (hi2 > hi)
        hi = hi2;
    if (x < lo)
        x = lo;
    if (x > hi)
        x = hi;
    r->d[0] = set_word(r->d[0], x);
    r->d[2] = set_word(r->d[2], hi);
}

/* 0x0C04A2: publish a pair of hit-box anchors. */
static void refresh_hit_box(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t frame = rd32(m, a4 + 0x9Cu);
    uint16_t flip = rd16(m, a4 + 0x6Au);
    if (rd16(m, rd32(m, a4 + 0x72u) + 0xCu)) {
        int16_t x = ((int8_t)rd8(m, frame + 0x1Cu) +
                     (int8_t)rd8(m, frame + 0x1Du)) >> 1;
        r->d[1] = set_word(r->d[1], (int8_t)rd8(m, frame + 0x1Du));
        r->d[2] = set_word(r->d[2], (int8_t)rd8(m, frame + 0x1Fu));
        r->a[0] = frame + 0x20u;
        if (flip) {
            r->a[0] = rd32(m, frame);
            uint16_t width = (rd16(m, r->a[0] + 2u) + 1u) * 16u - 1u;
            r->d[1] = set_word(r->d[1], width);
            x = (int16_t)(width - x);
        }
        r->d[0] = set_word(r->d[0], x);
        wr16(m, a4 + 0x8Eu, r->d[0]);
        wr16(m, a4 + 0x90u, r->d[2]);
        wr16(m, a4 + 0x92u, r->d[0]);
        wr16(m, a4 + 0x94u, r->d[2]);
    } else {
        uint16_t side = rd16(m, frame + 8u);
        if (side <= 3u && flip)
            side ^= 1u;
        r->d[3] = set_word(r->d[3], side);
        clamp_anchor(m, r, 0x0C0518u, side);
        wr16(m, a4 + 0x8Eu, r->d[0]);
        wr16(m, a4 + 0x90u, r->d[1]);
        if ((uint16_t)r->d[4] <= 3u) {
            r->d[4] ^= 1u;
            clamp_anchor(m, r, 0x0C056Au, r->d[4]);
        }
        wr16(m, a4 + 0x92u, r->d[0]);
        wr16(m, a4 + 0x94u, r->d[1]);
    }
    r->a[7] += 4u;
}

/* 0x0BFB20: run the animation transition conditions and install the next frame. */
static int advance_frame(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    push_movem(m, r, 0x0901u);
    uint32_t frame = rd32(m, a4 + 0x9Cu);
    if ((int32_t)frame <= 0)
        goto restore;

    /* 0x0BFB2C: skip the transition search if a pending transition can fire. */
    r->a[3] = rd32(m, a4 + 0x72u) + 4u;
    int ready = BitTest(m, frame + 0x20u, 11);
    if (!rd16(m, a4 + 0x7Au) || !ready) {
        for (;;) {                                 /* 0x0BFB46 */
            r->a[3] += 10u;
            uint32_t entry = r->a[3];
            if ((int16_t)rd16(m, entry) < 0)
                goto restore;
            uint32_t target = rd32(m, entry);
            push_long(m, r, 0x0BFB54u);
            uint32_t result;
            switch (target) {                      /* 0x0BFB50 */
            case 0x0C0068: result = Sub_C0068(m, a4); break;
            case 0x0C0074: result = Sub_C0074(m, a4); break;
            case 0x0BFED0: result = Sub_BFED0(m, a4); break;
            case 0x0C0080: result = Sub_C0080(m, a4); break;
            case 0x0C1BDC: result = Sub_C1BDC(m, r, a4, a5); break;
            case 0x0C273C: result = Sub_C273C(m, r, a4, a5); break;
            case 0x0C2936: case 0x0C2948: case 0x0C295A:
                result = Sub_C29xA(m, a4, target); break;
            case 0x0C29D8: result = Sub_C29D8(m, a4); break;
            case 0x0C2904: case 0x0C290E: case 0x0C2918: case 0x0C2922: case 0x0C292C:
                result = Sub_C29xx(m, a4, target); break;
            default:
                result = Sub_BFF(m, a4, entry, target); break;
            }
            r->a[7] += 4u;
            if (result == 0xFFFFFFFFu)
                return -1;
            if ((uint16_t)result) {
                wr32(m, a4 + 0x76u, rd32(m, entry + 4u));
                wr16(m, a4 + 0x7Au, 0xFFFFu);
                r->d[0] = set_word(r->d[0], rd16(m, entry + 8u) & 2u);
                if (!(uint16_t)r->d[0] && !BitTest(m, rd32(m, a4 + 0x9Cu) + 0x20u, 11))
                    goto restore;
                break;
            }
        }
    }

    /* 0x0BFB7A: latch the old frame and install the new record. */
    uint16_t old_flip = rd16(m, a4 + 0x6Au);
    wr16(m, a4 + 0xA8u, old_flip);
    wr32(m, a4 + 0xAAu, rd32(m, a4 + 0x9Cu));
    uint16_t flip = old_flip;
    if (rd16(m, a4 + 0x7Cu)) {
        flip ^= 1u;
        wr16(m, a4 + 0x6Au, flip);
    }
    wr16(m, a4 + 0x7Cu, 0);
    wr16(m, a4 + 0x80u, 0xFFFFu);
    uint32_t next = rd32(m, a4 + 0x76u);
    wr32(m, a4 + 0x72u, next);
    wr32(m, a4 + 0x76u, rd32(m, next + 8u));
    wr16(m, a4 + 0x82u, 0);
    uint32_t list = rd32(m, next);
    wr16(m, a4 + 0x7Eu, 0xFFFFu);
    wr16(m, a4 + 0x834u, 0);
    wr16(m, a4 + 0x7Au, 0);
    wr32(m, a4 + 0xAEu, list);
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0xB2u) << 2);
    frame = rd32(m, list + (uint32_t)(int32_t)(int16_t)r->d[1]);
    r->a[0] = frame;
    wr32(m, a4 + 0x9Cu, frame);
    r->d[0] = set_word(r->d[0], BitTest(m, frame + 0x20u, 10));
    wr16(m, a4 + 0x7Cu, r->d[0]);
    wr16(m, a4 + 0x84u, rd16(m, frame + 4u));

    /* 0x0BFBEA: compensate for the anchor change, then refresh both boxes. */
    uint16_t side = rd16(m, frame + 8u);
    if (side <= 3u && flip)
        side ^= 1u;
    r->d[4] = set_word(r->d[4], side);
    call_frame_offset(m, r, 0x0BFC12u, rd32(m, a4 + 0xAAu), side, old_flip);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));
    r->d[1] = set_word(r->d[1], rd16(m, r->a[7] + 2u));
    r->a[7] += 8u;
    call_frame_offset(m, r, 0x0BFC28u, frame, side, flip);
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));
    r->d[3] = set_word(r->d[3], rd16(m, r->a[7] + 2u));
    r->a[7] += 8u;
    r->d[0] = set_word(r->d[0], r->d[0] - r->d[2]);
    r->d[1] = set_word(r->d[1], r->d[1] - r->d[3]);
    wr16(m, a4 + 0xA0u, rd16(m, a4 + 0xA0u) + r->d[0]);
    wr16(m, a4 + 0xA4u, rd16(m, a4 + 0xA4u) + r->d[1]);
    push_long(m, r, 0x0BFC3Eu);
    frame_anchors(m, r);
    push_long(m, r, 0x0BFC42u);
    if (Ea_0C019E(m, r) < 0)
        return -1;
    push_long(m, r, 0x0BFC46u);
    refresh_hit_box(m, r);

restore:                                           /* 0x0BFC48, 0x0BFC50 */
    r->d[0] = rd32(m, r->a[7]);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u;
    return 0;
}

/* 0x0C76EA: find an empty sound event slot and append it to the list. */
static int reserve_event(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    push_movem(m, r, 0x0203u);
    uint16_t slot = rd16(m, a5 + 0x1CACu);
    r->a[0] = a5 + 0x1B1Cu;
    int found = 0;
    for (unsigned i = 0; i < 16; ++i) {           /* 0x0C76F8 */
        slot = (slot + 4u) & 0x3Cu;
        if (!rd16(m, r->a[0] + slot)) {
            found = 1;
            break;
        }
    }
    if (found) {                                   /* 0x0C7710 */
        wr16(m, a5 + 0x1CACu, slot);
        r->a[0] += slot;
        uint16_t count = rd16(m, a5 + 0x1CAEu) + 1u;
        wr16(m, a5 + 0x1CAEu, count);
        wr32(m, a5 + 0x1ADCu + (uint32_t)(4 * (int16_t)count), r->a[0]);
    }
    r->d[0] = found ? rd32(m, r->a[7]) : 0u;
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 16u;
    return found;
}

static void queue_event(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                        uint16_t id, uint16_t group)
{
    push_long(m, r, ret);
    if (reserve_event(m, r)) {
        wr16(m, r->a[0] + 2u, id);
        wr16(m, r->a[0], group);
    }
}

/* 0x15039A: test the stage cell and report whether it doubles the award. */
static int score_multiplier(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int doubled = 1;
    if (!rd16(m, a5 + 0x3790u)) {
        r->a[0] = a5 + 0x4A68u;
        int16_t i = (int16_t)(r->d[0] - rd16(m, a5 + 0x1BC6u));
        uint16_t cell = rd16(m, r->a[0] + (uint32_t)(2 * i));
        doubled = cell != 0xBBBBu && cell != 0x0B0Bu;
    }
    r->d[0] = doubled ? UINT32_MAX : 0u;
    r->a[7] += 4u;
    return doubled;
}

/* 0x0C1D6C: copy the current frame flags to the actor and its sprite. */
static void frame_flags(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->a[0] = rd32(m, a4 + 0x3Eu);
    r->a[1] = rd32(m, rd32(m, a4 + 0x72u));
    r->a[1] += (uint32_t)(int32_t)(int16_t)(rd16(m, a4 + 0x82u) * 16u);
    r->d[0] = rd32(m, r->a[1] + 0xCu);
    r->d[1] = set_word(r->d[1], r->d[0] & 0x10u);
    r->d[2] = set_word(r->d[2], r->d[0] & 0x40u);
    wr16(m, r->a[0] + 0x10u, r->d[0] & 0xFu);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1] ? 0u : 0xFFFFu);
    wr16(m, a4 + 0x96u, r->d[0]);
    wr16(m, a4 + 0x98u, 2u);
    if ((uint16_t)r->d[2])
        wr16(m, a4 + 0x98u, 4u);
    r->a[7] += 4u;
}

/* 0x0C205A: translate the animation rectangles into stage coordinates. */
static void publish_rectangles(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    wr16(m, a4 + 0x814u, 0u);
    uint16_t x = rd16(m, a4 + 0xA0u), y = rd16(m, a4 + 0xA4u);
    r->d[2] = set_word(r->d[2], x);
    r->d[3] = set_word(r->d[3], y);
    for (uint32_t offset = 0; offset < 16; offset += 8u) {
        uint32_t xs = rd32(m, a4 + 0xE6u + offset);
        uint32_t ys = rd32(m, a4 + 0xEAu + offset);
        r->d[0] = ((uint32_t)(uint16_t)((xs >> 16) + x) << 16) | (uint16_t)(xs + x);
        r->d[1] = ((uint32_t)(uint16_t)((ys >> 16) + y) << 16) | (uint16_t)(ys + y);
        wr32(m, a4 + 0x816u + offset, r->d[0]);
        wr32(m, a4 + 0x81Au + offset, r->d[1]);
    }
    wr16(m, a4 + 0x826u, 0);
    wr32(m, a4 + 0x5Au, 0);
    wr8(m, a4 + 0x828u, 0);
    r->a[7] += 4u;
}

/* 0x0C2416: update the HUD and play a frame-triggered sound. */
static int frame_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    push_long(m, r, 0x0C241Au);
    if (Ea_0C25A6(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x846u, 0);
    int16_t timer = (int16_t)rd16(m, a4 + 0x70u);
    if (timer >= 0)
        wr16(m, a4 + 0x70u, --timer);
    uint32_t frame = rd32(m, a4 + 0x9Cu);
    if (rd16(m, a4 + 0x80u) && BitTest(m, frame + 0x20u, 9u)) {
        if ((int16_t)rd16(m, frame + 0x2Eu) < 0) {
            if (timer < 0)
                goto done;
            wr16(m, a4 + 0x82Cu, rd16(m, a4 + 0xBAu));
            wr16(m, a4 + 0x82Eu, rd16(m, a4 + 0xBEu));
            wr16(m, a4 + 0x70u, 0xFFFFu);
        }
        /* 0x0C2462: select the sound row and sample its tile. */
        uint32_t table = rd32(m, frame + 0x2Au);
        uint16_t count = rd16(m, table);
        r->a[1] = table + 2u;
        r->d[1] = set_word(r->d[1], count);
        if (count) {
            uint16_t v = rd16(m, a5 - 0x785Eu);
            uint32_t product = (uint32_t)(uint16_t)((v << 8) | (v >> 8)) * count;
            uint32_t swapped = (product << 16) | (product >> 16);
            r->d[0] = set_word(swapped, (uint16_t)(swapped << 3));
            uint32_t row = r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0];
            if ((int32_t)rd32(m, row) <= 0)
                goto done;
            r->a[1] = row;
        }
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 4u));
        r->a[1] = rd32(m, r->a[1] + (uint32_t)(4 * (int16_t)r->d[0]));
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x82Cu));
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x82Eu));
        push_long(m, r, 0x0C249Au);
        Sub_BDE8C(m, r, a5, &r->d[0], &r->d[1], &r->a[0]);
        r->d[3] = set_word(r->d[3], rd16(m, r->a[1] + 2u * (uint16_t)r->d[0]));
        int16_t pan = (int16_t)(rd16(m, a4 + 0x82Cu) - rd16(m, a5 + 0x1BC8u) - 0xA0u);
        r->d[2] = set_word(r->d[2], pan >> 1);
        push_word(m, r, r->d[3]);
        push_long(m, r, 0x0C24B4u);
        if (snd_2F3A(m, r) < 0)
            return -1;
        r->a[7] += 2u;
        if ((int16_t)rd16(m, frame + 0x30u) < 0) {
            push_word(m, r, r->d[2]);
            push_word(m, r, r->d[3]);
            push_long(m, r, 0x0C24CAu);
            Sub_34A0(m, r, a5);
            r->a[7] += 4u;
        }
    }
done:                                              /* 0x0C24CC */
    wr16(m, a4 + 0x830u, rd16(m, a4 + 0x80u));
    r->a[7] += 4u;
    return 0;
}

/* 0x14FD52, 0x150172, 0x150266: link the first overlapping stage actor. */
static void link_actor(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], actor = rd32(m, r->a[7] + 4u);
    r->d[0] = 0;
    for (unsigned slot = 0; slot < 8u; ++slot) {
        uint32_t entry = a5 + 0x4DCAu + 4u * slot;
        uint32_t target = rd32(m, entry);
        if (!target)
            continue;
        int16_t x = (int16_t)(rd16(m, target + (rd16(m, target + 0xACu) ? 0x72u : 0x70u)) +
                              rd16(m, target + 0x46u) + rd16(m, target + 0x52u));
        int16_t y = (int16_t)(rd16(m, target + 0x74u) +
                              rd16(m, target + 0x4Au) + rd16(m, target + 0x54u));
        wr16(m, a5 + 0x3776u, x);
        wr16(m, a5 + 0x3778u, x + rd16(m, target + 0x76u));
        wr16(m, a5 + 0x377Au, y);
        wr16(m, a5 + 0x377Cu, y + rd16(m, target + 0x78u));
        for (unsigned b = 0x816u; b <= 0x81Eu; b += 8u) {
            if ((!OutsideBounds(m, a5 + 0x3776u, rd16(m, actor + b)) ||
                 !OutsideBounds(m, a5 + 0x3776u, rd16(m, actor + b + 2u))) &&
                (!OutsideBounds(m, a5 + 0x377Au, rd16(m, actor + b + 4u)) ||
                 !OutsideBounds(m, a5 + 0x377Au, rd16(m, actor + b + 6u)))) {
                wr32(m, target + 0xD4u, actor);
                wr16(m, target + 0x56u, 0);
                wr32(m, entry, 0);
                r->d[0] = 1u;
                r->a[7] += 4u;
                return;
            }
        }
    }
    r->a[7] += 4u;
}

/* 0x0C2706: publish the actor when its animation flags request a link. */
static void check_actor_link(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, rd32(m, r->a[4] + 0x72u));
    r->d[0] = rd32(m, r->a[0] + 0xCu) & 0x1000u;
    if (r->d[0]) {
        push_movem(m, r, 0x130Eu);
        push_long(m, r, r->a[4]);
        push_long(m, r, 0x0C2724u);
        link_actor(m, r);
        r->a[7] += 28u;
    }
    r->a[7] += 4u;
}

int Ea_0C371C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    /* 0x0C371C: save the old animation and latch its position. */
    push_long(m, r, rd32(m, a4 + 0x72u));
    push_long(m, r, 0x0C3726u);
    wr16(m, a4 + 0xCAu, rd16(m, a4 + 0xA0u));
    wr16(m, a4 + 0xCCu, rd16(m, a4 + 0xA4u));
    r->a[7] += 4u;
    push_long(m, r, 0x0C372Cu);
    if (Ea_0C00A2(m, r) < 0)
        return -1;
    push_long(m, r, 0x0C3732u);
    if (Ea_0C05A2(m, r) < 0)
        return -1;

    /* 0x0C3732: integrate motion and refresh the animation rectangles. */
    push_long(m, r, 0x0C3738u);
    h_C03CC(m, a4, &r->d[0], &r->d[1]);
    r->a[7] += 4u;
    push_long(m, r, 0x0C373Eu);
    if (advance_frame(m, r) < 0)
        return -1;
    push_long(m, r, 0x0C3744u);
    frame_anchors(m, r);
    push_long(m, r, 0x0C374Au);
    if (!rd16(m, a4 + 0x7Eu)) {
        if (Ea_0C019E(m, r) < 0)
            return -1;
    } else {
        r->a[7] += 4u;
    }
    push_long(m, r, 0x0C3750u);
    if (Ea_0C0E92(m, r) < 0)
        return -1;
    push_long(m, r, 0x0C3756u);
    frame_flags(m, r);
    wr8(m, r->a[0], rd8(m, r->a[0]) & 1u);
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* 0x0C3764: handle an animation transition and award points. */
    if (r->d[0] != rd32(m, a4 + 0x72u)) {
        wr16(m, a4 + 0x82Au, 0x3Cu);
        if (!rd16(m, a4 + 4u))
            queue_event(m, r, 0x0C3776u, 0x73u, 1u);
        else
            queue_event(m, r, 0x0C378Au, 0xC9u, 1u);
        uint32_t sprite = rd32(m, a4 + 0x3Eu);
        r->a[0] = sprite;
        wr8(m, sprite, 0);
        r->d[2] = rd16(m, sprite + 8u) < 2u ? 500u : 1000u;
        push_long(m, r, sprite);
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xBEu));
        push_long(m, r, 0x0C37B8u);
        if (score_multiplier(m, r))
            r->d[2] *= 2u;
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        wr32(m, a4 + 0x62u, rd32(m, a4 + 0x62u) + r->d[2]);
        if (rd16(m, sprite + 8u) >= 2u) {            /* 0x0C37CA */
            wr16(m, a5 + 0x1BC2u, 1u);
            push_word(m, r, 0x42u);
            push_long(m, r, 0x0C37DAu);
            if (snd_2F3A(m, r) < 0)
                return -1;
            r->a[7] += 2u;
            queue_event(m, r, 0x0C37E2u, 0x42u, 4u);
            queue_event(m, r, 0x0C37F4u, 0x42u, 8u);
            queue_event(m, r, 0x0C3806u, 0x42u, 12u);
        }
    }

    /* 0x0C3812: present the frame, then tail-call the floor contact handler. */
    push_long(m, r, 0x0C3818u);
    publish_rectangles(m, r);
    push_long(m, r, 0x0C381Eu);
    if (frame_sound(m, r) < 0)
        return -1;
    push_long(m, r, 0x0C3824u);
    check_actor_link(m, r);
    return floor_contact(m, r);
}
