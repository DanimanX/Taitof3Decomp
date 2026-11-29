/* ROM 0x0C3880: one full per-frame step of the actor at A4, run in the order
 * the actor update uses it:
 *
 *   0C3880  0x0BFA38  refresh the anim corners
 *   0C3886  0x0C00A2  advance the script records
 *   0C388C  0x0C05A2  run the car/elevator step and its frame selectors
 *   0C3892  0x0C03CC  apply the 2-bit motion mode of the script long +0x20
 *   0C3898  0x0BFA96  re-read the cell corners
 *   0C389E  0x0C0196  ease the target box towards its destination
 *   0C38A4  clr.l +0xC2/+0xC6 (the velocity pair)
 *   0C38AC  0x0C2390  floor/edge contact probe
 *   0C38B2  0x0C1A8C  integrate +0x48/+0x4A into +0xA0/+0xA4
 *   0C38B8  0x0C205A  camera block refresh (+0x816..0x822)
 *   0C38BE  0x0C38D4  drop +0x56 when the state flags carry 0x800
 *   0C38C2  0x0C2416  HUD strip, frame event, sprite emission
 *   0C38C8  0x0C2706  run the script record's +0xC 0x1000 hook
 *   0C38CE  jmp 0x0C24D4  floor-contact sound and exit (tail call)
 *
 * The helpers below carry the verified texts of the same ROM addresses from
 * src/ea_0C019E.c, src/ea_0C0426.c, src/ea_0C2062.c and src/ea_0C2DDA.c;
 * the 0x2F3A/0x34A0/0xBDE8C sound and map lookups are the ones those routines
 * use too. */
#include "ea_auto.h"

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
    d0 = (uint32_t)((rd8(m, a0 + (d0 >> 3)) >> (4u - (d0 & 7u))) & 0x0Fu); /* 0x0BDEAE */
    *pd0 = d0;
    *pd1 = d1;
    *pa0 = a0;
    r->a[7] += 4u;                                   /* 0x0BDEB2 rts */
    return;
zero:                                                /* 0x0BDEB4 moveq #0,d0 */
    *pd0 = 0u;
    *pd1 = d1;
    *pa0 = a0;
    r->a[7] += 4u;                                   /* 0x0BDEB6 rts */
}

static void Sub_34A0(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    const uint16_t id = rd16(m, r->a[7] + 4u);       /* 0x0034A4 move.w $18(a7),d0 */
    const uint8_t pitch = rd8(m, r->a[7] + 7u);      /* 0x0034EC move.b $1b(a7) */
    uint32_t d0s = r->d[0], d1s = r->d[1];
    uint32_t a0s = r->a[0], a1s = r->a[1], a2s = r->a[2];
    uint32_t a0, a1;
    uint16_t d0, d1;

    push_movem(m, r, 0x0703u);                       /* 0x0034A0 */
    a0 = rd32(m, a5 - 0x7EB4u);                      /* 0x0034A8 */
    a1 = 0x00C00000u;                                /* 0x0034D0 lea.l $c00000 */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);      /* 0x0034D6/0x0034DA */

    a0 = rd32(m, a0 + 4u * (uint32_t)(int32_t)(int16_t)id); /* 0x0034AC */
    a0 += 1u;                                        /* 0x0034B0 adda.w #$1 */
    d0 = (uint16_t)((uint16_t)rd8(m, a0) - 1u);      /* 0x0034B4/0x0034B8 */
    d0 = (uint16_t)(d0 << 3);                        /* 0x0034BC asl.w #3 */
    d0 = (uint16_t)((d0 & 0xFF00u) |
                    (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u))); /* add.b $2(a0) */
    d0 = (uint16_t)rd8(m, a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)d0); /* 0x0034C2 */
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
    d1 = (uint16_t)(r->d[1] + r->d[1]);              /* 0x0034F2 add.w d1,d1 */
    wr16(m, a1 + 0x480u, d1);                        /* 0x0034F4 */

restore:                                             /* 0x0034F8 movem.l (a7)+ */
    r->d[0] = d0s;
    r->d[1] = d1s;
    r->a[0] = a0s;
    r->a[1] = a1s;
    r->a[2] = a2s;
    r->a[7] += 24u;                                  /* 0x0034FC rts */
}

static void snd_vol(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);             /* 0x0370C */
    uint16_t vol = rd16(m, a5 - 0x7E1Au);

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {               /* 0x03710 tst.w ; beq */
        d0 = (uint16_t)(d0 - 0x0020u);               /* 0x03716 */
        if ((int16_t)d0 < 0) {                       /* 0x0371A bge */
            int16_t t = (int16_t)(d0 * vol);         /* 0x0371C muls.w */
            d0 = (uint16_t)(((uint16_t)(t >> 8)) + vol); /* 0x03720 asr.w #8 ; add.w */
        } else {
            d0 = vol;                                /* 0x0373C */
        }
    } else {
        d0 = (uint16_t)(d0 - 0x0020u);               /* 0x03728 */
        if ((int16_t)d0 > 0) {                       /* 0x0372C ble */
            int16_t t = (int16_t)(d0 * vol);
            d0 = (uint16_t)((uint16_t)(-(uint16_t)(t >> 8)) + vol); /* 0x03732 neg.w */
        } else {
            d0 = vol;
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)(d0 & 0x007Fu));   /* 0x03740/0x03744 */
}

