/* ROM 0x00AB0C: clear 14-char continue prompt lines in tilemap RAM via 0x0022B2 for 1P (D2=0x140) or 2P side. */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline NUL-terminated byte string at (SP) backwards as words to -(A0) and advance return PC. */
static int sub_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7), a1 */
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];
    uint32_t next_pc;

    for (;;) {
        uint8_t b = rd8(m, a1);                                    /* 0x0022B4 move.b (a1)+, d6 */
        a1 += 1u;
        d6 = (d6 & 0xFFFFFF00u) | b;
        if (b == 0u) {                                             /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, a0, (uint16_t)d6);
    }

    next_pc = (a1 + 1u) & ~1u;                                     /* 0x0022BC..0x0022C0 exg d6,a1 ; addq.l #1,d6 ; bclr #0,d6 */
    wr32(m, r->a[7], next_pc);                                     /* 0x0022C4 move.l d6, (a7) */
    r->a[0] = a0;
    r->a[1] = next_pc;                                             /* 0x0022C6 exg d6, a1 */
    r->d[6] = d6;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
    return 0;
}

int Kk_00AB0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int i;

    r->a[7] = sp - 32u;                                            /* 0x00AB0C movem.l d0-d7, -(a7) */
    for (i = 0; i < 8; i++) {
        wr32(m, r->a[7] + (uint32_t)i * 4u, r->d[i]);
    }

    if ((uint16_t)(r->d[2] & 0xFFFFu) == 0x0140u) {                /* 0x00AB10..0x00AB14 cmpi.w #$140, d2 ; bne.b $ab4c */
        r->a[0] = 0x0061CED2u;                                     /* 0x00AB16 lea.l $61ced2.l, a0 */
        push_long(m, r, 0x0000AB20u);                              /* 0x00AB1C jsr $22b2.w */
        sub_0022B2(m, r);                                      /* DATA 0x00AB20-0x00AB2F: inline string of 14 blanks, NUL, pad 0xFF */
        r->a[0] = 0x0061CE52u;                                     /* 0x00AB30 lea.l $61ce52.l, a0 */
        push_long(m, r, 0x0000AB3Au);                              /* 0x00AB36 jsr $22b2.w */
        sub_0022B2(m, r);                                      /* DATA 0x00AB3A-0x00AB49: inline string of 14 blanks, NUL, pad 0xFF */
    } else {
        r->a[0] = 0x0061CE9Au;                                     /* 0x00AB4C lea.l $61ce9a.l, a0 */
        push_long(m, r, 0x0000AB56u);                              /* 0x00AB52 jsr $22b2.w */
        sub_0022B2(m, r);                                      /* DATA 0x00AB56-0x00AB65: inline string of 14 blanks, NUL, pad 0xFF */
        r->a[0] = 0x0061CE1Au;                                     /* 0x00AB66 lea.l $61ce1a.l, a0 */
        push_long(m, r, 0x0000AB70u);                              /* 0x00AB6C jsr $22b2.w */
        sub_0022B2(m, r);                                      /* DATA 0x00AB70-0x00AB7F: inline string of 14 blanks, NUL, pad 0xFF */
    }

    for (i = 0; i < 8; i++) {                                      /* 0x00AB80 movem.l (a7)+, d0-d7 */
        r->d[i] = rd32(m, r->a[7] + (uint32_t)i * 4u);
    }
    r->a[7] = sp + 4u;                                             /* 0x00AB84 rts */
    return 0;
}
