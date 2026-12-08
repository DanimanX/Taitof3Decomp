/* Shared tail 0x04D482 and the routines it calls (0x025676, 0x04D612) are not
 * reachable through gl_auto.h, so they are reproduced in this file in the order
 * the ROM runs them.  The 0x04D218..0x04D314 states have no rts of their own
 * between them: each "re-arm" block falls through into the next state's code. */
#include "gl_auto.h"

/* ROM 0x025676: push the continuation and tail-call 0x025930 after 0x0256AA. */
static int sub_25676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x02567Au);                     /* 0x025676 jsr $256aa(pc) */
    if (Gl_0256AA(m, r) < 0) {
        return -1;
    }
    return Gl_025930(m, r);                         /* 0x02567A bra.w $25930 */
}

/* ROM 0x04D612: sample the three probe points stored at 0x04D6D0 and the three
 * at 0x04D6E4*32-level.. and accumulate the hit mask in $70(a4) / $72(a4). */
static int sub_4D612(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t idx;
    uint16_t w;

    wr16(m, a4 + 0x0072u, 0u);                      /* 0x04D612 clr.w $72(a4) */
    wr16(m, a4 + 0x0070u, 0u);                      /* 0x04D616 clr.w $70(a4) */

    r->d[2] = rd32(m, 0x04D6D0u);                   /* 0x04D620 move.l (a0),d2 */
    r->d[3] = rd32(m, 0x04D6D8u);                   /* 0x04D622 move.l $8(a0),d3 */
    r->d[4] = rd32(m, 0x04D6D4u);                   /* 0x04D626 move.l $4(a0),d4 */
    r->d[5] = rd32(m, 0x04D6DCu);                   /* 0x04D62A move.l $c(a0),d5 */
    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x04D62E movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] += r->d[0];                             /* 0x04D634 add.l d0,d2 */
    r->d[3] += r->d[0];                             /* 0x04D636 add.l d0,d3 */
    r->d[4] += r->d[1];                             /* 0x04D638 add.l d1,d4 */
    r->d[5] += r->d[1];                             /* 0x04D63A add.l d1,d5 */

    push_long(m, r, 0x04D642u);                     /* 0x04D63C jsr $25676.l */
    if (sub_25676(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x04D642 move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                  /* 0x04D644 beq */
        r->d[0] = set_word(r->d[0],                 /* 0x04D646 andi.w #$3fff,d0 */
                           (uint16_t)((uint16_t)r->d[0] & 0x3FFFu));
        w = (uint16_t)(rd16(m, a4 + 0x0070u) + (uint16_t)r->d[0]);
        wr16(m, a4 + 0x0070u, w);                   /* 0x04D64A add.w d0,$70(a4) */
        wr16(m, a4 + 0x0072u, (uint16_t)r->d[1]);   /* 0x04D64E move.w d1,$72(a4) */
    }

    w = (uint16_t)(rd16(m, a4 + 0x0062u) << 5);     /* 0x04D658 move.w $62(a4),d6 ; lsl.w #$5,d6 */
    r->d[6] = set_word(r->d[6], w);
    idx = (int32_t)(int16_t)(uint16_t)r->d[6];

    r->d[2] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x00));  /* 0x04D65E move.l (a0,d6.w),d2 */
    r->d[3] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x08));  /* 0x04D662 move.l $8(a0,d6.w),d3 */
    r->d[4] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x04));  /* 0x04D666 move.l $4(a0,d6.w),d4 */
    r->d[5] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x0C));  /* 0x04D66A move.l $c(a0,d6.w),d5 */
    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x04D66E movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] += r->d[0];                             /* 0x04D674 add.l d0,d2 */
    r->d[3] += r->d[0];                             /* 0x04D676 add.l d0,d3 */
    r->d[4] += r->d[1];                             /* 0x04D678 add.l d1,d4 */
    r->d[5] += r->d[1];                             /* 0x04D67A add.l d1,d5 */

    push_long(m, r, 0x04D682u);                     /* 0x04D67C jsr $25676.l */
    if (sub_25676(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x04D682 move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                  /* 0x04D684 beq */
        r->d[0] = set_word(r->d[0],                 /* 0x04D686 andi.w #$3fff,d0 */
                           (uint16_t)((uint16_t)r->d[0] & 0x3FFFu));
        w = (uint16_t)(rd16(m, a4 + 0x0070u) + (uint16_t)r->d[0]);
        wr16(m, a4 + 0x0070u, w);                   /* 0x04D68A add.w d0,$70(a4) */
        wr16(m, a4 + 0x0072u, (uint16_t)r->d[1]);   /* 0x04D68E move.w d1,$72(a4) */
    }

    r->d[2] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x10));  /* 0x04D698 move.l $10(a0,d6.w),d2 */
    r->d[3] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x18));  /* 0x04D69C move.l $18(a0,d6.w),d3 */
    r->d[4] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x14));  /* 0x04D6A0 move.l $14(a0,d6.w),d4 */
    r->d[5] = rd32(m, (uint32_t)(0x04D6E0 + idx + 0x1C));  /* 0x04D6A4 move.l $1c(a0,d6.w),d5 */
    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x04D6A8 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] += r->d[0];                             /* 0x04D6AE add.l d0,d2 */
    r->d[3] += r->d[0];                             /* 0x04D6B0 add.l d0,d3 */
    r->d[4] += r->d[1];                             /* 0x04D6B2 add.l d1,d4 */
    r->d[5] += r->d[1];                             /* 0x04D6B4 add.l d1,d5 */

    push_long(m, r, 0x04D6BCu);                     /* 0x04D6B6 jsr $25676.l */
    if (sub_25676(m, r) < 0) {
        return -1;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]); /* 0x04D6BC move.w d1,d0 */
    if ((uint16_t)r->d[1] != 0u) {                  /* 0x04D6BE beq */
        r->d[0] = set_word(r->d[0],                 /* 0x04D6C0 andi.w #$3fff,d0 */
                           (uint16_t)((uint16_t)r->d[0] & 0x3FFFu));
        w = (uint16_t)(rd16(m, a4 + 0x0070u) + (uint16_t)r->d[0]);
        wr16(m, a4 + 0x0070u, w);                   /* 0x04D6C4 add.w d0,$70(a4) */
        wr16(m, a4 + 0x0072u, (uint16_t)r->d[1]);   /* 0x04D6C8 move.w d1,$72(a4) */
    }
    r->a[7] += 4u;                                  /* 0x04D6CC rts */
    return 0;
}

