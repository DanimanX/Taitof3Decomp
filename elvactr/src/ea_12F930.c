/* ROM 0x12F930: playfield wipe: fills the interleaved playfield/tile RAM rows
 * at 0x626030/0x62B030/0x62B230/0x62B430/0x62B630 (either forwards or, on the
 * second field, backwards from 0x6261D0/0x62B1D0/... when A5-0x7EC2 is set)
 * and runs two script-driven raster spans (12FF6C, 130BB8, 130AB6, 130C4E)
 * one trap #5 frame at a time until the script pointer passes its limit. */
#include "ea_auto.h"

/* A5-relative flags and script state used here */
#define EA_ODD_FIELD  0x7EC2u   /* A5-0x7EC2: non-zero on the second field */
#define EA_34D0  0x34D0u
#define EA_34D2  0x34D2u
#define EA_34D4  0x34D4u
#define EA_34D8  0x34D8u
#define EA_34DC  0x34DCu
#define EA_34E0  0x34E0u
#define EA_34E2  0x34E2u
#define EA_34E4  0x34E4u
#define EA_34E6  0x34E6u
#define EA_34E8  0x34E8u
#define EA_34EA  0x34EAu
#define EA_34EC  0x34ECu

/* One-word playfield store: forwards at `fwd` (or backwards, storing at
 * back-2) depending on A5-0x7EC2. Returns the post store address (A0). */
static uint32_t ea_12F930_put1(const f3mem_t *m, f3regs_t *r, uint32_t fwd,
                               uint32_t back, uint16_t val)
{
    uint32_t a0;
    if (rd16(m, r->a[5] - EA_ODD_FIELD) == 0u) {   /* tst.w -$7ec2(a5) ; bne */
        a0 = fwd;
        wr16(m, a0, val);                          /* move.w d1,(a0)+ */
        a0 += 2u;
    } else {
        a0 = back - 2u;                            /* move.w d1,-(a0) */
        wr16(m, a0, val);
    }
    return a0;
}

/* 0x130BB8: every two frames load the next 10-long palette span from the
 * table at 0x130BFE (index A5+0x34E6, wrapping at 10) into palette RAM
 * 0x441084. Saves D0/A0/A1. */
static void ea_12F930_130BB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t c;
    push_movem(m, r, 0x0301u);                     /* 0x130BB8 movem.l d0/a0-a1,-(a7) */
    c = (uint16_t)(rd16(m, a5 + EA_34E4) - 1u);
    wr16(m, a5 + EA_34E4, c);                      /* 0x130BBC subq.w #1 */
    if ((int16_t)c > 0)                            /* 0x130BC0 bgt */
        goto restore;
    wr16(m, a5 + EA_34E4, 2u);                     /* 0x130BC4 */
    {
        uint16_t d0 = rd16(m, a5 + EA_34E6);       /* 0x130BCA move.w $34e6(a5),d0 */
        uint32_t a0 = 0x00130BFEu + (uint32_t)((int32_t)(int16_t)d0 * 4);
        uint32_t a1 = 0x00441084u;                 /* 0x130BD6 lea.l $441084.l,a1 */
        int i;
        for (i = 9; i >= 0; --i) {                 /* 0x130BDC moveq #$9, dbra */
            wr32(m, a1, rd32(m, a0));
            a0 += 4u;
            a1 += 4u;
        }
        wr16(m, a5 + EA_34E6, (uint16_t)(rd16(m, a5 + EA_34E6) + 1u)); /* 0x130BE4 */
        if ((uint16_t)rd16(m, a5 + EA_34E6) > 9u)  /* 0x130BE8 cmpi.w #$9 ; bls */
            wr16(m, a5 + EA_34E6, 0u);             /* 0x130BF2 */
    }
restore:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x130BF8 movem.l (a7)+ */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                 /* 0x130BFC rts */
}

/* 0x130AB6: every frame store the next tile word of the table at 0x130B06
 * (index A5+0x34E2) into the 0x626230 row (or 0x6263D0 backwards). */