/* One 0x2E8C command block: byte 0 is the count, the rest is the payload. */
static void snd_blk(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                    uint8_t count, const uint8_t *bytes)
{
    uint32_t a2 = r->a[5] - 0x7E2Cu;
    unsigned i;

    wr8(m, a2, count);                               /* move.w #$ccNN,(a2)+ */
    for (i = 0; i + 1u < (unsigned)count && i < 8u; i++)
        wr8(m, a2 + 1u + i, bytes[i]);
    push_long(m, r, ret);
    Ea_002E8C(m, r);
}

/* 0x002F3A: queue sound id (the word argument at 4(SP)). The record table at
 * A5-0x7EB4 selects one of five handlers at 0x2F84 (+0x0A, +0xA0, +0xF6,
 * +0x19A, +0x1B0). Returns -1 for a handler this file does not have. */
static int snd_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t id, off;

    push_movem(m, r, 0x0707u);                       /* 0x002F3A d0-d2/a0-a2 */
    if (rd8(m, a5 - 0x7EB0u) != 0u)                  /* 0x002F3E tst.b */
        goto restore;
    id = rd16(m, r->a[7] + 0x1Cu);                   /* 0x002F44 move.w 0x1c(a7),d0 */
    if ((int16_t)id < 0)                             /* 0x002F48 bmi */
        goto restore;
    if ((int16_t)id > (int16_t)rd16(m, 0x00008334u)) /* 0x002F4A cmp.w $8334.l */
        goto restore;
    {
        uint32_t a0, a1 = 0x00C00000u;               /* 0x002F54 lea.l $c00000.l,a1 */
        uint16_t d0;
        uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x002F5A */

        a0 = rd32(m, rd32(m, a5 - 0x7EB4u)
                     + (uint32_t)((int32_t)(int16_t)id * 4)); /* 0x002F60/0x002F64 */
        d0 = (uint16_t)rd8(m, a0);                   /* 0x002F68 moveq/move.b (a0)+ */
        a0 += 1u;
        off = rd16(m, 0x00002F84u + (uint32_t)d0 * 2u); /* 0x002F6C */
        r->a[1] = a1;
        r->a[0] = a0;
        r->d[1] = set_word(r->d[1], d1);
        r->d[0] = set_word(r->d[0], off);

        switch (off) {
        case 0x000Au:                                /* 0x002F8E: voice on */
            d0 = (uint16_t)rd8(m, a0);
            if ((d0 & 0x0080u) == 0u) {              /* 0x002F92 bmi 0x2fd0 */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                wr8(m, a5 - 0x7EACu + d0, snd);      /* 0x002F98 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0012FA6Cu, 3u, b);   /* 0x002F9C */
                wr16(m, a5 - 0x7E1Cu, 0u);           /* 0x002FAA */
                wr16(m, a5 - 0x7E1Au, 0u);           /* 0x002FAE */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FB2 */
                snd_vol(m, r);                       /* 0x002FB8 bsr $3706 */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x0012FCA6u, 4u, b);   /* 0x002FBC */
            } else {                                 /* 0x002FD0: voice off */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                d0 &= 0x007Fu;                       /* 0x002FD0 andi.b #$7f */
                wr8(m, a5 - 0x7EACu + d0, snd);      /* 0x002FD8 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x0012FDE8u, 3u, b);   /* 0x002FDE */
                wr16(m, a5 - 0x7E1Cu, 0u);           /* 0x002FEC */
                wr16(m, a5 - 0x7E1Au, 0u);           /* 0x002FF0 */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FF4 */
                snd_vol(m, r);                       /* 0x002FFA */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x0013000Cu, 4u, b);   /* 0x002FFE */
                b[1] = (uint8_t)d0;                  /* 0x003018 move.b d2,(a2)+ */
                snd_blk(m, r, 0x0013001Eu, 4u, b);   /* 0x003010 */
            }
            break;
        case 0x00A0u:                                /* 0x003024: voice on, cmd 0x88 */
        {
            uint8_t b[4];
            const uint8_t snd = (uint8_t)rd8(m, a0);
            d0 = (uint16_t)(snd & 0x7Fu);            /* 0x003028 */
            wr8(m, a5 - 0x7EACu + d0, snd);          /* 0x003030 */
            b[0] = 0x81u; b[1] = snd;
            snd_blk(m, r, 0x0013030Eu, 3u, b);       /* 0x003034 */
            wr16(m, a5 - 0x7E1Cu, 0u);               /* 0x003042 */
            wr16(m, a5 - 0x7E1Au, 0u);               /* 0x003046 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));   /* 0x00304A */
            snd_vol(m, r);                           /* 0x003050 */
            b[0] = 0x86u; b[1] = snd;
            b[2] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x0013033Eu, 4u, b);       /* 0x003054 */
            b[0] = 0x88u; b[1] = rd8(m, a0 + 2u);
            snd_blk(m, r, 0x00130340u, 4u, b);       /* 0x003066 */
            break;
        }
        case 0x00F6u:                                /* 0x00307A: note on */
        {
            uint8_t b[6];
            uint32_t tbl2, tbl1;
            d0 = (uint16_t)(rd8(m, a0) - 1u);        /* 0x00307C subi.w #1 */
            d0 = (uint16_t)(d0 << 3);                /* 0x003082 asl.w #3 */
            d0 = (uint16_t)(d0 + rd8(m, a0 + 2u));   /* 0x003084 add.b $2(a0),d0 */
            tbl2 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)d0 * 2);
            tbl1 = a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)d0;
            if (rd16(m, tbl2) != 0u) {               /* 0x003094 tst.w */
                uint8_t v = rd8(m, tbl1);
                if (v != 0u) {                       /* 0x00309C beq */
                    b[0] = 0x8Fu; b[1] = rd8(m, a0);
                    b[2] = rd8(m, a0 + 2u); b[3] = v;
                    snd_blk(m, r, 0x0013035Eu, 5u, b); /* 0x0030A4 */
                }
            }
            b[0] = 0x8Du; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 3u);
            b[4] = rd8(m, a0 + 4u);
            snd_blk(m, r, 0x00130374u, 6u, b);       /* 0x0030B8 */
            wr16(m, a5 - 0x7E1Cu, 0xFFFFu);          /* 0x0030D2 */
            wr16(m, a5 - 0x7E1Au, 0u);               /* 0x0030D8 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));   /* 0x0030DC */
            snd_vol(m, r);                           /* 0x0030E2 */
            b[0] = 0x8Eu; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 5u);
            b[4] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x001303A6u, 6u, b);       /* 0x0030E6 */
            wr8(m, tbl1, rd8(m, a0 + 5u));           /* 0x003102 move.b $5(a0),(a2) */
            {
                int16_t v = (int16_t)(int8_t)rd8(m, a0 + 6u); /* 0x00310A ext.w */
                if (v == 0)                          /* 0x003112 bne / 0x003114 */
                    v = 1;
                if (v > 0)                           /* 0x003110 bmi */
                    v = (int16_t)(v * 0x003Cu);      /* 0x003116 muls.w #$3c */
                wr16(m, tbl2, (uint16_t)v);          /* 0x00311A */
            }
            break;
        }
        case 0x019Au:                                /* 0x00311E: raw byte stream */
        {
            uint16_t n = (uint16_t)rd8(m, a0);       /* 0x003120 move.b (a0)+,d0 */
            uint16_t d1v = d1;
            a0 += 1u;
            for (;;) {                               /* 0x003124..0x00312E dbra */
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
        case 0x01B0u:                                /* 0x003134: bare rts */
            break;
        default:
            return -1;                               /* handler not decompiled */
        }

        /* 0x002F78 add.w d1,d1 ; move.w d1,$480(a1). The sound-side DPRAM is
         * 8 bits wide and drops A1, so this word also lands at +0x482. */
        {
            uint16_t v = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
            wr16(m, a1 + 0x480u, v);
            wr16(m, a1 + 0x482u, v);
        }
    }
