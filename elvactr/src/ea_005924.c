/* ROM 0x005924: pick the row the actor at A4 stands on.  0x00471A returns the
 * nearer of the two row descriptors (D0.w = key, D1.w = limit); when the
 * actor's A4+0x4A position is within D7 (4) of that limit the routine probes
 * the strip table with 0x0BD620 or 0x0BD5B6 depending on which side of
 * A4+0x46 the key lies, and either bails out with -1 or refines the answer
 * through 0x005986 (the side flag D0.w = (key > A4+0x46) ^ A4+0xAC).  D0-D1
 * are stacked and popped back as D1-D2, so the caller sees the key in D2. */
#include "ea_auto.h"

/* 0x00471A: pick the nearer of the two row descriptors A5-0x842 and A5+0x9A
 * and return its key (D0.w = +0xBA) and limit (D1.w = +0x66), with A0 on the
 * winner (0 when neither is valid) and A1 = A5+0x9A. */
static void h_471A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0 = a5 - 0x842u;
    uint32_t a1 = a5 + 0x9Au;
    uint16_t d0, d1;

    /* 0x004722 tst.w (a0) ; bge.b $472c */
    if ((int16_t)rd16(m, a0) < 0) {
        /* 0x004726 tst.w (a1) ; bge.b $4772 ; 0x00472A bra.b $4734 */
        if ((int16_t)rd16(m, a1) >= 0)
            goto L4772;
        goto L4734;
    }
    /* 0x00472C tst.w (a1) ; bge.b $477c */
    if ((int16_t)rd16(m, a1) >= 0)
        goto L477C;
    a0 = a1;                                       /* 0x004730 movea.l a1,a0 */
    goto L4772;

L4734:
    /* 0x004734/0x004738: reload both descriptors */
    a0 = a5 - 0x842u;
    a1 = a5 + 0x9Au;
    d0 = rd16(m, a4 + 0x4Au);                      /* 0x00473C move.w $4a(a4),d0 */
    d1 = d0;                                       /* 0x004740 */
    d0 = (uint16_t)(d0 - rd16(m, a0 + 0x66u));     /* 0x004742 */
    d1 = (uint16_t)(d1 - rd16(m, a1 + 0x66u));     /* 0x004746 */
    if (d1 == d0)                                  /* 0x00474A cmp/beq */
        goto L4756;
    if (d0 == 0u)                                  /* 0x00474E tst.w d0 ; beq */
        goto L4772;
    a0 = a1;                                       /* 0x004752 */
    goto L4772;

L4756:
    d0 = rd16(m, a4 + 0x46u);                      /* 0x004756 move.w $46(a4),d0 */
    d1 = d0;                                       /* 0x00475A */
    d0 = (uint16_t)(d0 - rd16(m, a0 + 0xBAu));     /* 0x00475C */
    if ((int16_t)d0 < 0)                           /* 0x004760 bge */
        d0 = (uint16_t)(0u - d0);                  /* 0x004762 neg.w */
    d1 = (uint16_t)(d1 - rd16(m, a1 + 0xBAu));     /* 0x004764 */
    if ((int16_t)d1 < 0)
        d1 = (uint16_t)(0u - d1);                  /* 0x00476A neg.w */
    if ((int16_t)d1 < (int16_t)d0)                 /* 0x00476C cmp/bge */
        a0 = a1;                                   /* 0x004770 */

L4772:
    /* 0x004772/0x004776: the winner's key and limit */
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xBAu));
    r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x66u));
    r->a[0] = a0;
    r->a[1] = a1;
    return;

L477C:
    /* 0x00477C move.w $1bc4(a5),d0 ; addi.w #$a0 ; $1bc6(a5),d1 ; addi.w #$78 ;
     * A0 = 0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a5 + 0x1BC4u) + 0x00A0u));
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0x0078u));
    r->a[0] = 0u;
    r->a[1] = a1;
}

/* 0x0BD5B6: row of the strip table A5+0x98C covering (D0.w = depth,
 * D1.w = position).  Yields D0.w = row key and A0 = the row record, or
 * D0.w = 0x8000 with A0 = 0x0BD5AE outside the grid.  D2 is restored. */
static uint16_t h_BD5B6(const f3mem_t *m, f3regs_t *r, uint16_t depth,
                        uint16_t pos, uint32_t *a0p)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t idx, key;

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x0BD5B6 move.w d2,-(a7) */
    idx = (uint16_t)((int16_t)(uint16_t)(depth - rd16(m, a5 + 0x99Au)) >> 1); /* 0x0BD5B8 */
    if (idx >= rd16(m, a5 + 0x99Eu))               /* 0x0BD5BE cmp/bcc */
        goto err;
    if ((uint16_t)((int16_t)(uint16_t)(pos - rd16(m, a5 + 0x998u)) >> 2) /* 0x0BD5C4 */
        >= rd16(m, a5 + 0x99Cu))
        goto err;                                  /* 0x0BD5D0 bcc */
    a0 = rd32(m, a5 + 0x98Cu);                     /* 0x0BD5D2 */
    goto walk;

err:
    key = 0x8000u;                                 /* 0x0BD612 */
    a0 = 0x000BD5AEu;                              /* 0x0BD616 */
    goto out;

walk:
    /* 0x0BD5F8..0x0BD602 */
    key = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)idx * 2u);
    key = (uint16_t)(0u - key);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)key * 2u - 2u);
    a0 -= 4u;
    /* 0x0BD604 addq.w #$4,a0 ; 0x0BD606 cmp.w (a0),d1 ; blt */
    do {
        a0 += 4u;
    } while ((int16_t)pos < (int16_t)rd16(m, a0));
    key = rd16(m, a0);                             /* 0x0BD60A move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD60C adda.w (a0),a0 */