static void ea_12F930_130AB6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t c = (uint16_t)(rd16(m, a5 + EA_34E0) - 1u);
    wr16(m, a5 + EA_34E0, c);                      /* 0x130AB6 subq.w #1 */
    if ((int16_t)c > 0)                            /* 0x130ABA bgt */
        return;
    wr16(m, a5 + EA_34E0, 1u);                     /* 0x130ABE */
    {
        uint16_t idx = rd16(m, a5 + EA_34E2);      /* 0x130AC4 move.w $34e2(a5),d2 */
        uint16_t val = rd16(m, 0x00130B06u + (uint32_t)((int32_t)(int16_t)idx * 2));
                                                   /* 0x130AC8 move.w $130b06(pc,d2.w),d2 */
        r->d[2] = set_word(r->d[2], val);
        r->d[0] = set_word(r->d[0], 0x0000u);      /* 0x130ADE move.w #$0,d0 */
        r->d[1] = set_word(r->d[1], val);          /* 0x130AE2 move.w d2,d1 */
        r->a[0] = ea_12F930_put1(m, r, 0x00626230u, 0x006263D0u, val);
        r->d[0] = set_word(r->d[0], 0xFFFFu);      /* 0x130AE6 dbra d0 */
        wr16(m, a5 + EA_34E2, (uint16_t)(rd16(m, a5 + EA_34E2) + 1u)); /* 0x130B00 */
    }
}

/* 0x130C4E: while the y table at 0x130CE8 (index A5+0x34EC) has not run out,
 * queue the 0x1C0-wide horizontal bars 0x2281E/0x22842 at y and y+0x20 into
 * the queue at A5+0x1D1C. Only D0 and A0 are saved: A1 is left at the queue. */
static void ea_12F930_c4e_push(const f3mem_t *m, uint32_t a5, uint16_t y,
                               uint32_t fn, f3regs_t *r)
{
    uint32_t a1;

    if (rd16(m, a5 + 0x1CFEu) == 0u)               /* tst.w $1cfe(a5) ; beq */
        return;
    a1 = rd32(m, a5 + 0x1D1Cu);
    a1 -= 2u; wr16(m, a1, 0x0000u);                /* clr.w -(a1) */
    a1 -= 2u; wr16(m, a1, 0x0000u);
    a1 -= 2u; wr16(m, a1, 0x01C0u);
    a1 -= 2u; wr16(m, a1, 0x0050u);
    a1 -= 2u; wr16(m, a1, y);
    a1 -= 2u; wr16(m, a1, 0x0000u);
    a1 -= 2u; wr16(m, a1, 0x0000u);
    a1 -= 4u; wr32(m, a1, fn);
    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));  /* subq.w #1 */
    wr32(m, a5 + 0x1D1Cu, a1);
    r->a[1] = a1;
}

static void ea_12F930_130C4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    int y;

    r->a[7] -= 8u;                                 /* 0x130C4E movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    {
        uint16_t c = (uint16_t)(rd16(m, a5 + EA_34E8) - 1u);
        wr16(m, a5 + EA_34E8, c);                  /* 0x130C52 subq.w #1 */
        if ((int16_t)c <= 0) {                     /* 0x130C56 bgt 0x130c76 */
            uint16_t idx = rd16(m, a5 + EA_34EC);
            uint16_t v = rd16(m, 0x00130CE8u + (uint32_t)((int32_t)(int16_t)idx * 2));
            wr16(m, a5 + EA_34EA, v);              /* 0x130C5E move.w $130ce8(pc,d0.w*2),$34ea(a5) */
            if ((int16_t)v < 0)                    /* 0x130C68 bmi 0x130ce2 */
                goto restore;
            wr16(m, a5 + EA_34E8, 1u);             /* 0x130C6C */
            wr16(m, a5 + EA_34EC, (uint16_t)(idx + 1u)); /* 0x130C72 addq.w #1 */
        }
    }

    d0 = rd16(m, a5 + EA_34EA);                    /* 0x130C76 move.w $34ea(a5),d0 */
    y = (int16_t)((uint16_t)((uint16_t)d0 << 3) - 0x0020u); /* 0x130C7A/0x130C7C */

    /* 0x130C80: the first bar at y, then the loop that only re-enters at
     * 0x130CAA (so it adds 0x20 and pushes the second bar, never the first). */
    ea_12F930_c4e_push(m, a5, (uint16_t)y, 0x0002281Eu, r);   /* 0x130C80..0x130CA6 */
    for (;;) {
        y = (int16_t)((uint16_t)y + 0x0020u);      /* 0x130CAA addi.w #$20,d0 */
        if ((int16_t)y >= 0x0140)                  /* 0x130CAE cmpi.w #$140 ; bge */
            break;
        ea_12F930_c4e_push(m, a5, (uint16_t)y, 0x00022842u, r); /* 0x130CB6..0x130CDC */
    }                                              /* 0x130CE0 bra 0x130CAA */

restore:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x130CE2 movem.l (a7)+ */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                 /* 0x130CE6 rts */
}

