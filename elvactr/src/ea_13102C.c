/* ROM 0x13102C: the stage-transition wipe. Writes the palette, clears the
 * interrupt/particle state, then steps a scripted sequence of playfield rows
 * (one frame delay per step, sound cue 0x16 on the negative steps), and once
 * the delay table returns 0 it assembles the scene for 256 frames with
 * palette cycling, tiles, raster bands, a "beam" sprite and an 0xA0-slot
 * particle system, finally restoring the rows. Each trap #5 yields a frame.
 *
 * The capture pairs run entry -> 0x1311B6 (the first trap #5, SP balanced back
 * to the entry value), so what is verified is 0x13102C..0x1311B6 one frame
 * deep: the palette store, 0x131A92, the 0x34E8 step delay, the row fills of
 * either sign branch and the three tick calls (0x131512, 0x131ACA, 0x131C10).
 * The translation returns at that trap; the 0x1311BC / 0x13125E / 0x131296
 * tail (the 256-frame scene and the final row restore) is transcribed after
 * it but no capture reaches it. */
#include "ea_auto.h"

#define EA_ODD    0x7EC2u   /* A5-0x7EC2: non-zero on the second interlace field */

/* Full-format indexed EAs (mode 011 with bit 8 set, base displacement word)
 * used by the tables below; the PC base is the address of the extension
 * word, which follows the 2-byte opcode:
 *   303b 0320 0548 at 0x13104A (ext 0x13104C) -> 0x131594  (step delays)
 *   4abb 0520 00ae at 0x13154A (ext 0x13154C) -> 0x1315FA  (beam sprite longs)
 *   323b 0456     at 0x13155E (ext 0x131560, brief) -> 0x1315B6 (beam x)
 *   343b 0450     at 0x131566 (ext 0x131568, brief) -> 0x1315B8 (beam y) */
#define EA_STEP_TBL   0x00131594u
#define EA_BEAM_SPR   0x001315FAu
#define EA_BEAM_X     0x001315B6u
#define EA_BEAM_Y     0x001315B8u
#define EA_PAL_TBL    0x00131664u
#define EA_ROW_TBL    0x001318C8u
#define EA_SPR_TBL    0x00131CD6u

/* ROM 0x03706: derive the "volume" byte A5-0x7E18 from the master volume
 * A5-0x7F2A and the ramp state A5-0x7E1C/A5-0x7E1A. Saves D0. */
static void ea_13102C_vol(const f3mem_t *m, f3regs_t *r)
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
static void ea_13102C_blk(const f3mem_t *m, f3regs_t *r, uint32_t ret,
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
static int ea_13102C_snd(const f3mem_t *m, f3regs_t *r)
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
                ea_13102C_blk(m, r, 0x0012FA6Cu, 3u, b);   /* 0x002F9C */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FAA */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FAE */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FB2 */
                ea_13102C_vol(m, r);               /* 0x002FB8 bsr $3706 */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                ea_13102C_blk(m, r, 0x0012FCA6u, 4u, b);   /* 0x002FBC */
            } else {                               /* 0x002FD0: voice off */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                d0 &= 0x007Fu;                     /* 0x002FD0 andi.b #$7f */
                wr8(m, a5 - 0x7EACu + d0, snd);    /* 0x002FD8 */
                b[0] = 0x81u; b[1] = snd;
                ea_13102C_blk(m, r, 0x0012FDE8u, 3u, b);   /* 0x002FDE */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FEC */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FF0 */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FF4 */
                ea_13102C_vol(m, r);               /* 0x002FFA */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                ea_13102C_blk(m, r, 0x0013000Cu, 4u, b);   /* 0x002FFE */
                b[1] = (uint8_t)d0;                /* 0x003018 move.b d2,(a2)+ */
                ea_13102C_blk(m, r, 0x0013001Eu, 4u, b);   /* 0x003010 */
            }
            break;
        case 0x00A0u:                              /* 0x003024: voice on, cmd 0x88 */
        {
            uint8_t b[4];
            const uint8_t snd = (uint8_t)rd8(m, a0);
            d0 = (uint16_t)(snd & 0x7Fu);          /* 0x003028 */
            wr8(m, a5 - 0x7EACu + d0, snd);        /* 0x003030 */
            b[0] = 0x81u; b[1] = snd;
            ea_13102C_blk(m, r, 0x0013030Eu, 3u, b);       /* 0x003034 */
            wr16(m, a5 - 0x7E1Cu, 0u);             /* 0x003042 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x003046 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x00304A */
            ea_13102C_vol(m, r);                   /* 0x003050 */
            b[0] = 0x86u; b[1] = snd;
            b[2] = rd8(m, a5 - 0x7E18u);
            ea_13102C_blk(m, r, 0x0013033Eu, 4u, b);       /* 0x003054 */
            b[0] = 0x88u; b[1] = rd8(m, a0 + 2u);
            ea_13102C_blk(m, r, 0x00130340u, 4u, b);       /* 0x003066 */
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
                    ea_13102C_blk(m, r, 0x0013035Eu, 5u, b); /* 0x0030A4 */
                }
            }
            b[0] = 0x8Du; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 3u);
            b[4] = rd8(m, a0 + 4u);
            ea_13102C_blk(m, r, 0x00130374u, 6u, b);   /* 0x0030B8 */
            wr16(m, a5 - 0x7E1Cu, 0xFFFFu);        /* 0x0030D2 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x0030D8 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x0030DC */
            ea_13102C_vol(m, r);                   /* 0x0030E2 */
            b[0] = 0x8Eu; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 5u);
            b[4] = rd8(m, a5 - 0x7E18u);
            ea_13102C_blk(m, r, 0x001303A6u, 6u, b);   /* 0x0030E6 */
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

