/* ROM 0x0C2DDA: per-frame driver of the actor at A4. When the global
 * +0x1BEE(A5) flag is set the step is forced to 0xB4 and the frame runs the
 * standard chain (0x0BFA38 anim corners, 0x0C1A1E step, 0x0C18F2 floor,
 * 0x0C00A2/0x0C05A2 script records, 0x0C03CC motion, 0x0BFC56/0x0BFA96
 * boxes, 0x0C019E easing, 0x0C1B98 effect spawns, 0x0C2062 camera,
 * 0x0C2ECC contact points, 0x0C2416 HUD/sprite, 0x0C2706 script hook) and
 * finally tails into 0x0C24D4 (floor-contact sound).
 *
 *   0C2DDA  tst.w $1bee(a5) ; bne 0C2E08 (force the 0xB4 step)
 *   0C2DE0  tst.l $9c(a4) ; ble 0C2E0E ; tst.w $828(a4) ; bne 0C2AD8
 *   0C2DEE  tst.w $82a(a4) ; bpl 0C2E0E ; tst.w $826(a4) ; beq 0C2E0E
 *   0C2DFC  sub.l $5a(a4),$52(a4) ; bra 0C2AD8
 *   0C2E0E..0C2E6E  the per-frame chain (see above)
 *   0C2E72  tst.w $1bee(a5) ; bne 0C2EBA
 *   0C2E78  jsr 0C216E / beq 0C2E9A: walk probe, else 0C20D6 contact probe;
 *           a positive answer runs 0C2216/0C2204 and tail-jumps into the
 *           script record's code pointer (not decompiled here).
 *   0C2EBA  jsr 0C2416 ; jsr 0C2706 ; jmp 0C24D4
 *
 * The 0C2AD8 continuation belongs to the old 0x0C2B0A copy of this driver
 * (its tail still holds 0xAAAAAAAA placeholders), so it is left undecompiled. */
#include "ea_auto.h"

/* ---- 0x0BD516 / 0x0BD546: map-cell and object-box probes --------------- */

/* cmp2.w (ea),Dn: 1 when the word is outside the signed {lo, hi} pair. */
static int outside_bounds(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* 0x0BD516: probe one tile: D0.b = 0xFF when bit 7 of the tile byte is set. */
static int h_BD516(const f3mem_t *m, uint32_t a5, uint32_t *pd0, uint32_t *pd1,
                   uint32_t *pa0)
{
    uint32_t d0 = *pd0, d1 = *pd1;
    uint16_t x = (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u));
    int z;

    x = (uint16_t)((int16_t)x >> 2);                 /* 0x0BD51A asr.w #2 */
    d0 = set_word(d0, x);
    if (x >= rd16(m, a5 + 0x099Cu)) {                /* 0x0BD51C bcc 0x0BD542 */
        d0 = 0u;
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
            bits = (rd8(m, a0 + (uint32_t)(off >> 3)) >>
                    (7u - ((uint32_t)off & 7u))) & 1u;   /* 0x0BD538 bftst */
            d0 = set_word((uint32_t)off, bits ? 0xFFFFu : 0u);
            *pa0 = a0;
            z = bits == 0u;
        }
    }
    *pd0 = d0;
    *pd1 = d1;
    return z;
}

/* 0x0BD546: region lookup over the count at 0x41B818 and the record pointers
 * at 0x41B81C (box 1 = +0x34..+0x3E, optional box 2 = +0x24..+0x2E).
 * D0 = 1 first box, 2 second box, 0 none; the grid-hit path leaves D0 = 0xFFFF.
 * Returns 0 when D0.w is zero, 1 otherwise (2 for the grid-bit path). */
