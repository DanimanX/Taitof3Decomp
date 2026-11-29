/* ROM 0x0C3932: run then compact the two pending sub-handler lists of the object in A4. */
#include "ea_auto.h"

/* 0x0C3932: 0x0C393C drains the A4+0x150 handler list (count A4+0x14C), then
 * 0x0C39BE (the static helper below) runs and compacts the A4+0x190 list
 * (count A4+0x14E):
 *
 *   0C3932  bsr.w 0x0C393C
 *   0C3936  bsr.w 0x0C39BE
 *   0C393A  rts
 *
 * Both callees pop their own return address, so only the trailing rts is left
 * to account for: SP ends at entry SP + 4. */

/* 0x0C39BE: save D0/D1/D7/A2/A3, call the handler at l[a2+4] of every slot of
 * the A4+0x190 list, then compact the list in place, dropping the null slots
 * and storing the new (count-1) word in w[A4+0x14E]. A negative count jumps to
 * the 0x0C39FC tail, which parks that word at 0xFFFF. The handler targets are
 * runtime pointers into untranslated code, so a live one makes the call
 * un-replayable and is reported as undecompiled (-1). */
static int s_c39be(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t e = r->a[7];                  /* pushed return address */
    const uint32_t a4 = r->a[4];
    uint32_t d0, d1, d7, a2, a3;

    /* 0x0C39BE movem.l d0-d1/d7/a2-a3,-(a7) */
    r->a[7] = e - 20u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);
    wr32(m, r->a[7] + 16u, r->a[3]);

    d7 = (uint16_t)rd16(m, a4 + 0x14Eu);         /* 0x0C39C2 move.w $14e(a4),d7 */
    if ((int16_t)d7 < 0) {                       /* 0x0C39C6 bmi.b $c39fc */
        wr16(m, a4 + 0x14Eu, 0xFFFFu);           /* 0x0C39FC */
        goto L_C39F6;
    }

    a3 = a4 + 0x190u;                            /* 0x0C39C8 lea.l $190(a4),a3 */
    for (;;) {                                   /* 0x0C39CC */
        a2 = rd32(m, a3);                        /* 0x0C39CC movea.l (a3),a2 */
        /* 0x0C39CE jsr ([$4,a2]): call the slot's handler. Nothing translated
         * answers that pointer, so stop here and flag the pair. */
        if (rd32(m, a2 + 4u) != 0u)
            return -1;
        a3 += 4u;                                /* 0x0C39D4 addq.w #4,a3 */
        d7 = (uint16_t)(d7 - 1u);                /* 0x0C39D6 dbra d7 */
        if (d7 == 0xFFFFu)
            break;
    }

    d7 = (uint16_t)rd16(m, a4 + 0x14Eu);         /* 0x0C39DA move.w $14e(a4),d7 */
    a3 = a4 + 0x190u;                            /* 0x0C39DE lea.l $190(a4),a3 */
    a2 = a3;                                     /* 0x0C39E2 lea.l (a3),a2 */
    d1 = 0xFFFFFFFFu;                            /* 0x0C39E4 moveq #$ff,d1 */
    for (;;) {
        d0 = rd32(m, a3);                        /* 0x0C39E6 move.l (a3)+,d0 */
        a3 += 4u;
        if (d0 != 0u) {                          /* 0x0C39E8 beq.b $c39ee */
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x0C39EA addq.w #1,d1 */
            wr32(m, a2, d0);                     /* 0x0C39EC move.l d0,(a2)+ */
            a2 += 4u;
        }
        d7 = (uint16_t)(d7 - 1u);                /* 0x0C39EE dbra d7 */
        if (d7 == 0xFFFFu)
            break;
    }
    wr16(m, a4 + 0x14Eu, (uint16_t)d1);          /* 0x0C39F2 move.w d1,$14e(a4) */

L_C39F6:
    /* 0x0C39F6 / 0x0C3A02 movem.l (a7)+,d0-d1/d7/a2-a3 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[2] = rd32(m, r->a[7] + 12u);
    r->a[3] = rd32(m, r->a[7] + 16u);
    r->a[7] = e + 4u;                            /* 0x0C39FA / 0x0C3A06 rts */
    return 0;
}

int Ea_0C3932(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000C3936u);                /* 0x0C3932 bsr.w $c393c */
    rc = Ea_0C393C(m, r);                        /* callee pops its return address */

    push_long(m, r, 0x000C393Au);                /* 0x0C3936 bsr.w $c39be */
    if (s_c39be(m, r) < 0)                       /* helper pops its return address */
        rc = -1;

    r->a[7] += 4u;                               /* 0x0C393A rts pops the caller's PC */
    return rc;
}
