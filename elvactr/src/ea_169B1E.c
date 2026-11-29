/* ROM 0x169B1E: start the "camera follow" state of object A4 — set +0xAC = 1,
 * play sound 0x57 once, clear +0x56, select sprite group +0x4E = 2, then aim
 * the object's screen X (+0x4A) at the A5+0x1BC6 origin +0x74 and pick the
 * horizontal speed +0x68 (0x50000 right, -0x50000 right after the origin).
 *
 *   169B1E  move.w #$1,$ac(a4)
 *   169B24  bsr.w $169baa
 *   169B28  move.w #$ffff,$56(a4) ; move.w #$2,$4e(a4)
 *   169B34  d0 = $1bc6(a5) + $74 - $4a(a4) ; blt $169b54
 *   169B42  $68(a4) = $50000 ; $4a(a4) = $1bc6(a5) ; bra $169b68 (rts)
 *   169B54  $68(a4) = $fffb0000 ; $4a(a4) = $1bc6(a5) + $10f
 *   169B68  rts */
#include "ea_auto.h"

/* ROM 0x03706: derive the "volume" byte A5-0x7E18 from the master volume
 * A5-0x7F2A and the ramp state A5-0x7E1C/A5-0x7E1A. Saves D0.
 * (Same verified helper as in ea_002F3A.c.) */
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

/* ROM 0x002F3A (not accepted yet): queue sound id (the word argument at
 * 4(SP)) into the 1 KiB DPRAM ring at 0xC00000. The record table at A5-0x7EB4
 * gives the sound record; its first byte selects one of five handlers at
 * 0x2F84 (+0x0A, +0xA0, +0xF6, +0x19A, +0x1B0), which push command blocks
 * through 0x2E8C and write the per-voice shadow bytes at A5-0x7EAC/A5-0x6152.
 * The ring index at 0xC00480 becomes the new index doubled. Returns -1 for a
 * handler this file does not have. (Verified bit-exact in ea_002F3A.c.) */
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

/* ROM 0x169BAA: play sound 0x57 the first time (A5+0x4DFC not positive yet),
 * then bump A5+0x4DFC. Entered by bsr, so it pops its own return address. */
static int Sub_169BAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc = 0;

    if ((int16_t)rd16(m, a5 + 0x4DFCu) <= 0) {     /* 0x169BAA tst.w ; bgt */
        push_word(m, r, 0x0057u);                  /* 0x169BB0 move.w #$57,-(a7) */
        push_long(m, r, 0x169BBAu);                /* 0x169BB4 jsr $2f3a.l */
        rc = Sub_2F3A(m, r);
        r->a[7] += 2u;                             /* 0x169BBA addq.l #$2,a7 */
    }
    wr16(m, a5 + 0x4DFCu, (uint16_t)(rd16(m, a5 + 0x4DFCu) + 1u)); /* 0x169BBC */
    r->a[7] += 4u;                                 /* 0x169BC0 rts */
    return rc;
}

int Ea_169B1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t lo;
    int rc = 0, undec;

    wr16(m, a4 + 0x00ACu, 0x0001u);                /* 0x169B1E move.w #$1 */
    push_long(m, r, 0x169B28u);                    /* 0x169B24 bsr.w $169baa */
    undec = Sub_169BAA(m, r);
    if (undec < 0)
        rc = -1;

    wr16(m, a4 + 0x0056u, 0xFFFFu);                /* 0x169B28 move.w #$ffff */
    wr16(m, a4 + 0x004Eu, 0x0002u);                /* 0x169B2E move.w #$2 */

    /* 0x169B34..0x169B40: D0.w = (A5+0x1BC6 + 0x74) - A4+0x4A */
    lo = (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0x0074u);
    r->d[0] = set_word(r->d[0], lo);
    lo = (uint16_t)(lo - rd16(m, a4 + 0x004Au));
    r->d[0] = set_word(r->d[0], lo);

    if ((int16_t)lo < 0) {                         /* 0x169B40 blt.b $169b54 */
        wr32(m, a4 + 0x0068u, 0xFFFB0000u);        /* 0x169B54 move.l #$fffb0000 */
        lo = (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0x010Fu); /* 0x169B5C addi.w #$10f */
        r->d[0] = set_word(r->d[0], lo);
        wr16(m, a4 + 0x004Au, lo);                 /* 0x169B64 move.w d0,$4a(a4) */
    } else {
        wr32(m, a4 + 0x0068u, 0x00050000u);        /* 0x169B42 move.l #$50000 */
        lo = rd16(m, a5 + 0x1BC6u);                /* 0x169B4A move.w $1bc6(a5),d0 */
        r->d[0] = set_word(r->d[0], lo);
        wr16(m, a4 + 0x004Au, lo);                 /* 0x169B4E move.w d0,$4a(a4) */
    }

    r->a[7] += 4u;                                 /* 0x169B68 rts */
    return rc;
}
