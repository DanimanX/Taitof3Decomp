/* ROM 0x007FDE: sound test: balance line A5+0x315B (Z = selected): left/right change it by 2. */
#include "kk_auto.h"
int Kk_007F98(const f3mem_t *m, f3regs_t *r);

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* 0x0022B2: print the text after the jsr (up to a zero byte) backwards from A0 with the attribute in D6, and return behind it */
static void print_text(const f3mem_t *m, f3regs_t *r, uint32_t text)
{
    uint8_t c;

    while ((c = rd8(m, text++)) != 0u) {
        r->d[6] = set_byte(r->d[6], c);
        r->a[0] -= 2u;
        wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[6] = set_byte(r->d[6], 0u);                                 /* 0x0022BC..0x0022C8 */
    r->a[1] = (text + 1u) & ~1u;
    wr32(m, r->a[7] - 4u, r->a[1]);
}

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x002362: print the low byte of D0 as 2 hex digits before A0 */
static int sub_002362(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[5]);                                        /* 0x002362 movem.l d4-d5, -(a7) */
    push_long(m, r, r->d[4]);
    r->d[5] = set_word(r->d[5], 1u);                                 /* 0x002366 move.w #$1, d5 */
    r->d[4] = r->d[0];                                               /* 0x00236A move.l d0, d4 */
    r->d[4] = set_word(r->d[4], (uint16_t)(((uint16_t)r->d[4] << 8) | ((uint16_t)r->d[4] >> 8))); /* 0x00236C rol.w #$8, d4 */
    goto L_00237A;                                                   /* 0x00236E bra.b $237a */
L_00237A:
    r->d[4] = set_word(r->d[4], (uint16_t)(((uint16_t)r->d[4] << 4) | ((uint16_t)r->d[4] >> 12))); /* 0x00237A rol.w #$4, d4 */
    r->d[6] = set_byte(r->d[6], (uint8_t)r->d[4]);                   /* 0x00237C move.b d4, d6 */
    r->d[6] = set_byte(r->d[6], (uint8_t)(r->d[6] & 0xFu));          /* 0x00237E andi.b #$f, d6 */
    r->d[6] = set_byte(r->d[6], (uint8_t)(r->d[6] + 0x30u));         /* 0x002382 addi.b #$30, d6 */
    if ((uint8_t)r->d[6] < 0x3Au) goto L_00238E;                     /* 0x002386 cmpi.b #$3a, d6 ; 0x00238A bcs.b $238e */
    r->d[6] = set_byte(r->d[6], (uint8_t)(r->d[6] + 7u));            /* 0x00238C addq.b #$7, d6 */
L_00238E:
    r->a[0] -= 2u;                                                   /* 0x00238E move.w d6, -(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));           /* 0x002390 dbra d5, $237a */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L_00237A;
    r->d[4] = rd32(m, r->a[7]);                                      /* 0x002394 movem.l (a7)+, d4-d5 */
    r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x002398 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_007FDE(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = r->a[5] + 0x315Bu;                                     /* 0x007FDE lea.l $315b(a5), a1 */
    if ((r->sr & 4u) == 0u) goto L_007FF4;                           /* 0x007FE2 bne.b $7ff4 */
    CALL(Kk_0093AC, 0x0093ACu, 0x007FE8u);                           /* 0x007FE4 jsr $93ac(pc) */
    if ((r->d[0] & 4u) == 0u) goto L_008036;                         /* 0x007FE8 btst.b #$2, d0 ; 0x007FEC beq.b $8036 */
    if ((r->d[0] & 8u) == 0u) goto L_008042;                         /* 0x007FEE btst.b #$3, d0 ; 0x007FF2 beq.b $8042 */
L_007FF4:
    r->d[0] = 0x40u;                                                 /* 0x007FF4 moveq #$40, d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] - rd8(m, r->a[1]))); /* 0x007FF6 sub.b (a1), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] >> 1));   /* 0x007FF8 lsr.b #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3Fu));        /* 0x007FFA andi.w #$3f, d0 */
    r->d[1] = 7u;                                                    /* 0x007FFE moveq #$7, d1 */
    r->d[6] = set_word(r->d[6], 0x8500u);                            /* 0x008000 move.w #$8500, d6 */
    push_long(m, r, r->a[1]);                                        /* 0x008004 move.l a1, -(a7) */
    r->a[1] = r->a[0];                                               /* 0x008006 movea.l a0, a1 */
    CALL(Kk_0024B8, 0x0024B8u, 0x00800Eu);                           /* 0x008008 jsr $24b8.l */
    r->a[0] = r->a[1] - 0x10u;                                       /* 0x00800E lea.l -$10(a1), a0 */
    r->d[6] = set_word(r->d[6], 0x8300u);                            /* 0x008012 move.w #$8300, d6 */
    print_text(m, r, 0x00801Au);                              /* DATA 0x00801A-0x00801D: inline text "R -" read by 0x0022B2 */ /* 0x008016 jsr $22b2.w */
    r->a[1] = rd32(m, r->a[7]);                                      /* 0x00801E movea.l (a7)+, a1 */
    r->a[7] += 4u;
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[1])));         /* 0x008020 move.b (a1), d0 */
    if ((int8_t)r->d[0] >= 0) goto L_00802C;                         /* 0x008022 bpl.b $802c */
    wr8(m, r->a[0] + 1u, 0x2Bu);                                     /* 0x008024 move.b #$2b, $1(a0) */
    r->d[0] = set_byte(r->d[0], (uint8_t)-(int32_t)r->d[0]);         /* 0x00802A neg.b d0 */
L_00802C:
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] >> 1));   /* 0x00802C lsr.b #$1, d0 */
    CALL(sub_002362, 0x002362u, 0x008034u);                           /* 0x00802E jsr $2362.l */
    r->pc = rd32(m, r->a[7]);                                        /* 0x008034 rts */
    r->a[7] += 4u;
    return 0;
L_008036:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[1])));         /* 0x008036 move.b (a1), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] + 2u));            /* 0x008038 addq.b #$2, d1 */
    if ((int8_t)r->d[1] < 0x40) goto L_00804C;                       /* 0x00803A cmpi.b #$40, d1 ; 0x00803E blt.b $804c */
    goto L_00804E;                                                   /* 0x008040 bra.b $804e */
L_008042:
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[1])));         /* 0x008042 move.b (a1), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(r->d[1] - 2u));            /* 0x008044 subq.b #$2, d1 */
    if ((int8_t)r->d[1] <= -0x40) goto L_00804E;                     /* 0x008046 cmpi.b #$c0, d1 ; 0x00804A ble.b $804e */
L_00804C:
    wr8(m, r->a[1], (uint8_t)r->d[1]);                               /* 0x00804C move.b d1, (a1) */
L_00804E:
    r->a[1] -= 1u;                                                   /* 0x00804E subq.l #$1, a1 */
    CALL(Kk_007F98, 0x007F98u, 0x008054u);                           /* 0x008050 bsr.w $7f98.l */
    r->a[1] += 1u;                                                   /* 0x008054 addq.l #$1, a1 */
    goto L_007FF4;                                                   /* 0x008056 bra.b $7ff4 */
}