restore:
    r->d[0] = rd32(m, r->a[7] + 0u);                 /* 0x002F7E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                  /* the 24 saved + the word arg */
    return 0;
}

/* 0x0C0196: fall through into the 0x0C019E easing only when +0x7E is clear. */
static void h_0C0196(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[4] + 0x007Eu) != 0u) {          /* 0x0C019A bne 0x0C03CA */
        r->a[7] += 4u;
        return;
    }
    Ea_0C019E(m, r);                                 /* 0x0C019E fall-through */
}

/* 0x0C1A8C: integrate the latched step +0x48/+0x4A into +0xA0/+0xA4. */
static void h_0C1A8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = set_word(r->d[0], rd16(m, a4 + 0x0048u));
    uint32_t d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));

    r->d[0] = d0;
    r->d[1] = d1;
    wr16(m, a4 + 0x00A0u, (uint16_t)(rd16(m, a4 + 0x00A0u) + (uint16_t)d0));
    wr16(m, a4 + 0x00A4u, (uint16_t)(rd16(m, a4 + 0x00A4u) + (uint16_t)d1));
    r->a[7] += 4u;                                   /* 0x0C1A9C rts */
}

/* 0x0C03CC: dispatch on the 2-bit motion mode of the script long +0x20. */
static void h_0C03CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t script = rd32(m, a4 + 0x009Cu);
    uint32_t d0;

    d0 = (rd32(m, script + 0x0020u) >> 16) & 3u;     /* 0x0C03CC bfextu {14:2} */
    r->d[0] = d0;
    switch (d0) {
    case 0u:                                         /* 0x0C03F0 */
        if (rd16(m, a4 + 0x0080u) == 0u)             /* 0x0C03F4 beq 0x0C0416 */
            goto l0416;
        goto l03F6;
    case 1u:                                         /* 0x0C03F0 +0x0A */
        goto l0488;
    case 2u:
    l03F6:                                           /* 0x0C03F6 */
    {
        uint16_t v = rd16(m, script + 0x0022u);
        d0 = set_word(r->d[0], v);
        if (rd16(m, a4 + 0x006Au) != 0u)             /* 0x0C03FE beq +4 */
            d0 = set_word(d0, (uint16_t)(0u - v));   /* 0x0C0404 neg.w */
        r->d[0] = d0;
        wr16(m, a4 + 0x00A0u, (uint16_t)(rd16(m, a4 + 0x00A0u) + (uint16_t)d0));
        d0 = set_word(d0, rd16(m, script + 0x0026u)); /* 0x0C040A */
        r->d[0] = d0;
        wr16(m, a4 + 0x00A4u, (uint16_t)(rd16(m, a4 + 0x00A4u) + (uint16_t)d0));
        goto l0416;
    }
    case 3u:                                         /* 0x0C0426 (translated) */
        Ea_0C0426(m, r);
        return;
    default:
        break;
    }

