/* ROM 0x1427CE: per-frame tick of one scripted track entity (A4 is the
 * entity). It integrates the 16.16 velocity at A4+0x26/A4+0x2A into the
 * position at A4+0x1E/A4+0x22, drags the velocity by A4+0x18, applies
 * gravity 0x1400 and, once the fall reaches the floor clamp 0xFFFE0000,
 * switches the entity state A4+0x1C to 2. Then it runs the seven segment
 * helpers of the entity pair:
 *   0x143E20  queue the static label text through 0x12C348
 *   0x1429D2  step the A4+0x2E anim timer / A4+0x30 frame
 *   0x1429EC  step the A4+0x36 dwell timer / A4+0x34 frame
 *   0x142A16  run both script slots (A4+0x38 and A4+0x56) through the
 *             0x142A44 handler table
 *   0x142BCC / 0x142CDC  queue the two sprite blocks into the 0x1CF0 rings
 *   0x142D48  queue the moving sprite of both slots through 0x142D74
 * Every queued block is a work-RAM record of seven words and a long pushed
 * downwards from the ring pointer at A5+0x1D00+A5+0x1CF0 (per-buffer slots). */
#include "ea_auto.h"

/* ------------------------------------------------------------------ sound */

/* ROM 0x03706: recompute the volume byte at A5-0x5556 from the master volume
 * A5-0x7F2A, the ramp target A5-0x7E1A and the ramp direction A5-0x7E1C.
 * Saves D0. */
static void s_vol(const f3mem_t *m, uint32_t a5)
{
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);           /* 0x0370C */
    uint16_t vol = rd16(m, a5 - 0x7E1Au);          /* A5-0x7E1A */

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x03710 tst.w ; beq 0x3728 */
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03716 subi.w #$20 */
        if ((int16_t)d0 >= 0) {                    /* 0x0371A bge 0x373C */
            d0 = vol;                              /* 0x0373C */
        } else {
            int16_t t = (int16_t)((int16_t)d0 * (int16_t)vol); /* 0x0371C muls.w */
            d0 = (uint16_t)((uint16_t)(t >> 8) + vol); /* 0x03720 asr.w #8 ; add.w */
        }
    } else {
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03728 subi.w #$20 */
        if ((int16_t)d0 <= 0) {                    /* 0x0372C ble 0x373C */
            d0 = vol;
        } else {
            int16_t t = (int16_t)((int16_t)d0 * (int16_t)vol); /* 0x0372E muls.w */
            d0 = (uint16_t)((uint16_t)(-(int16_t)(t >> 8)) + vol); /* 0x03732..0x03736 */
        }
    }
    wr8(m, a5 - 0x5556u, (uint8_t)(d0 & 0x007Fu)); /* 0x03740/0x03744 */
}

/* One DPRAM command block: the record is written at A5-0x7E2C and 0x002E8C
 * copies `count` bytes of it into the sound DPRAM at A1+D1. */
static void s_snd_blk(const f3mem_t *m, f3regs_t *r, uint32_t a1, uint16_t d1,
                      uint8_t count, const uint8_t *bytes, uint32_t ret)
{
    uint32_t a2 = r->a[5] - 0x7E2Cu;
    unsigned i;

    wr8(m, a2, count);
    for (i = 0; i + 1u < (unsigned)count; ++i)
        wr8(m, a2 + 1u + i, bytes[i]);
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, ret);
    Ea_002E8C(m, r);
}

/* ROM 0x002F3A: queue sound id `id` (the word argument). Only the work-RAM
 * side of the five 0x2F84 handlers is observable here; the DPRAM writes of
 * 0x002E8C land in unmapped space in the verification harness. */
