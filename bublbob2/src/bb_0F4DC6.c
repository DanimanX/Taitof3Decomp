/* ROM 0x0F4DC6: debug-console command 0xD0: send the byte at SP+4 with the
 * 0xD0 bits set, then up to ten bytes of the string at *(SP+6) (each byte as
 * the 2-digit decimal of its value, 0x0F4F30 width 1), or ten 0x20 bytes when
 * the string ends early, then the 0xFF terminator.
 * Fix: track A0 across the calls (movea.l $a(a6), the (a0)+ loop step, the
 * movem.l (a7)+,d1/a0 restore and 0F4F30's digit-loop pointer) so 0F4FB4 saves it. */
#include "bb_auto.h"

static int s0F4F30(const f3mem_t *m, f3regs_t *r);

int Bb_0F4DC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = sp - 4u, a0, a7, d1;

    wr32(m, a6, r->a[6]);                      /* 0x0F4DC6 link.w a6,#0 */
    r->a[6] = a6;
    r->a[7] = a6;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a6 + 8u); /* 0x0F4DCA move.b 8(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] & 0xFFu) | 0xD0u); /* 0x0F4DCE ori.b #$d0 */
    r->a[7] -= 2u;                             /* 0x0F4DD2 move.b d0,-(a7) */
    wr8(m, r->a[7], (uint8_t)r->d[0]);
    push_long(m, r, 0x000F4DD8u);              /* 0x0F4DD4 bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4DD8 addq.l #2,a7 */

    r->d[1] = 9u;                              /* 0x0F4DDA moveq #9,d1 */
    a0 = rd32(m, a6 + 0xAu);                   /* 0x0F4DDC movea.l $a(a6),a0 */
    r->a[0] = a0;
    for (;;) {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0); /* 0x0F4DE0 move.b (a0)+,d0 */
        a0 += 1u;
        r->a[0] = a0;
        if ((r->d[0] & 0xFFu) == 0u) {          /* 0x0F4DE2 beq.w $f4e04 */
            /* 0x0F4E04: the rest of the 10-byte field is blanks */
            for (;;) {
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x20u; /* 0x0F4E04 move.b #$20,d0 */
                push_long(m, r, r->d[1]);       /* 0x0F4E08 movem.l d1,-(a7) */
                r->d[0] = (uint32_t)(int32_t)(int8_t)(r->d[0] & 0xFFu); /* 0x0F4E0C ext.l */
                push_word(m, r, 0x0001u);       /* 0x0F4E0E move.w #1,-(a7) */
                push_long(m, r, r->d[0]);       /* 0x0F4E12 move.l d0,-(a7) */
                push_long(m, r, 0x000F4E18u);   /* 0x0F4E14 bsr.w 0x0F4F30 */
                s0F4F30(m, r);
                a0 = r->a[0];                   /* s0F4F30 leaves a0 = 0x400DDA+2 */
                r->a[7] += 6u;                  /* 0x0F4E18 addq.l #6,a7 */
                r->d[1] = rd32(m, r->a[7]);     /* 0x0F4E1A movem.l (a7)+,d1 */
                r->a[7] += 4u;
                d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)((r->d[1] & 0xFFFFu) - 1u); /* 0x0F4E1E */
                r->d[1] = d1;
                if ((uint16_t)d1 == 0xFFFFu)    /* 0x0F4E1E dbra d1 */
                    break;
            }
            break;
        }
        push_long(m, r, a0);                   /* 0x0F4DE6 movem.l d1/a0,-(a7) */
        push_long(m, r, r->d[1]);
        r->d[0] = (uint32_t)(int32_t)(int8_t)(r->d[0] & 0xFFu); /* 0x0F4DEA ext.l */
        push_word(m, r, 0x0001u);              /* 0x0F4DEC move.w #1,-(a7) */
        push_long(m, r, r->d[0]);              /* 0x0F4DF0 move.l d0,-(a7) */
        push_long(m, r, 0x000F4DF6u);          /* 0x0F4DF2 bsr.w 0x0F4F30 */
        s0F4F30(m, r);
        r->a[7] += 6u;                         /* 0x0F4DF6 addq.l #6,a7 */
        r->d[1] = rd32(m, r->a[7]);            /* 0x0F4DF8 movem.l (a7)+,d1/a0 */
        r->a[7] += 4u;
        a0 = rd32(m, r->a[7]);
        r->a[0] = a0;
        r->a[7] += 4u;
        d1 = (r->d[1] & 0xFFFF0000u) | (uint16_t)((r->d[1] & 0xFFFFu) - 1u); /* 0x0F4DFC dbra d1 */
        r->d[1] = d1;
        if ((uint16_t)d1 == 0xFFFFu) {         /* 0x0F4E00 bra.w $f4e22 */
            r->a[0] = a0;
            break;
        }
    }
    r->a[7] -= 2u;                             /* 0x0F4E22 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000F4E2Au);              /* 0x0F4E26 bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4E2A addq.l #2,a7 */
    a7 = r->a[6];                              /* 0x0F4E2C unlk a6 */
    r->a[6] = rd32(m, a7);
    r->a[7] = a7 + 4u;
    r->a[7] += 4u;                             /* 0x0F4E2E rts */
    return 0;
}

