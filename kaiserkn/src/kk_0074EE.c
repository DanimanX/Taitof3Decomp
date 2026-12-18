/* ROM 0x0074EE: check special move button/motion triggers for fighter A2 (characters 0 and 2) and queue state A2+0x58. */
#include "kk_auto.h"

/* ROM 0x007408: return XOR of high-nibble button masks at A2+0x66 and A2+0x67 (bits 0..2) in D0.w. */
static int sKk_007408(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w = (uint16_t)((rd8(m, a2 + 0x66u) >> 4) & 0x07u);  /* 0x007408..0x007414 */
    uint16_t d1w = (uint16_t)((rd8(m, a2 + 0x67u) >> 4) & 0x07u);  /* 0x00740C..0x007418 */

    d0w ^= d1w;                                                    /* 0x00741C eor.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x00741E rts */
    return 0;
}

/* ROM 0x007420: return XOR of low 3-bit button masks at A2+0x68 and A2+0x69 in D0.w. */
static int sKk_007420(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w = (uint16_t)(rd8(m, a2 + 0x68u) & 0x07u);         /* 0x007420..0x007428 */
    uint16_t d1w = (uint16_t)(rd8(m, a2 + 0x69u) & 0x07u);         /* 0x007424..0x00742C */

    d0w ^= d1w;                                                    /* 0x007430 eor.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x007432 rts */
    return 0;
}

/* ROM 0x007434: map button mask D7.w through ROM table at 0x007440 into D7.w (0..4). */
static int sKk_007434(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = (uint16_t)(r->d[7] & 0xFFFFu);
    uint32_t addr = (uint32_t)(0x00007440 + (int32_t)(int16_t)(uint16_t)(d7w + d7w)); /* 0x007434..0x007436 */

    d7w = rd16(m, addr) & 0x00FFu;                                 /* 0x007436..0x00743A */
    r->d[7] = set_word(r->d[7], d7w);
    r->a[7] += 4u;                                                 /* 0x00743E rts */
    return 0;
}

/* ROM 0x007802: match motion input sequence (A0 right-facing / A1 left-facing) against ring buffer A2+0x70. */
static int sKk_007802(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d1 = r->d[1];
    uint16_t d0w;
    uint8_t d1b;

    if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                      /* 0x007802..0x007808 btst.b #$0,$c(a2) ; beq.b $780c */
        a1 = a0;                                                   /* 0x00780A movea.l a0,a1 */
    }
    d0w = ((rd8(m, a2) & 0x80u) != 0u) ? 0x000Bu : 0x0007u;        /* 0x00780C..0x00781A */
    a0 = rd32(m, a2 + 0x70u);                                      /* 0x00780E movea.l $70(a2),a0 */

    for (;;) {
        d1b = (uint8_t)((~rd8(m, a0)) & 0x0Fu);                    /* 0x00781E..0x007822 */
        d1 = (d1 & 0xFFFFFF00u) | d1b;
        if (d1b == rd8(m, a1)) {                                   /* 0x007826..0x007828 cmp.b (a1),d1 ; beq.b $7834 */
            break;
        }
        a0 += 1u;                                                  /* 0x00782A addq.w #$1,a0 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x00782E dbra d0,$781e */
        if (d0w == 0xFFFFu) {
            r->d[0] = 0x0000FFFFu;                                 /* 0x007832 rts */
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;
            return 0;
        }
    }

    for (;;) {
        a0 += 1u;                                                  /* 0x007834/007854 adda.w #$1,a0 */
        a1 += 1u;                                                  /* 0x007838/007858 adda.w #$1,a1 */
        d0w = 0x0009u;                                             /* 0x00783C/00785C moveq #$9,d0 */
        if ((int8_t)rd8(m, a1) < 0) {                              /* 0x00785E..0x007860 tst.b (a1) ; bpl.b $783e */
            r->d[0] = 0x00000009u;
            r->d[1] = d1;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;                                         /* 0x007862 rts */
            return 0;
        }
        for (;;) {
            d1b = (uint8_t)((~rd8(m, a0)) & 0x0Fu);                /* 0x00783E..0x007842 */
            d1 = (d1 & 0xFFFFFF00u) | d1b;
            if (d1b == rd8(m, a1)) {                               /* 0x007846..0x007848 cmp.b (a1),d1 ; beq.b $7854 */
                break;
            }
            a0 += 1u;                                              /* 0x00784A addq.w #$1,a0 */
            d0w = (uint16_t)(d0w - 1u);                            /* 0x00784E dbra d0,$783e */
            if (d0w == 0xFFFFu) {
                /* 0x007852 (no capture reaches it yet, not counted) */
                r->d[0] = 0x0000FFFFu;
                r->d[1] = d1;
                r->a[0] = a0;
                r->a[1] = a1;
                r->a[7] += 4u;
                return 0;
            }
        }
    }
}