static void s_snd(const f3mem_t *m, f3regs_t *r, uint16_t id)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0x00C00000u;
    uint16_t d1, off;
    uint32_t a0;
    uint8_t d0;

    if (rd8(m, a5 - 0x7EB0u) != 0u)                /* 0x002F3E bne 0x2F7E */
        return;
    if ((int16_t)id < 0)                           /* 0x002F48 bmi 0x2F7E */
        return;
    if ((int16_t)id > (int16_t)rd16(m, 0x00008334u)) /* 0x002F4A/0x002F50 bgt */
        return;

    d1 = (uint16_t)(rd16(m, 0x00C00480u) >> 1);    /* 0x002F5A/0x002F5E */
    a0 = rd32(m, a5 - 0x7EB4u);                    /* 0x002F60 */
    a0 = rd32(m, a0 + (uint32_t)(uint16_t)id * 4u); /* 0x002F64 */
    d0 = rd8(m, a0);                               /* 0x002F6A move.b (a0)+,d0 */
    a0 += 1u;
    off = rd16(m, 0x00002F84u + (uint32_t)d0 * 2u); /* 0x002F6C */

    switch (off) {
    case 0x000Au: {                                /* 0x002F8E */
        uint8_t blk[5];
        if ((int8_t)rd8(m, a0) < 0) {              /* 0x002F92 bmi 0x2FD0 */
            uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);
            wr8(m, a5 - 0x7EACu + ch, rd8(m, a0)); /* 0x002FD4/0x002FD8 */
            blk[0] = 0x81u; blk[1] = rd8(m, a0);
            s_snd_blk(m, r, a1, d1, 3u, blk, 0x00002FE8u);  /* 0x002FE2 */
            wr16(m, a5 - 0x7E1Cu, 0u);             /* 0x002FEC */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x002FF0 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FF4 */
            s_vol(m, a5);                          /* 0x002FFA bsr 0x3706 */
            blk[0] = 0x86u; blk[1] = rd8(m, a0);
            blk[2] = rd8(m, a5 - 0x7E18u);
            s_snd_blk(m, r, a1, d1, 4u, blk, 0x0000300Cu); /* 0x003002 */
            blk[0] = 0x86u; blk[1] = ch;
            blk[2] = rd8(m, a5 - 0x7E18u);
            s_snd_blk(m, r, a1, d1, 4u, blk, 0x0000301Eu); /* 0x003010 */
        } else {
            wr8(m, a5 - 0x7EACu + d0, rd8(m, a0)); /* 0x002F94/0x002F98 */
            blk[0] = 0x81u; blk[1] = rd8(m, a0);
            s_snd_blk(m, r, a1, d1, 3u, blk, 0x00002FA6u);  /* 0x002FA0 */
            wr16(m, a5 - 0x7E1Cu, 0u);             /* 0x002FAA */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x002FAE */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FB2 */
            s_vol(m, a5);                          /* 0x002FB8 */
            blk[0] = 0x86u; blk[1] = rd8(m, a0);
            blk[2] = rd8(m, a5 - 0x7E18u);
            s_snd_blk(m, r, a1, d1, 4u, blk, 0x00002FCAu);  /* 0x002FC0 */
        }
        break;
    }
    case 0x00A0u: {                                /* 0x003024 */
        uint8_t blk[5];
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);
        wr8(m, a5 - 0x7EACu + ch, rd8(m, a0));     /* 0x00302C/0x003030 */
        blk[0] = 0x81u; blk[1] = rd8(m, a0);
        s_snd_blk(m, r, a1, d1, 3u, blk, 0x0000303Eu);      /* 0x003038 */
        wr16(m, a5 - 0x7E1Cu, 0u);                 /* 0x003042 */
        wr16(m, a5 - 0x7E1Au, 0u);                 /* 0x003046 */
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));     /* 0x00304A */
        s_vol(m, a5);                              /* 0x003050 */
        blk[0] = 0x86u; blk[1] = rd8(m, a0);
        blk[2] = rd8(m, a5 - 0x7E18u);
        s_snd_blk(m, r, a1, d1, 4u, blk, 0x00003062u);      /* 0x003054 */
        blk[0] = 0x88u; blk[1] = rd8(m, a0);
        blk[2] = rd8(m, a0 + 2u);
        s_snd_blk(m, r, a1, d1, 4u, blk, 0x00003074u);      /* 0x003066 */
        break;
    }
    case 0x00F6u: {                                /* 0x00307A */
        uint8_t blk[6];
        uint32_t p1, p2;
        uint16_t idx;
        d0 = rd8(m, a0);                           /* 0x00307C */
        d0 = (uint8_t)(d0 - 1u);                   /* 0x00307E subi.w #1 */
        d0 = (uint8_t)(d0 << 3);                   /* 0x003082 asl.w #3 */
        d0 = (uint8_t)(d0 + rd8(m, a0 + 2u));      /* 0x003084 add.b */
        idx = d0;
        p1 = a5 + 0x9E8Fu + idx;                   /* 0x00308E pea, then (a7)+ */
        p2 = a5 + 0x9EAEu + (uint32_t)idx * 2u;    /* 0x003088 pea, then (a7)+ */
        if (rd16(m, p2) != 0u) {                   /* 0x003094 tst.w ; beq */
            uint8_t v = rd8(m, p1);                /* 0x00309C */
            if (v != 0u) {                         /* 0x0030A2 beq */
                blk[0] = 0x8Fu; blk[1] = rd8(m, a0);
                blk[2] = rd8(m, a0 + 2u); blk[3] = v;
                s_snd_blk(m, r, a1, d1, 5u, blk, 0x000030B4u); /* 0x0030A4 */
            }
        }
        blk[0] = 0x8Du; blk[1] = rd8(m, a0);       /* 0x0030B8 */
        blk[2] = rd8(m, a0 + 2u); blk[3] = rd8(m, a0 + 3u);
        blk[4] = rd8(m, a0 + 4u);
        s_snd_blk(m, r, a1, d1, 6u, blk, 0x000030CEu);
        wr16(m, a5 - 0x7E1Cu, 0xFFFFu);            /* 0x0030D2 */
        wr16(m, a5 - 0x7E1Au, 0u);                 /* 0x0030D8 */
        wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u));     /* 0x0030DC */
        s_vol(m, a5);                              /* 0x0030E2 */
        blk[0] = 0x8Eu; blk[1] = rd8(m, a0);       /* 0x0030E6 */
        blk[2] = rd8(m, a0 + 2u); blk[3] = rd8(m, a0 + 5u);
        blk[4] = rd8(m, a5 - 0x7E18u);
        s_snd_blk(m, r, a1, d1, 6u, blk, 0x000030FCu);
        wr8(m, p1, rd8(m, a0 + 5u));               /* 0x003100/0x003102 */
        {   /* 0x003108..0x00311A: the delay word, 0x3C per frame of hold */
            int16_t v = (int16_t)(int8_t)rd8(m, a0 + 6u);
            if (v >= 0) {
                if (v == 0)
                    v = 1;
                v = (int16_t)(v * 0x003C);
            }
            wr16(m, p2, (uint16_t)v);
        }
        break;
    }
    case 0x019Au: {                                /* 0x00311E: raw byte string */
        uint16_t cnt = rd8(m, a0);
        a0 += 1u;
        for (;;) {
            wr8(m, a1 + (d1 & 0x03FFu), rd8(m, a0)); /* 0x003124 */
            a0 += 1u;
            d1 = (uint16_t)((d1 + 1u) & 0x03FFu);
            if (cnt == 0u)
                break;
            cnt--;
        }
        break;
    }
    default:                                       /* 0x003134: bare rts */
        break;
    }

    d1 = (uint16_t)(d1 + d1);                      /* 0x002F78 */
    wr16(m, 0x00C00480u, d1);                      /* 0x002F7A */
}