static int h_BD546(const f3mem_t *m, f3regs_t *r, uint32_t a5,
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
    z = h_BD516(m, a5, &d0, &d1, &a0);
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
        *pd0 = 0u;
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
        if (!outside_bounds(m, a0 + 0x0034u, (uint16_t)d0) &&
            !outside_bounds(m, a0 + 0x003Cu, (uint16_t)d1)) {
            res = 1;                                 /* 0x0BD574 bcc 0x0BD5A6 */
            break;
        }
        /* 0x0BD57C: the optional second box */
        if (rd32(m, a0 + 0x0024u) != 0u &&
            !outside_bounds(m, a0 + 0x0024u, (uint16_t)d0) &&
            !outside_bounds(m, a0 + 0x002Cu, (uint16_t)d1)) {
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

/* ---- 0x0BDE8C: 4-bit tile attribute of the cell at (D0.w,D1.w) --------- */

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

/* ---- 0x0034A0: play sound id with the pitch byte of its second word ---- */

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

/* ---- 0x2F3A family: sound command queue -------------------------------- */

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

/* ---- 0x0C3A08: claim a free 32-byte record out of the 16-slot ring ------ */

/* Same as 0x0C3A0E but entering at 0x0C3A1A, i.e. without the +0x10A < 11
 * test. Z = 1 on failure, D0 = 0xFF on success (both restored on exit). */
static int h_claim(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t d0, d1;
    uint32_t a0;

    r->a[7] = sp - 12u;                              /* 0x0C3A08 movem.l d0-d1/a1 */
    wr32(m, r->a[7] + 0u, r->a[1]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[0]);

    if ((int16_t)rd16(m, a4 + 0x014Cu) >= 15)        /* 0x0C3A1A cmpi #$f / bge */
        goto fail;
    d0 = rd16(m, a4 + 0x0210u);                      /* 0x0C3A22 */
    a0 = a4 + 0x0214u;                               /* 0x0C3A26 */
    do {
        d0 = (uint16_t)((d0 + 1u) & 0x000Fu);        /* 0x0C3A2A/0x0C3A2C */
        d1 = (uint16_t)(d0 << 5);                    /* 0x0C3A30/0x0C3A32 */
    } while ((int8_t)rd8(m, a0 + d1) < 0);           /* 0x0C3A34 bmi */
    wr16(m, a4 + 0x0210u, d0);                       /* 0x0C3A3A */
    a0 += (uint32_t)(int32_t)(int16_t)d1;            /* 0x0C3A3E adda.w */
    r->a[0] = a0;
    wr16(m, a4 + 0x014Cu, (uint16_t)(rd16(m, a4 + 0x014Cu) + 1u)); /* 0x0C3A40 */
    wr16(m, a4 + 0x0108u, (uint16_t)(rd16(m, a4 + 0x0108u) + 1u)); /* 0x0C3A44 */
    wr16(m, a4 + 0x010Au, (uint16_t)(rd16(m, a4 + 0x010Au) + 1u)); /* 0x0C3A48 */
    d0 = rd16(m, a4 + 0x014Cu);                      /* 0x0C3A4C */
    wr32(m, a4 + 0x0150u + (uint32_t)(int32_t)(int16_t)d0 * 4u, a0); /* 0x0C3A50 */
    d0 = rd16(m, a4 + 0x0108u);                      /* 0x0C3A58 */
    wr32(m, a4 + 0x010Cu + (uint32_t)(int32_t)(int16_t)d0 * 4u, a0); /* 0x0C3A5C */
    wr8(m, a0 + 0x1Eu, 0xFFu);                       /* 0x0C3A64 st.b */
    wr8(m, a0 + 0x00u, 0xFFu);                       /* 0x0C3A68 st.b */
    wr8(m, a0 + 0x1Fu, 0x00u);                       /* 0x0C3A6A sf.b */
    wr16(m, a0 + 0x1Cu, 0u);                         /* 0x0C3A6E clr.w */
    wr32(m, a0 + 0x08u, 0x00008000u);                /* 0x0C3A72 */
    wr32(m, a0 + 0x0Cu, 0x00008000u);                /* 0x0C3A7C */
    d0 = 0x00FFu;                                    /* 0x0C3A80 moveq #$ff */
    goto restore;

fail:
    d0 = 0x0000u;                                    /* 0x0C3A88 moveq #$0 */

restore:
    r->a[1] = rd32(m, r->a[7] + 0u);                 /* 0x0C3A82 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                               /* rts pops the return address */
    return d0 == 0u;
}

/* 0x0C3ADC: spawn the "+0x5 frame" effect record and point it at 0x0C3EE0. */
static void h_0C3ADC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2, a0;

    push_long(m, r, 0x0C3AE0u);                      /* 0x0C3ADC bsr $c3a08 */
    if (h_claim(m, r)) {                             /* 0x0C3AE0 beq 0x0C3B1C */
        r->a[7] += 4u;                               /* 0x0C3B1C rts */
        return;
    }
    d2 = set_word(r->d[2], rd16(m, a4 + 0x006Au));   /* 0x0C3AE2 */
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);                   /* 0x0C3AE6 move.w d2,-(a7) */
    push_word(m, r, 5u);                             /* 0x0C3AE8 */
    push_long(m, r, rd32(m, a4 + 0x009Cu));          /* 0x0C3AEC */
    push_long(m, r, 0x0C3AF6u);                      /* 0x0C3AF0 jsr $bfa46 */
    Ea_0BFA46(m, r);
    d0 = set_word(r->d[0], rd16(m, r->a[7]));        /* 0x0C3AF6 */
    d1 = set_word(r->d[1], rd16(m, r->a[7] + 2u));   /* 0x0C3AF8 */
    r->a[7] += 8u;                                   /* 0x0C3AFA + 2 pops */
    r->d[0] = d0;
    r->d[1] = d1;
    a0 = r->a[0];                                    /* the claimed record */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x00A0u))); /* 0x0C3AFC */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x00A4u))); /* 0x0C3B00 */
    r->d[0] = d0;
    r->d[1] = d1;
    wr16(m, a0 + 0x08u, (uint16_t)d0);               /* 0x0C3B04 */
    wr16(m, a0 + 0x0Cu, (uint16_t)d1);               /* 0x0C3B08 */
    wr8(m, a0 + 0x01u, (uint8_t)(d2 & 0xFFu));       /* 0x0C3B0C move.b d2 */
    wr8(m, a0 + 0x1Du, 0xFFu);                       /* 0x0C3B10 st.b */
    wr32(m, a0 + 0x04u, 0x000C3EE0u);                /* 0x0C3B14 */
    r->a[7] += 4u;                                   /* 0x0C3B1C rts */
}