l0416:
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)          /* 0x0C041A bmi 0x0C0424 */
        goto out;
    wr32(m, a4 + 0x00C2u, 0u);                       /* 0x0C041C clr.l */
    wr32(m, a4 + 0x00C6u, 0u);                       /* 0x0C0420 clr.l */
out:
    r->a[7] += 4u;
    return;

l0488:
    wr32(m, a4 + 0x00C6u, rd32(m, a4 + 0x00C6u) + 0x2000u); /* 0x0C0488 */
    d0 = rd32(m, a4 + 0x00C2u);                      /* 0x0C0490 */
    r->d[0] = d0;
    wr32(m, a4 + 0x00A0u, rd32(m, a4 + 0x00A0u) + d0); /* 0x0C0494 add.l */
    d0 = rd32(m, a4 + 0x00C6u);                      /* 0x0C0498 */
    r->d[0] = d0;
    wr32(m, a4 + 0x00A4u, rd32(m, a4 + 0x00A4u) + d0); /* 0x0C049C add.l */
    r->a[7] += 4u;                                   /* 0x0C04A0 rts */
}

/* 0x000C58 (not translated yet): append one draw block to the 0x30-entry queue
 * at 0x417242/0x417240. The args follow the jsr: 4(SP) = block, 8(SP) = type
 * word, 0xC(SP) = height word. D0 = 0, or 0xFFFFFFFF when the queue is full.
 * D1, D2, A0 and A2 are saved and restored. */
static void Sub_C58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[7] + 4u);             /* 0x000C64 movea.l $8(a6),a0 */
    uint32_t d0 = rd32(m, r->a[7] + 8u);             /* 0x000C68 move.l $c(a6),d0 */
    uint32_t d1 = rd32(m, r->a[7] + 12u);            /* 0x000C6C move.l $10(a6),d1 */
    uint16_t d2 = rd16(m, 0x00417240u);              /* 0x000C70 */

    if ((int16_t)d2 >= 0x0030) {                     /* 0x000C76 bge 0x000CAC */
        r->d[0] = 0xFFFFFFFFu;                       /* 0x000CAC moveq #$ff,d0 */
    } else {
        uint32_t a2 = 0x00416000u + (uint32_t)(uint16_t)(d2 << 3); /* 0x000C7C..84 */

        wr16(m, a2, (uint16_t)d1);                   /* 0x000C86 move.w d1,(a2) */
        wr32(m, a2 + 2u, a0);                        /* 0x000C88 */
        wr16(m, a2 + 6u, (uint16_t)d0);              /* 0x000C8C */
        wr16(m, 0x00417242u, 0x0002u);               /* 0x000C90 */
        wr16(m, 0x00417240u, (uint16_t)(d2 + 1u));   /* 0x000C98 */
        r->d[0] = 0u;                                /* 0x000C9E moveq #$0,d0 */
    }
    r->a[7] += 4u;                                   /* 0x000CAA rts */
}

/* 0x0C25F6..0x0C2604 / 0x0C2632..0x0C2648: one faded sample, D1 = value,
 * D0 = 0xFF - value, D1 *= D5, D1 >>= 7 (32-bit), D0 += D1.w. */
static uint16_t fade(uint16_t v, uint16_t d5)
{
    int32_t t = ((int32_t)0x00FF - (int32_t)v) * (int32_t)(int16_t)d5;

    return (uint16_t)(v + (uint16_t)(t >> 7));
}

/* 0x0C2634 / 0x0C2652 / 0x0C26AE / 0x0C26C0: D0 = (D1 * D7) >> 5 with a
 * signed 16x16 product and a 32-bit arithmetic shift. */
static uint16_t slant(uint16_t k, uint32_t d7)
{
    int32_t t = (int32_t)(int16_t)k * (int32_t)(int16_t)(uint16_t)d7;

    return (uint16_t)(t >> 5);
}

