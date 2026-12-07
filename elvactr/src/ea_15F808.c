/* ROM 0x15F808: init routine of an A4 object: clears +0x5E/+0x64/+0x68/+0x52,
 * sets +0x4E = 2, +0x54 = 3, +0x90 = 0x5C00 and the sprite base +0x96 (0x2E,
 * or 0x76/0x68 for the stage words 2/3 at A5-0x6104), re-seats the collision
 * box through 0x14F550, points the state field +0x1C at 0x15F986, releases the
 * old sprite link through 0x0A6954 and enters the 0x3A4A pose helper.
 *
 *   15F808..15F838  field init
 *   15F83E  word A5-0x6104 == 2 -> +0x96 = 0x76
 *   15F84E  word A5-0x6104 == 3 -> +0x96 = 0x68
 *   15F85E/62 push +0x4A/+0x46 ; 15F866 0x14F550 ; 15F86C SP += 4
 *   15F86E  +0x1C = 0x15F986 ; 15F876 A0 = A4+0x34 ; +0x20 = A0
 *   15F87E  +0x44 = 0 ; 15F882 0x0A6954 ; 15F888 +0x04 = 0
 *   15F890  jmp 0x3A4A (re-arms the pose vectors, then rts)
 *
 * No register is saved: the exit values are the callees' (D0 = A4+0x04 and
 * A1 = A4+0x04 from 0x0A6954, A0 = A4+0x34 and A6 = 0x3A7A from 0x3A4A). */
#include "ea_auto.h"

/* cmp2.w (ea),Dn: true when v lies outside the signed bounds {lo, hi} at ea
 * (C is set in that case; 0x0BD546 branches on bcs/bcc only). */
static int cmp2_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x0BD546: probe the map cell at (D0.w,D1.w) and, unless that cell is
 * solid, scan the 0x41B81C rectangle list for the first record spanning the
 * point. D0 ends 0 / 1 / 2 and the returned condition codes are the ones
 * 0x14F584 tests with `ble`: true (BLE) unless D0 was set by a moveq #1/#2.
 *
 *   0BD546  movem.w d0-d1,-(a7) ; bsr 0xBD516 ; movem.w (a7)+,d0-d1
 *   0BD550  bne ->> rts            (solid cell: D0/D1 restored, N=1,Z=0)
 *   0BD552  tst.w 0x41B818 ; bmi ->> moveq #0,d0 ; rts
 *   0BD55A  movem.l d2/a1,-(a7) ; walk the list, dbra d2 ; movem.l (a7)+
 *   0BD59A  moveq #0,d0 ; rts      (Z=1 -> BLE taken)
 *   0BD5A6  moveq #1,d0 ; rts      (0xBD59E moveq #2)
 *
 * Returns 1 when 0x14F584's `ble` is taken. */
static int sub_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, a0;
    uint32_t d0, d1;
    uint16_t count;
    int ble = 0;
    int z;

    /* 0x0BD546 movem.w d0-d1,-(a7): D1 goes in first, so D0 ends up on top */
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x000BD54Cu);              /* 0x0BD54A bsr 0x0BD516 */
    Ea_0BD516(m, r);
    /* the probe's last flag-setting op is ext.w/moveq on D0: Z <=> D0.w == 0 */
    z = (r->d[0] & 0xFFFFu) == 0u;

    /* 0x0BD54C movem.w (a7)+,d0-d1: word loads sign-extend into data regs */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    r->d[0] = d0;
    r->d[1] = d1;

    /* 0x0BD550 bne 0x0BD59C: the movem above leaves the flags alone, so the
     * branch follows the probe. 0x0BD59C is a bare rts with N=1/Z=0: the solid
     * cell keeps D0/D1 restored and A0 = the cell. */
    if (!z)
        return 1;

    /* 0x0BD552 tst.w 0x41B818 ; 0x0BD558 bmi 0x0BD59A */
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {
        r->d[0] = 0u;                          /* 0x0BD59A moveq #0,d0 */
        return 1;                              /* Z=1 -> BLE taken */
    }

    /* 0x0BD55A movem.l d2/a1,-(a7): D2/A1 restored below, A0 is not saved */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[2]);
    count = rd16(m, 0x0041B818u);              /* 0x0BD55E move.w 0x41B818,d2 */
    a1 = 0x0041B81Cu;                          /* 0x0BD564 lea 0x41B81C,a1 */
    for (;;) {
        a0 = rd32(m, a1);                      /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        /* 0x0BD56C cmp2.w 0x34(a0),d0 ; 0x0BD572 bcs 0x0BD57C */
        if (!cmp2_out(m, a0 + 0x34u, (uint16_t)d0)) {
            /* 0x0BD574 cmp2.w 0x3C(a0),d1 ; 0x0BD57A bcc 0x0BD5A6 */
            if (!cmp2_out(m, a0 + 0x3Cu, (uint16_t)d1)) {
                r->d[0] = 1u;                  /* 0x0BD5A6 moveq #1,d0 */
                break;
            }
        }
        /* 0x0BD57C tst.l 0x24(a0) ; 0x0BD580 beq 0x0BD592 */
        if (rd32(m, a0 + 0x24u) != 0u &&
            /* 0x0BD582 cmp2.w 0x24(a0),d0 ; 0x0BD588 bcs 0x0BD592 */
            !cmp2_out(m, a0 + 0x24u, (uint16_t)d0) &&
            /* 0x0BD58A cmp2.w 0x2C(a0),d1 ; 0x0BD590 bcc 0x0BD59E */
            !cmp2_out(m, a0 + 0x2Cu, (uint16_t)d1)) {
            r->d[0] = 2u;                      /* 0x0BD59E moveq #2,d0 */
            break;
        }
        /* 0x0BD592 dbra d2,$0BD56A */
        if (count == 0u) {
            r->d[0] = 0u;                      /* 0x0BD59A moveq #0,d0 */
            ble = 1;
            break;
        }
        count = (uint16_t)(count - 1u);
    }
    /* 0x0BD596 / 0x0BD5A6 movem.l (a7)+,d2/a1: the moveq above decided Z */
    r->d[2] = rd32(m, r->a[7]);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return ble;
}

