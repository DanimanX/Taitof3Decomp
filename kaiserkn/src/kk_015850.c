/* ROM 0x0158F6: air attack with a height and range check for a throw. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int continuation(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x015912u: goto L_015912;
    case 0x015938u: goto L_015938;
    case 0x01594Cu: goto L_01594C;
    default: goto L_0158F6;
    }

L_0158F6:
    if ((int8_t)rd8(m, r->a[2]) >= 0) return leave(r, 0x0155FAu);      /* 0x0158F6 tst.b (a2); 0x0158F8 bpl.w $155fa */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 0x67u);       /* 0x0158FC move.b $67(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)~(uint8_t)r->d[0];    /* 0x015900 not.b d0 */
    if ((uint8_t)r->d[0] == 0u) goto L_01593E;                         /* 0x015902 beq.b $1593e */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0xFu);     /* 0x015904 andi.b #$f, d0 */
    if ((uint8_t)r->d[0] == 1u) goto L_01593E;                         /* 0x015908 cmpi.b #$1, d0; 0x01590C beq.b $1593e */
    push_long(m, r, 0x015912u);                                        /* 0x01590E jsr $7722.w */
    return leave(r, 0x007722u);
L_015912:
    if ((int16_t)r->d[0] > 0x46) goto L_01593E;                        /* 0x015912 cmpi.w #$46, d0; 0x015916 bgt.b $1593e */
    r->d[0] = set_word(r->d[0], rd16(m, rd32(m, r->a[2] + 0x6Cu) + 8u)); /* 0x015918 move.w ([$6c, a2], $8), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[2] + 8u))); /* 0x015920 sub.w $8(a2), d0 */
    if ((int16_t)r->d[0] < -0x20) goto L_01593E;                       /* 0x015924 cmpi.w #$ffe0, d0; 0x015928 blt.b $1593e */
    if ((int16_t)r->d[0] > 0x10) goto L_01593E;                        /* 0x01592A cmpi.w #$10, d0; 0x01592E bgt.b $1593e */
    r->d[0] = 0x11u;                                                   /* 0x015930 moveq #$11, d0 */
    r->d[1] = 2u;                                                      /* 0x015932 moveq #$2, d1 */
    push_long(m, r, 0x015938u);                                        /* 0x015934 jsr $7b0c.w */
    return leave(r, 0x007B0Cu);
L_015938:
    if ((int16_t)r->d[0] >= 0) return leave(r, 0x0162BCu);             /* 0x015938 tst.w d0; 0x01593A bpl.w $162bc */
L_01593E:
    push_long(m, r, r->d[0]);                                          /* 0x01593E movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0xADu);                                /* 0x015942 move.w #$ad, d0 */
    push_long(m, r, 0x01594Cu);                                        /* 0x015946 jsr $7c16.l */
    return leave(r, 0x007C16u);
L_01594C:
    r->d[0] = rd32(m, r->a[7]);                                        /* 0x01594C movem.l (a7)+, d0 */
    r->a[7] += 4u;
    if (rd32(m, r->a[2] + 0x34u) == 0u) {                              /* 0x015950 tst.l $34(a2); 0x015954 bne.b $15960 */
        wr16(m, r->a[2] + 0x5Au, 0x35u);                               /* 0x015956 move.w #$35, $5a(a2) */
        return leave(r, 0x005CB4u);                                    /* 0x01595C jmp $5cb4.w */
    }
    wr16(m, r->a[2] + 0x5Au, 0x3Fu);                                   /* 0x015960 move.w #$3f, $5a(a2) */
    return leave(r, 0x005CB4u);                                        /* 0x015966 jmp $5cb4.w */
}

/* ROM 0x015850: attack 0x33 (0x3D when it moves sideways) of a fighter in the air; on the ground it goes to 0x015552, the
 * ground form 0x15. Kk_015552 keeps its older captures, which cross several frames. */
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

int Kk_015850(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0158F6u:
    case 0x015912u:
    case 0x015938u:
    case 0x01594Cu:
        return continuation(m, r);
    }

    const uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x015552u: goto L_015552;
    default: goto L_015850;
    }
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
    r->pc = 0x005BF0u; return 0;
L_015850:
    if ((int8_t)rd8(m, a2) >= 0) goto L_015552;                        /* 0x015850..0x015852 tst.b (a2) ; bpl.w $15552 */
    if (play_sound(m, r, 0xABu, 0x015864u) < 0) return -1;             /* 0x015856..0x015864 jsr $7c16.l, sound 0xAB */
    if (rd32(m, a2 + 0x34u) != 0u) goto L_015878;                      /* 0x015868..0x01586C tst.l $34(a2) ; bne.b $15878 */
    wr16(m, a2 + 0x5Au, 0x0033u);                                      /* 0x01586E..0x015874 move.w #$33, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
L_015878:
    wr16(m, a2 + 0x5Au, 0x003Du);                                      /* 0x015878..0x01587E move.w #$3d, $5a(a2) ; jmp $5c9a.w */
    r->pc = 0x005C9Au; return 0;
}