/* 0x0C25A6: HUD strip for the object at A4 (text of src/ea_0C25A6.c). The
 * fade counter +0x858 is read back after its decrement, exactly as the ROM
 * does: with A4 pointing outside Work RAM the store is dropped and the ROM's
 * `move.w $858(a4),d5` sees the untouched word. */
static void sub_c25a6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1];

    if (rd16(m, a4 + 0x0002u) == 0u)                 /* 0x0C25A6 beq 0x0C25A4 */
        goto done;                                   /* bare rts, nothing changes */
    if (rd32(m, a4 + 0x0052u) == 0u)                 /* 0x0C25AC beq 0x0C25A4 */
        goto done;

    a0 = a4 + 0x085Au;                               /* 0x0C25B2 lea.l $85a(a4),a0 */
    a1 = 0x000C26FAu;                                /* 0x0C25B6 lea.l $c26fa(pc),a1 */
    d0 = set_word(d0, rd16(m, a4 + 0x004Eu));        /* 0x0C25BA move.w $4e(a4),d0 */
    a1 += 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x0C25BE */
    /* 0x0C25C2 movea.l (a1)+,a1: with the row taken from and written to A1 the
     * post-increment is lost, so A1 becomes the record pointer itself. */
    a1 = rd32(m, a1);

    d7 = set_word(d7, (uint16_t)(rd16(m, a5 + 0x1C2Eu) & 0x003Fu)); /* 0x0C25C4 */
    if (((uint8_t)d7 & 0x20u) != 0u) {               /* 0x0C25CC btst.b #5,d7 */
        d7 = set_word(d7, (uint16_t)(0u - (uint16_t)((uint16_t)d7 & 0x001Fu)));
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 0x0020u)); /* 0x0C25D8 */
    }

    a0 += 4u;                                        /* 0x0C25DC addq.w #4,a0 */
    a1 += 4u;                                        /* 0x0C25DE addq.w #4,a1 */

    if (rd16(m, a4 + 0x0858u) == 0u)                 /* 0x0C25E0 beq 0x0C2670 */
        goto copy;
    {
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x0858u) - 1u);

        wr16(m, a4 + 0x0858u, w);                    /* 0x0C25E8 subq.w #1 */
        if (w == 0u)                                 /* 0x0C25EC beq 0x0C2670 */
            goto copy;

        /* ---- 0x0C25F0: fade the 30 records towards white --------------- */
        d5 = set_word(d5, rd16(m, a4 + 0x0858u));    /* 0x0C25F0 re-read */
        d6 = 0x001Du;                                /* 0x0C25F4 moveq #$1d,d6 */
        do {
            d0 = set_word(d0, rd16(m, a1));          /* 0x0C25F6 move.w (a1)+,d0 */
            a1 += 2u;
            d0 = set_word(d0, fade((uint16_t)d0, (uint16_t)d5)); /* 0x0C25F8..04 */
            wr16(m, a0, (uint16_t)d0);               /* 0x0C2604 move.w d0,(a0)+ */
            a0 += 2u;
            for (unsigned i = 0; i < 3u; i++) {      /* 0x0C2606..0x0C262C */
                d0 = 0u;                             /* 0x0C2606 moveq #$0,d0 */
                d1 = 0u;                             /* 0x0C2608 moveq #$0,d1 */
                d0 = set_word(d0, rd8(m, a1));       /* 0x0C260A move.b (a1)+,d0 */
                a1 += 1u;
                d0 = set_word(d0, fade((uint16_t)d0, (uint16_t)d5));
                wr8(m, a0, (uint8_t)d0);             /* 0x0C2618 move.b d0,(a0)+ */
                a0 += 1u;
            }
            d6 = (uint16_t)(d6 - 1u);                /* 0x0C262E dbra d6 */
        } while (d6 != 0xFFFFu);
    }
    /* 0x0C2632: the two slant samples, faded as well */
    d0 = set_word(0u, slant(0x00D8u, d7));           /* 0x0C2632..0x0C263C */
    d0 = set_word(d0, fade((uint16_t)d0, (uint16_t)d5));
    wr16(m, a0, (uint16_t)d0);                       /* 0x0C264A */
    a0 += 2u;
    d1 = 0u;                                         /* 0x0C264C..0x0C264E */
    d0 = set_word(0u, slant(0x0038u, d7));           /* 0x0C2650..0x0C265A */
    d0 = set_word(d0, fade((uint16_t)d0, (uint16_t)d5));
    wr8(m, a0, (uint8_t)d0);                         /* 0x0C2668 move.b d0,(a0)+ */
    a0 += 1u;
    wr8(m, a0, 0u);                                  /* 0x0C266A clr.b (a0)+ */
    a0 += 1u;
    goto queue;                                      /* 0x0C266C bra.w 0x0C26CE */

