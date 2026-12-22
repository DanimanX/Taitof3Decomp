/* ROM 0x02DDF0: */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02DDF0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02DE2Au: goto L_02DE2A;
    case 0x02DE60u: goto L_02DE60;
    case 0x02DE72u: goto L_02DE72;
    case 0x02DE7Eu: goto L_02DE7E;
    case 0x02DE84u: goto L_02DE84;
    case 0x02DEA2u: goto L_02DEA2;
    default: break;
    }
    CALL(Kk_02ADD8, 0x02ADD8u, 0x02DDF6u);                           /* 0x02DDF0 jsr $2add8.l */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                  /* 0x02DDF6 move.w d0, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[4]);                  /* 0x02DDF8 move.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 4u));           /* 0x02DDFA subq.w #$4, d5 */
L_02DDFC:
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x2Cu) + 1u) < 0) goto L_02DE12; /* 0x02DDFC tst.b ([$2c, a3], $1) ; 0x02DE04 bmi.b $2de12 */
    if ((int8_t)rd8(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) { r->pc = 0x02D4D8u; return 0; } /* 0x02DE06 tst.b ([$30, a3], $1) ; 0x02DE0E bpl.w $2d4d8 */
L_02DE12:
    CALL(Kk_02ACB4, 0x02ACB4u, 0x02DE18u);                           /* 0x02DE12 jsr $2acb4.l */
    if ((int16_t)r->d[0] <= (int16_t)r->d[5]) { r->pc = 0x02DDBEu; return 0; } /* 0x02DE18 cmp.w d5, d0 ; 0x02DE1A ble.b $2ddbe */
    if ((int16_t)r->d[0] <= (int16_t)r->d[4]) goto L_02DE2C;         /* 0x02DE1C cmp.w d4, d0 ; 0x02DE1E ble.b $2de2c */
    wr16(m, r->a[2] + 0x58u, 0u);                                    /* 0x02DE20 clr.w $58(a2) */
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02DE2Au);                           /* 0x02DE24 jsr $2a8a2.l */
L_02DE2A:
    goto L_02DDFC;                                                   /* 0x02DE2A bra.b $2ddfc */
L_02DE2C:
    if (rd16(m, r->a[3] + 0x56u) == 0xAu) goto L_02DE76;             /* 0x02DE2C cmpi.w #$a, $56(a3) ; 0x02DE32 beq.b $2de76 */
    wr8(m, r->a[2] + 0x67u, 0xFDu);                                  /* 0x02DE34 move.b #$fd, $67(a2) */
    CALL(Kk_001FFA, 0x001FFAu, 0x02DE3Eu);                           /* 0x02DE3A jsr $1ffa.w */
    r->d[0] &= 3u;                                                   /* 0x02DE3E andi.l #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x21u));        /* 0x02DE44 addi.w #$21, d0 */
    r->d[0] |= 0x40000u;                                             /* 0x02DE48 ori.l #$40000, d0 */
    r->d[1] = 0x900048u;                                             /* 0x02DE4E move.l #$900048, d1 */
    r->d[4] = 0x800050u;                                             /* 0x02DE54 move.l #$800050, d4 */
    CALL(Kk_02AAB8, 0x02AAB8u, 0x02DE60u);                           /* 0x02DE5A jsr $2aab8.l */
L_02DE60:
    if ((uint16_t)r->d[2] > 0x40u) { r->pc = 0x02D4D8u; return 0; }  /* 0x02DE60 cmpi.w #$40, d2 ; 0x02DE64 bhi.w $2d4d8 */
    r->d[0] = set_word(r->d[0], 0x33u);                              /* 0x02DE68 move.w #$33, d0 */
    CALL(Kk_02A96A, 0x02A96Au, 0x02DE72u);                           /* 0x02DE6C jsr $2a96a.l */
L_02DE72:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02DE72 bra.w $2d4d8 */
L_02DE76:
    r->d[0] = 4u;                                                    /* 0x02DE76 moveq #$4, d0 */
    CALL(Kk_02AA22, 0x02AA22u, 0x02DE7Eu);                           /* 0x02DE78 jsr $2aa22.l */
L_02DE7E:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02DE84u);                           /* 0x02DE7E jsr $2a8a2.l */
L_02DE84:
    if ((int32_t)r->d[7] >= 0) { r->pc = 0x02D4D8u; return 0; }      /* 0x02DE84 tst.l d7 ; 0x02DE86 bpl.w $2d4d8 */
    if (rd16(m, r->a[3] + 0x5Cu) == 9u) goto L_02DE98;               /* 0x02DE8A cmpi.w #$9, $5c(a3) ; 0x02DE90 beq.b $2de98 */
    if ((uint16_t)r->d[2] > 0x70u) goto L_02DE7E;                    /* 0x02DE92 cmpi.w #$70, d2 ; 0x02DE96 bhi.b $2de7e */
L_02DE98:
    r->d[0] = set_word(r->d[0], 0x23u);                              /* 0x02DE98 move.w #$23, d0 */
    CALL(Kk_02A9E0, 0x02A9E0u, 0x02DEA2u);                           /* 0x02DE9C jsr $2a9e0.l */
L_02DEA2:
    r->pc = 0x02D4D8u; return 0;                                     /* 0x02DEA2 bra.w $2d4d8 */
}
