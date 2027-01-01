/* ROM 0x09D20C: queue P1/P2 HUD icons via Pb_08A5E2 for bits 0..1 of D1 when A5+0x3104 and A5+0x30FE are clear. */
#include "pb_auto.h"

int Pb_09D20C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, r->a[4]);                       /* 0x09D20C movem.l a4, -(a7) */

    if (rd8(m, a5 + 0x3104u) != 0u) {               /* 0x09D210 tst.b $3104(a5) */
        goto L_09D268;                                /* 0x09D214 bne.w $9d268 */
    }
    if (rd8(m, a5 + 0x30FEu) != 0u) {               /* 0x09D218 tst.b $30fe(a5) */
        goto L_09D260;                                /* 0x09D21C bne.w $9d260 */
    }

    /* DATA 0x09D272-0x09D279: 2-long RAM pointer table read by 0x09D232 via 0x09D220 lea.l $9d272(pc), a0 */
    r->a[0] = 0x0009D272u;                          /* 0x09D220 lea.l $9d272(pc), a0 */
    /* DATA 0x09D26E-0x09D271: 2-word X position table read by 0x09D24E via 0x09D224 lea.l $9d26e(pc), a1 */
    r->a[1] = 0x0009D26Eu;                          /* 0x09D224 lea.l $9d26e(pc), a1 */
    /* DATA 0x09D27A-0x09D299: 8-long sprite pointer table read by 0x09D252 via 0x09D228 lea.l $9d27a(pc), a2 */
    r->a[2] = 0x0009D27Au;                          /* 0x09D228 lea.l $9d27a(pc), a2 */
    /* DATA 0x09D29A-0x09D29D: 2-word parameter table read by 0x09D240 via 0x09D22C lea.l $9d29a(pc), a3 */
    r->a[3] = 0x0009D29Au;                          /* 0x09D22C lea.l $9d29a(pc), a3 */
    r->d[7] = 0u;                                   /* 0x09D230 moveq #$0, d7 */

L_09D232:
    r->a[4] = rd32(m, r->a[0]);                     /* 0x09D232 movea.l (a0)+, a4 */
    r->a[0] += 4u;
    if (((r->d[1] >> (r->d[7] & 31u)) & 1u) == 0u) { /* 0x09D234 btst.l d7, d1 */
        goto L_09D260;                                /* 0x09D236 beq.b $9d260 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[4]); /* 0x09D238 move.b (a4), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(int16_t)(int8_t)r->d[0]); /* 0x09D23A ext.w d0 */
    push_word(m, r, 0x0000u);                       /* 0x09D23C move.w #$0, -(a7) */
    push_word(m, r, rd16(m, r->a[3] + (uint32_t)((int32_t)(int16_t)r->d[7] * 2))); /* 0x09D240 move.w (a3, d7.w * 2), -(a7) */
    push_word(m, r, (uint16_t)r->d[7]);             /* 0x09D244 move.w d7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09D246 move.w #$0, -(a7) */
    push_word(m, r, 0x0050u);                       /* 0x09D24A move.w #$50, -(a7) */
    push_word(m, r, rd16(m, r->a[1] + (uint32_t)((int32_t)(int16_t)r->d[7] * 2))); /* 0x09D24E move.w (a1, d7.w * 2), -(a7) */
    push_long(m, r, rd32(m, r->a[2] + (uint32_t)((int32_t)(int16_t)r->d[0] * 4))); /* 0x09D252 move.l (a2, d0.w * 4), -(a7) */
    push_long(m, r, 0x0009D25Cu);                   /* 0x09D256 jsr $8a5e2.l */
    rc = Pb_08A5E2(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 16u;                                 /* 0x09D25C lea.l $10(a7), a7 */

L_09D260:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 1u)); /* 0x09D260 addq.w #$1, d7 */
    if ((int16_t)r->d[7] < 2) {                     /* 0x09D262 cmpi.w #$2, d7 */
        goto L_09D232;                                /* 0x09D266 blt.b $9d232 */
    }

L_09D268:
    r->a[4] = rd32(m, r->a[7]);                     /* 0x09D268 movem.l (a7)+, a4 */
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                       /* 0x09D26C rts */
    r->a[7] += 4u;
    return 0;
}
