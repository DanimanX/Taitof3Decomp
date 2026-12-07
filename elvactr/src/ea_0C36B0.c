/* ROM 0x0C36B0: per-frame update of the player object at A4 -- runs the
 * movement/state sub-steps in order, alters the guard byte behind the header
 * pointer when A4+0x38 or A4+0x3A is zero, then the floor-tile sound check,
 * the tail step 0x0C2706, and finally jumps to 0x0C24D4 (whose rts returns to
 * our own caller). */
#include "ea_auto.h"

/* ROM 0x0C0196: when A4+0x7E is nonzero the body is skipped with a branch to
 * the bare rts at 0x0C03CA; otherwise execution falls through into 0x0C019E,
 * which pops the return address 0x0C0196's jsr pushed. */
static void sub_0C0196(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[4] + 0x07Eu) != 0u) {              /* 0x0C0196 tst.w $7e(a4) */
        r->a[7] += 4u;                                  /* 0x0C019A bne.w 0x0C03CA (rts) */
        return;
    }
    Ea_0C019E(m, r);                                    /* fall-through at 0x0C019E */
}

/* ROM 0x0C2416: floor-tile sound check for the object at A4. The object
 * header pointer P = long(A4+0x9C) is the base of the ([$9c,a4],od) forms. */
static void sub_0C2416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4, a5, p, a1;
    uint16_t w;

    push_long(m, r, 0x0C241Au);                         /* 0x0C2416 bsr.w 0x0C25A6 */
    Ea_0C25A6(m, r);

    a4 = r->a[4];
    wr16(m, a4 + 0x846u, 0u);                            /* 0x0C241A clr.w $846(a4) */

    /* 0x0C241E tst.w $70(a4) ; 0x0C2422 bmi.b 0x0C2428 */
    w = rd16(m, a4 + 0x070u);
    if ((int16_t)w >= 0)
        wr16(m, a4 + 0x070u, (uint16_t)(w - 1u));        /* 0x0C2424 subq.w #1,$70(a4) */

    if (rd16(m, a4 + 0x080u) == 0u)                      /* 0x0C2428 ; 0x0C242C beq.w 0x0C24CC */
        goto done;

    /* 0x0C2430 bftst ([$9c,a4],$20){9:1}: bit 9 counted from the MSB of the
     * first byte = bit 6 of the byte at P+0x21. */
    p = rd32(m, a4 + 0x09Cu);
    if ((rd8(m, p + 0x021u) & 0x40u) == 0u)              /* 0x0C243A beq.w 0x0C24CC */
        goto done;

    /* 0x0C243E tst.w ([$9c,a4],$2e) ; 0x0C2446 bpl.b 0x0C2462 */
    p = rd32(m, a4 + 0x09Cu);
    if ((int16_t)rd16(m, p + 0x02Eu) >= 0)
        goto L_C2462;

    if ((int16_t)rd16(m, a4 + 0x070u) < 0)               /* 0x0C2448 ; 0x0C244C bmi.w 0x0C24CC */
        goto done;

    wr16(m, a4 + 0x82Cu, rd16(m, a4 + 0x0BAu));          /* 0x0C2450 move.w $ba(a4),$82c(a4) */
    wr16(m, a4 + 0x82Eu, rd16(m, a4 + 0x0BEu));          /* 0x0C2456 move.w $be(a4),$82e(a4) */
    wr16(m, a4 + 0x070u, 0xFFFFu);                       /* 0x0C245C move.w #$ffff,$70(a4) */