/* 0x0C3B1E: same spawn with the +0x6 frame selector. */
static void h_0C3B1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2, a0;

    push_long(m, r, 0x0C3B22u);                      /* 0x0C3B1E bsr $c3a08 */
    if (h_claim(m, r)) {                             /* 0x0C3B22 beq 0x0C3B5E */
        r->a[7] += 4u;
        return;
    }
    d2 = set_word(r->d[2], rd16(m, a4 + 0x006Au));   /* 0x0C3B24 */
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);                   /* 0x0C3B28 */
    push_word(m, r, 6u);                             /* 0x0C3B2A */
    push_long(m, r, rd32(m, a4 + 0x009Cu));          /* 0x0C3B2E */
    push_long(m, r, 0x0C3B38u);                      /* 0x0C3B32 jsr $bfa46 */
    Ea_0BFA46(m, r);
    d0 = set_word(r->d[0], rd16(m, r->a[7]));        /* 0x0C3B38 */
    d1 = set_word(r->d[1], rd16(m, r->a[7] + 2u));   /* 0x0C3B3A */
    r->a[7] += 8u;                                   /* 0x0C3B3C */
    r->d[0] = d0;
    r->d[1] = d1;
    a0 = r->a[0];
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x00A0u))); /* 0x0C3B3E */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x00A4u))); /* 0x0C3B42 */
    r->d[0] = d0;
    r->d[1] = d1;
    wr16(m, a0 + 0x08u, (uint16_t)d0);               /* 0x0C3B46 */
    wr16(m, a0 + 0x0Cu, (uint16_t)d1);               /* 0x0C3B4A */
    wr8(m, a0 + 0x01u, (uint8_t)(d2 & 0xFFu));       /* 0x0C3B4E */
    wr8(m, a0 + 0x1Du, 0xFFu);                       /* 0x0C3B52 */
    wr32(m, a0 + 0x04u, 0x000C3EE0u);                /* 0x0C3B56 */
    r->a[7] += 4u;                                   /* 0x0C3B5E rts */
}