/* ------------------------------------------------------------------- text */

/* ROM 0x12C348: draw (or measure, or both) the string through the 0x12C38A
 * dispatch table: entry k = {handler, font table} with an 8-byte stride,
 * selected by (word at 0x18(A6)) & 0xF. Arguments at A6+0xC..A6+0x18. */
static void s_text(const f3mem_t *m, f3regs_t *r, uint16_t idx, uint32_t str,
                   uint16_t x, uint16_t y, uint16_t color, uint16_t scale_raw,
                   uint16_t arg14, uint16_t buf)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = str;
    uint32_t a0 = rd32(m, 0x0012C38Au + ((uint32_t)idx * 8u) + 4u); /* font */
    uint32_t handler = rd32(m, 0x0012C38Au + (uint32_t)idx * 8u);
    uint16_t d0 = x, d1 = y;
    uint16_t d2 = (uint16_t)(((uint16_t)~scale_raw & 0x00FFu) + 1u);
    uint16_t measure = 0u;

    /* 0x12C48C / 0x12C4BE: advance X by the measured width of the string */
    if (handler == 0x0012C48Cu || handler == 0x0012C4BEu) {
        uint32_t a2 = a1;
        uint8_t c;
        int32_t prod;
        uint16_t d01;

        for (;;) {                                 /* 0x12C490..0x12C4A2 */
            c = rd8(m, a2);
            a2 += 1u;
            if (c == 0u)
                break;
            measure = (uint16_t)(measure +
                rd16(m, a0 + (uint32_t)(uint16_t)(int16_t)(int8_t)c * 16u + 8u));
        }
        d01 = (uint16_t)((uint16_t)~scale_raw & 0x00FFu);
        d01 = (uint16_t)(d01 + 1u);                /* 0x12C4A4..0x12C4AE */
        prod = (int32_t)(int16_t)measure * (int32_t)(int16_t)d01; /* muls.w */
        prod >>= 8;                                /* 0x12C4B2 asr.l #8 */
        if (handler == 0x0012C48Cu)
            prod >>= 1;                            /* 0x12C4B4 asr.l #1 */
        x = (uint16_t)(x - (uint16_t)prod);        /* 0x12C4B6 sub.w d0,$c(a6) */
        d0 = x;
    } else if (handler != 0x0012C40Au) {
        return;                                    /* a slot the ROM leaves null */
    }

    /* 0x12C40A: emit one sprite record per character */
    for (;;) {
        uint32_t a2, a3, slot;
        uint16_t d4, d6;
        uint8_t c = rd8(m, a1);                    /* 0x12C422 */

        a1 += 1u;
        if (c == 0u)                               /* 0x12C424 beq 0x12C48A */
            break;
        d4 = (uint16_t)((uint16_t)(int16_t)(int8_t)c - 0x0020u); /* 0x12C428/0x12C42A */
        d4 = (uint16_t)(d4 << 4);                  /* 0x12C42E lsl.w #4 */
        a2 = a0 + (uint32_t)(int32_t)(int16_t)d4;  /* 0x12C430 lea (a0,d4.w) */
        d4 = (uint16_t)rd16(m, a2 + 4u);           /* 0x12C434 */
        d4 = (uint16_t)((int16_t)d4 * (int16_t)d2); /* 0x12C438 muls.w */
        d4 = (uint16_t)((int32_t)d4 >> 8);         /* 0x12C43A asr.l #8 */
        d4 = (uint16_t)(d4 + d0);                  /* 0x12C43C add.w d0,d4 */

        d6 = (uint16_t)(buf & 0x0007u);            /* 0x12C43E/0x12C442 */
        a3 = a5 + 0x1CF0u + (uint32_t)d6 * 2u;     /* 0x12C446/0x12C44A */
        if (rd16(m, a3) != 0u) {                   /* 0x12C44E beq 0x12C47A */
            uint32_t p;
            wr16(m, a3, (uint16_t)(rd16(m, a3) - 1u)); /* 0x12C452 */
            slot = a5 + 0x1D00u + (uint32_t)d6 * 4u;   /* 0x12C454/0x12C458 */
            p = rd32(m, slot);                     /* 0x12C45E */
            p -= 2u; wr16(m, p, 0u);               /* 0x12C460 clr.w -(a3) */
            p -= 2u; wr16(m, p, 0u);               /* 0x12C462 */
            p -= 2u; wr16(m, p, color);            /* 0x12C464 */
            p -= 2u; wr16(m, p, d1);               /* 0x12C468 */
            p -= 2u; wr16(m, p, d4);               /* 0x12C46A */
            p -= 2u; wr16(m, p, scale_raw);        /* 0x12C46C */
            p -= 2u; wr16(m, p, arg14);            /* 0x12C470 */
            p -= 4u; wr32(m, p, rd32(m, a2));      /* 0x12C474 move.l (a2),-(a3) */
            wr32(m, slot, p);                      /* 0x12C476 */
        }

        /* 0x12C47A..0x12C488: X += ((word at a2+8) * scale) rounded to 16.16 */
        d4 = (uint16_t)rd16(m, a2 + 8u);
        {
            /* 0x12C47E muls.w ; 0x12C480 asl.l #8 ; 0x12C482 swap d0 ;
             * 0x12C484 add.l d4,d0 ; 0x12C486 swap d0: the 8.8 advance goes
             * into the fractional part of D0. */
            uint32_t frac = (uint32_t)(int32_t)(int16_t)
                            ((int16_t)d4 * (int16_t)d2) << 8;
            uint32_t acc = (d0 << 16) | (d0 >> 16); /* swap */
            acc += frac;
            d0 = (uint16_t)((acc << 16) | (acc >> 16));
        }
    }

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], a1);
    r->d[2] = set_word(r->d[2], d1);
}

