/* ROM 0x14E8A8: one tick of the "call elevator / press the panel button"
 * actor branch. The byte bit (D0) at A5-0x6105 gates the whole tick; a
 * non-zero word at A2+2 skips straight to the state epilogue. Otherwise D7
 * bits 2/3 bump the counter at (A0) by -1/+1 with sound 0xB2, the counter is
 * clamped to 0..2, and while the (D1) bit of the same gate byte stays set and
 * (A0) still equals the selected index at (A1) with a live (A1)+8 the counter
 * is advanced again. When the brake word A5+0x3738 is positive only D7 bit 4
 * lets the tick through; that path plays sound 0x10, arms A2+2/A2+4/A2+6,
 * queues the string at 0x14F1D8 through 0x0069F4 into the sprite text block
 * 0x61C000 + (word[D4*4+0x14E9BA]<<1) + (word[D4*4+0x14E9BC]<<7), and then
 * (also on every other path) sets the state word of the table entry at
 * 0x14E9CA[D4] and the "armed" word at A2+8. */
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

int Ea_14E8A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint16_t d3 = (uint16_t)r->d[3];
    uint16_t d4;
    uint16_t v;

    /* 0x14E8A8 btst.l d0,-$6105(a5) ; 0x14E8AC beq.w $14e9b8. The memory
     * operand is a byte, so the bit number is D0 mod 8. */
    if (((rd8(m, a5 - 0x6105u) >> (r->d[0] & 7u)) & 1u) == 0u)
        goto rts;

    /* 0x14E8B0 tst.w $2(a0) ; 0x14E8B4 bne.w $14e998 */
    if (rd16(m, a0 + 2u) != 0u)
        goto state;

    /* 0x14E8B8 move.w #$0,d3 */
    d3 = 0u;

    /* 0x14E8BC btst.b #$2,d7 ; 0x14E8C0 beq.w $14e8d4 */
    if ((r->d[7] & 0x04u) != 0u) {
        push_word(m, r, 0x00B2u);                  /* 0x14E8C4 */
        push_long(m, r, 0x14E8CEu);                /* 0x14E8C8 jsr $2f3a */
        (void)snd_2F3A(m, r);
        r->a[7] += 2u;                             /* 0x14E8CE addq.l #2,a7 */
        d3 = 0xFFFFu;                              /* 0x14E8D0 move.w #$ffff,d3 */
    }

    /* 0x14E8D4 btst.b #$3,d7 ; 0x14E8D8 beq.w $14e8ec */
    if ((r->d[7] & 0x08u) != 0u) {
        push_word(m, r, 0x00B2u);                  /* 0x14E8DC */
        push_long(m, r, 0x14E8E6u);                /* 0x14E8E0 jsr $2f3a */
        (void)snd_2F3A(m, r);
        r->a[7] += 2u;                             /* 0x14E8E6 addq.l #2,a7 */
        d3 = 1u;                                   /* 0x14E8E8 move.w #$1,d3 */
    }

    /* 0x14E8EC is both the fall-through and the loop head of 0x14E922. */
    for (;;) {
        /* 0x14E8EC add.w d3,(a0) ; 0x14E8EE bpl.w $14e8f6 */
        v = (uint16_t)(rd16(m, a0) + d3);
        wr16(m, a0, v);
        if ((int16_t)v < 0)
            wr16(m, a0, 2u);                       /* 0x14E8F2 move.w #$2,(a0) */

        /* 0x14E8F6 cmpi.w #$2,(a0) ; 0x14E8FA bls.w $14e902 */
        if (rd16(m, a0) > 2u)
            wr16(m, a0, 0u);                       /* 0x14E8FE move.w #$0,(a0) */

        /* 0x14E902 move.w (a0),d4 */
        d4 = rd16(m, a0);
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;

        /* 0x14E904 btst.l d1,-$6105(a5) ; 0x14E908 beq.w $14e924 */
        if (((rd8(m, a5 - 0x6105u) >> (r->d[1] & 7u)) & 1u) == 0u)
            break;
        /* 0x14E90C cmp.w (a1),d4 ; 0x14E90E bne.w $14e924 */
        if (rd16(m, a1) != d4)
            break;
        /* 0x14E912 tst.w $8(a1) ; 0x14E916 beq.w $14e924 */
        if (rd16(m, a1 + 8u) == 0u)
            break;
        /* 0x14E91A tst.w d3 ; 0x14E91C bne.b $14e8ec */
        if (d3 != 0u)
            continue;
        d3 = 1u;                                   /* 0x14E91E move.w #$1,d3 */
        /* 0x14E922 bra.b $14e8ec */
    }

    /* 0x14E924 tst.w $3738(a5) ; 0x14E928 ble.w $14e934 */
    if ((int16_t)rd16(m, a5 + 0x3738u) > 0) {
        /* 0x14E92C btst.b #$4,d7 ; 0x14E930 beq.w $14e998 */
        if ((r->d[7] & 0x10u) == 0u)
            goto state;
    }

    /* 0x14E934 move.w #$10,-(a7) ; 0x14E938 jsr $2f3a ; 0x14E93E addq */
    push_word(m, r, 0x0010u);
    push_long(m, r, 0x14E93Eu);
    (void)snd_2F3A(m, r);
    r->a[7] += 2u;

    wr16(m, a0 + 2u, 1u);                          /* 0x14E940 */
    wr16(m, a0 + 4u, 0u);                          /* 0x14E946 */
    wr16(m, a0 + 6u, 0u);                          /* 0x14E94C */

    /* 0x14E952 tst.l $14e9ba(pc,d4.w*4) ; 0x14E95A beq.w $14e998.
     * The brief extension word 0x4466 has scale 4 (bits 10-9 = 10) and a
     * word index. */
    {
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d4 * 4u;

        if (rd32(m, 0x14E9BAu + idx) == 0u)
            goto state;

        /* 0x14E95E move.w $14e9ba(pc,d4.w),d0 ;
         * 0x14E966 move.w $14e9bc(pc,d4.w),d1 */
        {
            uint16_t s0 = rd16(m, 0x14E9BAu + idx);
            uint16_t s1 = rd16(m, 0x14E9BCu + idx);
            uint32_t esp = r->a[7];

            /* 0x14E96E movem.l d0-d1,-(a7) ; 0x14E972 move.w d2,-(a7) */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | s0;  /* the table words are what gets saved */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | s1;
            push_movem(m, r, 0x0003u);
            push_word(m, r, (uint16_t)r->d[2]);

            /* 0x14E974 lsl.w #$7,d1 ; 0x14E976 add.w d0,d0 ;
             * 0x14E978 add.w d1,d0 ; 0x14E97A ext.l d0 ;
             * 0x14E97C addi.l #$61c000,d0 */
            s1 = (uint16_t)(s1 << 7);
            s0 = (uint16_t)(s0 << 1);
            s0 = (uint16_t)(s0 + s1);
            {
                uint32_t dst = (uint32_t)(int32_t)(int16_t)s0 + 0x0061C000u;

                push_long(m, r, dst);              /* 0x14E982 */
                push_long(m, r, 0x14F1D8u);        /* 0x14E984 */
                push_long(m, r, 0x14E990u);        /* 0x14E98A jsr $69f4 */
                (void)Ea_0069F4(m, r);
            }

            /* 0x14E990 lea.l $a(a7),a7 ; 0x14E994 movem.l (a7)+,d0-d1.
             * 0x0069F4 leaves A7 wrong (it stores the popped return address
             * back), so restore from the saved frame directly. */
            r->d[0] = rd32(m, esp - 8u);
            r->d[1] = rd32(m, esp - 4u);
            r->a[7] = esp;
        }
    }

state:
    /* 0x14E998 move.w (a0),d4 */
    d4 = rd16(m, a0);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;

    /* 0x14E99A tst.l $14e9ca(pc,d4.w*4) ; 0x14E9A2 beq.w $14e9b2 */
    if (rd32(m, 0x14E9CAu + (uint32_t)(int32_t)(int16_t)d4 * 4u) != 0u) {
        uint32_t a2 = rd32(m, 0x14E9CAu + (uint32_t)(int32_t)(int16_t)d4 * 4u);

        r->a[2] = a2;                              /* 0x14E9A6 movea.l */
        wr16(m, a2, 1u);                           /* 0x14E9AE move.w #$1,(a2) */
    }

    wr16(m, a0 + 8u, 1u);                          /* 0x14E9B2 move.w #$1,$8(a0) */

rts:
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[7] += 4u;                                 /* 0x14E9B8 rts */
    return 0;
}