/* 0x0C1B98: run the two effect spawns when script flag bit 19 is set. */
static void h_0C1B98(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t script = rd32(m, a4 + 0x009Cu);

    if ((rd32(m, script + 0x0020u) & 0x00080000u) != 0u) { /* bftst {12:1} */
        push_long(m, r, 0x0C1BAAu);                  /* 0x0C1BA4 jsr $c3adc */
        h_0C3ADC(m, r);
        push_long(m, r, 0x0C1BB0u);                  /* 0x0C1BAA jsr $c3b1e */
        h_0C3B1E(m, r);
    }
    r->a[7] += 4u;                                   /* 0x0C1BB0 rts */
}

/* ---- small per-frame steps -------------------------------------------- */

/* 0x0C0196: fall through into the 0x0C019E easing only when +0x7E is clear. */
static void h_0C0196(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[4] + 0x007Eu) != 0u) {          /* 0x0C019A bne 0x0C03CA */
        r->a[7] += 4u;
        return;
    }
    Ea_0C019E(m, r);                                 /* 0x0C019E fall-through */
}

/* 0x0C1A1E: latch the pending step of the object at +0x42 into +0x48/+0x4A. */
static void h_0C1A1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x0042u);             /* 0x0C1A1E move.l $42(a4),d0 */
    uint32_t a0;

    r->d[0] = d0;
    if ((int32_t)d0 <= 0)                            /* 0x0C1A22 ble 0x0C1A4C */
        goto clear48;
    a0 = d0;                                         /* 0x0C1A24 movea.l d0,a0 */
    r->a[0] = a0;
    if (rd16(m, a0 + 0x0004u) == 0u)                 /* 0x0C1A2A beq 0x0C1A48 */
        goto clear42;
    d0 = set_word(d0, (uint16_t)(rd16(m, a0 + 0x0018u) | rd16(m, a0 + 0x001Au)));
    r->d[0] = d0;
    if ((uint16_t)d0 == 0u)                          /* 0x0C1A34 beq 0x0C1A48 */
        goto clear42;
    wr16(m, a4 + 0x0048u, rd16(m, a0 + 0x0018u));    /* 0x0C1A36 */
    wr16(m, a4 + 0x004Au, rd16(m, a0 + 0x001Au));    /* 0x0C1A3C */
    if ((int16_t)rd16(m, a4 + 0x0086u) >= 0)         /* 0x0C1A46 bpl 0x0C1A54 */
        goto out;

clear42:
    wr32(m, a4 + 0x0042u, 0u);                       /* 0x0C1A48 clr.l */
clear48:
    wr16(m, a4 + 0x0048u, 0u);                       /* 0x0C1A4C clr.w */
    wr16(m, a4 + 0x004Au, 0u);                       /* 0x0C1A50 clr.w */
out:
    r->a[7] += 4u;                                   /* 0x0C1A54 rts */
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