copy:                                                /* 0x0C2670 */
    for (unsigned i = 0; i < 30u; i++) {             /* move.l (a1)+,(a0)+ */
        wr32(m, a0, rd32(m, a1));
        a1 += 4u;
        a0 += 4u;
    }
    /* 0x0C26AC: the slant samples without any fading */
    d0 = set_word(0u, slant(0x00D8u, d7));           /* 0x0C26AC..0x0C26B6 */
    wr16(m, a0, (uint16_t)d0);                       /* 0x0C26B8 */
    a0 += 2u;
    d1 = 0u;                                         /* 0x0C26BA..0x0C26BC */
    d0 = set_word(0u, slant(0x0038u, d7));           /* 0x0C26BE..0x0C26C8 */
    wr8(m, a0, (uint8_t)d0);                         /* 0x0C26CA */
    a0 += 1u;
    wr8(m, a0, 0u);                                  /* 0x0C26CC clr.b (a0)+ */
    a0 += 1u;

queue:                                               /* 0x0C26CE */
    a1 = a4 + 0x085Au;                               /* 0x0C26CE lea.l $85a(a4),a1 */
    d1 = 0x00005000u;                                /* 0x0C26D2 move.l #$5000,d1 */
    if (rd16(m, a4 + 0x0004u) != 0u)                 /* 0x0C26D8 beq 0x0C26E4 */
        d1 = 0x00005080u;                            /* 0x0C26DE move.l #$5080,d1 */
    push_long(m, r, 0x00000020u);                    /* 0x0C26E4 move.l #$20,-(a7) */
    push_long(m, r, d1);                             /* 0x0C26EA move.l d1,-(a7) */
    push_long(m, r, a1);                             /* 0x0C26EC move.l a1,-(a7) */
    push_long(m, r, 0x0C26F4u);                      /* 0x0C26EE jsr $c58 */
    Sub_C58(m, r);
    d0 = r->d[0];
    r->a[7] += 12u;                                  /* 0x0C26F4 lea.l $c(a7),a7 */

done:                                                /* 0x0C25A4 / 0x0C26F8 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;
}


/* 0x0C2416: HUD strip (0x0C25A6) and the sprite emission for the current
 * anim frame (sprite RAM via 0x2F3A / 0x34A0). */
static void h_0C2416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a1, script;
    uint16_t w;

    push_long(m, r, 0x0C241Au);                      /* 0x0C2416 bsr $c25a6 */
    sub_c25a6(m, r);
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];

    wr16(m, a4 + 0x0846u, 0u);                       /* 0x0C241A clr.w */
    w = rd16(m, a4 + 0x0070u);                       /* 0x0C241E */
    if ((int16_t)w >= 0)                             /* 0x0C2422 bmi */
        wr16(m, a4 + 0x0070u, (uint16_t)(w - 1u));   /* 0x0C2424 subq.w */

    if (rd16(m, a4 + 0x0080u) == 0u)                 /* 0x0C242C beq.w 0x0C24CC */
        goto l24cc;
    script = rd32(m, a4 + 0x009Cu);
    if ((rd32(m, script + 0x0020u) & 0x00400000u) == 0u) /* 0x0C2430 bftst {9:1} */
        goto l24cc;
    if ((int16_t)rd16(m, script + 0x002Eu) >= 0)     /* 0x0C2446 bpl 0x0C2462 */
        goto l2462;
    if ((int16_t)rd16(m, a4 + 0x0070u) < 0)          /* 0x0C244C bmi.w */
        goto l24cc;
    wr16(m, a4 + 0x082Cu, rd16(m, a4 + 0x00BAu));    /* 0x0C2450 */
    wr16(m, a4 + 0x082Eu, rd16(m, a4 + 0x00BEu));    /* 0x0C2456 */
    wr16(m, a4 + 0x0070u, 0xFFFFu);                  /* 0x0C245C */

