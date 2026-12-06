/* ROM 0x00BB18: fragment of a task body (resume point after the Line-A 0xA042
 * of 0x00BB0E): clear the 0x0D object group and the 0x630000 tile page, reset
 * the object pools (0x01B3E0, 0x006480), load the message block 0x00BD88
 * (0x017578) and the text table 0x00BCDA (0x01B4C2), then fill the 0x20-byte
 * message records at A5-0x6BB8 from the ROM table 0x00BD12 until the 0xFFFF
 * terminator, and queue the 0x0702 / 0x00BCD4 text call (0x01C724).  The
 * capture's post state is taken at 0x00BBA6 (jsr 0x01C87E, not translated). */
#include "bb_auto.h"

/* ROM 0x00385A: clear the 0x630000 tile page (0x4000 longs). Called with the
 * ROM's jsr frame: return address 0x00BB2E plus the movem.l d0-d1/a0 save. */
static void h_00385A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0];
    int i;

    push_long(m, r, 0x0000BB2Eu);                      /* 0x00BB28 jsr $385a */
    r->a[7] -= 12u;                                    /* 0x00385A movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0x00u, sv_d0);
    wr32(m, r->a[7] + 0x04u, sv_d1);
    wr32(m, r->a[7] + 0x08u, sv_a0);
    for (i = 0; i < 0x4000; i++)                       /* 0x00386A move.l d1,(a0)+ ; dbra */
        wr32(m, 0x00630000u + (uint32_t)i * 4u, 0u);
    /* 0x003870 movem.l (a7)+,d0-d1/a0 ; 0x003874 rts */
    r->a[7] += 12u + 4u;
}

int Bb_00BB18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, a1;
    uint16_t d0;

    r->a[7] += 2u;                                     /* 0x00BB18 addq.l #$2,a7 */
    push_word(m, r, 0x000Du);                          /* 0x00BB1A move.w #$d,-(a7) */
    push_long(m, r, 0x0000BB24u);                      /* 0x00BB1E jsr $1c78c */
    if (Bb_01C78C(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                     /* 0x00BB24 adda.w #$2,a7 */
    h_00385A(m, r);                                    /* 0x00BB28 jsr $385a */
    push_long(m, r, 0x0000BB34u);                      /* 0x00BB2E jsr $1b3e0 */
    if (Bb_01B3E0(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000BB3Au);                      /* 0x00BB34 jsr $6480 */
    if (Bb_006480(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000BD88u);                      /* 0x00BB3A pea.l $bd88(pc) */
    push_long(m, r, 0x0000BB3Eu);                      /* 0x00BB3E jsr $17578 */
    if (Bb_017578(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x00BB44 adda.w #$4,a7 */
    push_long(m, r, 0x0000BCDAu);                      /* 0x00BB48 pea.l $bcda(pc) */
    push_long(m, r, 0x0000BB4Cu);                      /* 0x00BB4C jsr $1b4c2 */
    if (Bb_01B4C2(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x00BB52 adda.w #$4,a7 */

    r->a[1] = 0x0000BD12u;                             /* 0x00BB56 lea.l $bd12(pc),a1 */
    r->a[0] = a5 - 0x6BB8u;                            /* 0x00BB5A lea.l -$6bb8(a5),a0 */
    a1 = r->a[1];
    a0 = r->a[0];
    for (;;) {
        d0 = rd16(m, a1);                              /* 0x00BB5E move.w (a1)+,d0 */
        a1 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0xFFFFu)                             /* 0x00BB60 cmpi.w #$ffff,d0 */
            break;                                     /* 0x00BB64 beq.b $bb94 */
        wr8(m, a0, 0x84u);                             /* 0x00BB66 move.b #$84,(a0) */
        wr16(m, a0 + 0x10u, 0u);                       /* 0x00BB6A move.w #$0,$10(a0) */
        wr16(m, a0 + 0x06u, d0);                       /* 0x00BB70 move.w d0,$6(a0) */
        wr16(m, a0 + 0x0Au, rd16(m, a1));              /* 0x00BB74 move.w (a1)+,$a(a0) */
        a1 += 2u;
        wr16(m, a0 + 0x04u, rd16(m, a1));              /* 0x00BB78 move.w (a1)+,$4(a0) */
        a1 += 2u;
        a1 += 1u;                                      /* 0x00BB7C adda.w #$1,a1 */
        wr8(m, a0 + 0x0Eu, rd8(m, a1));                /* 0x00BB80 move.b (a1)+,$e(a0) */
        a1 += 1u;
        wr16(m, a0 + 0x12u, (uint16_t)(rd16(m, a1) + 0xF800u)); /* 0x00BB84 / 0x00BB88 */
        a1 += 2u;
        a0 += 0x20u;                                   /* 0x00BB8E lea.l $20(a0),a0 */
    }                                                  /* 0x00BB92 bra.b $bb5e */
    r->a[0] = a0;
    r->a[1] = a1;

    push_word(m, r, 0x0702u);                          /* 0x00BB94 move.w #$702,-(a7) */
    push_long(m, r, 0x0000BCD4u);                      /* 0x00BB98 pea.l $bcd4(pc) */
    push_long(m, r, 0x0000BBA2u);                      /* 0x00BB9C jsr $1c724 */
    if (Bb_01C724(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                     /* 0x00BBA2 adda.w #$6,a7 */
    /* 0x00BBA6 jsr $1c87e: the capture's post state is taken here (0x01C87E is
     * not translated yet). */
    r->pc = 0x0000BBA6u;
    return 0;
}
