/* ROM 0x0CECE0: the "arrive at the floor" step of the elevator state machine.
 * The caller passes the floor record in A0, the harness value in D0 (kept in
 * A1) and the object in A4; the state word A4+0xA decides whether the object
 * is being called down (< 0) or up (>= 0). It fences the object's A4+0x10
 * height against the floor thresholds, probes the floor grid at
 * (A4+0xC, A4+0x10+8) through 0x0BD5D8, and re-arms A4+0xA; the decision it
 * leaves in D2 (0xFFFF = "target") and the state word then go to the shared
 * tail 0x0CEC4E, which calls 0x0CEDF6(a0 = A4, arg1 = D2, arg2 = A4+0xA) and
 * returns.
 *
 *   0CECE0  A1 = D0 ; D2 = (A0+4).w ; A4+0xA < 0 -> 0CECEC else 0CED30
 *   0CECEC  A4+0xA = -1 ; D0 = A4+0x10 - A5+0x1BCA, clamped by (A1)
 *   0CED06  probe(A4+0xC, A4+0x10+8) ; A4+0xA = 1 unless the probe says 0x38
 *   0CED30  A4+0xA = 1 ; D0 = A4+0x10 - A5+0x1BCA against (A1+2)
 *   0CED54  A4+0xA = -1
 *   0CEC4E  push A4+0xA and D2, A0 = A4, 0x0CEDF6, addq #4, rts */
#include "ea_auto.h"

/* 0x0BD5D8: the floor-cell probe. D0.w/D1.w are the grid coordinates; the
 * bounds at A5+0x998/0x99C and 0x99A/0x99E reject out-of-grid points with
 * D0 = 0x8000 and A0 = 0x0BD5AE. Inside, the row list at A5+0x984 gives a
 * word offset, then the cell list is walked in 4-byte steps while D1 is below
 * the step's threshold. D2.w is saved around it. Pops its return address. */
static void sub_bd5d8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0;

    r->a[7] -= 2u;                                     /* 0x0BD5D8 move.w d2,-(a7) */
    wr16(m, r->a[7], (uint16_t)d2);

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u)));
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2));    /* 0x0BD5DE asr.w #2 */
    if ((uint16_t)d0 < rd16(m, a5 + 0x099Cu)) {        /* 0x0BD5E0 bcc 0x0BD612 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au)));
        d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1)); /* 0x0BD5EC */
        if ((uint16_t)d2 < rd16(m, a5 + 0x099Eu)) {    /* 0x0BD5EE bcc */
            a0 = rd32(m, a5 + 0x0984u);                /* 0x0BD5F4 */
            d0 = set_word(d0, rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0));
            d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));      /* 0x0BD5FC neg.w d0 */
            /* 0x0BD5FE adda.w -$2(a0,d0.w*2),a0 */
            a0 += (uint32_t)(int32_t)(int16_t)
                  rd16(m, a0 + 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d0 - 2u);
            a0 -= 4u;                                  /* 0x0BD602 subq.w #4,a0 */
            do {
                a0 += 4u;                              /* 0x0BD604 addq.w #4,a0 */
            } while ((int16_t)(uint16_t)d1 < (int16_t)rd16(m, a0)); /* 0x0BD606/0x0BD608 */
            d0 = set_word(d0, rd16(m, a0));            /* 0x0BD60A move.w (a0)+,d0 */
            a0 += 2u;
            a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD60C adda.w (a0),a0 */
            r->a[0] = a0;
            d2 = set_word(d2, rd16(m, r->a[7]));       /* 0x0BD60E move.w (a7)+,d2 */
            r->a[7] += 2u;
            r->d[0] = d0;
            r->d[1] = d1;
            r->d[2] = d2;
            r->a[7] += 4u;                             /* 0x0BD610 rts */
            return;
        }
    }
    /* 0x0BD612: outside the grid */
    d0 = set_word(d0, 0x8000u);
    r->a[0] = 0x000BD5AEu;
    d2 = set_word(d2, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                     /* 0x0BD61E rts */
}

int Ea_0CECE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a1 = r->d[0];                             /* 0x0CECE0 movea.l d0,a1 */

    d2 = set_word(d2, rd16(m, a0 + 0x0004u));          /* 0x0CECE2 */

    if ((int16_t)rd16(m, a4 + 0x000Au) < 0) {           /* 0x0CECE6 bpl 0x0CED30 */
        /* ---- the "called down" path, 0x0CECEC..0x0CED2C ---------------- */
        wr16(m, a4 + 0x000Au, 0xFFFFu);                 /* 0x0CECEC */
        d0 = set_word(d0, rd16(m, a4 + 0x0010u));       /* 0x0CECF2 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BCAu)));
        if ((int16_t)(uint16_t)d0 <= (int16_t)rd16(m, a1))  /* 0x0CECFA bgt */
            d2 = 0xFFFFFFFFu;                           /* 0x0CECFE moveq #$ff (=-1) */
        if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1))   /* 0x0CED00 bgt 0x0CEC4E */
            goto tail;

        d0 = set_word(d0, rd16(m, a4 + 0x000Cu));       /* 0x0CED06 */
        d1 = set_word(d1, rd16(m, a4 + 0x0010u));       /* 0x0CED0A */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 8u));   /* 0x0CED0E */
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->a[0] = a0;
        push_long(m, r, 0x000CED16u);                   /* 0x0CED10 jsr 0x0BD5D8 */
        sub_bd5d8(m, r);
        d0 = r->d[0];
        d1 = r->d[1];
        d2 = r->d[2];
        a0 = r->a[0];

        d1 = set_word(d1, rd16(m, a4 + 0x0010u));       /* 0x0CED16 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 7u)); /* 0x0CED1A subq.w #7,d0 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - (uint16_t)d0)); /* 0x0CED1C */
        if ((uint16_t)d1 != 0x0038u)                    /* 0x0CED1E beq 0x0CEC4E */
            wr16(m, a4 + 0x000Au, 1u);                  /* 0x0CED26 */
    } else {
        /* ---- the "called up" path, 0x0CED30..0x0CED5A ------------------ */
        wr16(m, a4 + 0x000Au, 1u);                      /* 0x0CED30 */
        d0 = set_word(d0, rd16(m, a4 + 0x0010u));       /* 0x0CED36 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BCAu)));
        d1 = set_word(d1, rd16(m, a1 + 0x0002u));       /* 0x0CED3E */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x0038u)); /* 0x0CED42 */
        if ((int16_t)(uint16_t)d0 >= (int16_t)(uint16_t)d1) /* 0x0CED46 blt */
            d2 = 0xFFFFFFFFu;                           /* 0x0CED4A moveq #$ff */
        if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a1 + 0x0002u)) /* 0x0CED4C blt */
            goto tail;
        wr16(m, a4 + 0x000Au, 0xFFFFu);                 /* 0x0CED54 */
    }

tail:
    /* 0x0CEC4E..0x0CEC5C: the shared tail through 0x0CEDF6 */
    push_word(m, r, rd16(m, a4 + 0x000Au));             /* 0x0CEC4E */
    push_word(m, r, (uint16_t)d2);                      /* 0x0CEC52 move.w d2,-(a7) */
    a0 = a4;                                            /* 0x0CEC54 movea.l a4,a0 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    push_long(m, r, 0x000CEC5Au);                       /* 0x0CEC56 bsr 0x0CEDF6 */
    Ea_0CEDF6(m, r);
    r->a[7] += 4u;                                      /* 0x0CEC5A addq.w #$4,a7 */
    r->a[7] = sp + 4u;                                  /* 0x0CEC5C rts */
    return 0;
}