/* ROM 0x143E20: queue the static label string 0x143F74 at (0xA0,0x40) with
 * the 0x12C348 text queue, unless the "no draw" word A5+0x34FE is set. The
 * argument words are pushed in ROM order; the 0x20 at A6+0x18 selects the
 * dispatch entry. */
static void s_143E20(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    if (rd16(m, a5 + 0x34FEu) != 0u)               /* 0x143E20 tst.w ; beq */
        return;

    push_word(m, r, 0x0001u);                      /* 0x143E2A */
    push_word(m, r, 0x0000u);                      /* 0x143E2E */
    push_word(m, r, 0x0080u);                      /* 0x143E32 */
    push_word(m, r, 0x0000u);                      /* 0x143E36 */
    push_word(m, r, 0x0020u);                      /* 0x143E3A */
    push_word(m, r, 0x0040u);                      /* 0x143E3E */
    push_word(m, r, 0x00A0u);                      /* 0x143E42 */
    push_long(m, r, 0x00143F74u);                  /* 0x143E46 */
    push_long(m, r, 0x00143E52u);                  /* 0x143E4C jsr 0x12C348 */

    s_text(m, r, (uint16_t)(rd16(m, sp - 2u) & 0x000Fu),   /* 0x18(a6) */
           rd32(m, sp - 18u),                              /* 0x8(a6) */
           rd16(m, sp - 14u),                              /* 0xc(a6) */
           rd16(m, sp - 12u),                              /* 0xe(a6) */
           rd16(m, sp - 10u),                              /* 0x10(a6) */
           rd16(m, sp - 8u),                               /* 0x12(a6) */
           rd16(m, sp - 6u),                               /* 0x14(a6) */
           rd16(m, sp - 4u));                              /* 0x16(a6) */

    r->a[7] = sp;                                  /* 0x143E52 lea $12(a7),a7 */
}

/* --------------------------------------------------------------- the slots */

/* ROM 0x1429D2: A4+0x2E counts 2..1 and then bumps the A4+0x30 frame. */
static void s_1429D2(const f3mem_t *m, uint32_t a4)
{
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x2Eu) - 1u);  /* 0x1429D2 */

    wr16(m, a4 + 0x2Eu, w);
    if ((int16_t)w > 0)                            /* 0x1429D6 bgt */
        return;
    wr16(m, a4 + 0x2Eu, 2u);                       /* 0x1429DA */
    wr16(m, a4 + 0x30u, (uint16_t)((rd16(m, a4 + 0x30u) + 1u) & 0x3u)); /* 0x1429E0 */
}

/* ROM 0x1429EC: A4+0x36 counts down; at zero the A4+0x34 frame advances and
 * is reloaded with the per-frame hold table at 0x142A0E. */
static void s_1429EC(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint16_t w = (uint16_t)(rd16(m, a4 + 0x36u) - 1u);  /* 0x1429EC */

    wr16(m, a4 + 0x36u, w);
    if ((int16_t)w > 0)                            /* 0x1429F0 bgt */
        return;
    w = (uint16_t)((rd16(m, a4 + 0x34u) + 1u) & 0x3u);  /* 0x1429F4/0x1429F8 */
    wr16(m, a4 + 0x34u, w);
    wr16(m, a4 + 0x36u,                      /* 0x142A02 move.w $142a0e(pc,d0.w) */
         rd16(m, 0x00142A0Eu + (uint32_t)w * 2u));
    r->d[0] = set_word(r->d[0], w);           /* 0x1429FE move.w $34(a4),d0 */
}