/* 0x0C2ECC: the two contact points (+0x82C/+0x82E) from frame selectors 2/3. */
static void h_0C2ECC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];

    push_word(m, r, rd16(m, a4 + 0x006Au));          /* 0x0C2ECC */
    push_word(m, r, 2u);                             /* 0x0C2ED0 */
    push_long(m, r, rd32(m, a4 + 0x009Cu));          /* 0x0C2ED4 */
    push_long(m, r, 0x0C2EDEu);                      /* 0x0C2ED8 jsr $bfa46 */
    Ea_0BFA46(m, r);
    d2 = set_word(d2, rd16(m, r->a[7]));             /* 0x0C2EDE move.w (a7)+,d2 */
    d3 = set_word(d3, rd16(m, r->a[7] + 2u));        /* 0x0C2EE0 */
    r->a[7] += 8u;                                   /* + two word pops */

    push_word(m, r, rd16(m, a4 + 0x006Au));          /* 0x0C2EE4 */
    push_word(m, r, 3u);                             /* 0x0C2EE8 */
    push_long(m, r, rd32(m, a4 + 0x009Cu));          /* 0x0C2EEC */
    push_long(m, r, 0x0C2EF6u);                      /* 0x0C2EF0 jsr $bfa46 */
    Ea_0BFA46(m, r);
    d0 = set_word(d0, rd16(m, r->a[7]));             /* 0x0C2EF6 move.w (a7)+,d0 */
    d1 = set_word(d1, rd16(m, r->a[7] + 2u));        /* 0x0C2EF8 */
    r->a[7] += 8u;                                   /* + two word pops */

    if ((int16_t)(uint16_t)d0 < (int16_t)(uint16_t)d2) { /* 0x0C2EFE bge */
        uint32_t t;
        t = d2; d2 = d0; d0 = t;                     /* 0x0C2F00 exg.l d2,d0 */
        t = d3; d3 = d1; d1 = t;                     /* 0x0C2F02 exg.l d3,d1 */
    }
    if (rd16(m, a4 + 0x006Au) != 0u) {               /* 0x0C2F04 beq 0x0C2F0E */
        uint32_t t;
        t = d2; d2 = d0; d0 = t;                     /* 0x0C2F0A */
        t = d3; d3 = d1; d1 = t;                     /* 0x0C2F0C */
    }
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 4u)); /* 0x0C2F0E subq.w #4 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x00A0u))); /* 0x0C2F10 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x00A4u))); /* 0x0C2F14 */
    wr16(m, a4 + 0x082Cu, (uint16_t)d0);             /* 0x0C2F18 */
    wr16(m, a4 + 0x082Eu, (uint16_t)d1);             /* 0x0C2F1C */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] += 4u;                                   /* 0x0C2F20 rts */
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
    Ea_0C25A6(m, r);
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

/* 0x0C20D6: contact probe in front of the object; D2 = 0xFF on a hit. */
static void h_0C20D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0];
    uint16_t w;

    if (rd32(m, a4 + 0x009Cu) == 0u)                 /* 0x0C20D6 beq.w */
        goto l216a;
    if ((int16_t)rd16(m, a4 + 0x0086u) < 0)          /* 0x0C20E2 bmi.w */
        goto l216a;
    if ((int32_t)rd32(m, a4 + 0x0042u) <= 0)         /* 0x0C20EA ble */
        goto l216a;
    if (rd16(m, a4 + 0x0046u) != 0u)                 /* 0x0C20F0 bne */
        goto l216a;

    d2 = set_word(d2, (uint16_t)(rd16(m, a4 + 0x00E2u) + rd16(m, a4 + 0x00A0u)));
    d3 = set_word(d3, rd16(m, a4 + 0x0066u));
    d0 = rd32(m, rd32(m, a4 + 0x00AEu) + 0x000Cu);   /* 0x0C20FE ([$ae,a4],$c) */
    d0 &= 0x00002000u;                               /* 0x0C2106 andi.l */
    if (d0 != 0u) {                                  /* 0x0C210C beq */
        if (rd16(m, a4 + 0x006Au) != 0u)             /* 0x0C2112 bne */
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 6u)); /* 0x0C2118 */
        else
            d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 6u)); /* 0x0C2114 */
    }
    d1 = set_word(d3, (uint16_t)d3);                 /* 0x0C211A move.w d3,d1 */
    d0 = set_word(d0, (uint16_t)d2);                 /* 0x0C211C move.w d2,d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C211E addq.w #1 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0C2126u);                      /* 0x0C2120 jsr $bd8ce */
    Ea_0BD8CE(m, r);
    d0 = r->d[0];
    a0 = r->a[0];

    d1 = set_word(d1, (uint16_t)(rd16(m, a4 + 0x00EAu) + rd16(m, a4 + 0x00A4u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 0x0C212E subq.w #1 */
    if ((int16_t)(uint16_t)d1 > (int16_t)(uint16_t)d0) /* 0x0C2132 bgt */
        goto l216a;
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d0)); /* 0x0C2134 */
    d1 = set_word(d1, (uint16_t)d0);                 /* 0x0C2136 */
    d0 = set_word(d0, (uint16_t)d2);                 /* 0x0C2138 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x0C2140u);                      /* 0x0C213A jsr $bd546 */
    (void)h_BD546(m, r, a5, &r->d[0], &r->d[1], &r->a[0]);
    d0 = r->d[0];
    a0 = r->a[0];
    if ((int16_t)(uint16_t)d0 < 0)                   /* 0x0C2140 bpl */
        goto l216a;

    d1 = set_word(d1, (uint16_t)(rd16(m, a4 + 0x00F4u) + rd16(m, a4 + 0x00A4u)));
    d0 = set_word(d0, (uint16_t)d2);                 /* 0x0C214A */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    push_long(m, r, 0x0C2152u);                      /* 0x0C214C jsr $bd546 */
    (void)h_BD546(m, r, a5, &r->d[0], &r->d[1], &r->a[0]);
    d0 = r->d[0];
    a0 = r->a[0];
    if ((int16_t)(uint16_t)d0 <= 0)                  /* 0x0C2152 ble */
        goto l216a;
    w = (uint16_t)((uint16_t)d0 - 2u);               /* 0x0C2154 subq.w #2 */
    d0 = set_word(d0, w);
    if (w != 0u)                                     /* 0x0C2156 bne */
        goto l216a;
    if (rd16(m, a0 + 0x0004u) == 0u)                 /* 0x0C2158 beq */
        goto l216a;
    if ((int16_t)rd16(m, a0 + 0x001Eu) >= 0)         /* 0x0C2162 bge */
        goto l216a;
    d3 = set_word(d3, (uint16_t)(0u - (uint16_t)d3)); /* 0x0C2164 neg.w d3 */
    d2 = set_word(d2, 0x00FFu);                      /* 0x0C2166 moveq #$ff,d2 */
    goto out;

l216a:
    d2 = set_word(d2, 0u);                           /* 0x0C216A moveq #$0,d2 */
out:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] += 4u;                                   /* 0x0C216C rts */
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