/* ROM 0x04D482: shared step tail. */
static int tail_4D482(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    push_long(m, r, 0x04D486u);                     /* 0x04D482 jsr $4d612(pc) */
    if (sub_4D612(m, r) < 0) {
        return -1;
    }
    /* 0x04D486 nop */

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0070u)); /* 0x04D488 move.w $70(a4),d0 */
    if ((uint16_t)r->d[0] != 0u) {                  /* 0x04D48C beq */
        w = (uint16_t)(rd16(m, a4 + 0x0036u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x0036u, w);                   /* 0x04D48E sub.w d0,$36(a4) */
        if ((int16_t)w < 0) {                       /* 0x04D492 bmi.w $4d51c */
            /* 0x04D51C..0x04D53E: the hit threw the object off the field */
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0072u)); /* 0x04D51C move.w $72(a4),d1 */
            r->d[1] = set_word(r->d[1],             /* 0x04D520 andi.w #$c000,d1 */
                               (uint16_t)((uint16_t)r->d[1] & 0xC000u));
            r->d[1] = set_word(r->d[1],             /* 0x04D524 add.w $70(a4),d1 */
                               (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x0070u)));
            r->d[0] = 0x00000500u;                  /* 0x04D528 move.l #$500,d0 */
            push_long(m, r, 0x04D534u);             /* 0x04D52E jsr $1f24.l */
            if (Gl_001F24(m, r) < 0) {
                return -1;
            }
            w = (uint16_t)(rd16(m, r->a[5] - 0x4732u) + 3u);
            wr16(m, r->a[5] - 0x4732u, w);          /* 0x04D534 addq.w #$3,$b8ce(a5) */
            wr32(m, a4 + 0x7801u,                   /* 0x04D538 subi.l #$b00,$7801(a4) */
                 rd32(m, a4 + 0x7801u) - 0x00000B00u);
            return -1;                              /* 0x04D540 jmp $3af02.l (not translated) */
        }
        if ((int16_t)rd16(m, a4 + 0x003Au) < 0) {   /* 0x04D496 tst.w $3a(a4) ; bpl */
            wr16(m, a4 + 0x003Au, 1u);              /* 0x04D49C move.w #$1,$3a(a4) */
        }
    }

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u)); /* 0x04D4A2 move.w $46(a4),d3 */
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) {      /* 0x04D4A6 tst.w $3a(a4) ; bmi */
        w = (uint16_t)(rd16(m, a4 + 0x003Au) - 1u);
        wr16(m, a4 + 0x003Au, w);                   /* 0x04D4AC subq.w #$1,$3a(a4) */
        if ((int16_t)w >= 0) {                      /* 0x04D4B0 bmi */
            r->d[3] = 2u;                           /* 0x04D4B2 moveq #$2,d3 */
        }
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0062u)); /* 0x04D4B4 move.w $62(a4),d0 */
    /* 0x04D4B8 movea.l $4d50c(pc,d0.w*4),a0  (d0 = sprite level 0..3) */
    r->a[0] = rd32(m, 0x04D50Cu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4));

    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x04D4BE movem.l $8(a4),d0-d2 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] = rd32(m, a4 + 0x0010u);

    push_long(m, r, r->d[3]);                       /* 0x04D4C4 movem.l d0-d3,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    if (rd16(m, a4 + 0x0062u) == 0u) {              /* 0x04D4C8 tst.w $62(a4) ; bne */
        r->d[1] -= 0x00000400u;                     /* 0x04D4CE subi.l #$400,d1 */
    }
    push_long(m, r, 0x04D4DAu);                     /* 0x04D4D4 jsr $2d9c4.l */
    if (Gl_02D9C4(m, r) < 0) {
        return -1;
    }
    r->a[0] = 0x000C2358u;                          /* 0x04D4DA lea $c2358.l,a0 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x04D4E0 movem.l (a7)+,d0-d3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    push_long(m, r, 0x04D4EAu);                     /* 0x04D4E4 jsr $2d904.l */
    if (Gl_02D904(m, r) < 0) {
        return -1;
    }
    wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);       /* 0x04D4EA move.w d0,$24(a4) */
    wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);       /* 0x04D4EE move.w d1,$26(a4) */

    w = (uint16_t)((uint16_t)r->d[0] + 0x00D8u);
    r->d[0] = set_word(r->d[0], w);                 /* 0x04D4F2 addi.w #$d8,d0 */
    if (w > 0x01B0u) {                              /* 0x04D4F6 cmpi.w #$1b0,d0 ; bhi.w */
        wr16(m, a4, 0u);                            /* 0x04D548 clr.w (a4) */
        r->a[7] += 4u;                              /* 0x04D54A rts */
        return 0;
    }
    w = (uint16_t)((uint16_t)r->d[1] + 0x0120u);
    r->d[1] = set_word(r->d[1], w);                 /* 0x04D4FE addi.w #$120,d1 */
    if (w > 0x0240u) {                              /* 0x04D502 cmpi.w #$240,d1 ; bhi.w */
        wr16(m, a4, 0u);                            /* 0x04D548 clr.w (a4) */
        r->a[7] += 4u;                              /* 0x04D54A rts */
        return 0;
    }
    r->a[7] += 4u;                                  /* 0x04D50A rts */
    return 0;
}