/* Store `cnt`+1 copies of `val` into the row at fwd (or, on the second field,
 * backwards from back). dbra leaves D1 = 0xFFFF and the row pointer in A0. */
static void ea_fill(const f3mem_t *m, f3regs_t *r, uint32_t fwd, uint32_t back,
                    uint16_t val, uint16_t cnt)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    unsigned n = (unsigned)(uint16_t)(cnt + 1u);

    if (rd16(m, a5 - EA_ODD) == 0u) {
        a0 = fwd;
        for (unsigned i = 0; i < n; i++) {         /* move.w d2,(a0)+ ; dbra */
            wr16(m, a0, val);
            a0 += 2u;
        }
    } else {
        a0 = back;
        for (unsigned i = 0; i < n; i++) {         /* move.w d2,-(a0) ; dbra */
            a0 -= 2u;
            wr16(m, a0, val);
        }
    }
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->d[2] = set_word(r->d[2], val);
    r->a[0] = a0;
}

/* 0x131A92: reset the beam/particle counters and clear the 0xA0 particle
 * slots at A5-0x4F70 (0x20 bytes each). No registers are saved. */
static void ea_13102C_init(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    wr16(m, a5 + 0x34EEu, 0u);                     /* 0x131A92 */
    wr16(m, a5 + 0x34F0u, 0u);
    wr16(m, a5 + 0x34F2u, 0xFFFFu);
    wr16(m, a5 + 0x34F4u, 1u);
    wr16(m, a5 + 0x34F6u, 2u);
    wr16(m, a5 + 0x34F8u, 3u);
    a0 = a5 - 0x4F70u;                             /* 0x131AB6 lea.l -$4f70(a5) */
    r->d[0] = 0x00000020u;                         /* 0x131ABA moveq #$20 */
    r->d[1] = set_word(r->d[1], 0x009Fu);          /* 0x131ABC */
    do {                                           /* 0x131AC0 clr.w (a0) */
        wr16(m, a0, 0u);
        a0 += r->d[0];                             /* 0x131AC2 adda.l d0,a0 */
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));
    } while ((int16_t)(uint16_t)r->d[1] >= 0);     /* 0x131AC4 dbra d1 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[0] = a0;
}


/* 0x131C10: move the live particles (+0x08/+0x0C by their velocities
 * +0x10/+0x14, the vertical one accelerating by 0x4000) and retire them once
 * their x passes 0x140. */