/* ROM 0x14F550: copy the collision rectangle found at (A4+0x46, A4+0x4A) into
 * A4+0xBC..0xC4 and keep its pointer at A4+0xC6 only when 0x0BD546 reports a
 * span; otherwise +0xC6 = 0. */
static void sub_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;

    /* 0x14F550 move.w 0x4A(a4),d1 ; 0x14F554 move.w 0x46(a4),d0 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x4Au));
    d0 = set_word(r->d[0], rd16(m, a4 + 0x46u));
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0014F55Eu);              /* 0x14F558 jsr 0x0BD9F2 */
    Ea_0BD9F2(m, r);
    a4 = r->a[4];
    d0 = r->d[0];                              /* the box key word */

    wr16(m, a4 + 0x0BCu, (uint16_t)d0);        /* 0x14F55E move.w d0,0xBC(a4) */
    wr16(m, a4 + 0x0BEu, rd16(m, r->a[0]));    /* 0x14F562 move.w (a0),0xBE(a4) */
    wr16(m, a4 + 0x0C0u, rd16(m, r->a[0] + 2u)); /* 0x14F566 */
    wr16(m, a4 + 0x0C2u, rd16(m, r->a[0] + 4u)); /* 0x14F56C */
    wr16(m, a4 + 0x0C4u, rd16(m, r->a[0] + 6u)); /* 0x14F572 */

    /* 0x14F578 move.w d0,d1 ; 0x14F57A move.w 0x46(a4),d0 */
    d1 = set_word(r->d[1], (uint16_t)d0);
    d0 = set_word(r->d[0], rd16(m, a4 + 0x46u));
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x0014F584u);              /* 0x14F57E jsr 0x0BD546 */
    if (sub_0BD546(m, r)) {                    /* 0x14F584 ble 0x14F58E */
        wr32(m, a4 + 0x0C6u, 0u);              /* 0x14F58E move.l #0,0xC6(a4) */
    } else {
        wr32(m, a4 + 0x0C6u, r->a[0]);         /* 0x14F588 move.l a0,0xC6(a4) */
    }
    r->a[7] += 4u;                             /* 0x14F596 rts */
}

/* ROM 0x003A4A: install the four pose vectors at A4+0x0C..0x18, A4+0x20 =
 * A4+0x34 and the state word A4+0x00 = 0x3A7A (A6 too), then rts. */
static void sub_003A4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003A9Au);          /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);          /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);          /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);          /* 0x003A62 */
    r->a[0] = a4 + 0x34u;                      /* 0x003A6A lea 0x34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);              /* 0x003A6E move.l a0,0x20(a4) */
    r->a[6] = 0x00003A7Au;                     /* 0x003A72 lea 0x3A7A(pc),a6 */
    wr32(m, a4 + 0x00u, r->a[6]);              /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                             /* 0x003A78 rts */
}

static int ea_15f808_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t stage;

    wr16(m, a4 + 0x5Eu, 0u);                   /* 0x15F808 */
    wr16(m, a4 + 0x4Eu, 2u);                   /* 0x15F80E */
    wr32(m, a4 + 0x64u, 0u);                   /* 0x15F814 */
    wr32(m, a4 + 0x68u, 0u);                   /* 0x15F81C */
    wr32(m, a4 + 0x90u, 0x00005C00u);          /* 0x15F824 */
    wr16(m, a4 + 0x52u, 0u);                   /* 0x15F82C */
    wr16(m, a4 + 0x54u, 3u);                   /* 0x15F832 */
    wr16(m, a4 + 0x96u, 0x002Eu);              /* 0x15F838 */
    stage = rd16(m, r->a[5] - 0x6104u);
    if (stage == 2u)                           /* 0x15F83E cmpi.w #2 */
        wr16(m, a4 + 0x96u, 0x0076u);          /* 0x15F848 */
    if (stage == 3u)                           /* 0x15F84E cmpi.w #3 */
        wr16(m, a4 + 0x96u, 0x0068u);          /* 0x15F858 */

    push_word(m, r, rd16(m, a4 + 0x4Au));      /* 0x15F85E move.w 0x4A(a4),-(a7) */
    push_word(m, r, rd16(m, a4 + 0x46u));      /* 0x15F862 move.w 0x46(a4),-(a7) */
    push_long(m, r, 0x0015F86Cu);              /* 0x15F866 jsr $14F550.l */
    sub_14F550(m, r);
    r->a[7] += 4u;                             /* 0x15F86C addq.w #4,a7 */

    wr32(m, a4 + 0x1Cu, 0x0015F986u);          /* 0x15F86E */
    r->a[0] = a4 + 0x34u;                      /* 0x15F876 lea 0x34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);              /* 0x15F87A move.l a0,0x20(a4) */
    wr16(m, a4 + 0x44u, 0u);                   /* 0x15F87E clr.w 0x44(a4) */
    push_long(m, r, 0x0015F888u);              /* 0x15F882 jsr $A6954.l */
    Ea_0A6954(m, r);
    wr32(m, a4 + 0x04u, 0u);                   /* 0x15F888 move.l #0,4(a4) */

    sub_003A4A(m, r);                          /* 0x15F890 jmp $3A4A.l */
    return 0;
}

/* 0x15F808 leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_15F808(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_15f808_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
