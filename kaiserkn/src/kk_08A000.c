/* ROM 0x08A000: load animation target X and sprite script pointers from A1 into frame A6, step A6-0x20 by +0x20000 per frame via Kk_08A144 until reaching A6-0x14, then switch to final script A6-0x10 and loop drawing via Kk_08A144 (yielding with jsr $A86). */
#include "kk_auto.h"

/* ROM 0x087514: initialize script cursor at A2 with A0-4 and clear timer word A2+4. */
static void sKk_087514(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] -= 4u;                                                 /* 0x087514 subq.l #$4,a0 */
    wr32(m, r->a[2], r->a[0]);                                     /* 0x087516 move.l a0,(a2) */
    wr16(m, r->a[2] + 4u, 0u);                                     /* 0x087518 clr.w $4(a2) */
    r->a[7] += 4u;                                                 /* 0x08751C rts */
}

int Kk_08A000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    switch (r->pc) {
    case 0x0008A000u:
        goto L_08A000;
    case 0x0008A034u:
        goto L_08A034;
    case 0x0008A056u:
        goto L_08A056;
    default:
        return -1;
    }

L_08A000:
    wr16(m, a6 - 0x14u, rd16(m, r->a[1]));                         /* 0x08A000 move.w (a1)+,-$14(a6) */
    r->a[1] += 2u;
    wr16(m, a6 - 0x12u, 0u);                                       /* 0x08A004 clr.w -$12(a6) */
    r->a[0] = rd32(m, r->a[1]);                                    /* 0x08A008 movea.l (a1)+,a0 */
    r->a[1] += 4u;
    wr32(m, a6 - 0x10u, rd32(m, r->a[1]));                         /* 0x08A00A move.l (a1)+,-$10(a6) */
    r->a[1] += 4u;
    r->a[2] = a6 - 6u;                                             /* 0x08A00E lea.l -$6(a6),a2 */
    push_long(m, r, 0x0008A016u);                                  /* 0x08A012 jsr $87514(pc) */
    sKk_087514(m, r);
    goto L_08A016;

L_08A034:
    r->a[7] += 2u;                                                 /* 0x08A034 addq.l #$2,a7 */
    goto L_08A016;                                                 /* 0x08A036 bra.b $8a016 */

L_08A016: {
    uint32_t d0 = (uint32_t)(rd32(m, a6 - 0x20u) + 0x00020000u);   /* 0x08A016 addi.l #$20000,-$20(a6) */
    uint32_t target = rd32(m, a6 - 0x14u);
    wr32(m, a6 - 0x20u, d0);
    r->d[0] = d0;                                                  /* 0x08A01E move.l -$20(a6),d0 */
    if ((int32_t)d0 < (int32_t)target) {                           /* 0x08A022..0x08A026 cmp.l -$14(a6),d0 ; bge.b $8a038 */
        push_long(m, r, 0x0008A02Cu);                              /* 0x08A028 jsr $8a144(pc) */
        if (Kk_08A144(m, r) < 0) {
            return -1;
        }
        push_word(m, r, 1u);                                       /* 0x08A02C move.w #$1,-(a7) */
        push_long(m, r, 0x0008A034u);                              /* 0x08A030 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }
    wr32(m, a6 - 0x20u, target);                                   /* 0x08A038 move.l -$14(a6),-$20(a6) */
    r->a[0] = rd32(m, a6 - 0x10u);                                 /* 0x08A03E movea.l -$10(a6),a0 */
    r->a[2] = a6 - 6u;                                             /* 0x08A042 lea.l -$6(a6),a2 */
    push_long(m, r, 0x0008A04Au);                                  /* 0x08A046 jsr $87514(pc) */
    sKk_087514(m, r);
    goto L_08A04A;
    }

L_08A056:
    r->a[7] += 2u;                                                 /* 0x08A056 addq.l #$2,a7 */
    /* 0x08A058 bra.b $8a04a */

L_08A04A:
    push_long(m, r, 0x0008A04Eu);                                  /* 0x08A04A jsr $8a144(pc) */
    if (Kk_08A144(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x08A04E move.w #$1,-(a7) */
    push_long(m, r, 0x0008A056u);                                  /* 0x08A052 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
