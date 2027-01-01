/* ROM 0x04F5E6: (0x04F5E6 is mid-instruction of 0x04F5E4 move.w #$19e, -(a7) in routine 0x04F5DC..0x04F668): set up 7 palette fade-in-from-white slots from descriptor pointers at A4+0..A4+0x18 via unrelocated kernel entry 0x003064 and helper sub_04F66A. */
#include "pb_auto.h"

/* partial 0x04F66A (not counted): push (0x10, D2.w, D1.w, A0) and jump to unrelocated kernel entry 0x003064 (returns to 0x04F67A). */
static int sub_04F66A(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0010u);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x0004F67Au);
    r->pc = 0x00003064u;
    return 0;
}

int Pb_04F5E6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0004F5DCu: break;
    case 0x0004F5F0u: goto L_04F5F0;
    case 0x0004F60Au: goto L_04F60A;
    case 0x0004F624u: goto L_04F624;
    case 0x0004F638u: goto L_04F638;
    case 0x0004F648u: goto L_04F648;
    case 0x0004F658u: goto L_04F658;
    case 0x0004F668u: goto L_04F668;
    default: break;
    }

    push_word(m, r, 0x0010u);                       /* 0x04F5DC move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x04F5E0 move.w #$5, -(a7) */
    push_word(m, r, 0x019Eu);                       /* 0x04F5E4..0x04F5E6 move.w #$19e, -(a7) */
    push_long(m, r, rd32(m, r->a[4]));              /* 0x04F5E8 move.l (a4), -(a7) */
    push_long(m, r, 0x0004F5F0u);                   /* 0x04F5EA jsr $3064.l */
    r->pc = 0x00003064u;
    return 0;

L_04F5F0:
    r->a[7] += 0x0Au;                               /* 0x04F5F0 lea.l $a(a7), a7 */
    push_word(m, r, 0x0010u);                       /* 0x04F5F4 move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x04F5F8 move.w #$5, -(a7) */
    push_word(m, r, 0x019Fu);                       /* 0x04F5FC move.w #$19f, -(a7) */
    push_long(m, r, rd32(m, r->a[4] + 4u));         /* 0x04F600 move.l $4(a4), -(a7) */
    push_long(m, r, 0x0004F60Au);                   /* 0x04F604 jsr $3064.l */
    r->pc = 0x00003064u;
    return 0;

L_04F60A:
    r->a[7] += 0x0Au;                               /* 0x04F60A lea.l $a(a7), a7 */
    push_word(m, r, 0x0010u);                       /* 0x04F60E move.w #$10, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x04F612 move.w #$5, -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x04F616 move.w #$1a0, -(a7) */
    push_long(m, r, rd32(m, r->a[4] + 8u));         /* 0x04F61A move.l $8(a4), -(a7) */
    push_long(m, r, 0x0004F624u);                   /* 0x04F61E jsr $3064.l */
    r->pc = 0x00003064u;
    return 0;

L_04F624:
    r->a[7] += 0x0Au;                               /* 0x04F624 lea.l $a(a7), a7 */
    r->a[0] = rd32(m, r->a[4] + 0x0Cu);             /* 0x04F628 movea.l $c(a4), a0 */
    r->d[1] = set_word(r->d[1], 0x0020u);           /* 0x04F62C move.w #$20, d1 */
    r->d[2] = set_word(r->d[2], 0x0005u);           /* 0x04F630 move.w #$5, d2 */
    push_long(m, r, 0x0004F638u);                   /* 0x04F634 bsr.w $4f66a */
    return sub_04F66A(m, r);

L_04F638:
    r->a[0] = rd32(m, r->a[4] + 0x10u);             /* 0x04F638 movea.l $10(a4), a0 */
    r->d[1] = set_word(r->d[1], 0x0024u);           /* 0x04F63C move.w #$24, d1 */
    r->d[2] = set_word(r->d[2], 0x0005u);           /* 0x04F640 move.w #$5, d2 */
    push_long(m, r, 0x0004F648u);                   /* 0x04F644 bsr.w $4f66a */
    return sub_04F66A(m, r);

L_04F648:
    r->a[0] = rd32(m, r->a[4] + 0x14u);             /* 0x04F648 movea.l $14(a4), a0 */
    r->d[1] = set_word(r->d[1], 0x0028u);           /* 0x04F64C move.w #$28, d1 */
    r->d[2] = set_word(r->d[2], 0x0005u);           /* 0x04F650 move.w #$5, d2 */
    push_long(m, r, 0x0004F658u);                   /* 0x04F654 bsr.w $4f66a */
    return sub_04F66A(m, r);

L_04F658:
    r->a[0] = rd32(m, r->a[4] + 0x18u);             /* 0x04F658 movea.l $18(a4), a0 */
    r->d[1] = set_word(r->d[1], 0x002Cu);           /* 0x04F65C move.w #$2c, d1 */
    r->d[2] = set_word(r->d[2], 0x0005u);           /* 0x04F660 move.w #$5, d2 */
    push_long(m, r, 0x0004F668u);                   /* 0x04F664 bsr.w $4f66a */
    return sub_04F66A(m, r);

L_04F668:
    r->pc = rd32(m, r->a[7]);                       /* 0x04F668 rts */
    r->a[7] += 4u;
    return 0;
}