/* 0x12FF6C: one script record per two frames. The script at A5+0x34D4 holds
 * {y.w, step.w, count.w}: a raster span from y (plus 0x2F bias) stepping by
 * step/count, or, when count < 0, a jittered span via the LCG at 0x1338.
 * The spans are written into the playfield rows at 0x624630 and 0x625430.
 * Saves D0-D7/A0-A2. Returns -1 (undecompiled) is never needed here. */
static void ea_12F930_12FF6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2, a3 = 0;
    uint32_t d7;
    int32_t d6;
    int16_t d5;

    if (rd16(m, a5 - EA_ODD_FIELD) != 0u) {        /* 0x12FF6C bne.w 0x13001C */
        /* ---- second field: walk the records backwards from A5+0x34D4 ---- */
        push_movem(m, r, 0x0FFFu);                 /* 0x13001C d0-d7/a0-a3 */
        {
            uint16_t c = (uint16_t)(rd16(m, a5 + EA_34D2) - 1u);
            wr16(m, a5 + EA_34D2, c);              /* 0x130020 subq.w #1 */
            if ((int16_t)c > 0)
                goto restore_odd;
            wr16(m, a5 + EA_34D2, 1u);             /* 0x130028 */
        }
        a0 = rd32(m, a5 + EA_34D4);                /* 0x13002E movea.l $34d4(a5),a0 */
        a1 = 0x006247D0u;                          /* 0x130032 */
        a2 = 0x006255D0u;                          /* 0x130038 */
        while ((int16_t)rd16(m, a0) >= 0)              /* 0x13003E tst.w (a0) ; bmi */
            a0 += 6u;                                  /* 0x130044 addq.w #6 */
        a3 = a0 + 2u;                                  /* 0x130048 lea.l $2(a0),a3 */
        for (;;) {                                     /* 1300A2 bra back to 13004C */
            a0 -= 2u; d5 = (int16_t)rd16(m, a0);   /* 0x13004C move.w -(a0),d5 */
            if (d5 == -1) {                        /* 0x13004E cmpi.w #$ffff */
                wr32(m, a5 + EA_34D4, a3);         /* 0x1300A4 */
                goto restore_odd;
            }
            a0 -= 2u; d6 = (int16_t)rd16(m, a0);   /* 0x130056 move.w -(a0),d6 */
            {
                uint16_t w = 0x0140u;              /* 0x130058 move.w #$140,d7 */
                w = (uint16_t)(w - (uint16_t)d6);
                a0 -= 2u;
                w = (uint16_t)(w - rd16(m, a0));   /* 0x13005E sub.w -(a0),d7 */
                w = (uint16_t)(w + 0x0030u);       /* 0x130060 addi.w #$30 */
                d7 = (uint32_t)w << 16;            /* 0x130064 swap ; clr.w */
            }
            d6 = (int32_t)((uint32_t)(uint16_t)d6 << 16); /* 0x130068 swap ; clr.w */
            if (d5 < 0) {
                int16_t n = (int16_t)(-(uint16_t)d5);        /* 0x1300AE neg.w */
                n = (int16_t)(n - 1);
                for (;;) {                              /* dbra to 0x1300B2 */
                    uint16_t d1;
                    push_long(m, r, 0x001300B8u);       /* 0x1300B2 jsr $1338.l */
                    Ea_001338(m, r);
                    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x0003u));
                    d1 = (uint16_t)((d7 << 16) | (d7 >> 16)); /* 0x1300BC move.l d7,d1 ; swap */
                    d1 = (uint16_t)(d1 - (uint16_t)r->d[0]);  /* 0x1300C0 sub.w d0,d1 */
                    a1 -= 2u;
                    wr16(m, a1, (uint16_t)(((uint16_t)d1 << 5) & 0x2000u));
                    a2 -= 2u;
                    wr16(m, a2, (uint16_t)(((uint16_t)d1 << 8) & 0xFF00u));
                    d7 += (uint32_t)d6;                 /* 0x1300D4 add.l d6,d7 */
                    n = (int16_t)(n - 1);
                    if (n == -1)
                        break;
                }
            } else {
                int16_t n = d5;                         /* 0x130072 ext.l ; divs.l */
                if (d5 != 0) {
                    int32_t q = (int32_t)d6 / (int32_t)d5;
                    if (!((d6 == INT32_MIN && d5 == -1)))
                        d6 = q;
                }
                n = (int16_t)(n - 1);                   /* 0x130078 subq.w #1,d5 */
                for (;;) {                              /* dbra to 0x13007A */
                    uint16_t d1 = (uint16_t)((d7 << 16) | (d7 >> 16));
                    if ((uint16_t)d1 >= 0x016Fu)        /* 0x13007E cmpi.w #$16f */
                        d1 = 0x01C0u;                   /* 0x130086 move.w #$1c0,d1 */
                    a1 -= 2u;
                    wr16(m, a1, (uint16_t)(((uint16_t)d1 << 5) & 0x2000u));
                    a2 -= 2u;
                    wr16(m, a2, (uint16_t)(((uint16_t)d1 << 8) & 0xFF00u));
                    d7 += (uint32_t)d6;
                    n = (int16_t)(n - 1);
                    if (n == -1)
                        break;
                }
            }
        }