l2462:
    a1 = rd32(m, script + 0x002Au);                  /* 0x0C2462 */
    d1 = set_word(d1, rd16(m, a1));                  /* 0x0C246A move.w (a1)+,d1 */
    a1 += 2u;
    if ((uint16_t)d1 != 0u) {                        /* 0x0C246C beq 0x0C2484 */
        uint32_t t = (uint16_t)rd16(m, a5 - 0x785Eu);
        t = (uint16_t)((t << 8) | (t >> 8));         /* 0x0C2472 rol.w #8 */
        t = (uint16_t)t * (uint16_t)d1;              /* 0x0C2474 mulu.w d1,d0 */
        t = (t << 16) | (t >> 16);                   /* 0x0C2476 swap */
        d0 = set_word(d0, (uint16_t)(t << 3));       /* 0x0C2478 lsl.w #3 */
        if ((int32_t)rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d0) <= 0) /* 0x0C247A */
            goto l24cc;
        a1 += (uint32_t)(int32_t)(int16_t)d0;        /* 0x0C2482 adda.w */
    }
    d0 = set_word(d0, rd16(m, a4 + 0x0004u));        /* 0x0C2484 */
    a1 = rd32(m, a1 + 4u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0); /* 0x0C2488 */
    r->a[1] = a1;
    d1 = set_word(d1, rd16(m, a4 + 0x082Eu));        /* 0x0C248C */
    d0 = set_word(d0, rd16(m, a4 + 0x082Cu));        /* 0x0C2490 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0C249Au);                      /* 0x0C2494 jsr $bde8c */
    Sub_BDE8C(m, r, a5, &r->d[0], &r->d[1], &r->a[0]);
    d0 = r->d[0];
    d1 = r->d[1];

    d3 = set_word(d3, rd16(m, a1 + 2u * (uint16_t)d0)); /* 0x0C249A */
    d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x082Cu) - rd16(m, a5 + 0x1BC8u)));
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 0x00A0u)); /* 0x0C24A6 subi.w */
    d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1)); /* 0x0C24AA asr.w */
    push_word(m, r, (uint16_t)d3);                   /* 0x0C24AC */
    push_long(m, r, 0x0C24B4u);                      /* 0x0C24AE jsr $2f3a */
    (void)snd_2F3A(m, r);
    r->a[7] += 2u;                                   /* 0x0C24B4 addq.l #2 */
    if ((int16_t)rd16(m, script + 0x0030u) < 0) {    /* 0x0C24B6 bpl */
        push_word(m, r, (uint16_t)d2);               /* 0x0C24C0 */
        push_word(m, r, (uint16_t)d3);               /* 0x0C24C2 */
        push_long(m, r, 0x0C24CAu);                  /* 0x0C24C4 jsr $34a0 */
        Sub_34A0(m, r, a5);
        r->a[7] += 4u;                               /* 0x0C24CA */
    }

l24cc:
    wr16(m, a4 + 0x0830u, rd16(m, a4 + 0x0080u));    /* 0x0C24CC */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] += 4u;                                   /* 0x0C24D2 rts */
}

/* 0x14FD52: hand the argument object to the first free slot of the 8-entry
 * ring at A5+0x4DCA whose 0x150172 overlap test fails. */
static void h_14FD52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[7] + 4u);             /* 0x14FD52 movea.l $4(a7),a0 */
    uint32_t a1 = r->a[5] + 0x4DCAu;                 /* 0x14FD56 */
    uint16_t d3 = 7u;                                /* 0x14FD5A */
    uint32_t a4 = r->a[4];

    r->a[0] = a0;
    for (;;) {
        uint32_t slot = rd32(m, a1);                 /* 0x14FD5E tst.l (a1) */
        if (slot == 0u)                              /* 0x14FD60 beq 0x14FD84 */
            goto next;
        a4 = slot;                                   /* 0x14FD64 movea.l (a1),a4 */
        r->a[4] = a4;
        r->d[0] = 0u;                                /* 0x14FD66 moveq #0,d0 */
        push_long(m, r, 0x14FD6Cu);                  /* 0x14FD68 bsr $150172 */
        Ea_150172(m, r);
        if ((uint16_t)r->d[0] == 0u)                 /* 0x14FD6E beq 0x14FD84 */
            goto next;
        wr32(m, a4 + 0x00D4u, a0);                   /* 0x14FD72 move.l a0,$d4(a4) */
        wr16(m, a4 + 0x0056u, 0u);                   /* 0x14FD76 move.w #$0,$56(a4) */
        wr32(m, a1, 0u);                             /* 0x14FD7C move.l #$0,(a1) */
        break;                                       /* 0x14FD82 bra 0x14FD8E */

    next:
        a1 += 4u;                                    /* 0x14FD84 lea.l $4(a1),a1 */
        if (d3 == 0u) {                              /* 0x14FD88 dbra d3 */
            r->d[0] = set_word(r->d[0], 0u);         /* 0x14FD8C moveq #$0,d0 */
            break;
        }
        d3 = (uint16_t)(d3 - 1u);
    }
    r->a[7] += 4u;                                   /* 0x14FD8E rts */
}

/* 0x0C2706: run the script record's +0xC 0x1000 hook. */
static void h_0C2706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, rd32(m, a4 + 0x0072u));    /* 0x0C2706 ([$72,a4]) */
    uint32_t sp;

    r->a[0] = a0;
    if ((rd32(m, a0 + 0x000Cu) & 0x1000u) == 0u) {   /* 0x0C2716 beq 0x0C272A */
        r->a[7] += 4u;
        return;
    }
    sp = r->a[7];
    r->a[7] = sp - 24u;                              /* 0x0C2718 movem.l */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[1]);
    wr32(m, r->a[7] + 20u, a4);
    push_long(m, r, a4);                             /* 0x0C271C move.l a4,-(a7) */
    push_long(m, r, 0x0C2724u);                      /* 0x0C271E jsr $14fd52 */
    h_14FD52(m, r);
    r->a[7] += 4u;                                   /* 0x0C2724 addq.w #$4,a7 */
    r->d[1] = rd32(m, r->a[7] + 0u);                 /* 0x0C2726 movem.l (a7)+ */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                               /* 0x0C272A rts */
}

/* 0x0C205A: clear the +0x814 fade word, then the camera block refresh that
 * Ea_0C2062 shares from 0x0C2080 (this entry always takes the bpl branch). */
