/* ROM 0x09887C: poll player start confirmation & tasks (0x0989FE); once A5+0x30D4 != 0, init mode (0x09A5A8) and advance state A5+0x30CA to 0x098898. */
#include "pb_auto.h"

/* ROM 0x0989FE: update confirmation flags (Pb_098920) and run coroutine slots (Pb_08A6C0). */
static int sub_0989FE(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00098A04u);                   /* 0x0989FE jsr $98920.l */
    if ((rc = Pb_098920(m, r)) < 0) return rc;

    push_long(m, r, 0x00098A0Au);                   /* 0x098A04 jsr $8a6c0.l */
    if ((rc = Pb_08A6C0(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x098A0A rts */
    return 0;
}

/* ROM 0x08A62A: clear all 8 coroutine slots at A5-0x3D6 and active mask A5-0x3EA. */
static int sub_08A62A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x03D6u;                     /* 0x08A62E lea.l -$3d6(a5), a0 */
    uint32_t d1 = 0u;                               /* 0x08A632 moveq #$0, d1 */
    uint16_t d0w = 7u;                              /* 0x08A634 move.w #$7, d0 */

    r->a[7] -= 12u;                                 /* 0x08A62A movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    do {
        wr32(m, a0, d1);                            /* 0x08A638 move.l d1, (a0)+ */
        a0 += 4u;
        d0w--;                                      /* 0x08A63A dbra d0, $8a638 */
    } while (d0w != 0xFFFFu);

    wr32(m, a5 - 0x03EAu, d1);                      /* 0x08A63E move.l d1, -$3ea(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08A642 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x08A646 rts */
    return 0;
}

/* ROM 0x08A648: install coroutine handler A0 into slot D0.w (A5-0x3D6) and set bit D0 in mask A5-0x3EA. */
static int sub_08A648(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t a1 = a5 - 0x03D6u;                     /* 0x08A64C lea.l -$3d6(a5), a1 */
    uint32_t d1;

    r->a[7] -= 8u;                                  /* 0x08A648 movem.l d1/a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    wr32(m, a1 + (uint32_t)((int32_t)(int16_t)d0w * 4), r->a[0]); /* 0x08A650 move.l a0, (a1, d0.w * 4) */
    d1 = rd32(m, a5 - 0x03EAu);                     /* 0x08A654 move.l -$3ea(a5), d1 */
    d1 |= (1u << (r->d[0] & 31u));                  /* 0x08A658 bset.b d0, d1 */
    wr32(m, a5 - 0x03EAu, d1);                      /* 0x08A65A move.l d1, -$3ea(a5) */

    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x08A65E movem.l (a7)+, d1/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x08A662 rts */
    return 0;
}

/* ROM 0x09A5A8: select player/CPU side order from 0x41F85E bit 0, clear flags/coroutines, and install mode coroutine 0. */
static int sub_09A5A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = 0u;                               /* 0x09A5A8 moveq #$0, d0 */
    uint32_t d1 = 1u;                               /* 0x09A5AA moveq #$1, d1 */
    uint32_t a0;
    uint16_t idx;
    int rc;

    if ((rd8(m, 0x0041F85Eu) & 1u) == 0u) {         /* 0x09A5AC..0x09A5B4 btst.b #$0, $41f85e.l ; bne.b $9a5b8 */
        uint32_t tmp = d0;                          /* 0x09A5B6 exg.l d0, d1 */
        d0 = d1;
        d1 = tmp;
    }

    wr16(m, a5 + 0x30F8u, (uint16_t)d0);            /* 0x09A5B8 move.w d0, $30f8(a5) */
    wr16(m, a5 + 0x30FAu, (uint16_t)d1);            /* 0x09A5BC move.w d1, $30fa(a5) */
    wr8(m, a5 + 0x30FCu, 0u);                       /* 0x09A5C0 sf.b $30fc(a5) */
    wr8(m, a5 + 0x30FDu, 0u);                       /* 0x09A5C4 sf.b $30fd(a5) */
    wr8(m, a5 + 0x30FEu, 0u);                       /* 0x09A5C8 sf.b $30fe(a5) */
    wr8(m, a5 + 0x30CFu, 0u);                       /* 0x09A5CC sf.b $30cf(a5) */

    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0009A5D6u);                   /* 0x09A5D0 jsr $8a62a.l */
    if ((rc = sub_08A62A(m, r)) < 0) return rc;

    a0 = 0x0009A8E8u;                               /* 0x09A5D6 lea.l $9a8e8.l, a0 */
    idx = rd16(m, a5 + 0x30FAu);                    /* 0x09A5DC move.w $30fa(a5), d0 */
    d0 = set_word(d0, idx);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x09A5E0 movea.l (a0, d0.w * 4), a0 */

    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0);           /* 0x09A5E4 move.b (a0), d0 */
    d0 = set_word(d0, (uint16_t)(d0 & 0x000Fu));    /* 0x09A5E6 andi.w #$f, d0 */
    a0 = 0x0009A606u;                               /* 0x09A5EA lea.l $9a606(pc), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x09A5EE movea.l (a0, d0.w * 4), a0 */

    d0 = set_word(d0, 0u);                          /* 0x09A5F2 move.w #$0, d0 */
    r->d[0] = d0;
    r->a[0] = a0;
    push_long(m, r, 0x0009A5FCu);                   /* 0x09A5F6 jsr $8a648.l */
    if ((rc = sub_08A648(m, r)) < 0) return rc;

    wr32(m, a5 + 0x30ECu, 0x0009A636u);             /* 0x09A5FC move.l #$9a636, $30ec(a5) */
    r->a[7] += 4u;                                  /* 0x09A604 rts */
    return 0;
}

int Pb_09887C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x00098882u);                   /* 0x09887C jsr $989fe.l */
    if ((rc = sub_0989FE(m, r)) < 0) return rc;

    if (rd8(m, a5 + 0x30D4u) == 0u) {               /* 0x098882..0x098886 tst.b $30d4(a5) ; beq.b $98872 */
        wr32(m, a5 + 0x30CAu, 0x0009887Cu);         /* 0x098872 move.l #$9887c, $30ca(a5) */
        r->a[7] += 4u;                              /* 0x09887A rts */
        return 0;
    }

    push_long(m, r, 0x0009888Eu);                   /* 0x098888 jsr $9a5a8.l */
    if ((rc = sub_09A5A8(m, r)) < 0) return rc;

    wr32(m, a5 + 0x30CAu, 0x00098898u);             /* 0x09888E move.l #$98898, $30ca(a5) */
    r->a[7] += 4u;                                  /* 0x098896 rts */
    return 0;
}
