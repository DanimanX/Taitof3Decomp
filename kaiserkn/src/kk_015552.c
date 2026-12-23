/* ROM 0x015552: attack 0x15 of a fighter on the ground, after a check for a special move (0x006A32); in the air it goes to
 * 0x015850, the air form 0x33 (0x3D when it moves sideways). */
#include "kk_auto.h"

/* movem.l d0,-(a7) ; move.w #sound,d0 ; jsr $7c16.l ; movem.l (a7)+,d0 */
static int play_sound(const f3mem_t *m, f3regs_t *r, uint16_t sound, uint32_t ret)
{
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], sound);
    push_long(m, r, ret);
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

/* jump into another routine, whose rts goes back to our caller */
static int tail(const f3mem_t *m, f3regs_t *r, int (*fn)(const f3mem_t *, f3regs_t *), uint32_t target)
{
    r->pc = target;
    return fn(m, r);
}

/* jsr: push the return address and run the callee; at its yield (0x000A86) stop here, the task goes on at a resume PC */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_015552(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if (r->pc == 0x00690Au) {           /* resumed inside 0x0066DE: finish it, then go on after its jsr */
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc != 0x005D0Au) return 0;   /* yielded, or rts to another caller of 0x0066DE */
    }
    if (r->pc == 0x005D0Au) goto L_005D0A;
L_015552:
    if ((rd8(m, a2) & 0x80u) != 0u) goto L_015850;                     /* 0x015552..0x015558 btst.b #$7, $0(a2) ; bne.w $15850 */
    push_long(m, r, 0x015560u);                                        /* 0x01555C jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) goto L_015572;             /* 0x015560..0x015566 btst.b #$5, $1(a2) ; beq.b $15572 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x015568..0x01556E bclr.b #$5, $1(a2) ; bra.w $153a4 */
    r->pc = 0x0153A4u; return 0;
L_015572:
    if (play_sound(m, r, 0xABu, 0x015580u) < 0) return -1;             /* 0x015572..0x015580 jsr $7c16.l, sound 0xAB */
    wr16(m, a2 + 0x5Au, 0x0015u);                                      /* 0x015584..0x01558A move.w #$15, $5a(a2) ; jmp $5bf0.w */
    return tail(m, r, Kk_005BF0, 0x005BF0u);
L_015850:
    if ((int8_t)rd8(m, a2) >= 0) goto L_015552;                        /* 0x015850..0x015852 tst.b (a2) ; bpl.w $15552 */
    if (play_sound(m, r, 0xABu, 0x015864u) < 0) return -1;             /* 0x015856..0x015864 jsr $7c16.l, sound 0xAB */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_015878;                      /* 0x015868..0x01586C tst.l $34(a2) ; bne.b $15878 */
    wr16(m, a2 + 0x5Au, 0x0033u);                                      /* 0x01586E..0x015874 move.w #$33, $5a(a2) ; jmp $5c9a.w */
    goto L_005C9A;
L_015878:
    wr16(m, a2 + 0x5Au, 0x003Du);                                      /* 0x015878..0x01587E move.w #$3d, $5a(a2) ; jmp $5c9a.w */
    goto L_005C9A;
L_005C9A:
    /* bit 7 is still set, so no beq to 0x005B6A here */
    CALL(Kk_0066D0, 0x0066D0u, 0x005CDAu);                             /* 0x005CA4 bra.w $5cd6 ; 0x005CD6 jsr $66d0(pc) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & 0xFBu));               /* 0x005CDA bclr.b #$2, $3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                           /* 0x005CE0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                      /* 0x005CE4 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                           /* 0x005CEA clr.w $54(a2) ; 0x005CEE bra.b $5d06 */
L_005D06:
    CALL(Kk_0066DE, 0x0066DEu, 0x005D0Au);                             /* 0x005D06 jsr $66de(pc) */
L_005D0A:                                                              /* 0x005D0A bra.b $5cf0 */
    if ((rd8(m, a2 + 1u) & 0x20u) == 0u) {                             /* 0x005CF0 btst.b #$5, $1(a2) ; 0x005CF6 bne.b $5d0c */
        if ((int32_t)rd32(m, a2 + 8u) > 0) goto L_005D06;              /* 0x005CF8 tst.l $8(a2) ; 0x005CFC bgt.b $5d06 */
        wr16(m, a2 + 0x5Cu, 0u);                                       /* 0x005CFE clr.w $5c(a2) */
        return tail(m, r, Kk_005A74, 0x005A70u);                       /* 0x005D02 bra.w $5a70 */
    }
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & 0xDFu));               /* 0x005D0C bclr.b #$5, $1(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                           /* 0x005D12 clr.w $5e(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                     /* 0x005D16 movea.l $78(a2), a0 */
    r->pc = r->a[0];                                                   /* 0x005D1A jmp (a0) */
    return 0;
}
