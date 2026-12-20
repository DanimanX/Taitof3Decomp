/* ROM 0x040E92: animated sprite effect task that plays sound 0x1F3 (when enabled), sets D2=0x100, steps through byte table 0x040E6E drawing sprites 0x122E+id via 0x003E3C, yields via jsr $A86, spawns 0x040F1E/0x040F24 on 0xFE, and exits via jsr $CFE on 0xFF. */
#include "kk_auto.h"

/* ROM 0x096D0A: sound request gate; returns immediately when A5+0x1398 is non-negative and bit 6 of A5+0x3156 is clear. */
static int sKk_096D0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 + 0x1398u) >= 0 &&                       /* 0x096D0A..0x096D0E tst.b $1398(a5) ; bmi.b $96d1a */
        (rd8(m, a5 + 0x3156u) & 0x40u) == 0u) {                    /* 0x096D10..0x096D16 btst.b #$6,$3156(a5) ; bne.b $96d1a */
        r->a[7] += 4u;                                             /* 0x096D18 rts */
        return 0;
    }
    /* 0x096D1A (no capture reaches it yet, not counted) */
    return -1;
}

int Kk_040E92(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d7w;
    uint8_t b;

    switch (r->pc) {
    case 0x00040E92u: goto L_040E92;
    case 0x00040EE2u: goto L_040EE2;
    default: return -1;
    }

L_040E92:
    push_word(m, r, 0x01F3u);                                      /* 0x040E92 move.w #$1f3,-(a7) */
    push_long(m, r, 0x00040E9Cu);                                  /* 0x040E96 jsr $96d0a.l */
    if (sKk_096D0A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x040E9C addq.l #$2,a7 */
    r->d[2] = set_word(r->d[2], 0x0100u);                          /* 0x040E9E move.w #$100,d2 */
                                                                   /* 0x040EA2 bra.b $40eb4 */
    r->a[4] = 0x00040E6Eu;                                         /* 0x040EB4 lea.l $40e6e(pc),a4 */
    r->d[3] = set_word(r->d[3], 0x0040u);                          /* 0x040EB8 move.w #$40,d3 */
    r->d[4] = 0x000000A1u;                                         /* 0x040EBC move.l #$a1,d4 */
    r->d[5] = set_word(r->d[5], 0x032Au);                          /* 0x040EC2 move.w #$32a,d5 */

L_040EC6:
    r->d[0] = 0u;                                                  /* 0x040EC6 moveq #$0,d0 */
    b = rd8(m, r->a[4]);                                           /* 0x040EC8 move.b (a4)+,d0 */
    r->a[4] += 1u;
    r->d[0] = (uint32_t)b;
    if ((int8_t)b < 0) {                                           /* 0x040ECA bmi.b $40eea */
        goto L_040EEA;
    }
    d0w = (uint16_t)(r->d[0] + 0x122Eu);                           /* 0x040ECC addi.w #$122e,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[7] = (uint32_t)rd8(m, r->a[4]);                           /* 0x040ED0..0x040ED2 moveq #$0,d7 ; move.b (a4)+,d7 */
    r->a[4] += 1u;

L_040ED4:
    push_long(m, r, 0x00040EDAu);                                  /* 0x040ED4 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 0x0001u);                                      /* 0x040EDA move.w #$1,-(a7) */
    push_long(m, r, 0x00040EE2u);                                  /* 0x040EDE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_040EE2:
    r->a[7] += 2u;                                                 /* 0x040EE2 addq.l #$2,a7 */
    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);                      /* 0x040EE4 dbra d7,$40ed4 */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        goto L_040ED4;
    }
    goto L_040EC6;                                                 /* 0x040EE8 bra.b $40ec6 */

L_040EEA:
    if ((uint8_t)r->d[0] != 0xFEu) {                               /* 0x040EEA..0x040EEE cmpi.b #$fe,d0 ; bne.b $40f1a */
        push_long(m, r, 0x00040F1Eu);                              /* 0x040F1A jsr $cfe.w */
        r->pc = 0x00000CFEu;
        return 0;
    }
    if ((int16_t)(uint16_t)r->d[2] > 0x00A0) {                     /* 0x040EF0..0x040EF4 cmpi.w #$a0,d2 ; ble.b $40f08 */
        push_long(m, r, 0x00040F1Eu);                              /* 0x040EF6 move.l #$40f1e,-(a7) */
    } else {
        push_long(m, r, 0x00040F24u);                              /* 0x040F08 move.l #$40f24,-(a7) */
    }
    push_word(m, r, 0x000Au);                                      /* 0x040EFC / 0x040F0E move.w #$a,-(a7) */
    push_long(m, r, ((int16_t)(uint16_t)r->d[2] > 0x00A0) ? 0x00040F04u : 0x00040F16u); /* 0x040F00 / 0x040F12 jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x040F04 / 0x040F16 addq.l #$6,a7 */
    goto L_040EC6;                                                 /* 0x040F06 / 0x040F18 bra.b $40ec6 */
}
