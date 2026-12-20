/* ROM 0x0274D0: palette fade task that steps brightness D2 from 0xF0 down to 0x40 by 2, queueing RGB555 palette fades for 0x3880 and 0x3900 via Kk_029FEE on alternating frames. */
#include "kk_auto.h"

int Kk_0274D0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0274D0u: break;
    case 0x0274F2u: goto L_0274F2;
    case 0x02750Eu: goto L_02750E;
    default: return -1;
    }

    push_long(m, r, r->a[6]);                                        /* 0x0274D0 link.w a6,#$ff80 */
    r->a[6] = r->a[7];
    r->a[7] = r->a[6] - 0x80u;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x00F0u;                     /* 0x0274D4 move.w #$f0,d2 */

L_0274D8:
    r->a[1] = r->a[6] - 0x80u;                                       /* 0x0274D8 lea.l -$80(a6),a1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x3880u;                     /* 0x0274DC move.w #$3880,d0 */
    r->d[1] = 0x1Fu;                                                 /* 0x0274E0 moveq #$1f,d1 */
    r->a[0] = 0x00028BC2u;                                           /* 0x0274E2 lea.l $28bc2(pc),a0 */
    push_long(m, r, 0x000274EAu);                                    /* 0x0274E6 jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                        /* 0x0274EA move.w #$1,-(a7) */
    push_long(m, r, 0x000274F2u);                                    /* 0x0274EE jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0274F2:
    r->a[7] += 2u;                                                   /* 0x0274F2 addq.l #2,a7 */
    r->a[1] = r->a[6] - 0x80u;                                       /* 0x0274F4 lea.l -$80(a6),a1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x3900u;                     /* 0x0274F8 move.w #$3900,d0 */
    r->d[1] = 0x1Fu;                                                 /* 0x0274FC moveq #$1f,d1 */
    r->a[0] = 0x00028C42u;                                           /* 0x0274FE lea.l $28c42(pc),a0 */
    push_long(m, r, 0x00027506u);                                    /* 0x027502 jsr $29fee(pc) */
    if (Kk_029FEE(m, r) < 0) return -1;
    push_word(m, r, 0x0002u);                                        /* 0x027506 move.w #$2,-(a7) */
    push_long(m, r, 0x0002750Eu);                                    /* 0x02750A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_02750E:
    r->a[7] += 2u;                                                   /* 0x02750E addq.l #2,a7 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(r->d[2] - 2u);    /* 0x027510 subq.w #$2,d2 */
    if ((uint16_t)r->d[2] >= 0x0040u) {                              /* 0x027512 cmpi.w #$40,d2; 0x027516 bcc.b $274d8 */
        goto L_0274D8;
    }
    push_long(m, r, 0x0002751Cu);                                    /* 0x027518 jsr $cfe.w */
    r->pc = 0x000CFEu;
    return 0;
}