/* ---- the routine ------------------------------------------------------- */

int Ea_0C2DDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0;

    /* 0x0C2DDA tst.w $1bee(a5) ; 0x0C2DDE bne.b 0x0C2E08 */
    if (rd16(m, a5 + 0x1BEEu) != 0u)
        goto l2e08;

    /* 0x0C2DE0 tst.l $9c(a4) ; 0x0C2DE4 ble.b 0x0C2E0E */
    if ((int32_t)rd32(m, a4 + 0x009Cu) <= 0)
        goto l2e0e;
    /* 0x0C2DE6 tst.w $828(a4) ; 0x0C2DEA bne.w 0x0C2AD8 */
    if (rd16(m, a4 + 0x0828u) != 0u)
        goto l2ad8;
    /* 0x0C2DEE tst.w $82a(a4) ; 0x0C2DF2 bpl.b 0x0C2E0E */
    if ((int16_t)rd16(m, a4 + 0x082Au) >= 0)
        goto l2e0e;
    /* 0x0C2DF4 tst.w $826(a4) ; 0x0C2DF8 beq.w 0x0C2E0E */
    if (rd16(m, a4 + 0x0826u) == 0u)
        goto l2e0e;
    /* 0x0C2DFC move.l $5a(a4),d0 ; 0x0C2E00 sub.l d0,$52(a4) ; bra 0x0C2AD8 */
    d0 = rd32(m, a4 + 0x005Au);
    r->d[0] = d0;
    wr32(m, a4 + 0x0052u, rd32(m, a4 + 0x0052u) - d0);
    goto l2ad8;

