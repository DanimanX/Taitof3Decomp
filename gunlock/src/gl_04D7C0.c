/* ROM 0x04D7C0: spark/effect spawner for the object at A4.  If the latch word
 * at $68(a4) is already set the routine does nothing.  Otherwise it queues a
 * point 0x800 right and 0xc00 up from the object position at $8/$c(a4), then a
 * point 0x900 left of it, through 0x0424AE, and sets $68(a4) = 1.
 *
 *   04D7C0 tst.w $68(a4) ; bne.w $4d806 (rts)
 *   04D7C8 movem.l $8(a4),d0-d1
 *   04D7CE addi.l #$800,d0 ; 04D7D4 subi.l #$c00,d1
 *   04D7DA move.l #$20000,d4
 *   04D7E0 move.w -$5cf0(a5),d2
 *   04D7E4 move.w $4d808(pc,d2.w),d4   (word table, index *2)
 *   04D7EA jsr $424ae.l
 *   04D7F0 move.l $8(a4),d0 ; 04D7F4 subi.l #$900,d0
 *   04D7FA jsr $424ae.l
 *   04D800 move.w #$1,$68(a4) ; 04D806 rts
 *
 * 0x0424AE itself ends in jsr $3a51a.l, and 0x03A51A is not translated: a pair
 * that reaches that call is counted as undecompiled. */
#include "gl_auto.h"

/* ROM 0x0424AE: queue one spark slot for the caller's D0.l/D1.l position.
 * D4 = sprite id, D2 = kind.  Everything is restored on the way out. */
static int sub_424AE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[1]);                       /* 0x0424AE movem.l d0-d4/a1,-(a7) */
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, r->a[5] - 0x34EFu) & 3u) != 0u) {   /* 0x0424B2 move.b -$34ef(a5),d2 ; andi.b #$3 ; beq */
        /* 0x0424C6 jsr $3a51a.l: 0x03A51A is not translated, so this pair is
         * counted as undecompiled.  The ROM would continue with
         * move.l a4,$60(a1) / sub.l $8(a4),d0 / sub.l $c(a4),d1 and the two
         * stores at $64/$68(a1). */
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0424E4 movem.l (a7)+,d0-d4/a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[1] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                  /* 0x0424E8 rts */
    return 0;
}

int Gl_04D7C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd16(m, a4 + 0x0068u) != 0u) {              /* 0x04D7C0 tst.w $68(a4) ; bne.w */
        r->a[7] += 4u;                              /* 0x04D806 rts */
        return 0;
    }

    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x04D7C8 movem.l $8(a4),d0-d1 */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[0] += 0x00000800u;                         /* 0x04D7CE addi.l #$800,d0 */
    r->d[1] -= 0x00000C00u;                         /* 0x04D7D4 subi.l #$c00,d1 */
    r->d[4] = 0x00020000u;                          /* 0x04D7DA move.l #$20000,d4 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] - 0x5CF0u)); /* 0x04D7E0 move.w -$5cf0(a5),d2 */
    /* 0x04D7E4 move.w $4d808(pc,d2.w),d4 */
    r->d[4] = set_word(r->d[4],
                       rd16(m, 0x04D808u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 2)));

    push_long(m, r, 0x04D7F0u);                     /* 0x04D7EA jsr $424ae.l */
    if (sub_424AE(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, a4 + 0x0008u);                /* 0x04D7F0 move.l $8(a4),d0 */
    r->d[0] -= 0x00000900u;                         /* 0x04D7F4 subi.l #$900,d0 */
    push_long(m, r, 0x04D800u);                     /* 0x04D7FA jsr $424ae.l */
    if (sub_424AE(m, r) < 0) {
        return -1;
    }

    wr16(m, a4 + 0x0068u, 1u);                      /* 0x04D800 move.w #$1,$68(a4) */
    r->a[7] += 4u;                                  /* 0x04D806 rts */
    return 0;
}
