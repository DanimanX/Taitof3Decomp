/* ROM 0x020000: also translated in this file (lines with its addresses) */
/* ROM 0x01FFF8, 0x020000: fighter teleport move task (entry segment up to the first yield): animation 0x4C, sound 0xB7;
   once $5e(a2) is set pick a random X within 0x80 of the opponent and inside the screen bounds A5+0x6156/0x6158,
   animation 0x4D, then wait in 0x0066DE (yields at 0x006906 to 0x000A86). 0x020000 is Ghidra's bogus entry in the
   middle of the jsr $66d0.w at 0x01FFFE; covered here. The code after the yields (0x020038, 0x02008E, 0x020090)
   runs only on later frames: verified up to the yield only. */
#include "kk_auto.h"

/* jsr $66de.w (its return address is already pushed): the task waits for the next frame inside it, or it comes
 * back at once at the end of the script; then the task goes on at the return address (r->pc) */
static int step_0066DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    if (Kk_0066DE(m, r) >= 0) { r->pc = rd32(m, sp); return 0; }
    if (r->a[7] != sp) return -1; /* passes on a failure below 0066DE (the stack is not back at this call) */
    push_word(m, r, 1u);                                           /* 0x006902 move.w #$1,-(a7) */
    push_long(m, r, 0x0000690Au);                                  /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}


int Kk_01FFF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a5 = r->a[5];
    uint16_t d0w, d1w;

    if (r->pc == 0x00020038u) goto L_02002E;                       /* 0x020038 bra.b $2002e: 0x0066DE returns here */
    if (r->pc == 0x0002008Eu) goto L_020084;                       /* 0x02008E bra.b $20084: 0x0066DE returns here */
    wr16(m, a2 + 0x5Au, 0x004Cu);                                  /* 0x01FFF8 move.w #$4c,$5a(a2) */
    push_long(m, r, 0x00020002u);                                  /* 0x01FFFE jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x020002 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x020006 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x02000A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x02000E clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x020012 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x020016 move.w #$b,$10(a2) */
    push_long(m, r, r->d[0]);                                      /* 0x02001C movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B7u);                          /* 0x020020 move.w #$b7,d0 */
    push_long(m, r, 0x0002002Au);                                  /* 0x020024 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x02002A movem.l (a7)+,d0 */
    r->a[7] += 4u;

L_02002E:
    if (rd16(m, a2 + 0x5Eu) == 0u) {                               /* 0x02002E tst.w $5e(a2) ; 0x020032 bne.b $2003a */
        push_long(m, r, 0x00020038u);                              /* 0x020034 jsr $66de.w (yields; the task resumes inside it) */
        if (step_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        goto L_02002E;                                             /* the script is over: it did not wait */
    }

    for (;;) {
        push_long(m, r, 0x0002003Eu);                              /* 0x02003A jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0)
            return -1;
        d0w = (uint16_t)(r->d[0] & 0x00FFu);                       /* 0x02003E andi.w #$ff,d0 */
        d0w = (uint16_t)(d0w - 0x80u);                             /* 0x020042 subi.w #$80,d0 */
        d0w = (uint16_t)(d0w + rd16(m, rd32(m, a2 + 0x6Cu) + 4u)); /* 0x020046 add.w ([$6c,a2],$4),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        d1w = (uint16_t)(d0w - rd16(m, a5 + 0x6156u));             /* 0x02004E move.w d0,d1 ; 0x020050 sub.w $6156(a5),d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d1w <= 0x40)                                  /* 0x020054 cmpi.w #$40,d1 ; 0x020058 ble.b $2003a */
            continue;
        d1w = (uint16_t)(rd16(m, a5 + 0x6158u) + 0x140u - d0w);    /* 0x02005A..0x020062 move.w $6158(a5),d1 ; addi.w #$140,d1 ; sub.w d0,d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d1w <= 0x40)                                  /* 0x020064 cmpi.w #$40,d1 ; 0x020068 ble.b $2003a */
            continue;
        break;
    }
    wr16(m, a2 + 4u, d0w);                                         /* 0x02006A move.w d0,$4(a2) */
    wr16(m, a2 + 0x5Au, 0x004Du);                                  /* 0x02006E move.w #$4d,$5a(a2) */
    push_long(m, r, 0x00020078u);                                  /* 0x020074 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    push_long(m, r, 0x0002007Cu);                                  /* 0x020078 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0)
        return -1;
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x02007C clr.w $5e(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x020080 clr.w $62(a2) */
L_020084:
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x020084..0x020088 tst.w $5e(a2) ; bne.b $20090 */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x020090 clr.w $5e(a2) */
        wr16(m, a2 + 0x62u, 0u);                                   /* 0x020094 clr.w $62(a2) */
        r->pc = 0x0001F228u;                                       /* 0x020098 bra.w $1f228 */
        return 0;
    }
    push_long(m, r, 0x0002008Eu);                                  /* 0x02008A jsr $66de.w (yields; the task resumes inside it) */
    if (step_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    goto L_020084;
}
