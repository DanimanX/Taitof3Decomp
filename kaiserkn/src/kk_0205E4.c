/* ROM 0x020640: also translated in this file (lines with its addresses) */
/* ROM 0x0205E4, 0x020640: step one falling debris particle A3 of the fighter-effect task 0x020556 (A2 = owner fighter): kill the task via jsr 0x000CFE once timer A3+0x17 reaches 0x3C, advance the timer once started, start it (and set y velocity 0x20000) when y A3+0xA <= 0, animate frame A3+0 from counter A3+0x16, integrate x/y/vy, then rts on odd timer (0x020640, Ghidra's separate entry) or draw sprite 0xD6+frame at (A2+4 + x, y) via Kk_003E34. */
#include "kk_auto.h"

int Kk_0205E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t d0;
    uint8_t b;

    if ((int8_t)rd8(m, a3 + 0x17u) >= 0x3C) {                      /* 0x0205E4..0x0205EA cmpi.b #$3c,$17(a3) ; blt.b $205f0 */
        push_long(m, r, 0x000205F0u);                              /* 0x0205EC jsr $cfe.w (kills the task, never returns) */
        r->pc = 0x00000CFEu;
        return 0;
    }
    if (rd8(m, a3 + 0x17u) != 0u) {                                /* 0x0205F0..0x0205F4 tst.b $17(a3) ; beq.b $205fa */
        wr8(m, a3 + 0x17u, (uint8_t)(rd8(m, a3 + 0x17u) + 1u));    /* 0x0205F6 addq.b #$1,$17(a3) */
    }
    if ((int32_t)rd32(m, a3 + 0x0Au) <= 0) {                       /* 0x0205FA..0x0205FE tst.l $a(a3) ; bgt.b $2060c */
        wr32(m, a3 + 0x0Eu, 0x00020000u);                          /* 0x020600 move.l #$20000,$e(a3) */
        wr8(m, a3 + 0x17u, (uint8_t)(rd8(m, a3 + 0x17u) + 1u));    /* 0x020608 addq.b #$1,$17(a3) */
    }
    b = (uint8_t)(rd8(m, a3 + 0x16u) + 1u);                        /* 0x02060C moveq #$0,d0 ; 0x02060E move.b $16(a3),d0 ; 0x020612 addq.b #$1,d0 */
    wr8(m, a3 + 0x16u, b);                                         /* 0x020614 move.b d0,$16(a3) */
    b = (uint8_t)((b >> 2) & 1u);                                  /* 0x020618 lsr.b #$2,d0 ; 0x02061A andi.b #$1,d0 */
    wr16(m, a3, b);                                                /* 0x02061E move.w d0,(a3) */
    d0 = rd32(m, a3 + 0x06u);                                      /* 0x020620 move.l $6(a3),d0 */
    wr32(m, a3 + 0x02u, rd32(m, a3 + 0x02u) + d0);                 /* 0x020624 add.l d0,$2(a3) */
    d0 = rd32(m, a3 + 0x0Eu);                                      /* 0x020628 move.l $e(a3),d0 */
    wr32(m, a3 + 0x0Au, rd32(m, a3 + 0x0Au) + d0);                 /* 0x02062C add.l d0,$a(a3) */
    d0 = rd32(m, a3 + 0x12u);                                      /* 0x020630 move.l $12(a3),d0 */
    wr32(m, a3 + 0x0Eu, rd32(m, a3 + 0x0Eu) + d0);                 /* 0x020634 add.l d0,$e(a3) */
    r->d[0] = d0;
    if ((rd8(m, a3 + 0x17u) & 0x01u) != 0u) {                      /* 0x020638..0x02063E btst.b #$0,$17(a3) ; beq.b $20642 */
        r->a[7] += 4u;                                             /* 0x020640 rts */
        return 0;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a3) + 0x00D6u)); /* 0x020642 move.w (a3),d0 ; 0x020644 addi.w #$d6,d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a3 + 0x02u) + rd16(m, a2 + 0x04u))); /* 0x020648 move.w $2(a3),d2 ; 0x02064C add.w $4(a2),d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a3 + 0x0Au));              /* 0x020650 move.w $a(a3),d3 */
    r->d[4] = 0x0000000Fu;                                         /* 0x020654 moveq #$0,d4 ; 0x020656 move.w #$f,d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu))); /* 0x02065A move.w $12(a2),d5 ; 0x02065E or.w $c(a2),d5 */
    return Kk_003E34(m, r);                                        /* 0x020662 jmp $3e34.w */
}
