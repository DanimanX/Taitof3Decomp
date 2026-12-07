/* ROM 0x0C3818: one floor-contact frame for the object at A4 (the walking
 * actor): run the 0x0C2416 hit-scan, tick 0x0C2706, then let 0x0C24D4 pick
 * the floor-contact sound. Tail-jumps into 0x0C24D4. */
#include "ea_auto.h"

/* ROM 0x0C2416: scan the animation/frame table hanging off the pointer at
 * 0xA4+0x9C and play the frame's sound; latch the contact state into 0x830(A4).
 * Ends with its own rts (0x0C24D2) for the bsr.w caller. */
static int sub_0C2416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t p;                                    /* ptr at 0x9C(A4) */
    uint16_t v;
    int32_t idx;

    push_long(m, r, 0x0C241Au);                    /* 0x0C2416 bsr.w $c25a6 */
    if (Ea_0C25A6(m, r) < 0)
        return -1;

    wr16(m, a4 + 0x846u, 0u);                      /* 0x0C241A clr.w */
    if ((int16_t)rd16(m, a4 + 0x70u) >= 0)         /* 0x0C241E tst.w ; bmi */
        wr16(m, a4 + 0x70u,                        /* 0x0C2424 subq.w #1 */
             (uint16_t)(rd16(m, a4 + 0x70u) - 1u));

    if (rd16(m, a4 + 0x80u) == 0u)                 /* 0x0C2428 tst.w ; beq.w */
        goto done;
    p = rd32(m, a4 + 0x9Cu);                       /* the ([$9c,A4],d) base */
    if ((rd8(m, p + 0x21u) & 0x40u) == 0u)         /* 0x0C2430 bftst bit 9 */
        goto done;                                 /* 0x0C243A beq.w */
    if ((int16_t)rd16(m, p + 0x2Eu) >= 0)          /* 0x0C243E tst.w ; bpl */
        goto table;                                /* 0x0C2446 */
    if ((int16_t)rd16(m, a4 + 0x70u) < 0)          /* 0x0C2448 tst.w ; bmi.w */
        goto done;
    wr16(m, a4 + 0x82Cu, rd16(m, a4 + 0xBAu));     /* 0x0C2450 */
    wr16(m, a4 + 0x82Eu, rd16(m, a4 + 0xBEu));     /* 0x0C2456 */
    wr16(m, a4 + 0x70u, 0xFFFFu);                  /* 0x0C245C */

table:
    r->a[1] = rd32(m, p + 0x2Au);                  /* 0x0C2462 movea.l */
    v = rd16(m, r->a[1]);                          /* 0x0C246A move.w (a1)+ */
    r->a[1] += 2u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | v;
    if (v != 0u) {                                 /* 0x0C246C beq.b */
        uint16_t w = rd16(m, a5 - 0x785Eu);        /* 0x0C246E move.w */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)(w << 8) | (uint16_t)(w >> 8)); /* 0x0C2472 rol.w #8 */
        r->d[0] = (uint32_t)(uint16_t)r->d[0]      /* 0x0C2474 mulu.w d1,d0 */
                * (uint32_t)(uint16_t)r->d[1];
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16); /* 0x0C2476 swap */
        r->d[0] = (r->d[0] & 0xFFFF0000u)          /* 0x0C2478 lsl.w #3 */
                | (uint16_t)((uint16_t)r->d[0] << 3);
        idx = (int16_t)(uint16_t)r->d[0];
        if ((int32_t)rd32(m, r->a[1] + (uint32_t)idx) <= 0) /* 0x0C247A tst.l ; 0x0C247E ble.w */
            goto done;
        r->a[1] += (uint32_t)idx;                  /* 0x0C2482 adda.w d0,a1 */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u)              /* 0x0C2484 move.w $4(a4),d0 */
            | rd16(m, a4 + 0x4u);
    idx = (int16_t)(uint16_t)r->d[0];
    r->a[1] = rd32(m, r->a[1] + (uint32_t)(idx * 4)); /* 0x0C2488 movea.l (a1,d0.w*4) */
    r->d[1] = (r->d[1] & 0xFFFF0000u)              /* 0x0C248C */
            | rd16(m, a4 + 0x82Eu);
    r->d[0] = (r->d[0] & 0xFFFF0000u)              /* 0x0C2490 */
            | rd16(m, a4 + 0x82Cu);

    push_long(m, r, 0x0C249Au);                    /* 0x0C2494 jsr $bde8c */
    if (Ea_0BDE8C(m, r) < 0)
        return -1;

    idx = (int16_t)(uint16_t)r->d[0];
    r->d[3] = (r->d[3] & 0xFFFF0000u)              /* 0x0C249A move.w (a1,d0.w*2),d3 */
            | rd16(m, r->a[1] + (uint32_t)(idx * 2));
    r->d[2] = (r->d[2] & 0xFFFF0000u)              /* 0x0C249E move.w $82c(a4),d2 */
            | rd16(m, a4 + 0x82Cu);
    r->d[2] = (r->d[2] & 0xFFFF0000u)              /* 0x0C24A2 sub.w $1bc8(a5),d2 */
            | (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x1BC8u));
    r->d[2] = (r->d[2] & 0xFFFF0000u)              /* 0x0C24A6 subi.w #$a0 */
            | (uint16_t)((uint16_t)r->d[2] - 0xA0u);
    r->d[2] = (r->d[2] & 0xFFFF0000u)              /* 0x0C24AA asr.w #1 */
            | (uint16_t)((int16_t)(uint16_t)r->d[2] >> 1);

    push_word(m, r, (uint16_t)r->d[3]);            /* 0x0C24AC move.w d3,-(a7) */
    push_long(m, r, 0x0C24B4u);                    /* 0x0C24AE jsr $2f3a */
    if (Ea_002F3A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                 /* 0x0C24B4 addq.l #2,a7 */

    if ((int16_t)rd16(m, rd32(m, a4 + 0x9Cu) + 0x30u) < 0) { /* 0x0C24B6 tst.w ; bpl */
        push_word(m, r, (uint16_t)r->d[2]);        /* 0x0C24C0 move.w d2,-(a7) */
        push_word(m, r, (uint16_t)r->d[3]);        /* 0x0C24C2 move.w d3,-(a7) */
        push_long(m, r, 0x0C24CAu);                /* 0x0C24C4 jsr $34a0 */
        if (Ea_0034A0(m, r) < 0)
            return -1;
        r->a[7] += 4u;                             /* 0x0C24CA addq.l #4,a7 */
    }

done:
    wr16(m, a4 + 0x830u, rd16(m, a4 + 0x80u));     /* 0x0C24CC */
    return 0;                                      /* 0x0C24D2 rts */
}

/* ROM 0x0C3818: A4 = actor, A5 = 0x408000. */
static int ea_0c3818_body(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0C381Eu);                    /* 0x0C3818 jsr $c2416 */
    if (sub_0C2416(m, r) < 0)
        return -1;

    push_long(m, r, 0x0C3824u);                    /* 0x0C381E jsr $c2706 */
    if (Ea_0C2706(m, r) < 0)
        return -1;

    /* 0x0C3824 jmp $c24d4: the callee's rts pops our caller's return address,
     * so it runs with A7 still at the entry SP. */
    return Ea_0C24D4(m, r);
}

/* 0x0C3818 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0C3818(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0c3818_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
