/* ROM 0x00753E: check command motion input sequence on fighter A2 and trigger move 0x42 when matched. */
#include "kk_auto.h"

/* ROM 0x007408: compare high nibbles of A2+0x66 and A2+0x67 (bits 6..4), returning non-zero in D0.w if changed. */
static int sub_007408(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w = (uint16_t)((rd8(m, a2 + 0x66u) >> 4) & 7u);    /* 0x007408..0x007414 */
    uint16_t d1w = (uint16_t)((rd8(m, a2 + 0x67u) >> 4) & 7u);    /* 0x00740C..0x007418 */

    d0w ^= d1w;                                                    /* 0x00741C eor.w d1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->a[7] += 4u;                                                 /* 0x00741E rts */
    return 0;
}

/* ROM 0x007802: match directional input sequence (A0 if facing right, A1 if facing left) in A2+0x70 buffer; D0.w < 0 on failure. */
static int sub_007802(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint16_t d0w;
    uint8_t d1b;

    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x007802..0x007808 btst.b #$0,$c(a2) ; beq.b $780c */
        a1 = a0;                                                   /* 0x00780A movea.l a0,a1 */
    }
    r->d[0] = 7u;                                                  /* 0x00780C moveq #$7,d0 */
    a0 = rd32(m, a2 + 0x70u);                                      /* 0x00780E movea.l $70(a2),a0 */
    if ((rd8(m, a2) & 0x80u) != 0u) {                              /* 0x007812..0x007818 btst.b #$7,$0(a2) ; beq.b $781e */
        r->d[0] = 0x000Bu;                                         /* 0x00781A move.w #$b,d0 */
    }

    d0w = (uint16_t)r->d[0];
    for (;;) {
        d1b = (uint8_t)((~rd8(m, a0)) & 0x0Fu);                    /* 0x00781E..0x007822 */
        if (d1b == rd8(m, a1)) {                                   /* 0x007826..0x007828 cmp.b (a1),d1 ; beq.b $7834 */
            break;
        }
        a0 += 1u;                                                  /* 0x00782A adda.w #$1,a0 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x00782E dbra d0,$781e */
        if (d0w == 0xFFFFu) {
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
            r->a[0] = a0;
            r->a[1] = a1;
            r->a[7] += 4u;                                         /* 0x007832 rts */
            return 0;
        }
    }

    a0 += 1u;                                                      /* 0x007834 adda.w #$1,a0 */
    a1 += 1u;                                                      /* 0x007838 adda.w #$1,a1 */
    r->d[0] = 9u;                                                  /* 0x00783C moveq #$9,d0 */
    d0w = 9u;
    for (;;) {
        d1b = (uint8_t)((~rd8(m, a0)) & 0x0Fu);                    /* 0x00783E..0x007842 */
        if (d1b == rd8(m, a1)) {                                   /* 0x007846..0x007848 cmp.b (a1),d1 ; beq.b $7854 */
            a0 += 1u;                                              /* 0x007854 adda.w #$1,a0 */
            a1 += 1u;                                              /* 0x007858 adda.w #$1,a1 */
            d0w = 9u;                                              /* 0x00785C moveq #$9,d0 */
            if ((int8_t)rd8(m, a1) < 0) {                          /* 0x00785E..0x007860 tst.b (a1) ; bpl.b $783e */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                r->a[0] = a0;
                r->a[1] = a1;
                r->a[7] += 4u;                                     /* 0x007862 rts */
                return 0;
            }
        } else {
            a0 += 1u;                                              /* 0x00784A adda.w #$1,a0 */
            d0w = (uint16_t)(d0w - 1u);                            /* 0x00784E dbra d0,$783e */
            if (d0w == 0xFFFFu) {
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
                r->a[0] = a0;
                r->a[1] = a1;
                r->a[7] += 4u;                                     /* 0x007852 rts */
                return 0;
            }
        }
    }
}

int Kk_00753E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00007542u);                                  /* 0x00753E jsr $7408(pc) */
    sub_007408(m, r);
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x007542 beq.b $752a */
        r->a[7] += 4u;                                             /* 0x00752A rts */
        return 0;
    }

    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)r->d[0];         /* 0x007544 move.w d0,d7 */
    r->a[0] = 0x00007534u;                                         /* 0x007546 lea.l $7534(pc),a0 */
    r->a[1] = 0x00007539u;                                         /* 0x00754A lea.l $7539(pc),a1 */
    push_long(m, r, 0x00007552u);                                  /* 0x00754E jsr $7802(pc) */
    sub_007802(m, r);
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x007552..0x007554 tst.w d0 ; bmi.b $752a */
        r->a[7] += 4u;                                             /* 0x00752A rts */
        return 0;
    }

    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) | 0x20u));           /* 0x007556 bset.b #$5,$1(a2) */
    wr16(m, a2 + 0x58u, 0x0042u);                                  /* 0x00755C move.w #$42,$58(a2) */
    r->a[7] += 4u;                                                 /* 0x007562 rts */
    return 0;
}