/* ROM 0x04D314: ease $1c(a4) toward 0xfffffc80 (asr #5) and step $c(a4), then
 * run the shared tail.  Reached by fall-through from 0x04D30C. */
static int step_4D314(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    d0 = 0xFFFFFC80u;                               /* 0x04D314 move.l #$fffffc80,d0 */
    d0 -= rd32(m, a4 + 0x001Cu);                    /* 0x04D31A sub.l $1c(a4),d0 */
    d0 = (uint32_t)((int32_t)d0 >> 5);              /* 0x04D31E asr.l #$5,d0 */
    wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + d0); /* 0x04D320 add.l d0,$1c(a4) */
    d0 = rd32(m, a4 + 0x001Cu);                     /* 0x04D324 move.l $1c(a4),d0 */
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + d0); /* 0x04D328 add.l d0,$c(a4) */
    r->d[0] = d0;
    return tail_4D482(m, r);                        /* 0x04D32C bra.w $4d482 */
}

/* ROM 0x04D2E6: see gl_04D2E6.c; reached by fall-through from 0x04D2DE. */
static int step_4D2E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    if (rd16(m, a4 + 0x0064u) != 0u) {              /* 0x04D2E6 tst.w $64(a4) ; beq */
        d0 = 0xFFFFFCC0u;                           /* 0x04D2EC move.l #$fffffcc0,d0 */
        d0 -= rd32(m, a4 + 0x001Cu);                /* 0x04D2F2 sub.l $1c(a4),d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);          /* 0x04D2F6 asr.l #$8,d0 */
        wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + d0); /* 0x04D2F8 add.l d0,$1c(a4) */
        d0 = rd32(m, a4 + 0x001Cu);                 /* 0x04D2FC move.l $1c(a4),d0 */
        wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + d0); /* 0x04D300 add.l d0,$c(a4) */
        r->d[0] = d0;
        push_long(m, r, 0x04D308u);                 /* 0x04D304 jsr $4d760(pc) */
        if (Gl_04D760(m, r) < 0) {
            return -1;
        }
        return tail_4D482(m, r);                    /* 0x04D308 bra.w $4d482 */
    }
    wr32(m, a4 + 0x0004u, 0x0004D314u);             /* 0x04D30C move.l #$4d314,$4(a4) */
    return step_4D314(m, r);                        /* 0x04D312 (no rts, next state follows) */
}