l2ad8:
    /* 0x0C2AD8: the "landing" entry of this driver. */
    wr16(m, a4 + 0x0070u, 0x0258u);                  /* 0x0C2AD8 */
    wr16(m, a4 + 0x082Cu, rd16(m, a4 + 0x00BAu));    /* 0x0C2ADE */
    wr16(m, a4 + 0x082Eu, rd16(m, a4 + 0x00BEu));    /* 0x0C2AE4 */
    wr16(m, a4 + 0x082Eu, (uint16_t)(rd16(m, a4 + 0x082Eu) - 4u)); /* 0x0C2AEA */
    push_long(m, r, 0x0C2AF4u);                      /* 0x0C2AEE jsr $bfa38 */
    Ea_0BFA38(m, r);
    push_long(m, r, 0x0C2AFAu);                      /* 0x0C2AF4 jsr $c1a1e */
    h_0C1A1E(m, r);
    push_long(m, r, 0x0C2B00u);                      /* 0x0C2AFA jsr $c18f2 */
    if (Ea_0C18F2(m, r) != 0) return -1;
    push_long(m, r, 0x0C2B06u);                      /* 0x0C2B00 jsr $c1e20 */
    Ea_0C1E20(m, r);
    goto l2b48;                                      /* 0x0C2B06 bra.w */

l2e08:
    wr16(m, a4 + 0x082Au, 0x00B4u);                  /* 0x0C2E08 move.w #$b4 */

l2e0e:
    push_long(m, r, 0x0C2E14u);                      /* 0x0C2E0E jsr $bfa38 */
    Ea_0BFA38(m, r);
    push_long(m, r, 0x0C2E1Au);                      /* 0x0C2E14 jsr $c1a1e */
    h_0C1A1E(m, r);
    push_long(m, r, 0x0C2E20u);                      /* 0x0C2E1A jsr $c18f2 */
    if (Ea_0C18F2(m, r) != 0) return -1;
    push_long(m, r, 0x0C2E26u);                      /* 0x0C2E20 jsr $c00a2 */
    Ea_0C00A2(m, r);
    push_long(m, r, 0x0C2E2Cu);                      /* 0x0C2E26 jsr $c1a8c */
    h_0C1A8C(m, r);
    push_long(m, r, 0x0C2E32u);                      /* 0x0C2E2C jsr $c05a2 */
    Ea_0C05A2(m, r);
    push_long(m, r, 0x0C2E38u);                      /* 0x0C2E32 jsr $c03cc */
    h_0C03CC(m, r);
    push_long(m, r, 0x0C2E3Eu);                      /* 0x0C2E38 jsr $bfc56 */
    if (Ea_0BFC56(m, r) != 0) return -1;
    push_long(m, r, 0x0C2E44u);                      /* 0x0C2E3E jsr $bfa96 */
    Ea_0BFA96(m, r);
    push_long(m, r, 0x0C2E4Au);                      /* 0x0C2E44 jsr $c0196 */
    h_0C0196(m, r);

    /* 0x0C2E4A tst.w $848(a4) ; 0x0C2E4E bne.b 0x0C2E62 */
    if (rd16(m, a4 + 0x0848u) == 0u) {
        push_long(m, r, 0x0C2E56u);                  /* 0x0C2E50 jsr $c07d6 */
        Ea_0C07D6(m, r);
        push_long(m, r, 0x0C2E5Cu);                  /* 0x0C2E56 jsr $c177a */
        Ea_0C177A(m, r);
        push_long(m, r, 0x0C2E62u);                  /* 0x0C2E5C jsr $c0e92 */
        Ea_0C0E92(m, r);
    }
    push_long(m, r, 0x0C2E68u);                      /* 0x0C2E62 jsr $c1b98 */
    h_0C1B98(m, r);
    push_long(m, r, 0x0C2E6Eu);                      /* 0x0C2E68 jsr $c2062 */
    Ea_0C2062(m, r);
    push_long(m, r, 0x0C2E72u);                      /* 0x0C2E6E bsr $c2ecc */
    h_0C2ECC(m, r);

    /* 0x0C2E72 tst.w $1bee(a5) ; 0x0C2E76 bne.b 0x0C2EBA */
    if (rd16(m, a5 + 0x1BEEu) != 0u)
        goto l2eba;

    /* 0x0C2E78 jsr $c216e ; 0x0C2E7E beq.b 0x0C2E9A */
    push_long(m, r, 0x0C2E7Eu);
    Ea_0C216E(m, r);
    if ((uint16_t)r->d[2] != 0u)                     /* Z from moveq #$ff,d2 */
        return -1;         /* 0x0C2E80 jsr $c2216 ; jmp (a0): script handler */
    push_long(m, r, 0x0C2EA0u);                      /* 0x0C2E9A jsr $c20d6 */
    h_0C20D6(m, r);
    if ((uint16_t)r->d[2] != 0u)                     /* 0x0C2EA0 beq.b 0x0C2EBA */
        return -1;         /* 0x0C2EA2 jsr $c2204 ; jmp (a0): script handler */
    goto l2eba;

