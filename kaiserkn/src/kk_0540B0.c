/* ROM 0x0540B0: task resume after jsr $b56 (task 0x2B): drop the wait word, reset
 * the 0x626200 line-RAM bank (0x0055B2), then run the 32-frame fade 0x00A974 that
 * adds 0x1111/0x0101 to its words and yields one frame per step. */
#include "kk_auto.h"

/* ROM 0x00A974: line-RAM fade, one jsr $a86 per outer step (d5 = 0x1F..0).
 * resume = 0 starts at 0x00A974; resume = 1 resumes after the jsr $a86 (0x00A9E2).
 * Returns 1 when it yields (r->pc = 0x000A86), 0 at its rts. */
static int Kk_00A974(const f3mem_t *m, f3regs_t *r, int resume)
{
    uint32_t a0;
    uint16_t d1;

    if (resume)
        goto L_A9E2;

    r->d[3] = 0u;                                                   /* 0x00A974 moveq #$0,d3 */
    r->d[4] = 0x0000000Fu;                                          /* 0x00A976 moveq #$f,d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x001Fu;                    /* 0x00A978 move.w #$1f,d5 */
L_A97C:
    a0 = 0x00626200u;                                               /* 0x00A97C lea.l $626200.l,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u);  /* 0x00A982 adda.w -$7ef8(a5),a0 */
    r->d[6] = 6u;                                                   /* 0x00A986 moveq #$6,d6 */
    do {
        r->d[7] = 0x0000000Fu;                                      /* 0x00A988 moveq #$f,d7 */
        do {
            if (!((int16_t)r->d[7] > (int16_t)r->d[3])) {           /* 0x00A98A cmp.w d3,d7 ; bgt.b $a9b6 */
                d1 = rd16(m, a0);                                   /* 0x00A98E move.w (a0),d1 */
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                if (d1 != 0xFFFFu) {                                /* 0x00A990 cmpi.w #$ffff,d1 ; beq.b $a9b6 */
                    if ((uint16_t)r->d[6] == 6u && (int16_t)r->d[7] > 7) { /* 0x00A996..0x00A9A0 */
                        if (d1 != 0x0FFFu) {                        /* 0x00A9A2 cmpi.w #$fff,d1 ; beq.b $a9b6 */
                            d1 = (uint16_t)(d1 + 0x0101u);          /* 0x00A9A8 addi.w #$101,d1 */
                            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                            wr16(m, a0, d1);                        /* 0x00A9AC move.w d1,(a0) */
                        }
                    } else {
                        d1 = (uint16_t)(d1 + 0x1111u);              /* 0x00A9B0 addi.w #$1111,d1 */
                        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                        wr16(m, a0, d1);                            /* 0x00A9B4 move.w d1,(a0) */
                    }
                }
            }
            a0 += 2u;                                               /* 0x00A9B6 addq.w #$2,a0 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); /* 0x00A9B8 dbra d7,$a98a */
        } while ((uint16_t)r->d[7] != 0xFFFFu);

        r->d[7] = 0x0000000Fu;                                      /* 0x00A9BC moveq #$f,d7 */
        do {
            if (!((int16_t)r->d[7] < (int16_t)r->d[4])) {           /* 0x00A9BE cmp.w d4,d7 ; blt.b $a9d0 */
                d1 = rd16(m, a0);                                   /* 0x00A9C2 move.w (a0),d1 */
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                if (d1 != 0xFFFFu) {                                /* 0x00A9C4 cmpi.w #$ffff,d1 ; beq.b $a9d0 */
                    d1 = (uint16_t)(d1 + 0x1111u);                  /* 0x00A9CA addi.w #$1111,d1 */
                    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                    wr16(m, a0, d1);                                /* 0x00A9CE move.w d1,(a0) */
                }
            }
            a0 += 2u;                                               /* 0x00A9D0 addq.w #$2,a0 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] - 1u); /* 0x00A9D2 dbra d7,$a9be */
        } while ((uint16_t)r->d[7] != 0xFFFFu);

        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(r->d[6] - 1u); /* 0x00A9D6 dbra d6,$a988 */
    } while ((uint16_t)r->d[6] != 0xFFFFu);
    r->a[0] = a0;

    push_word(m, r, 0x0001u);                                       /* 0x00A9DA move.w #$1,-(a7) */
    push_long(m, r, 0x0000A9E2u);                                   /* 0x00A9DE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 1;

L_A9E2:
    /* resume after the frame wait (no capture reaches it yet) */
    r->a[7] += 2u;                                                  /* 0x00A9E2 addq.l #$2,a7 */
    if ((uint16_t)r->d[4] != 0u) {                                  /* 0x00A9E4 tst.w d4 ; beq.b $a9ec */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(r->d[3] + 1u); /* 0x00A9E8 addq.w #$1,d3 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(r->d[4] - 1u); /* 0x00A9EA subq.w #$1,d4 */
    }
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)(r->d[5] - 1u);   /* 0x00A9EC dbra d5,$a97c */
    if ((uint16_t)r->d[5] != 0xFFFFu)
        goto L_A97C;
    r->a[7] += 4u;                                                  /* 0x00A9F0 rts */
    return 0;
}

int Kk_0540B0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x000540B0u: goto L_0540B0;
    case 0x0000A9E2u: goto L_A9E2;
    default: return -1;
    }

L_0540B0:
    r->a[7] += 2u;                                                  /* 0x0540B0 addq.l #$2,a7 */
    push_long(m, r, 0x000540B8u);                                   /* 0x0540B2 jsr $55b2.l */
    Kk_0055B2(m, r);
    push_long(m, r, 0x000540BEu);                                   /* 0x0540B8 jsr $a974.l */
    if (Kk_00A974(m, r, 0))
        return 0;                                                   /* 0x00A9DE jsr $a86.w: yield */
    goto L_0540BE;

L_A9E2:
    /* resume inside 0x00A974 (no capture reaches it yet) */
    if (Kk_00A974(m, r, 1))
        return 0;
L_0540BE:
    /* (no capture reaches it yet) */
    wr16(m, r->a[5] + 0x6362u, 0u);                                 /* 0x0540BE clr.w $6362(a5) */
    wr8(m, r->a[5] + 0x13CFu, 0u);                                  /* 0x0540C2 sf.b $13cf(a5) */
    return -1;                                                      /* 0x0540C6 bra.w $535da (continues in another routine, not translated) */
}