static void ea_13102C_move(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x4F70u;                    /* 0x131C10 */
    uint32_t d0 = 0x20u;                           /* 0x131C14 moveq #$20 */
    uint16_t d1 = 0x009Fu;                         /* 0x131C16 */
    uint16_t d2 = 0x0140u, d3 = 2u, d4 = 2u;       /* 0x131C1A..0x131C22 */
    uint32_t d5 = 0x00004000u;                     /* 0x131C26 */
    uint32_t d7 = r->d[7];
    uint16_t d6 = (uint16_t)r->d[6];

    do {                                           /* 0x131C2C slot scan */
        d6 = rd16(m, a0);                          /* 0x131C2C move.w (a0),d6 */
        if (d6 == 0u)                              /* 0x131C2E beq 0x131C6C */
            goto next;
        if (!((int16_t)d2 > (int16_t)rd16(m, a0 + 8u))) { /* 0x131C32 cmp.w ; bgt */
            wr16(m, a0, 0u);                       /* 0x131C3A clr.w (a0) */
            goto next;
        }
        {
            uint16_t c = (uint16_t)(rd16(m, a0 + 4u) - 1u);
            wr16(m, a0 + 4u, c);                   /* 0x131C40 subq.w #1 */
            if ((int16_t)c <= 0) {                 /* 0x131C44 bgt */
                wr16(m, a0 + 4u, d3);              /* 0x131C48 */
                {
                    uint16_t p = (uint16_t)(rd16(m, a0 + 2u) - 1u);
                    wr16(m, a0 + 2u, p);           /* 0x131C4C */
                    if ((int16_t)p < 0)            /* 0x131C50 bpl */
                        wr16(m, a0 + 2u, d4);      /* 0x131C54 */
                }
            }
        }
        d7 = rd32(m, a0 + 0x10u);                  /* 0x131C58 */
        wr32(m, a0 + 8u, rd32(m, a0 + 8u) + d7);   /* 0x131C5C add.l d7,$8(a0) */
        d7 = rd32(m, a0 + 0x14u);                  /* 0x131C60 */
        wr32(m, a0 + 0x0Cu, rd32(m, a0 + 0x0Cu) + d7); /* 0x131C64 */
        wr32(m, a0 + 0x14u, rd32(m, a0 + 0x14u) + d5); /* 0x131C68 add.l d5,$14(a0) */
next:
        a0 += d0;                                  /* 0x131C6C adda.l d0,a0 */
        d1 = (uint16_t)(d1 - 1u);
    } while ((int16_t)d1 >= 0);                    /* 0x131C6E dbra d1 */
    r->d[0] = d0;                                  /* 0x131C14 moveq #$20,d0 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = d5;
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = d7;
    r->a[0] = a0;
}

/* 0x131C74: queue one sprite entry per live particle into queue
 * ($6(a0)&7): the sprite long comes from the table at 0x131CD6, indexed by
 * type*4+frame; the queue head at A5+0x1D00+4q is the full-format indexed
 * store `move.l a2,(d7.l)` at 0x131CCA. */
static void ea_13102C_queue(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x4F70u;                    /* 0x131C74 */
    uint32_t a1 = EA_SPR_TBL;                      /* 0x131C78 lea.l $131cd6(pc),a1 */
    uint32_t d0 = 0x20u;                           /* 0x131C7C moveq #$20 */
    uint16_t d1 = 0x009Fu;                         /* 0x131C7E */
    uint32_t d6 = 0u, d7 = 0u;
    uint32_t a2 = 0u;

    do {
        d6 = rd16(m, a0);                          /* 0x131C82 */
        if (d6 == 0u)                              /* 0x131C84 beq 0x131cce */
            goto next;
        d6 = (uint16_t)(d6 + d6);                  /* 0x131C88 */
        d6 = (uint16_t)(d6 + d6);                  /* 0x131C8A */
        d6 = (uint16_t)(d6 + rd16(m, a0 + 2u));    /* 0x131C8C add.w $2(a0),d6 */
        d7 = rd16(m, a0 + 6u) & 0x0007u;           /* 0x131C90/0x131C94 */
        a2 = a5 + 0x1CF0u + d7 * 2u;               /* 0x131C98/0x131C9C */
        if (rd16(m, a2) == 0u)                     /* 0x131CA0 beq 0x131cce */
            goto next;
        wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u)); /* 0x131CA4 subq.w #1,(a2) */
        d7 = a5 + 0x1D00u + d7 * 4u;               /* 0x131CA6/0x131CAA */
        a2 = rd32(m, d7);                          /* 0x131CB0 movea.l (a2),a2 */
        a2 -= 2u; wr16(m, a2, 0x0000u);            /* 0x131CB2 clr.w -(a2) */
        a2 -= 2u; wr16(m, a2, 0x0000u);
        a2 -= 2u; wr16(m, a2, 0x0106u);            /* 0x131CB6 */
        a2 -= 2u; wr16(m, a2, rd16(m, a0 + 0x0Cu)); /* 0x131CBA move.w $c(a0),-(a2) */
        a2 -= 2u; wr16(m, a2, rd16(m, a0 + 8u));   /* 0x131CBE move.w $8(a0),-(a2) */
        a2 -= 2u; wr16(m, a2, 0x0000u);
        a2 -= 2u; wr16(m, a2, 0x0000u);
        a2 -= 4u;
        wr32(m, a2, rd32(m, a1 + (uint32_t)(uint16_t)d6 * 4u)); /* 0x131CC6 */
        wr32(m, d7, a2);                           /* 0x131CCA move.l a2,(d7.l) */
next:
        a0 += d0;                                  /* 0x131CCE adda.l d0,a0 */
        d1 = (uint16_t)(d1 - 1u);
    } while ((int16_t)d1 >= 0);                    /* 0x131CD0 dbra d1 */
    r->d[0] = d0;                                  /* 0x131C7C moveq #$20,d0 */
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->d[6] = set_word(r->d[6], (uint16_t)d6);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
}

