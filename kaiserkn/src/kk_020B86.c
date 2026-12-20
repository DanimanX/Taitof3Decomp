/* ROM 0x020B86: spawn/animate sliding dust/spark effect task, yielding per frame at 0x000A86 until finished then exiting via 0x000CFE. */
#include "kk_auto.h"

int Kk_020B86(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2;
    uint16_t d0w, d2w, d3w, d6w, d7w;

    switch (r->pc) {
    case 0x020B86u:
        goto L_020B86;
    case 0x020BDEu:
        goto L_020BDE;
    case 0x020C18u:
        goto L_020C18;
    default:
        return -1;
    }

L_020B86:
    a2 = rd32(m, r->a[7]);                                         /* 0x020B86 movea.l (a7)+,a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    d7w = 3u;                                                      /* 0x020B88 moveq #$3,d7 */
    r->d[7] = 3u;
    d0w = rd16(m, a2 + 0x56u);                                     /* 0x020B8A move.w $56(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    d2w = rd16(m, 0x00020B56u + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x020B8E move.w $20b56(pc,d0.w*4),d2 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) == 0u) {                         /* 0x020B92..0x020B98 btst.b #$0,$c(a2) ; bne.b $20b9e */
        d2w = (uint16_t)(-(int16_t)d2w);                           /* 0x020B9A neg.w d2 */
        d7w = (uint16_t)(-(int16_t)d7w);                           /* 0x020B9C neg.w d7 */
        r->d[7] = set_word(r->d[7], d7w);
    }
    d2w = (uint16_t)(d2w + rd16(m, a2 + 4u));                      /* 0x020B9E add.w $4(a2),d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = rd16(m, 0x00020B58u + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x020BA2 move.w $20b58(pc,d0.w*4),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = 0x0000000Fu;                                         /* 0x020BA6..0x020BA8 moveq #0,d4 ; move.w #$f,d4 */
    r->d[5] = set_word(r->d[5], 0x0338u);                          /* 0x020BAC move.w #$338,d5 */
    d6w = 0u;                                                      /* 0x020BB0 moveq #$0,d6 */
    r->d[6] = 0u;
    if ((rd8(m, a5 + 0x3161u) & 4u) != 0u) {                       /* 0x020BB2..0x020BB8 btst.b #$2,$3161(a5) ; bne.b $20bf0 */
        /* 0x020BF0 (no capture reaches it yet, not counted) */
        goto L_020BF0;
    }

L_020BBA:
    d6w = (uint16_t)((uint16_t)r->d[6] + 1u);                      /* 0x020BBA addq.w #$1,d6 */
    r->d[6] = set_word(r->d[6], d6w);
    if ((int16_t)d6w >= 0x0010) {                                  /* 0x020BBC..0x020BC0 cmpi.w #$10,d6 ; bge.b $20bec */
        r->pc = 0x020BECu;                                         /* 0x020BEC jsr $cfe.w (task termination exit) */
        return 0;
    }

L_020BC2:
    d0w = (uint16_t)(((uint16_t)r->d[6] >> 2) + 0x12BBu);          /* 0x020BC2..0x020BC6 */
    r->d[0] = set_word(r->d[0], d0w);
    /* 0x020BCA movem.l d2-d6,-(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, 0x00020BD2u);                                  /* 0x020BCE jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) {
        return -1;
    }
    /* 0x020BD2 movem.l (a7)+,d2-d6 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    push_word(m, r, 1u);                                           /* 0x020BD6 move.w #$1,-(a7) */
    push_long(m, r, 0x00020BDEu);                                  /* 0x020BDA jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_020BDE:
    r->a[7] += 2u;                                                 /* 0x020BDE addq.l #$2,a7 */
    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x020BE0..0x020BE6 btst.b #$0,$13a9(a5) ; bne.b $20bc2 */
        goto L_020BC2;
    }
    d2w = (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[7]);       /* 0x020BE8 add.w d7,d2 */
    r->d[2] = set_word(r->d[2], d2w);
    goto L_020BBA;                                                 /* 0x020BEA bra.b $20bba */

L_020BF0:
    /* 0x020BF0..0x020C26 (no capture reaches it yet, not counted) */
    return -1;

L_020C18:
    /* 0x020C18..0x020C26 (no capture reaches it yet, not counted) */
    return -1;
}