/* ROM 0x04D2A4: see gl_04D2A4.c; reached by fall-through from 0x04D2DE. */
static int step_4D2A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    if (rd16(m, a4 + 0x006Eu) != 0u) {              /* 0x04D2A4 tst.w $6e(a4) ; beq */
        d0 = 0xFFFFFCC0u;                           /* 0x04D2AA move.l #$fffffcc0,d0 */
        d0 -= rd32(m, a4 + 0x001Cu);                /* 0x04D2B0 sub.l $1c(a4),d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);          /* 0x04D2B4 asr.l #$8,d0 */
        wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + d0); /* 0x04D2B6 add.l d0,$1c(a4) */
        d0 = rd32(m, a4 + 0x001Cu);                 /* 0x04D2BA move.l $1c(a4),d0 */
        wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + d0); /* 0x04D2BE add.l d0,$c(a4) */
        r->d[0] = d0;
        /* 0x04D2C2 jsr $4d828(pc): 0x04D828 is not translated, so a pair that
         * reaches it is counted as undecompiled.  The ROM would continue at
         * 0x04D2C6 with jsr $4d7c0(pc), subq.w #$1,$6e(a4), bra.w $4d482. */
        return -1;
    }
    wr16(m, a4 + 0x006Cu, 1u);                      /* 0x04D2D2 move.w #$1,$6c(a4) */
    wr16(m, a4 + 0x0064u, 1u);                      /* 0x04D2D8 move.w #$1,$64(a4) */
    wr32(m, a4 + 0x0004u, 0x0004D2E6u);             /* 0x04D2DE move.l #$4d2e6,$4(a4) */
    return step_4D2E6(m, r);                        /* 0x04D2E4 (no rts, next state follows) */
}
/* ROM 0x04D262: see gl_04D262.c; reached by fall-through from 0x04D25A. */
static int step_4D262(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint16_t w;

    if (rd16(m, a4 + 0x006Eu) != 0u) {              /* 0x04D262 tst.w $6e(a4) ; beq */
        d0 = 0xFFFFFCC0u;                           /* 0x04D268 move.l #$fffffcc0,d0 */
        d0 -= rd32(m, a4 + 0x001Cu);                /* 0x04D26E sub.l $1c(a4),d0 */
        d0 = (uint32_t)((int32_t)d0 >> 8);          /* 0x04D272 asr.l #$8,d0 */
        d0 = (uint32_t)((int32_t)d0 >> 1);          /* 0x04D274 asr.l #$1,d0 */
        wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + d0); /* 0x04D276 add.l d0,$1c(a4) */
        d0 = rd32(m, a4 + 0x001Cu);                 /* 0x04D27A move.l $1c(a4),d0 */
        wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + d0); /* 0x04D27E add.l d0,$c(a4) */
        r->d[0] = d0;
        push_long(m, r, 0x04D286u);                 /* 0x04D282 jsr $4d760(pc) */
        if (Gl_04D760(m, r) < 0) {
            return -1;
        }
        w = (uint16_t)(rd16(m, a4 + 0x006Eu) - 1u);
        wr16(m, a4 + 0x006Eu, w);                   /* 0x04D286 subq.w #$1,$6e(a4) */
        return tail_4D482(m, r);                    /* 0x04D28A bra.w $4d482 */
    }
    wr16(m, a4 + 0x0066u, 0u);                      /* 0x04D28E clr.w $66(a4) */
    wr16(m, a4 + 0x0068u, 0u);                      /* 0x04D292 clr.w $68(a4) */
    wr16(m, a4 + 0x006Eu, 0x0018u);                 /* 0x04D296 move.w #$18,$6e(a4) */
    wr32(m, a4 + 0x0004u, 0x0004D2A4u);             /* 0x04D29C move.l #$4d2a4,$4(a4) */
    return step_4D2A4(m, r);                        /* 0x04D2A2 (no rts, next state follows) */
}
/* ROM 0x04D218: object state step.  While the vertical speed at $1c(a4) is
 * below 0x100 it eases toward 0x2c0 (or 0x4c0 once the speed turned positive)
 * with asr #6, advances $c(a4) and runs the shared tail at 0x04D482.  Once the
 * speed reached 0x100 it arms the countdown ($6c=0, $64=1, $6e=$25), re-arms
 * $4(a4) to 0x04D262 and falls through into that state (no rts). */