/* 0x13163E: copy the gradient palette for the current step (0x131664 plus
 * (0x34EC mod 10) longs) into palette RAM 0x441084. */
static void ea_13102C_pal(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    int32_t q, rem;
    int i;

    r->d[0] = 0u;                                  /* 0x13163E clr.l d0 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x34ECu)); /* 0x131640 */
    {
        int16_t v = (int16_t)(uint16_t)r->d[0];
        q = v / 10;                                /* 0x131644 divs.w #$a */
        rem = v % 10;
    }
    r->d[0] = ((uint32_t)(uint16_t)q << 16) | (uint16_t)rem; /* 0x131648 swap d0 */
    a0 = EA_PAL_TBL + (uint32_t)(int32_t)(int16_t)rem * 4u; /* 0x13164A */
    a1 = 0x00441084u;                              /* 0x131652 lea.l $441084.l,a1 */
    r->d[0] = set_word(r->d[0], 0x0009u);          /* 0x131658 move.w #$9,d0 */
    for (i = 0; i < 10; i++) {                     /* 0x131658 moveq/move.w #$9 ; dbra */
        wr32(m, a1, rd32(m, a0));
        a0 += 4u;
        a1 += 4u;
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);          /* dbra d0 */
    r->a[0] = a0;
    r->a[1] = a1;
}

/* 0x1316B4: the alternating playfield rows: even steps zero the 0x62A030 row
 * and light 0x62B430/0x62B630/0x627430, odd steps fill 0x62A030 with
 * 0x5000/0xB000 and 0x627430 with 0xF300. */
static void ea_13102C_step_rows(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x34ECu)); /* 0x1316B4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 2)); /* 0x1316B8 asr.w #2 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x0001u));      /* 0x1316BA */
    if ((uint16_t)r->d[0] != 0u) {                 /* 0x1316BE bne 0x131796 */
        uint16_t v = rd16(m, a5 - EA_ODD) != 0u ? 0xB000u : 0x5000u; /* 0x131796 */
        r->d[0] = set_word(r->d[0], v);            /* 0x13179E / 0x1317A6 */
        ea_fill(m, r, 0x0062A030u, 0x0062A1D0u, v, 0u);      /* 0x1317AA */
        ea_fill(m, r, 0x0062B430u, 0x0062B5D0u, 0x300Bu, 0u); /* 0x1317DA */
        ea_fill(m, r, 0x0062B630u, 0x0062B7D0u, 0x700Cu, 0u); /* 0x13180E */
        ea_fill(m, r, 0x00627430u, 0x006275D0u, 0xF300u, 0u); /* 0x131842 */
        return;
    }
    r->d[0] = set_word(r->d[0], 0x0000u);          /* 0x1316C2 move.w #$0,d0 */
    ea_fill(m, r, 0x0062A030u, 0x0062A1D0u, 0x0000u, 0u); /* 0x1316C6 */
    ea_fill(m, r, 0x0062B430u, 0x0062B5D0u, 0x300Bu, 0u); /* 0x1316F6 */
    ea_fill(m, r, 0x0062B630u, 0x0062B7D0u, 0x700Cu, 0u); /* 0x13172A */
    ea_fill(m, r, 0x00627430u, 0x006275D0u, 0x0300u, 0u); /* 0x13175E */
}