static void h_0C205A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2, d3;
    uint32_t d0, d1;
    unsigned i;

    wr16(m, a4 + 0x0814u, 0u);                       /* 0x0C205A clr.w */

    d2 = rd16(m, a4 + 0x00A0u);                      /* 0x0C2080 */
    d3 = rd16(m, a4 + 0x00A4u);                      /* 0x0C2084 */
    for (i = 0; i < 2u; i++) {                       /* 0x0C2088..0x0C20C4 */
        uint32_t src = (i == 0u) ? 0xE6u : 0xEEu;
        uint32_t dst = (i == 0u) ? 0x816u : 0x81Eu;

        d0 = rd32(m, a4 + src);
        d1 = rd32(m, a4 + src + 4u);
        d0 = (d0 & 0xFFFF0000u) | ((d0 + d2) & 0xFFFFu);
        d1 = (d1 & 0xFFFF0000u) | ((d1 + d3) & 0xFFFFu);
        d0 = (d0 << 16) | (d0 >> 16);
        d1 = (d1 << 16) | (d1 >> 16);
        d0 = (d0 & 0xFFFF0000u) | ((d0 + d2) & 0xFFFFu);
        d1 = (d1 & 0xFFFF0000u) | ((d1 + d3) & 0xFFFFu);
        d0 = (d0 << 16) | (d0 >> 16);
        d1 = (d1 << 16) | (d1 >> 16);
        wr32(m, a4 + dst, d0);
        wr32(m, a4 + dst + 4u, d1);
    }
    wr16(m, a4 + 0x0826u, 0u);                       /* 0x0C20C8 */
    wr32(m, a4 + 0x005Au, 0u);                       /* 0x0C20CC */
    wr8(m, a4 + 0x0828u, 0u);                        /* 0x0C20D0 clr.b */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)d3;
    r->a[7] += 4u;                                   /* 0x0C20D4 rts */
}

/* 0x0C38D4: when the state record at *(A4+0xAE) has bit 0x800 in its +0xC
 * word, drop the object's +0x56 field. */
static void sub_c38d4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];

    d0 = rd32(m, rd32(m, a4 + 0x00AEu) + 0x000Cu);   /* 0x0C38D4 move.l ([$ae,a4],$c),d0 */
    r->d[0] = d0;
    d0 &= 0x0800u;                                   /* 0x0C38DC andi.l #$800 */
    if (d0 == 0u) {                                  /* 0x0C38E2 beq 0x0C38E8 */
        r->a[7] += 4u;
        return;
    }
    wr32(m, a4 + 0x0056u, 0u);                       /* 0x0C38E4 clr.l $56(a4) */
    r->a[7] += 4u;                                   /* 0x0C38E8 rts */
}

int Ea_0C3880(const f3mem_t *m, f3regs_t *r)
{
    uint32_t e = r->a[7];
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x0C3886u);                      /* 0x0C3880 jsr $bfa38.l */
    Ea_0BFA38(m, r);
    push_long(m, r, 0x0C388Cu);                      /* 0x0C3886 jsr $c00a2.l */
    Ea_0C00A2(m, r);
    push_long(m, r, 0x0C3892u);                      /* 0x0C388C jsr $c05a2.l */
    Ea_0C05A2(m, r);
    push_long(m, r, 0x0C3898u);                      /* 0x0C3892 jsr $c03cc.l */
    h_0C03CC(m, r);
    push_long(m, r, 0x0C389Eu);                      /* 0x0C3898 jsr $bfa96.l */
    Ea_0BFA96(m, r);
    push_long(m, r, 0x0C38A4u);                      /* 0x0C389E jsr $c0196.l */
    h_0C0196(m, r);

    a4 = r->a[4];
    wr32(m, a4 + 0x00C2u, 0u);                       /* 0x0C38A4 clr.l $c2(a4) */
    wr32(m, a4 + 0x00C6u, 0u);                       /* 0x0C38A8 clr.l $c6(a4) */

    push_long(m, r, 0x0C38B2u);                      /* 0x0C38AC jsr $c2390.l */
    Ea_0C2390(m, r);
    push_long(m, r, 0x0C38B8u);                      /* 0x0C38B2 jsr $c1a8c.l */
    h_0C1A8C(m, r);
    push_long(m, r, 0x0C38BEu);                      /* 0x0C38B8 jsr $c205a.l */
    h_0C205A(m, r);
    push_long(m, r, 0x0C38C2u);                      /* 0x0C38BE bsr.w $c38d4 */
    sub_c38d4(m, r);
    push_long(m, r, 0x0C38C8u);                      /* 0x0C38C2 jsr $c2416.l */
    h_0C2416(m, r);
    push_long(m, r, 0x0C38CEu);                      /* 0x0C38C8 jsr $c2706.l */
    h_0C2706(m, r);

    /* 0x0C38CE jmp $c24d4.l: the tail target returns straight to our caller. */
    push_long(m, r, rd32(m, e));
    Ea_0C24D4(m, r);
    r->a[7] = e + 4u;
    return 0;
}