/* ROM 0x142B44: reload the A4+0xC hold counter from the per-type table row. */
static void s_142B44(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a1)
{
    uint16_t d0 = rd16(m, a0 + 0x4Eu);             /* 0x142B44 */
    uint32_t a2 = rd32(m, 0x00142B5Cu + (uint32_t)d0 * 4u); /* 0x142B48 */

    /* 0x142B50 move.w $a(a1),d0 -- the capture's D0 at the rts still holds
     * the drag word 0x1427DE loaded, so the load stays in a local here. */
    d0 = rd16(m, a1 + 0x0Au);
    wr16(m, a1 + 0x0Cu, rd16(m, a2 + (uint32_t)d0 * 2u)); /* 0x142B54 */
    r->a[2] = a2;
}

/* One script slot of 0x142A16: A0 is the slot source, A1 the slot state. */
static void s_slot(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a1)
{
    uint32_t a4 = r->a[4];
    uint16_t state = rd16(m, a1 + 0x8u);           /* 0x142A1E/0x142A34 */
    uint16_t d0, d1, d4;

    /* 0x142A22/0x142A38 movea.l $142a44(pc,d0.w*4),a2 */
    r->a[2] = rd32(m, 0x00142A44u + (uint32_t)state * 4u);

    switch (state) {
    case 0u:                                       /* 0x142A54 */
        if ((int16_t)rd16(m, a0) < 0)              /* 0x142A54 bpl 0x142A60 */
            wr16(m, a1 + 0x8u, 1u);                /* 0x142A5A */
        return;

    case 1u:                                       /* 0x142A62 */
        if (rd16(m, a4 + 0x1Cu) == 4u) {           /* 0x142A62 bne 0x142A84 */
            wr16(m, a1 + 0x8u, 2u);                /* 0x142A6C */
            d0 = rd16(m, a0 + 0x4Eu);              /* 0x142A72 */
            r->d[0] = set_word(r->d[0], d0);
            wr16(m, a1 + 0x0Au,                    /* 0x142A76 */
                 rd16(m, 0x00142AB6u + (uint32_t)d0 * 2u));
            s_142B44(m, r, a0, a1);               /* 0x142A80 bra -> 0x142AAA */
            return;
        }
        d0 = (uint16_t)(rd16(m, a1 + 0x0Cu) - 1u); /* 0x142A84 subq.w */
        wr16(m, a1 + 0x0Cu, d0);
        if ((int16_t)d0 > 0)                       /* 0x142A88 bgt */
            return;
        d0 = rd16(m, a0 + 0x4Eu);                  /* 0x142A8C */
        d1 = rd16(m, 0x00142AB0u + (uint32_t)d0 * 2u); /* 0x142A90 */
        r->d[1] = set_word(r->d[1], d1);
        wr16(m, a1 + 0x0Au, (uint16_t)(rd16(m, a1 + 0x0Au) + 1u)); /* 0x142A98 */
        if ((uint16_t)d1 < rd16(m, a1 + 0x0Au))    /* 0x142A9C bcc 0x142AAA */
            wr16(m, a1 + 0x0Au, 0u);               /* 0x142AA4 */
        s_142B44(m, r, a0, a1);                   /* 0x142AAA */
        return;

    case 2u: {                                     /* 0x142ABC */
        uint32_t v0 = rd32(m, a1 + 0x16u);         /* 0x142ABC */
        uint32_t v1 = rd32(m, a1 + 0x1Au);         /* 0x142AC0 */
        wr32(m, a1 + 0x0Eu, rd32(m, a1 + 0x0Eu) + v0); /* 0x142AC4 */
        wr32(m, a1 + 0x12u, rd32(m, a1 + 0x12u) + v1); /* 0x142AC8 */
        wr32(m, a1 + 0x1Au, rd32(m, a1 + 0x1Au) + 0x2000u); /* 0x142ACC */
        if ((int32_t)rd32(m, a1 + 0x12u) < 0x004A0000) {    /* 0x142AD4 blt */
            d0 = (uint16_t)(rd16(m, a1 + 0x0Cu) - 1u);      /* 0x142B12 */
            wr16(m, a1 + 0x0Cu, d0);
            if ((int16_t)d0 > 0)                            /* 0x142B16 bgt */
                return;
            wr16(m, a1 + 0x0Au, (uint16_t)(rd16(m, a1 + 0x0Au) + 1u)); /* 0x142B1A */
            s_142B44(m, r, a0, a1);                        /* 0x142B1E */
            return;
        }
        wr16(m, a1 + 0x8u, 3u);                             /* 0x142AE0 */
        wr32(m, a1 + 0x12u, 0x004A0000u);                   /* 0x142AE6 */
        d0 = rd16(m, a0 + 0x4Eu);                           /* 0x142AEE */
        r->d[0] = set_word(r->d[0], d0);
        wr16(m, a1 + 0x0Au,                                 /* 0x142AF2 */
             rd16(m, 0x00142B24u + (uint32_t)d0 * 2u));
        d1 = rd16(m, 0x00142B2Au + (uint32_t)d0 * 2u);      /* 0x142AFC */
        r->d[1] = set_word(r->d[1], d1);
        s_snd(m, r, d1);                                    /* 0x142B04 jsr 0x2F3A */
        s_142B44(m, r, a0, a1);                            /* 0x142B0E */
        return;
    }

    case 3u:                                       /* 0x142B32 */
        d4 = (uint16_t)(rd16(m, a1 + 0x0Cu) - 1u); /* 0x142B32 subq.w */
        wr16(m, a1 + 0x0Cu, d4);
        if ((int16_t)d4 > 0)                       /* 0x142B36 bgt */
            return;
        wr16(m, a1 + 0x0Au, (uint16_t)(rd16(m, a1 + 0x0Au) + 1u)); /* 0x142B3A */
        s_142B44(m, r, a0, a1);                   /* 0x142B3E */
        return;

    default:                                       /* no such state in the table */
        return;
    }
}