int Kk_0074EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint16_t disp;
    uint32_t target;

    if (rd8(m, a5 + 0x139Au) != 0u) {                              /* 0x0074F2 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    if ((int16_t)rd16(m, a2 + 0x64u) >= 0x000C) {                  /* 0x0074FA (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x007502 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    d0w = rd16(m, a2 + 0x56u);                                     /* 0x007504 move.w $56(a2),d0 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x007508 add.w d0,d0 */
    disp = rd16(m, (uint32_t)(0x00007512 + (int32_t)(int16_t)d0w));/* 0x00750A move.w $7512(pc,d0.w),d0 */
    r->d[0] = set_word(r->d[0], disp);
    target = (uint32_t)(0x00007512 + (int32_t)(int16_t)disp);      /* 0x00750E jmp $7512(pc,d0.w) */

    if (target == 0x0000752Au) {
        r->a[7] += 4u;                                             /* 0x00752A rts */
        return 0;
    }

    if (target == 0x0000753Eu) {
        push_long(m, r, 0x00007542u);                              /* 0x00753E jsr $7408(pc) */
        sKk_007408(m, r);
        if ((uint16_t)r->d[0] == 0u) {                             /* 0x007542 (no capture reaches it yet, not counted) */
            r->a[7] += 4u;
            return 0;
        }
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);            /* 0x007544 move.w d0,d7 */
        r->a[0] = 0x00007534u;                                     /* 0x007546 lea.l $7534(pc),a0 */
        r->a[1] = 0x00007539u;                                     /* 0x00754A lea.l $7539(pc),a1 */
        push_long(m, r, 0x00007552u);                              /* 0x00754E jsr $7802(pc) */
        sKk_007802(m, r);
        if ((int16_t)(uint16_t)r->d[0] < 0) {                      /* 0x007554 (no capture reaches it yet, not counted) */
            r->a[7] += 4u;
            return 0;
        }
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));       /* 0x007556 bset.b #$5,$1(a2) */
        wr16(m, a2 + 0x58u, 0x0042u);                              /* 0x00755C move.w #$42,$58(a2) */
        r->a[7] += 4u;                                             /* 0x007562 rts */
        return 0;
    }

    if (target == 0x00007564u) {
        push_long(m, r, 0x00007568u);                              /* 0x007564 jsr $7408(pc) */
        sKk_007408(m, r);
        if ((uint16_t)r->d[0] != 0u) {                             /* 0x007568 beq.b $759c */
            r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);        /* 0x00756A move.w d0,d7 */
            if ((int8_t)rd8(m, rd32(m, a2 + 0x2Cu) + 1u) >= 0) {   /* 0x00756C..0x007574 tst.b ([$2c,a2],$1) ; bmi.b $759c */
                r->a[0] = 0x0000752Cu;                             /* 0x007576 lea.l $752c(pc),a0 */
                r->a[1] = 0x00007530u;                             /* 0x00757A lea.l $7530(pc),a1 */
                push_long(m, r, 0x00007582u);                      /* 0x00757E jsr $7802(pc) */
                sKk_007802(m, r);
                if ((int16_t)(uint16_t)r->d[0] >= 0) {             /* 0x007582..0x007584 tst.w d0 ; bmi.b $759c */
                    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u)); /* 0x007586 bset.b #$5,$1(a2) */
                    wr16(m, a2 + 0x58u, 0x0041u);                  /* 0x00758C move.w #$41,$58(a2) */
                    push_long(m, r, 0x00007596u);                  /* 0x007592 jsr $7434(pc) */
                    sKk_007434(m, r);
                    wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x007596 add.w d7,$58(a2) */
                    r->a[7] += 4u;                                 /* 0x00759A rts */
                    return 0;
                }
            }
        }
        /* 0x00759C */
        push_long(m, r, 0x000075A0u);                              /* 0x00759C jsr $7420(pc) */
        sKk_007420(m, r);
        if ((uint16_t)r->d[0] == 0u) {                             /* 0x0075A0 beq.b $752a */
            r->a[7] += 4u;
            return 0;
        }
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);            /* 0x0075A2 move.w d0,d7 */
        r->a[0] = 0x00006AD3u;                                     /* 0x0075A4 lea.l $6ad3(pc),a0 */
        r->a[1] = 0x00006ACFu;                                     /* 0x0075A8 lea.l $6acf(pc),a1 */
        push_long(m, r, 0x000075B0u);                              /* 0x0075AC jsr $7802(pc) */
        sKk_007802(m, r);
        if ((int16_t)(uint16_t)r->d[0] < 0) {                      /* 0x0075B2 (no capture reaches it yet, not counted) */
            r->a[7] += 4u;
            return 0;
        }
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));       /* 0x0075B6 bset.b #$5,$1(a2) */
        wr16(m, a2 + 0x58u, 0x003Bu);                              /* 0x0075BC move.w #$3b,$58(a2) */
        push_long(m, r, 0x000075C6u);                              /* 0x0075C2 jsr $7434(pc) */
        sKk_007434(m, r);
        wr16(m, a2 + 0x58u, (uint16_t)(rd16(m, a2 + 0x58u) + (uint16_t)r->d[7])); /* 0x0075C6 add.w d7,$58(a2) */
        r->a[7] += 4u;                                             /* 0x0075CA rts */
        return 0;
    }

    return -1;
}