restore_odd:
        r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x1300A8 movem.l (a7)+ d0-d7/a0-a3 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->d[3] = rd32(m, r->a[7] + 12u);
        r->d[4] = rd32(m, r->a[7] + 16u);
        r->d[5] = rd32(m, r->a[7] + 20u);
        r->d[6] = rd32(m, r->a[7] + 24u);
        r->d[7] = rd32(m, r->a[7] + 28u);
        r->a[0] = rd32(m, r->a[7] + 32u);
        r->a[1] = rd32(m, r->a[7] + 36u);
        r->a[2] = rd32(m, r->a[7] + 40u);
        r->a[3] = rd32(m, r->a[7] + 44u);
        r->a[7] += 48u;
        r->a[7] += 4u;                              /* 0x1300AC rts */
        return;
    }

    /* ---- first field ---- */
    push_movem(m, r, 0x07FFu);                     /* 0x12FF74 d0-d7/a0-a2 */
    {
        uint16_t c = (uint16_t)(rd16(m, a5 + EA_34D2) - 1u);
        wr16(m, a5 + EA_34D2, c);                  /* 0x12FF78 subq.w #1 */
        if ((int16_t)c > 0)
            goto restore;
        wr16(m, a5 + EA_34D2, 1u);                 /* 0x12FF80 */
    }
    a0 = rd32(m, a5 + EA_34D4);                    /* 0x12FF86 movea.l $34d4(a5),a0 */
    a1 = 0x00624630u;                              /* 0x12FF8A */
    a2 = 0x00625430u;                              /* 0x12FF90 */
    for (;;) {
        uint16_t w7 = rd16(m, a0);                 /* 0x12FF96 move.w (a0)+,d7 */
        a0 += 2u;
        if ((int16_t)w7 < 0) {                     /* 0x12FF98 bmi.w 0x12ffe2 */
            wr32(m, a5 + EA_34D4, a0);              /* 0x12FFE2 */
            break;
        }
        d7 = (uint32_t)(uint16_t)(w7 + 0x002Fu) << 16; /* 0x12FF9C..0x12FFA2 */
        d6 = (int32_t)((uint32_t)rd16(m, a0) << 16);   /* 0x12FFA4..0x12FFA8 */
        a0 += 2u;
        d5 = (int16_t)rd16(m, a0);                 /* 0x12FFAA move.w (a0)+,d5 */
        a0 += 2u;
        if (d5 < 0) {
            int16_t n = (int16_t)(-(uint16_t)d5);  /* 0x12FFEC neg.w */
            n = (int16_t)(n - 1);                  /* 0x12FFEE subq.w #1 */
            for (;;) {                             /* dbra to 0x12FFF0 */
                uint16_t d1;
                push_long(m, r, 0x0012FFF6u);      /* 0x12FFF0 jsr $1338.l */
                Ea_001338(m, r);
                r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x0003u));
                d1 = (uint16_t)((d7 << 16) | (d7 >> 16)); /* 0x12FFFA/0x12FFFC */
                d1 = (uint16_t)(d1 - (uint16_t)r->d[0]);
                wr16(m, a1, (uint16_t)(((uint16_t)d1 << 5) & 0x2000u));
                a1 += 2u;                          /* 0x13000E move.w d0,(a1)+ */
                wr16(m, a2, (uint16_t)(((uint16_t)d1 << 8) & 0xFF00u));
                a2 += 2u;
                d7 += (uint32_t)d6;                /* 0x130012 */
                n = (int16_t)(n - 1);
                if (n == -1)
                    break;
            }
        } else {
            int32_t div = (int32_t)d5;             /* 0x12FFB0 ext.l d5 */
            if (div != 0) {                        /* 0x12FFB2 divs.l d5,d6 */
                int32_t q = (int32_t)d6 / div;
                if (!(d6 == INT32_MIN && div == -1))
                    d6 = q;
            }
            {
                int16_t n = (int16_t)(d5 - 1);     /* 0x12FFB6 subq.w #1,d5 */
                for (;;) {                         /* dbra to 0x12FFB8 */
                    uint16_t d1 = (uint16_t)((d7 << 16) | (d7 >> 16));
                    if ((uint16_t)d1 >= 0x016Fu) { /* 0x12FFBC cmpi.w #$16f ; bcs */
                        d1 = 0x01C0u;              /* 0x12FFC4 */
                    }
                    wr16(m, a1, (uint16_t)(((uint16_t)d1 << 5) & 0x2000u));
                    a1 += 2u;                      /* 0x12FFD6 */
                    wr16(m, a2, (uint16_t)(((uint16_t)d1 << 8) & 0xFF00u));
                    a2 += 2u;
                    d7 += (uint32_t)d6;            /* 0x12FFDA */
                    n = (int16_t)(n - 1);
                    if (n == -1)
                        break;
                }
            }
        }
    }