/* ROM 0x142A16: both slots, A4+0x38 against A5-0x842 and A4+0x56 against
 * A5+0x9A. */
static void s_142A16(const f3mem_t *m, f3regs_t *r, uint32_t a5, uint32_t a4)
{
    s_slot(m, r, a5 - 0x842u, a4 + 0x38u);         /* 0x142A16 */
    s_slot(m, r, a5 + 0x9Au, a4 + 0x56u);          /* 0x142A2C */
    r->a[0] = a5 + 0x9Au;                          /* 0x142A2C lea */
    r->a[1] = a4 + 0x56u;                          /* 0x142A30 lea */
}

/* ROM 0x0C66BC: blit one sprite record: copy `w` bytes from A0 with the
 * attribute XOR-ed into the destination 0x612000+D0. Arguments are A1 = dest
 * base, D0 = dest word offset, D1 = row, D6 = attribute mask. */
static void s_C66BC(const f3mem_t *m, uint32_t a0, uint32_t a1, uint16_t d0,
                    uint16_t d1, uint32_t d6)
{
    uint16_t d3 = rd16(m, a0);                     /* 0x0C66D6 move.w (a0)+,d3 */
    uint16_t col = d0, row = d1, n3;
    uint32_t d2;

    a0 += 2u;
    d2 = rd32(m, a0) - 0x00010001u;                /* 0x0C66D8..0x0C66DC */
    a0 += 2u;
    d3 = (uint16_t)(d3 - 1u);                      /* 0x0C66E2 subq.w #1 */
    d6 &= 0x03FF0000u;                             /* 0x0C66D0 andi.l #$3ff0000 */
    n3 = d3;
    for (;;) {
        uint16_t n2 = (uint16_t)d2;                /* dbra d2 */

        for (;;) {
            uint32_t d4 = ((uint32_t)row & 0x1Fu) << 8;   /* 0x0C66EA {19:5} */
            uint32_t d5;
            d4 |= ((uint32_t)col & 0x3Fu) << 2;    /* 0x0C66EE {24:6} */
            d5 = rd32(m, a0) ^ d6;                 /* 0x0C66F2/0x0C66F4 eor.l */
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)d4, d5); /* 0x0C66F6 */
            a0 += 4u;
            col = (uint16_t)(col + 1u);            /* 0x0C66FA addq.w #1,d0 */
            if (n2 == 0u)
                break;
            n2--;
        }
        {   /* 0x0C6700 move.l d2,d0 ; swap d0 ; move.w d0,d2 */
            uint32_t t = (d2 << 16) | (d2 >> 16);
            d2 = (d2 & 0xFFFF0000u) | (t & 0xFFFFu);
        }
        row = (uint16_t)(row + 1u);                /* 0x0C6706 addq.w #1,d1 */
        if (n3 == 0u)                              /* 0x0C6708 dbra d3 */
            break;
        n3--;
    }
}

/* The queue of one sprite record with the seven-word header, as 0x142BCC,
 * 0x142CDC and 0x142D74 build it: {0,1,cmd,dy,dx,0,0,sprite.l}. */
static void s_queue(const f3mem_t *m, uint32_t a5, uint32_t count_addr,
                    uint32_t ring_addr, uint16_t cmd, uint16_t dx, uint16_t dy,
                    uint32_t sprite)
{
    uint16_t n = rd16(m, a5 + count_addr);
    uint32_t p;

    if (n == 0u)                                   /* tst.w ; beq */
        return;
    p = rd32(m, a5 + ring_addr);                   /* movea.l (a5),a0 */
    p -= 2u; wr16(m, p, 0u);                       /* clr.w -(a0) */
    p -= 2u; wr16(m, p, 1u);                       /* move.w #$1,-(a0) */
    p -= 2u; wr16(m, p, cmd);
    p -= 2u; wr16(m, p, dy);
    p -= 2u; wr16(m, p, dx);
    p -= 2u; wr16(m, p, 0u);
    p -= 2u; wr16(m, p, 0u);
    p -= 4u; wr32(m, p, sprite);
    wr16(m, a5 + count_addr, (uint16_t)(n - 1u));  /* subq.w #1 */
    wr32(m, a5 + ring_addr, p);
}

/* ROM 0x142BCC: the two static sprite blocks of the entity (commands 0x24
 * at (+0x20,0) and (+0,8)), one per 0x1CF0[0] ring slot. */