l2b48:
    /* 0x0C2B48: the shared tail of the 0x0C2AD8 entry. */
    push_long(m, r, 0x0C2B4Eu);                      /* 0x0C2B48 jsr $c1a8c */
    h_0C1A8C(m, r);
    push_long(m, r, 0x0C2B54u);                      /* 0x0C2B4E jsr $c05a2 */
    Ea_0C05A2(m, r);
    push_long(m, r, 0x0C2B5Au);                      /* 0x0C2B54 jsr $c03cc */
    h_0C03CC(m, r);
    push_long(m, r, 0x0C2B60u);                      /* 0x0C2B5A jsr $bfa96 */
    Ea_0BFA96(m, r);
    push_long(m, r, 0x0C2B66u);                      /* 0x0C2B60 jsr $c0196 */
    h_0C0196(m, r);
    if (rd16(m, a4 + 0x0848u) == 0u) {               /* 0x0C2B66 bne.b */
        push_long(m, r, 0x0C2B72u);                  /* 0x0C2B6C jsr $c07d6 */
        Ea_0C07D6(m, r);
        push_long(m, r, 0x0C2B78u);                  /* 0x0C2B72 jsr $c177a */
        Ea_0C177A(m, r);
        push_long(m, r, 0x0C2B7Eu);                  /* 0x0C2B78 jsr $c0e92 */
        Ea_0C0E92(m, r);
    }
    push_long(m, r, 0x0C2B84u);                      /* 0x0C2B7E jsr $c205a */
    h_0C205A(m, r);
    d0 = rd32(m, rd32(m, a4 + 0x00AEu) + 0x000Cu);   /* 0x0C2B84 ([$ae,a4],$c) */
    d0 &= 0x00000800u;                               /* 0x0C2B8C andi.l #$800 */
    if (d0 != 0u) {                                  /* 0x0C2B92 beq.b */
        wr32(m, a4 + 0x0056u, rd32(m, a4 + 0x0052u)); /* 0x0C2B94 */
        wr16(m, a4 + 0x082Au, 0x00B4u);              /* 0x0C2B9A */
    }
    if (rd16(m, a5 + 0x1BEEu) != 0u)                 /* 0x0C2BA4 bne.b */
        goto l2be8;
    push_long(m, r, 0x0C2BACu);                      /* 0x0C2BA6 jsr $c216e */
    Ea_0C216E(m, r);
    if ((uint16_t)r->d[2] != 0u)                     /* 0x0C2BAC beq.b */
        return -1;         /* 0x0C2BAE jsr $c2216 ; jmp (a0): script handler */
    push_long(m, r, 0x0C2BC8u);                      /* 0x0C2BC8 jsr $c20d6 */
    h_0C20D6(m, r);
    if ((uint16_t)r->d[2] != 0u)                     /* 0x0C2BCE beq.b */
        return -1;         /* 0x0C2BD0 jsr $c2204 ; jmp (a0): script handler */

l2be8:
l2eba:
    push_long(m, r, 0x0C2EC0u);                      /* 0x0C2EBA jsr $c2416 */
    h_0C2416(m, r);
    push_long(m, r, 0x0C2EC6u);                      /* 0x0C2EC0 jsr $c2706 */
    h_0C2706(m, r);
    /* 0x0C2EC6 / 0x0C2BF4 jmp $c24d4.l: tail call, pops our own return */
    if (Ea_0C24D4(m, r) != 0) return -1;
    return 0;
}