static int step_4D218(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    if ((int32_t)rd32(m, a4 + 0x001Cu) < 0x00000100) { /* 0x04D218 cmpi.l #$100,$1c(a4) ; bge */
        d0 = 0x000002C0u;                           /* 0x04D222 move.l #$2c0,d0 */
        if ((int32_t)rd32(m, a4 + 0x001Cu) >= 0) {  /* 0x04D228 tst.l $1c(a4) ; bmi */
            d0 = 0x000004C0u;                       /* 0x04D22E move.l #$4c0,d0 */
        }
        d0 -= rd32(m, a4 + 0x001Cu);                /* 0x04D234 sub.l $1c(a4),d0 */
        d0 = (uint32_t)((int32_t)d0 >> 6);          /* 0x04D238 asr.l #$6,d0 */
        wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + d0); /* 0x04D23A add.l d0,$1c(a4) */
        d0 = rd32(m, a4 + 0x001Cu);                 /* 0x04D23E move.l $1c(a4),d0 */
        wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + d0); /* 0x04D242 add.l d0,$c(a4) */
        r->d[0] = d0;
        return tail_4D482(m, r);                    /* 0x04D246 bra.w $4d482 */
    }
    wr16(m, a4 + 0x006Cu, 0u);                      /* 0x04D24A clr.w $6c(a4) */
    wr16(m, a4 + 0x0064u, 1u);                      /* 0x04D24E move.w #$1,$64(a4) */
    wr16(m, a4 + 0x006Eu, 0x0025u);                 /* 0x04D254 move.w #$25,$6e(a4) */
    wr32(m, a4 + 0x0004u, 0x0004D262u);             /* 0x04D25A move.l #$4d262,$4(a4) */
    return step_4D262(m, r);                        /* 0x04D260 (no rts, next state follows) */
}
/* ROM 0x04D1B8: spawn/init one object of the "04D" family.  Clears the sprite
 * level words, arms the timers, sets the speed pair at $28/$2c(a4) to $800,
 * the height word $36(a4) to $9b and $38(a4) to $c000.  Then it branches on the
 * byte at $41(a4):
 *   - non-zero: jump into 0x04D330, the spin/accelerate state (612 bytes, not
 *               part of this translation).
 *   - zero:     clear $18/$20(a4), $1c(a4) = -$500, $c(a4) = $c000, re-arm
 *               $4(a4) to 0x04D218 and fall through into that state (the
 *               move.l at 0x04D210 is the last instruction: no rts).
 *
 *   04D1B8 clr.w $60(a4) ; clr.w $62(a4) ; clr.w $64(a4)
 *   04D1C4 move.w #$1,$66(a4) ; move.w #$1,$68(a4) ; move.w #$28,$46(a4)
 *   04D1D6 move.l #$800,d0 ; move.l d0,$28(a4) ; move.l d0,$2c(a4)
 *   04D1E4 move.w #$9b,$36(a4) ; move.w #$c000,$38(a4)
 *   04D1F0 tst.b $41(a4) ; bne.w $4d330
 *   04D1F8 clr.l $18(a4) ; move.l #$fffffb00,$1c(a4) ; clr.l $20(a4)
 *   04D208 move.l #$c000,$c(a4) ; move.l #$4d218,$4(a4) */