static void s_142BCC(const f3mem_t *m, uint32_t a5, uint32_t a4)
{
    uint16_t d0, d1, d2, d3, d4;

    if (rd16(m, a5 + 0x34FEu) != 0u)               /* 0x142BCC beq 0x142BD6 */
        return;
    d0 = rd16(m, a4 + 0x1Eu);                      /* 0x142BD6 */
    d1 = rd16(m, a4 + 0x22u);                      /* 0x142BDA */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));   /* 0x142BDE */
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u));   /* 0x142BE2 */
    d4 = (uint16_t)(rd16(m, a4 + 0x30u) & 0x1u);   /* 0x142BF2/0x142BF6 */

    d2 = (uint16_t)(d0 + 0x0020u);                 /* 0x142BEA addi.w #$20 */
    d3 = (uint16_t)(d1 + 0x0000u);                 /* 0x142BEE addi.w #0 */
    s_queue(m, a5, 0x1CF0u, 0x1D00u, 0x0024u, d2, d3,
            rd32(m, 0x00142CCCu + (uint32_t)d4 * 4u)); /* 0x142C16 */

    d2 = (uint16_t)(d0 + 0x0000u);                 /* 0x142C2A */
    d3 = (uint16_t)(d1 + 0x0008u);                 /* 0x142C2E */
    d4 = (uint16_t)(rd16(m, a4 + 0x30u) & 0x1u);   /* 0x142C36 */
    s_queue(m, a5, 0x1CF0u, 0x1D00u, 0x0024u, d2, d3,
            rd32(m, 0x00142CD4u + (uint32_t)d4 * 4u)); /* 0x142C56 */

    d2 = (uint16_t)(d0 + 0x0090u);                 /* 0x142C6A */
    d3 = (uint16_t)(d1 + 0x0020u);                 /* 0x142C6E */
    s_queue(m, a5, 0x1CF0u, 0x1D00u, 0x002Au, d2, d3, 0x0004366Eu); /* 0x142C8E */

    d2 = d0;                                       /* 0x142C9C */
    d3 = d1;                                       /* 0x142C9E */
    s_queue(m, a5, 0x1CF4u, 0x1D08u, 0x0024u, d2, d3, 0x00041EAAu); /* 0x142CBC */
}

/* ROM 0x142CDC: the 8x8 explosion block of command 0x28 with a 4-entry
 * sprite table indexed by A4+0x30 & 3. */
static void s_142CDC(const f3mem_t *m, uint32_t a5, uint32_t a4)
{
    uint16_t d0, d1, d2, d3, d4;

    if (rd16(m, a5 + 0x34FEu) != 0u)               /* 0x142CDC beq 0x142CE6 */
        return;
    d0 = rd16(m, a4 + 0x1Eu);                      /* 0x142CE6 */
    d1 = rd16(m, a4 + 0x22u);                      /* 0x142CEA */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));   /* 0x142CEE */
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u));   /* 0x142CF2 */
    d2 = (uint16_t)(d0 + 0x00A0u);                 /* 0x142CFA */
    d3 = (uint16_t)(d1 + 0x0038u);                 /* 0x142CFE */
    d4 = (uint16_t)(rd16(m, a4 + 0x30u) & 0x3u);   /* 0x142D02/0x142D06 */
    s_queue(m, a5, 0x1CF2u, 0x1D04u, 0x0028u, d2, d3,
            rd32(m, 0x00142D38u + (uint32_t)d4 * 4u)); /* 0x142D26 */
}

/* ROM 0x142D74: queue the moving sprite of one slot; the record table is the
 * 3-entry pointer table at 0x142DFE and each row is an 8-byte
 * {sprite.l, dx.w, dy.w}; the ring slot is the per-type word at 0x142E0A. */
static void s_142D74(const f3mem_t *m, f3regs_t *r, uint32_t a5, uint32_t a4,
                     uint32_t a0, uint32_t a1, uint16_t d2)
{
    uint16_t d0, d1, d3, d7, n;
    uint32_t a2, slot, p;

    if (rd16(m, a1 + 0x8u) == 0u)                  /* 0x142D74 beq 0x142DFC */
        return;
    d0 = rd16(m, a0 + 0x4Eu);                      /* 0x142D7C */
    a2 = rd32(m, 0x00142DFEu + (uint32_t)d0 * 4u); /* 0x142D80 */
    d7 = rd16(m, 0x00142E0Au + (uint32_t)d0 * 2u); /* 0x142D88 */

    d3 = rd16(m, a1 + 0x0Au);                      /* 0x142D90 */
    d0 = rd16(m, a1 + 0x0Eu);                      /* 0x142D94 */
    d1 = rd16(m, a1 + 0x12u);                      /* 0x142D98 */
    if (rd16(m, a1 + 0x8u) == 1u) {                /* 0x142D9C bne 0x142DB6 */
        d0 = (uint16_t)(d0 + rd16(m, a4 + 0x1Eu)); /* 0x142DA6 */
        d1 = (uint16_t)(d1 + rd16(m, a4 + 0x22u)); /* 0x142DAA */
        d0 = (uint16_t)(d0 - 0x0008u);             /* 0x142DAE */
        d1 = (uint16_t)(d1 - 0xFFC9u);             /* 0x142DB2 subi.w #$ffc9 */
    }
    a2 = a2 + (uint32_t)(int32_t)(int16_t)d3 * 8u; /* 0x142DB6 lea (a2,d3.w*8) */
    {
        uint32_t sprite = rd32(m, a2);             /* 0x142DBA move.l (a2)+,d3 */
        d0 = (uint16_t)(d0 + rd16(m, a2 + 4u));    /* 0x142DBC add.w (a2)+,d0 */
        d1 = (uint16_t)(d1 + rd16(m, a2 + 6u));    /* 0x142DBE add.w (a2)+,d1 */
        d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u)); /* 0x142DC0 */
        d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u)); /* 0x142DC4 */
        r->d[3] = sprite;                          /* 0x142DBA move.l (a2)+,d3 */
        d7 = (uint16_t)(d7 & 0x7u);                /* 0x142DC8 andi.w #7 */
        slot = a5 + 0x1CF0u + (uint32_t)d7 * 2u;   /* 0x142DCC/0x142DD0 */
        n = rd16(m, slot);                         /* 0x142DD4 tst.w ; beq */
        if (n != 0u) {
            uint32_t ring = a5 + 0x1D00u + (uint32_t)d7 * 4u; /* 0x142DDA */
            wr16(m, slot, (uint16_t)(n - 1u));     /* 0x142DD8 */
            p = rd32(m, ring);                     /* 0x142DE4 */
            p -= 2u; wr16(m, p, 0u);               /* 0x142DE6 clr.w -(a2) */
            p -= 2u; wr16(m, p, 0u);               /* 0x142DE8 move.w #0 */
            p -= 2u; wr16(m, p, d2);               /* 0x142DEC */
            p -= 2u; wr16(m, p, d1);               /* 0x142DEE */
            p -= 2u; wr16(m, p, d0);               /* 0x142DF0 */
            p -= 2u; wr16(m, p, 0u);               /* 0x142DF2 */
            p -= 2u; wr16(m, p, 0u);               /* 0x142DF4 */
            p -= 4u; wr32(m, p, sprite);           /* 0x142DF6 */
            wr32(m, ring, p);                      /* 0x142DF8 */
        }
    }
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->a[0] = a0;
    r->a[1] = a1;
}