out:
    r->a[7] += 2u;                                 /* 0x0BD60E move.w (a7)+,d2 */
    *a0p = a0;
    return key;
}

/* 0x0BD620: the same probe against A5+0x990, walking while the position stays
 * above the row and answering 0x7FFF outside the grid. */
static uint16_t h_BD620(const f3mem_t *m, f3regs_t *r, uint16_t depth,
                        uint16_t pos, uint32_t *a0p)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t idx, key;

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x0BD620 move.w d2,-(a7) */
    idx = (uint16_t)((int16_t)(uint16_t)(depth - rd16(m, a5 + 0x99Au)) >> 1); /* 0x0BD622 */
    if (idx >= rd16(m, a5 + 0x99Eu))               /* 0x0BD628 bcc */
        goto err;
    if ((uint16_t)((int16_t)(uint16_t)(pos - rd16(m, a5 + 0x998u)) >> 2) /* 0x0BD62E */
        >= rd16(m, a5 + 0x99Cu))
        goto err;                                  /* 0x0BD63A bcc */
    a0 = rd32(m, a5 + 0x990u);                     /* 0x0BD63C */
    goto walk;

err:
    key = 0x7FFFu;                                 /* 0x0BD67C */
    a0 = 0x000BD5AEu;                              /* 0x0BD680 */
    goto out;

walk:
    /* 0x0BD662..0x0BD66C */
    key = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)idx * 2u);
    key = (uint16_t)(0u - key);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)key * 2u - 2u);
    a0 -= 4u;
    /* 0x0BD66E addq.w #$4,a0 ; 0x0BD670 cmp.w (a0),d1 ; bgt */
    do {
        a0 += 4u;
    } while ((int16_t)pos > (int16_t)rd16(m, a0));
    key = rd16(m, a0);                             /* 0x0BD674 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD676 */

out:
    r->a[7] += 2u;                                 /* 0x0BD678 */
    *a0p = a0;
    return key;
}

int Ea_005924(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp;
    uint32_t a0;
    uint16_t d0, d1, d2, d3;
    uint16_t d7 = 4u;                              /* 0x005924 moveq #$4,d7 */

    r->d[7] = 4u;

    /* 0x005926 bra.b $592a (the 0x005928 moveq #$20,d7 belongs to another
     * entry point, not reachable from here). */
    h_471A(m, r);                                  /* 0x00592A jsr $471a.w */

    /* 0x00592E movem.l d0-d1,-(a7) */
    push_long(m, r, (uint32_t)r->d[1]);
    push_long(m, r, (uint32_t)r->d[0]);
    sp = r->a[7];

    d0 = (uint16_t)r->d[0];
    d1 = (uint16_t)r->d[1];

    d1 = (uint16_t)(d1 - rd16(m, a4 + 0x004Au));   /* 0x005932 sub.w $4a(a4),d1 */
    if ((int16_t)d1 < 0)                           /* 0x005936 tst/bge */
        d1 = (uint16_t)(0u - d1);                  /* 0x00593A neg.w d1 */
    if (d1 > d7) {                                 /* 0x00593C cmp.w d7,d1 ; bls */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x005940 moveq #$ff,d0 */
        goto out;
    }

    d2 = d0;                                       /* 0x005944 move.w d0,d2 */
    d3 = (uint16_t)(rd16(m, a4 + 0x004Au) - 0x0010u); /* 0x005946/0x00594A */
    if ((int16_t)d2 >= (int16_t)rd16(m, a4 + 0x0046u)) { /* 0x00594E cmp/blt */
        d0 = h_BD620(m, r, d3, rd16(m, a4 + 0x0046u), &a0); /* 0x005954..0x00595A */
        if ((int16_t)d0 <= (int16_t)d2) {          /* 0x005960 cmp.w d2,d0 ; bgt */
            r->d[0] = 0xFFFFFFFFu;                 /* 0x005964 moveq #$ff,d0 */
            goto out;
        }
    } else {
        d0 = h_BD5B6(m, r, d3, rd16(m, a4 + 0x0046u), &a0); /* 0x005968..0x00596E */
        if ((int16_t)d0 >= (int16_t)d2) {          /* 0x005974 cmp.w d2,d0 ; blt */
            r->d[0] = 0xFFFFFFFFu;                 /* 0x005978 moveq #$ff,d0 */
            goto out;
        }
    }

    /* 0x00597C bsr.w $5986 */
    h_471A(m, r);                                  /* 0x005986 jsr $471a.w */
    /* 0x00598A cmp.w $46(a4),d0 ; 0x00598E sgt.b d0 ; 0x005990 andi.w #$1,d0 */
    {
        uint16_t flag = (int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x46u)
                      ? 0x00FFu : 0x0000u;

        flag &= 1u;
        /* 0x005994 move.w $ac(a4),d1 ; 0x005998 eor.w d1,d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(flag ^ rd16(m, a4 + 0x00ACu)));
    }

out:
    /* 0x005980 movem.l (a7)+,d1-d2 : the ROM pops the saved D1 into D2 and the
     * saved D0 into D1 (D0 goes in first, so it sits at the lower address). */
    r->d[1] = rd32(m, sp + 0u);
    r->d[2] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u;
    r->a[7] += 4u;                                 /* 0x005984 rts */
    return 0;
}