int Gl_04D1B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    wr16(m, a4 + 0x0060u, 0u);                      /* 0x04D1B8 clr.w $60(a4) */
    wr16(m, a4 + 0x0062u, 0u);                      /* 0x04D1BC clr.w $62(a4) */
    wr16(m, a4 + 0x0064u, 0u);                      /* 0x04D1C0 clr.w $64(a4) */
    wr16(m, a4 + 0x0066u, 1u);                      /* 0x04D1C4 move.w #$1,$66(a4) */
    wr16(m, a4 + 0x0068u, 1u);                      /* 0x04D1CA move.w #$1,$68(a4) */
    wr16(m, a4 + 0x0046u, 0x0028u);                 /* 0x04D1D0 move.w #$28,$46(a4) */

    d0 = 0x00000800u;                               /* 0x04D1D6 move.l #$800,d0 */
    wr32(m, a4 + 0x0028u, d0);                      /* 0x04D1DC move.l d0,$28(a4) */
    wr32(m, a4 + 0x002Cu, d0);                      /* 0x04D1E0 move.l d0,$2c(a4) */
    r->d[0] = d0;

    wr16(m, a4 + 0x0036u, 0x009Bu);                 /* 0x04D1E4 move.w #$9b,$36(a4) */
    wr16(m, a4 + 0x0038u, 0xC000u);                 /* 0x04D1EA move.w #$c000,$38(a4) */

    if (rd8(m, a4 + 0x0041u) != 0u) {               /* 0x04D1F0 tst.b $41(a4) ; bne.w $4d330 */
        /* 0x04D330 is a 612-byte routine of its own that is not translated, so
         * a pair that takes this branch is counted as undecompiled. */
        return -1;
    }

    wr32(m, a4 + 0x0018u, 0u);                      /* 0x04D1F8 clr.l $18(a4) */
    wr32(m, a4 + 0x001Cu, 0xFFFFFB00u);             /* 0x04D1FC move.l #$fffffb00,$1c(a4) */
    wr32(m, a4 + 0x0020u, 0u);                      /* 0x04D204 clr.l $20(a4) */
    wr32(m, a4 + 0x000Cu, 0x0000C000u);             /* 0x04D208 move.l #$c000,$c(a4) */
    wr32(m, a4 + 0x0004u, 0x0004D218u);             /* 0x04D210 move.l #$4d218,$4(a4) */
    return step_4D218(m, r);                        /* 0x04D216 (no rts: 0x04D218 follows) */
}