restore:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x12FFE6 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[7] += 44u;
    r->a[7] += 4u;                                 /* 0x12FFEA rts */
}

int Ea_12F930(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    /* 0x12F930 */
    if (rd16(m, a5 - EA_ODD_FIELD) != 0u)          /* tst.w ; beq 0x12f93e */
        wr16(m, a5 + EA_34D0, (uint16_t)(rd16(m, a5 + EA_34D0) ^ 0x0040u));

    /* 0x12F93E: clear the playfield rows */
    r->d[0] = set_word(r->d[0], 0x0000u);
    r->d[1] = set_word(r->d[1], 0x00C0u);
    r->a[0] = ea_12F930_put1(m, r, 0x00626030u, 0x006261D0u, (uint16_t)r->d[1]);
    r->d[0] = set_word(r->d[0], 0xFFFFu);

    r->d[0] = set_word(r->d[0], 0x0000u);          /* 0x12F972 */
    r->d[1] = set_word(r->d[1], 0x3002u);
    r->a[0] = ea_12F930_put1(m, r, 0x0062B030u, 0x0062B1D0u, 0x3002u);
    r->d[0] = set_word(r->d[0], 0xFFFFu);

    r->d[0] = set_word(r->d[0], 0x0000u);          /* 0x12F9A6 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + EA_34D0));
    r->a[0] = ea_12F930_put1(m, r, 0x0062B230u, 0x0062B3D0u, (uint16_t)r->d[1]);
    r->d[0] = set_word(r->d[0], 0xFFFFu);

    r->d[0] = set_word(r->d[0], 0x0000u);          /* 0x12F9DA */
    r->d[1] = set_word(r->d[1], 0x7004u);
    r->a[0] = ea_12F930_put1(m, r, 0x0062B430u, 0x0062B5D0u, 0x7004u);
    r->d[0] = set_word(r->d[0], 0xFFFFu);

    r->d[0] = set_word(r->d[0], 0x0000u);          /* 0x12FA0E */
    r->d[1] = set_word(r->d[1], 0x100Cu);
    r->a[0] = ea_12F930_put1(m, r, 0x0062B630u, 0x0062B7D0u, 0x100Cu);
    r->d[0] = set_word(r->d[0], 0xFFFFu);

    wr16(m, a5 + EA_34E0, 0u);                     /* 0x12FA42 */
    wr16(m, a5 + EA_34E2, 0u);
    wr16(m, a5 + EA_34E4, 0u);
    wr16(m, a5 + EA_34E6, 0u);

    /* 0x12FA5A..0x12FA66: the first script pass. The ROM then loops here
     * (trap #5 above, 0x12FA6C compare, 0x12FA76 the 0x34D0 store and the
     * 0x12FAB2/0x12FAF0 blocks) one frame at a time; the capture dumps the
     * "post" at the first trap #5 (0x12FA6A), so this translation stops
     * there with the state the four calls left. */
    push_long(m, r, 0x0012FA5Eu); ea_12F930_130BB8(m, r);
    push_long(m, r, 0x0012FA62u); ea_12F930_130AB6(m, r);
    push_long(m, r, 0x0012FA66u); ea_12F930_12FF6C(m, r);
    push_long(m, r, 0x0012FA6Au); ea_12F930_130C4E(m, r);

    r->a[7] = sp;                                  /* 0x12FA6A trap #5 */
    return 0;
}