/* ROM 0x0F4F30: format the long at SP+4 as a 2*(SP+8)-column zero-padded
 * decimal string in the scratch buffer at A5-0x7226 (0x0F4FB4, pad '0', width
 * 2*(SP+8)), then send each digit pair as (c1-'0')<<4 | (c2-'0') through
 * 0x0F4F8A.  0x0F4F30 is not in bb_auto.h yet: embedded here. */
static int s0F4F30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a6 = sp - 4u, a0, d2;

    wr32(m, a6, r->a[6]);                      /* 0x0F4F30 link.w a6,#0 */
    r->a[6] = a6;
    r->a[7] = a6;
    push_long(m, r, r->d[2]);                  /* 0x0F4F34 movem.l d2,-(a7) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, a6 + 0xCu) << 1); /* 0x0F4F38/3C asl.w #1 */
    push_word(m, r, (uint16_t)r->d[0]);        /* 0x0F4F3E */
    push_word(m, r, 0x0030u);                  /* 0x0F4F40 move.w #$30,-(a7) */
    push_long(m, r, r->a[5] - 0x7226u);        /* 0x0F4F44 pea -$7226(a5) */
    push_long(m, r, rd32(m, a6 + 8u));         /* 0x0F4F48 move.l 8(a6),-(a7) */
    push_long(m, r, 0x000F4F50u);              /* 0x0F4F4C bsr.w 0x0F4FB4 */
    Bb_0F4FB4(m, r);
    r->a[7] += 12u;                            /* 0x0F4F50 lea $c(a7),a7 */
    a0 = r->a[5] - 0x7226u;                    /* 0x0F4F54 lea -$7226(a5),a0 */
    d2 = (r->d[2] & 0xFFFF0000u) | (uint16_t)(rd16(m, a6 + 0xCu) - 1u); /* 0x0F4F58/5C */
    for (;;) {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0); /* 0x0F4F5E move.b (a0)+,d0 */
        a0 += 1u;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] - 0x30u) & 0xFFu); /* 0x0F4F60 subi.b #$30 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] << 4) & 0xFFu);    /* 0x0F4F64 asl.b #4 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a0); /* 0x0F4F66 move.b (a0)+,d1 */
        a0 += 1u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)((r->d[1] - 0x30u) & 0xFFu); /* 0x0F4F68 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((r->d[0] | r->d[1]) & 0xFFu); /* 0x0F4F6C or.b */
        push_long(m, r, a0);                   /* 0x0F4F6E movem.l a0,-(a7) */
        r->a[7] -= 2u;                         /* 0x0F4F72 move.b d0,-(a7) */
        wr8(m, r->a[7], (uint8_t)r->d[0]);
        push_long(m, r, 0x000F4F78u);          /* 0x0F4F74 bsr.w 0x0F4F8A */
        Bb_0F4F8A(m, r);
        r->a[7] += 2u;                         /* 0x0F4F78 addq.l #2,a7 */
        a0 = rd32(m, r->a[7]);                 /* 0x0F4F7A movem.l (a7)+,a0 */
        r->a[7] += 4u;
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 - 1u); /* 0x0F4F7E dbra d2 */
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }
    r->d[2] = rd32(m, r->a[7]);                /* 0x0F4F82 movem.l (a7)+,d2 */
    r->a[7] += 4u;
    r->a[0] = a0;                              /* a0 = -$7226(a5) advanced by the digit loop */
    a0 = r->a[6];                              /* 0x0F4F86 unlk a6 */
    r->a[6] = rd32(m, a0);
    r->a[7] = a0 + 4u;
    r->a[7] += 4u;                             /* 0x0F4F88 rts */
    return 0;
}
