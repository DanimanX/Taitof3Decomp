/* ROM 0x16AEC2: spawn the object (type 0x186) that rides this elevator. Its
 * spawn point is A4+0x86 (or +0x88 when A4+0xAC is set) plus A4+0x46, and
 * A4+0x8A plus A4+0x4A. The new object points back at A4 with +0x3C, inherits
 * the side flag +0xAC and the index +0x4E, starts with +0x5C = 0, and gets
 * +0x5C = clamp(A5+0x4E00 - 7, 0..4) once seven riders exist. A5+0x4E00 then
 * advances. */
#include "ea_auto.h"

/* 0x3A4A: the shared object prologue: install the four handlers, arm the
 * A4+0x34 local frame at +0x20 and the 0x3A7A script at +0. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x3A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x3A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x3A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x3A62 */
    r->a[0] = a4 + 0x0034u;                        /* 0x3A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x3A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                         /* 0x3A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x3A76 move.l a6,(a4) */
}

/* 0x16F126: type 0x186 initialiser: arm 0x16FB26 and run the prologue. */
static void s_16f126(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x001Cu, 0x0016FB26u);       /* 0x16F126 move.l #$16fb26,$1c(a4) */
    s_3a4a(m, r);                                  /* 0x16F12E jmp $3a4a.w */
}

int Ea_16AEC2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1;
    uint32_t a0;

    if (rd16(m, a4 + 0x00ACu) == 0u) {             /* 0x16AEC2 tst.w $ac(a4) ; beq.b */
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0086u)); /* 0x16AECE move.w $86(a4),d0 */
    } else {
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0088u)); /* 0x16AEC8 move.w $88(a4),d0 */
    }
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0046u))); /* 0x16AED2 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x008Au)); /* 0x16AED6 move.w $8a(a4),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x004Au))); /* 0x16AEDA */
    r->d[0] = d0;
    r->d[1] = d1;
    wr16(m, a5 - 0x60C6u, (uint16_t)d0);           /* 0x16AEDE */
    wr16(m, a5 - 0x60C4u, (uint16_t)d1);           /* 0x16AEE2 */
    wr16(m, a5 - 0x60C2u, 0x0186u);                /* 0x16AEE6 move.w #$186 */
    push_long(m, r, 0x16AEF2u);                    /* 0x16AEEC jsr $393c.l */
    (void)Ea_00393C(m, r);

    if (r->d[0] != 0u) {
        /* 0x393C runs the type initialiser at 0xA6352[(0x186-1)&0xFF] = 0x16F126
         * with A4 = the new object; do it here since 0x393C has no case for it. */
        uint32_t a4save = r->a[4];

        r->a[4] = r->d[0];
        s_16f126(m, r);
        r->a[4] = a4save;
    }

    if (r->d[0] == 0u) goto l_32;                  /* 0x16AEF2 tst.l d0 ; beq.b */
    a0 = r->d[0];                                  /* 0x16AEF6 movea.l d0,a0 */
    r->a[0] = a0;
    wr32(m, a0 + 0x003Cu, a4);                     /* 0x16AEF8 move.l a4,$3c(a0) */
    wr16(m, a0 + 0x00ACu, rd16(m, a4 + 0x00ACu));  /* 0x16AEFC */
    wr16(m, a0 + 0x004Eu, rd16(m, a4 + 0x004Eu));  /* 0x16AF02 */
    wr16(m, a0 + 0x005Cu, 0u);                     /* 0x16AF08 clr.w $5c(a0) */
    if ((int16_t)rd16(m, a5 + 0x4E00u) < 7) goto l_2e; /* 0x16AF0C cmpi.w #$7 ; blt.b */
    d0 = set_word(r->d[0], rd16(m, a5 + 0x4E00u)); /* 0x16AF14 move.w $4e00(a5),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 7u)); /* 0x16AF18 subi.w #$7,d0 */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 <= 4) {              /* 0x16AF1C cmpi.w #$4 ; ble.b */
        wr16(m, a0 + 0x005Cu, (uint16_t)d0);       /* 0x16AF2A move.w d0,$5c(a0) */
        goto l_2e;
    }
    wr16(m, a0 + 0x005Cu, 0x0004u);                /* 0x16AF22 move.w #$4,$5c(a0) */

l_2e:
    /* 0x16AF2E addq.w #$1,$4e00(a5) */
    wr16(m, a5 + 0x4E00u, (uint16_t)(rd16(m, a5 + 0x4E00u) + 1u));

l_32:
    r->a[7] += 4u;                                 /* 0x16AF32 rts */
    return 0;
}
