/* ROM 0x00AF3A: task-body segment; yield 1 frame at 0x000A86, then print "WAIT" / "A MOMENT" at 0x00AEC4 (position based on D2.w == 0x140) and loop back to 0x00AF3A. */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline NUL-terminated byte string at (SP) backwards as words to -(A0) and advance return PC. */
static int sub_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7),a1 */
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];
    uint32_t next_pc;

    for (;;) {
        uint8_t b = rd8(m, a1);                                    /* 0x0022B4 move.b (a1)+,d6 */
        a1 += 1u;
        d6 = (d6 & 0xFFFFFF00u) | b;
        if (b == 0u) {                                             /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)d6);
    }

    next_pc = (a1 + 1u) & ~1u;                                     /* 0x0022BC..0x0022C0 exg d6,a1 ; addq.l #1,d6 ; bclr #0,d6 */
    wr32(m, r->a[7], next_pc);                                     /* 0x0022C4 move.l d6,(a7) */
    r->a[0] = a0;
    r->a[1] = next_pc;                                             /* 0x0022C6 exg d6,a1 */
    r->d[6] = d6;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
    return 0;
}

int Kk_00AF3A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00AEC4u: goto L_00AEC4;
    case 0x0000AF3Au:
        goto L_00AF3A;
    case 0x0000AF42u:
        goto L_00AF42;
    default:
        return -1;
    }

L_00AF42:
    r->a[7] += 2u;                                                 /* 0x00AF42 addq.l #$2,a7 */
    /* 0x00AF44 bra.w $aec4 */
L_00AEC4:
    r->d[6] = set_word(r->d[6], 0x8700u);                          /* 0x00AEC4 move.w #$8700,d6 */
    if ((uint16_t)r->d[2] == 0x0140u) {                            /* 0x00AEC8..0x00AECC cmpi.w #$140,d2 ; bne.w $af06 */
        r->a[0] = 0x0061CED2u;                                     /* 0x00AED0 lea.l $61ced2.l,a0 */
        push_long(m, r, 0x0000AEDAu);                              /* 0x00AED6 jsr $22b2.w */ /* DATA 0x00AEDA-0x00AEE9: "     WAIT     \0", the inline string printed by that jsr, which returns after it */
        sub_0022B2(m, r);
        r->a[0] = 0x0061CE52u;                                     /* 0x00AEEA lea.l $61ce52.l,a0 */
        push_long(m, r, 0x0000AEF4u);                              /* 0x00AEF0 jsr $22b2.w ("   A MOMENT   ") */
        sub_0022B2(m, r);
        /* 0x00AF04 bra.b $af3a */
    } else {
        r->a[0] = 0x0061CE9Au;                                     /* 0x00AF06 lea.l $61ce9a.l,a0 */
        push_long(m, r, 0x0000AF10u);                              /* 0x00AF0C jsr $22b2.w ("     WAIT     ") */
        sub_0022B2(m, r);
        r->a[0] = 0x0061CE1Au;                                     /* 0x00AF20 lea.l $61ce1a.l,a0 */
        push_long(m, r, 0x0000AF2Au);                              /* 0x00AF26 jsr $22b2.w ("   A MOMENT   ") */
        sub_0022B2(m, r);
    }

L_00AF3A:
    push_word(m, r, 0x0001u);                                      /* 0x00AF3A move.w #$1,-(a7) */
    push_long(m, r, 0x0000AF42u);                                  /* 0x00AF3E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