/* ROM 0x142D48: both slots, commands 0x40 / 0x42. */
static void s_142D48(const f3mem_t *m, f3regs_t *r, uint32_t a5, uint32_t a4)
{
    if (rd16(m, a5 + 0x34FEu) != 0u)               /* 0x142D48 beq 0x142D52 */
        return;
    s_142D74(m, r, a5, a4, a5 - 0x842u, a4 + 0x38u, 0x0040u); /* 0x142D52..5E */
    s_142D74(m, r, a5, a4, a5 + 0x9Au, a4 + 0x56u, 0x0042u);  /* 0x142D62..6E */
}

int Ea_1427CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    /* 0x1427CE..0x1427DA: integrate the velocity into the position */
    d0 = rd32(m, a4 + 0x26u);
    d1 = rd32(m, a4 + 0x2Au);
    wr32(m, a4 + 0x1Eu, rd32(m, a4 + 0x1Eu) + d0);
    wr32(m, a4 + 0x22u, rd32(m, a4 + 0x22u) + d1);

    /* 0x1427DE..0x1427E6: drag and gravity */
    d0 = rd32(m, a4 + 0x18u);
    wr32(m, a4 + 0x26u, rd32(m, a4 + 0x26u) - d0);
    wr32(m, a4 + 0x2Au, rd32(m, a4 + 0x2Au) - 0x1400u);

    r->d[0] = d0;                                  /* D0 = the drag at A4+0x18 */
    r->d[1] = d1;                                  /* D1 = the velocity long */

    /* 0x1427EE cmpi.l #$fffe0000,$2a(a4) ; 0x1427F6 bgt */
    if ((int32_t)rd32(m, a4 + 0x2Au) <= (int32_t)0xFFFE0000u)
        wr16(m, a4 + 0x1Cu, 2u);                   /* 0x1427FA */

    push_long(m, r, 0x00142806u);                  /* 0x142802 bsr 0x143E20 */
    s_143E20(m, r);
    r->a[7] = sp - 4u;

    push_long(m, r, 0x0014280Au);                  /* 0x142806 bsr 0x1429D2 */
    r->a[7] = sp - 8u;
    s_1429D2(m, a4);
    r->a[7] = sp - 4u;

    push_long(m, r, 0x0014280Eu);                  /* 0x14280A bsr 0x1429EC */
    r->a[7] = sp - 8u;
    s_1429EC(m, r, a4);
    r->a[7] = sp - 4u;

    push_long(m, r, 0x00142812u);                  /* 0x14280E bsr 0x142A16 */
    r->a[7] = sp - 8u;
    s_142A16(m, r, a5, a4);
    r->a[7] = sp - 4u;

    push_long(m, r, 0x00142816u);                  /* 0x142812 bsr 0x142BCC */
    r->a[7] = sp - 8u;
    s_142BCC(m, a5, a4);
    r->a[7] = sp - 4u;

    push_long(m, r, 0x0014281Au);                  /* 0x142816 bsr 0x142CDC */
    r->a[7] = sp - 8u;
    s_142CDC(m, a5, a4);
    r->a[7] = sp - 4u;

    push_long(m, r, 0x0014281Eu);                  /* 0x14281A bsr 0x142D48 */
    r->a[7] = sp - 8u;
    s_142D48(m, r, a5, a4);
    r->a[7] = sp + 4u;                             /* 0x14281E rts */
    return 0;
}