L_C2462:
    p = rd32(m, a4 + 0x09Cu);                            /* 0x0C2462 movea.l ([$9c,a4],$2a),a1 */
    a1 = rd32(m, p + 0x02Au);
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], rd16(m, a1));            /* 0x0C246A move.w (a1)+,d1 */
    r->a[1] = a1 + 2u;

    if ((r->d[1] & 0xFFFFu) != 0u) {                     /* 0x0C246C beq.b 0x0C2484 */
        w = rd16(m, r->a[5] - 0x785Eu);                  /* 0x0C246E move.w -$785e(a5),d0 */
        w = (uint16_t)((w << 8) | (w >> 8));             /* 0x0C2472 rol.w #8,d0 */
        r->d[0] = (uint32_t)w * (r->d[1] & 0xFFFFu);     /* 0x0C2474 mulu.w d1,d0 */
        r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);     /* 0x0C2476 swap d0 */
        r->d[0] = set_word(r->d[0],                         /* 0x0C2478 lsl.w #3,d0 */
                           (uint16_t)((r->d[0] & 0xFFFFu) << 3));
        /* 0x0C247A tst.l (a1,d0.w) ; 0x0C247E ble.w 0x0C24CC */
        if ((int32_t)rd32(m, r->a[1] +
                          (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu)) <= 0)
            goto done;
        r->a[1] += (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x0C2482 adda.w d0,a1 */
    }

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x004u));   /* 0x0C2484 move.w $4(a4),d0 */
    r->a[1] = rd32(m, r->a[1] + 4u *                     /* 0x0C2488 movea.l (a1,d0.w*4),a1 */
                   (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x82Eu));   /* 0x0C248C move.w $82e(a4),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x82Cu));   /* 0x0C2490 move.w $82c(a4),d0 */

    push_long(m, r, 0x0C249Au);                          /* 0x0C2494 jsr 0x0BDE8C */
    Ea_0BDE8C(m, r);

    a4 = r->a[4];
    a5 = r->a[5];
    r->d[3] = set_word(r->d[3],                          /* 0x0C249A move.w (a1,d0.w*2),d3 */
                       rd16(m, r->a[1] + 2u *
                            (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu)));
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x82Cu));   /* 0x0C249E move.w $82c(a4),d2 */
    r->d[2] = set_word(r->d[2],                          /* 0x0C24A2 sub.w $1bc8(a5),d2 */
                       (uint16_t)((r->d[2] & 0xFFFFu) - rd16(m, a5 + 0x1BC8u)));
    r->d[2] = set_word(r->d[2],                          /* 0x0C24A6 subi.w #$a0,d2 */
                       (uint16_t)((r->d[2] & 0xFFFFu) - 0xA0u));
    r->d[2] = set_word(r->d[2],                          /* 0x0C24AA asr.w #1,d2 */
                       (uint16_t)((int16_t)(r->d[2] & 0xFFFFu) >> 1));

    push_word(m, r, (uint16_t)r->d[3]);                  /* 0x0C24AC move.w d3,-(a7) */
    push_long(m, r, 0x0C24B4u);                          /* 0x0C24AE jsr 0x002F3A */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                       /* 0x0C24B4 addq.l #2,a7 */

    /* 0x0C24B6 tst.w ([$9c,a4],$30) ; 0x0C24BE bpl.b 0x0C24CC */
    p = rd32(m, r->a[4] + 0x09Cu);
    if ((int16_t)rd16(m, p + 0x030u) < 0) {
        push_word(m, r, (uint16_t)r->d[2]);              /* 0x0C24C0 move.w d2,-(a7) */
        push_word(m, r, (uint16_t)r->d[3]);              /* 0x0C24C2 move.w d3,-(a7) */
        push_long(m, r, 0x0C24CAu);                      /* 0x0C24C4 jsr 0x0034A0 */
        Ea_0034A0(m, r);
        r->a[7] += 4u;                                   /* 0x0C24CA addq.l #4,a7 */
    }

done:
    a4 = r->a[4];
    wr16(m, a4 + 0x830u, rd16(m, a4 + 0x080u));          /* 0x0C24CC move.w $80(a4),$830(a4) */
    r->a[7] += 4u;                                       /* 0x0C24D2 rts */
}

int Ea_0C36B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p;

    push_long(m, r, 0x0C36B6u); Ea_0BFA38(m, r);         /* 0x0C36B0 jsr 0x0BFA38 */
    wr16(m, r->a[4] + 0x06Au, 0u);                       /* 0x0C36B6 clr.w $6a(a4) */
    push_long(m, r, 0x0C36C0u); Ea_0C00A2(m, r);         /* 0x0C36BA jsr 0x0C00A2 */
    push_long(m, r, 0x0C36C6u); Ea_0C05A2(m, r);         /* 0x0C36C0 jsr 0x0C05A2 */
    push_long(m, r, 0x0C36CCu); Ea_0C03CC(m, r);         /* 0x0C36C6 jsr 0x0C03CC */
    push_long(m, r, 0x0C36D2u); Ea_0BFB20(m, r);         /* 0x0C36CC jsr 0x0BFB20 */
    push_long(m, r, 0x0C36D8u); Ea_0BFA96(m, r);         /* 0x0C36D2 jsr 0x0BFA96 */
    push_long(m, r, 0x0C36DEu); sub_0C0196(m, r);        /* 0x0C36D8 jsr 0x0C0196 */
    push_long(m, r, 0x0C36E4u); Ea_0C0E92(m, r);         /* 0x0C36DE jsr 0x0C0E92 */
    push_long(m, r, 0x0C36EAu); Ea_0C1D6C(m, r);         /* 0x0C36E4 jsr 0x0C1D6C */
    push_long(m, r, 0x0C36F0u); Ea_0C1DBC(m, r);         /* 0x0C36EA jsr 0x0C1DBC */
    push_long(m, r, 0x0C36F6u); Ea_0C205A(m, r);         /* 0x0C36F0 jsr 0x0C205A */

    /* 0x0C36F6 tst.w $38(a4) ; beq 0x0C3702 ; tst.w $3a(a4) ; bne 0x0C370A */
    if (rd16(m, r->a[4] + 0x038u) == 0u ||
        rd16(m, r->a[4] + 0x03Au) == 0u) {
        p = rd32(m, r->a[4] + 0x03Eu);                   /* 0x0C3702 andi.b #$1,([$3e,a4]) */
        wr8(m, p, (uint8_t)(rd8(m, p) & 1u));
    }

    push_long(m, r, 0x0C3710u); sub_0C2416(m, r);        /* 0x0C370A jsr 0x0C2416 */
    push_long(m, r, 0x0C3716u); Ea_0C2706(m, r);         /* 0x0C3710 jsr 0x0C2706 */
    if (Ea_0C24D4(m, r) != 0) return -1;                                     /* 0x0C3716 jmp 0x0C24D4 (its rts pops our return address) */
    return 0;
}