/* 0x131878: the 0x626230 text row, a word from the table at 0x1318C8
 * (index 0x34EC>>3, clamped to 0x10). Falls into 0x13188E. */
static void ea_13102C_text_row(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t idx, val;

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x34ECu)); /* 0x131878 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 3)); /* 0x13187C asr.w #3 */
    if ((uint16_t)r->d[0] > 0x0010u)               /* 0x13187E cmpi.w #$10 ; bls */
        r->d[0] = set_word(r->d[0], 0x0010u);      /* 0x131886 */
    idx = (uint16_t)r->d[0];
    val = rd16(m, EA_ROW_TBL + (uint32_t)idx * 2u); /* 0x13189C / 0x1318B8 */
    r->d[2] = set_word(r->d[2], val);
    r->d[1] = set_word(r->d[1], 0x0000u);
    if (rd16(m, a5 - EA_ODD) == 0u) {              /* 0x13188A tst.w ; bne */
        wr16(m, 0x00626230u, val);                 /* 0x131892/0x1318A4 */
        r->a[0] = 0x00626232u;
    } else {
        wr16(m, 0x006263CEu, val);                 /* 0x1318AE/0x1318C0 */
        r->a[0] = 0x006263CEu;
    }
    r->d[1] = set_word(r->d[1], 0xFFFFu);          /* dbra d1 */
}


int Ea_13102C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    wr32(m, 0x00441704u, 0x00F0F0F0u);             /* 0x13102C move.l #$f0f0f0 */

    push_long(m, r, 0x0013103Au);                  /* 0x131036 bsr.w $131a92 */
    ea_13102C_init(m, r);

    for (;;) {
        /* 0x13103A: step delay */
        {
            uint16_t c = (uint16_t)(rd16(m, a5 + 0x34E8u) - 1u);
            wr16(m, a5 + 0x34E8u, c);
            if ((int16_t)c > 0)                    /* 0x13103E bgt 0x1311aa */
                goto tick;
        }
        wr16(m, a5 + 0x34EAu, (uint16_t)(rd16(m, a5 + 0x34EAu) + 1u)); /* 0x131042 */
        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x34EAu));            /* 0x131046 */
        r->d[0] = set_word(r->d[0], rd16(m, EA_STEP_TBL +
                           (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2)));
                                                   /* 0x13104A */
        if ((int16_t)(uint16_t)r->d[0] < 0) {      /* 0x131052 bmi 0x1310fc */
            /* negative step: sound cue and the "flash" rows */
            push_word(m, r, 0x0016u);              /* 0x1310FC move.w #$16,-(a7) */
            push_long(m, r, 0x00131106u);          /* 0x131100 jsr $2f3a.l */
            if (ea_13102C_snd(m, r) < 0)
                return -1;
            r->a[7] += 2u;                         /* 0x131106 addq.l #2,a7 */
            ea_fill(m, r, 0x00626030u, 0x006261D0u, 0x0000u, 0u); /* 0x131108 */
            ea_fill(m, r, 0x0062B030u, 0x0062B1D0u, 0x1002u, 0u); /* 0x13113C */
            ea_fill(m, r, 0x0062B230u, 0x0062B3D0u, 0x3008u, 0u); /* 0x131170 */
            r->d[0] = set_word(r->d[0], (uint16_t)(0u - (uint16_t)r->d[0])); /* 0x1311A4 neg.w */
        } else {
            ea_fill(m, r, 0x00626030u, 0x006261D0u, 0x00FFu, 0u); /* 0x131056 */
            ea_fill(m, r, 0x0062B030u, 0x0062B1D0u, 0x3002u, 0u); /* 0x13108A */
            ea_fill(m, r, 0x0062B230u, 0x0062B3D0u, 0x1008u, 0u); /* 0x1310BE */
            if ((uint16_t)r->d[0] == 0u)           /* 0x1310F2 tst.w ; beq */
                goto assemble;
        }
        wr16(m, a5 + 0x34E8u, (uint16_t)r->d[0]);  /* 0x1311A6 */
