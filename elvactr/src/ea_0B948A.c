/* ROM 0x0B948A: pop one 4-byte word from the command ring [A5-0xA6E, 0x407584),
 * then arm the object record at A2 according to the queued motion id
 * ([A5-0xABE]) through the 8-entry table at ROM 0x0B94B2, storing the
 * per-record callback (0xB95A2 / 0xB961A) into (A2). */
#include "ea_auto.h"

/* Common tail of every table target 0-7: when the freeze flags are clear,
 * store D0 as the velocity at +0x14 and seed the position from A5-0xAC2 /
 * A5-0xAC0 minus 0x10, then arm the callback at the record's first long. */
static int b948a_arm(const f3mem_t *m, f3regs_t *r, int clear_e)
{
    uint32_t a5 = r->a[5], a2 = r->a[2];

    if (rd16(m, a5 - 0x85Eu) != 0)                 /* 0x0B9564 tst.w -$85e(a5) ; beq */
        return 0;
    if (rd16(m, a5 - 0xAC4u) == 0)                 /* 0x0B956C tst.w -$ac4(a5) ; bne */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);   /* 0x0B9572 neg.l d0 */
    wr32(m, a2 + 0x14u, r->d[0]);                  /* 0x0B9574 move.l d0,$14(a2) */
    wr16(m, a2 + 0x18u, 0u);                       /* 0x0B9578 clr.w $18(a2) */
    if (clear_e)
        wr16(m, a2 + 0x0Eu, 0u);                   /* 0x0B957C clr.w $e(a2) */
    wr32(m, a2 + 4u, 0u);                          /* 0x0B9580 clr.l $4(a2) */
    wr32(m, a2 + 8u, 0u);                          /* 0x0B9584 clr.l $8(a2) */
    wr16(m, a2 + 4u, rd16(m, a5 - 0xAC2u));        /* 0x0B9588 move.w -$ac2(a5),$4(a2) */
    wr16(m, a2 + 8u, rd16(m, a5 - 0xAC0u));        /* 0x0B958E move.w -$ac0(a5),$8(a2) */
    wr16(m, a2 + 8u, (uint16_t)(rd16(m, a2 + 8u) - 0x10u)); /* 0x0B9594 subi.w #$10,$8(a2) */
    r->a[6] = clear_e ? 0x000B95A2u : 0x000B961Au; /* 0x0B959A / 0x0B9612 lea.l ...,a6 */
    wr32(m, a2, r->a[6]);                          /* 0x0B959E / 0x0B9616 move.l a6,(a2) */
    return 0;
}

int Ea_0B948A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1, a2;
    uint16_t w;

    a0 = rd32(m, a5 - 0xA6Eu);                     /* 0x0B948A movea.l -$a6e(a5),a0 */
    r->a[0] = a0;
    if (a0 >= 0x00407584u)                         /* 0x0B948E cmpa.l #$407584,a0 ; bcc */
        goto done;
    a2 = rd32(m, a0);                              /* 0x0B9496 movea.l (a0),a2 */
    r->a[2] = a2;
    r->d[0] = a2;                                  /* 0x0B9498 move.l a2,d0 */
    wr32(m, a0, 0u);                               /* 0x0B949A clr.l (a0)+ */
    a0 += 4u;
    r->a[0] = a0;
    wr32(m, a5 - 0xA6Eu, a0);                      /* 0x0B949C move.l a0,-$a6e(a5) */
    w = rd16(m, a5 - 0xABEu);                      /* 0x0B94A0 move.w -$abe(a5),d0 */
    r->d[0] = set_word(r->d[0], w);
    a1 = rd32(m, 0x000B94B2u + (uint32_t)w * 4u);  /* 0x0B94A4 movea.l $b94b2(pc,d0.w),a1 */
    r->a[1] = a1;
    switch (w) {                                   /* 0x0B94AC jsr (a1) */
    case 0:                                        /* 0x0B94E0 */
        r->d[0] = 0x00048000u;
        wr32(m, a2 + 0x10u, 0x00010000u);
        b948a_arm(m, r, 1);
        break;
    case 1:                                        /* 0x0B9556 */
        r->d[0] = 0x0002C000u;
        wr32(m, a2 + 0x10u, 0x00010000u);
        b948a_arm(m, r, 1);
        break;
    case 2:                                        /* 0x0B9544 */
        r->d[0] = 0x00030000u;
        wr32(m, a2 + 0x10u, 0x00010000u);
        b948a_arm(m, r, 1);
        break;
    case 3:                                        /* 0x0B9536 -> 0x0B95E0 */
        r->d[0] = 0x00000001u;
        wr32(m, a2 + 0x10u, 0x00004000u);
        b948a_arm(m, r, 0);
        break;
    case 4:                                        /* 0x0B9528 -> 0x0B95E0 */
        r->d[0] = 0x00000001u;
        wr32(m, a2 + 0x10u, 0x00008000u);
        b948a_arm(m, r, 0);
        break;
    case 5:                                        /* 0x0B94F2 */
        r->d[0] = 0x00058000u;
        wr32(m, a2 + 0x10u, 0x00010000u);
        b948a_arm(m, r, 1);
        break;
    case 6:                                        /* 0x0B9504 */
        r->d[0] = 0x0002C000u;
        wr32(m, a2 + 0x10u, 0x00008000u);
        b948a_arm(m, r, 1);
        break;
    case 7:                                        /* 0x0B9516 */
        r->d[0] = 0x0002C000u;
        wr32(m, a2 + 0x10u, 0x00004000u);
        b948a_arm(m, r, 1);
        break;
    default:
        r->a[7] += 4u;                             /* the handler's rts */
        return -1;
    }
    r->a[7] += 4u;                                 /* handler rts pops 0x0B94AE */
done:
    r->a[7] = sp + 4u;                             /* 0x0B94AE / 0x0B94B0 rts */
    return 0;
}