tick:
        push_long(m, r, 0x001311AEu);              /* 0x1311AA bsr.w $131512 */
        Ea_131512(m, r);
        push_long(m, r, 0x001311B2u);              /* 0x1311AE bsr.w $131aca */
        Ea_131ACA(m, r);
        push_long(m, r, 0x001311B6u);              /* 0x1311B2 bsr.w $131c10 */
        ea_13102C_move(m, r);
        /* 0x1311B6 trap #5: the task yields and the capture stops here (its
         * "post" is the state at this trap, SP balanced back to the entry
         * value, so the whole stack frame chain unwound). The host resumes
         * at the trap itself. */
        r->a[7] = sp;
        r->pc = 0x001311B6u;
        return 0;
    }

assemble:
    /* 0x1311BC: set the rows for the 256-frame scene */
    ea_fill(m, r, 0x00627430u, 0x006275D0u, 0x0300u, 0u); /* 0x1311BC */
    ea_fill(m, r, 0x0062B430u, 0x0062B5D0u, 0xB00Bu, 0u); /* 0x1311F0 */
    ea_fill(m, r, 0x0062B630u, 0x0062B7D0u, 0x700Cu, 0u); /* 0x131224 */
    wr16(m, a5 + 0x34ECu, 0u);                     /* 0x131258 */

    for (;;) {                                     /* 0x13125E */
        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x34ECu));
        if ((uint16_t)r->d[0] >= 0x0100u)          /* 0x131262 bcc 0x131296 */
            break;
        push_long(m, r, 0x0013126Eu); ea_13102C_pal(m, r);      /* 0x13126A */
        push_long(m, r, 0x00131272u); ea_13102C_step_rows(m, r); /* 0x13126E */
        push_long(m, r, 0x00131276u); ea_13102C_text_row(m, r);  /* 0x131272 */
        push_long(m, r, 0x0013127Au); Ea_1316B4(m, r);     /* 0x131276 */
        push_long(m, r, 0x0013127Eu); Ea_13190C(m, r);     /* 0x13127A */
        push_long(m, r, 0x00131282u); Ea_131ACA(m, r); /* 0x13127E */
        push_long(m, r, 0x00131286u); ea_13102C_move(m, r);      /* 0x131282 */
        push_long(m, r, 0x0013128Au); ea_13102C_queue(m, r);     /* 0x131286 */
        push_long(m, r, 0x0013128Eu); Ea_131512(m, r);      /* 0x13128A */
        /* 0x13128E trap #5 */
        wr16(m, a5 + 0x34ECu, (uint16_t)(rd16(m, a5 + 0x34ECu) + 4u)); /* 0x131290 */
    }

    /* 0x131296: restore every row */
    wr32(m, 0x00441704u, 0u);
    ea_fill(m, r, 0x00626030u, 0x006261D0u, 0x0000u, 0u);  /* 0x1312A0 */
    ea_fill(m, r, 0x00627430u, 0x006275D0u, 0x0100u, 0u);  /* 0x1312D4 */
    ea_fill(m, r, 0x00628430u, 0x006285D0u, 0x0080u, 0u);  /* 0x131308 */
    ea_fill(m, r, 0x00628630u, 0x006287D0u, 0x0080u, 0u);  /* 0x13133C */
    ea_fill(m, r, 0x0062A030u, 0x0062A1D0u, 0x0000u, 0u);  /* 0x131370 */
    ea_fill(m, r, 0x0062A430u, 0x0062A5D0u, 0x0000u, 0u);  /* 0x1313A4 */
    ea_fill(m, r, 0x0062A630u, 0x0062A7D0u, 0x0000u, 0u);  /* 0x1313D8 */
    ea_fill(m, r, 0x0062B030u, 0x0062B1D0u, 0x1002u, 0u);  /* 0x13140C */
    ea_fill(m, r, 0x0062B430u, 0x0062B5D0u, 0x1004u, 0u);  /* 0x131440 */
    ea_fill(m, r, 0x0062B630u, 0x0062B7D0u, 0x100Cu, 0u);  /* 0x131474 */
    ea_fill(m, r, 0x00624430u, 0x006245D0u, 0x0000u, 0x00E7u); /* 0x1314A8 */
    ea_fill(m, r, 0x00624630u, 0x006247D0u, 0x0000u, 0x00E7u); /* 0x1314DC */

    r->a[7] = sp + 4u;                             /* 0x131510 rts */
    return 0;
}
