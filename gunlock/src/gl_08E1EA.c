/* ROM 0x08E1EA: spawn the object/effect described at A4 on behalf of the
 * layout record pointed to by A0=0x90F3C: when A4+0x21C is negative it uses
 * the 0x03BBAA variant (argument block A4+8), otherwise it loads A2=A4+0xCC
 * and uses 0x03BBC8; both allocate a slot through 0x03A3B8 and finally the
 * state word A4+0x1E2 is set to 1. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a free 0x180-byte slot in bank 0x414208 (or the
 * 0x418A08 bank scanning downwards when A5+0x6209 bit7 is set after the
 * toggle), seed it from D0-D2/D3/D4 and the ROM pointer table at
 * 0x3904C + D3.w*4. Returns 1 when a slot was found (A1 = slot, Z=0). */
static int s03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d3 = r->d[3], d7 = r->d[7];
    uint32_t a1 = r->a[1], a5 = r->a[5];
    uint8_t t;
    int i, found = 0;

    push_long(m, r, d7);                            /* 0x03A3B8 move.l d7,-(a7) */
    t = (uint8_t)~rd8(m, a5 + 0x6209u);             /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, t);
    if ((t & 0x80u) != 0u) {                        /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                           /* 0x03A3DE lea.l $418a08.l,a1 */
        d7 = (d7 & 0xFFFF0000u) | 0x002Fu;          /* 0x03A3E4 move.w #$2f,d7 */
        for (i = 0; i < 48; i++) {
            a1 -= 0x180u;                           /* 0x03A3E8 lea.l -$180(a1),a1 */
            if (rd16(m, a1) == 0u) {                /* 0x03A3EC tst.w (a1) */
                found = 1;
                break;
            }
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu)          /* 0x03A3F0 dbra d7,$3a3e8 */
                break;
        }
    } else {
        a1 = 0x00414208u;                           /* 0x03A3C0 (no capture reaches it yet, not counted) */
        d7 = (d7 & 0xFFFF0000u) | 0x002Fu;          /* 0x03A3C6 move.w #$2f,d7 */
        for (i = 0; i < 48; i++) {
            if (rd16(m, a1) == 0u) {                /* 0x03A3CA tst.w (a1) */
                found = 1;
                break;
            }
            a1 += 0x180u;                           /* 0x03A3CE lea.l $180(a1),a1 */
            d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
            if ((d7 & 0xFFFFu) == 0xFFFFu)          /* 0x03A3D2 dbra d7,$3a3ca */
                break;
        }
    }

    if (found) {
        wr16(m, a1, (uint16_t)(d3 & 0xFFFFu));      /* 0x03A3FC move.w d3,(a1) */
        wr32(m, a1 + 4u,
             rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu) * 4u));
                                                    /* 0x03A3FE move.l $ec4c(a16,d3.w*4),$4(a1) */
        wr32(m, a1 + 8u, r->d[0]);                  /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 12u, r->d[1]);
        wr32(m, a1 + 16u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);               /* 0x03A40C move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                    /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                    /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                    /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);               /* 0x03A41C move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);               /* 0x03A422 move.w #$7ff,$26(a1) */
    }
    r->d[7] = rd32(m, r->a[7]);                     /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] = sp + 4u;                              /* 0x03A3DC/0x03A3FA/0x03A42C rts */
    if (!found) {
        r->a[1] = 0u;                               /* 0x03A3D8/0x03A3F6 suba.l a1,a1 */
        return 0;
    }
    r->a[1] = a1;
    return 1;
}

/* 0x03BBAA (no capture reaches it yet, not counted): allocate through
 * 0x03A3B8 and bind the object callback A0 and the argument block A4+8 into
 * the new slot. */
static void s03BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[4] = rd32(m, a4 + 0x46u);                  /* 0x03BBAA move.l $46(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);
                                                    /* 0x03BBAE move.w d0,d4 */
    r->d[3] = 0x0000000Bu;                          /* 0x03BBB0 moveq #$b,d3 */
    push_long(m, r, 0x03BBB8u);                     /* 0x03BBB2 jsr $3a3b8.l */
    if (!s03A3B8(m, r)) {                           /* 0x03BBB8 beq.b $3bbc6 */
        r->a[7] += 4u;                              /* 0x03BBC6 rts */
        return;
    }
    wr32(m, r->a[1] + 0x64u, r->a[0]);              /* 0x03BBBA move.l a0,$64(a1) */
    r->a[0] = a4 + 8u;                              /* 0x03BBBE lea.l $8(a4),a0 */
    wr32(m, r->a[1] + 0x60u, r->a[0]);              /* 0x03BBC2 move.l a0,$60(a1) */
    r->a[7] += 4u;                                  /* 0x03BBC6 rts */
}

/* ROM 0x03BBC8: same as 0x03BBAA but binds A2 instead of A4+8. */
static void s03BBC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[4] = rd32(m, a4 + 0x46u);                  /* 0x03BBC8 move.l $46(a4),d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);
                                                    /* 0x03BBCC move.w d0,d4 */
    r->d[3] = 0x0000000Bu;                          /* 0x03BBCE moveq #$b,d3 */
    push_long(m, r, 0x03BBD6u);                     /* 0x03BBD0 jsr $3a3b8.l */
    if (!s03A3B8(m, r)) {                           /* 0x03BBD6 beq.b $3bbe0 */
        r->a[7] += 4u;                              /* 0x03BBE0 rts */
        return;
    }
    wr32(m, r->a[1] + 0x64u, r->a[0]);              /* 0x03BBD8 move.l a0,$64(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[2]);              /* 0x03BBDC move.l a2,$60(a1) */
    r->a[7] += 4u;                                  /* 0x03BBE0 rts */
}

int Gl_08E1EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = 0u;                                   /* 0x08E1EA moveq #$0,d0 */
    r->a[0] = 0x00090F3Cu;                          /* 0x08E1EC lea.l $90f3c(pc),a0 */
    if ((int16_t)rd16(m, a4 + 0x21Cu) >= 0) {       /* 0x08E1F0 tst.w $21c(a4) ; bpl.b $8e1fe */
        r->a[2] = a4 + 0xCCu;                       /* 0x08E1FE lea.l $cc(a4),a2 */
        push_long(m, r, 0x08E208u);                 /* 0x08E202 jsr $3bbc8.l */
        s03BBC8(m, r);
    } else {
        /* 0x08E1F6 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x08E1FCu);
        s03BBAA(m, r);
    }
    wr16(m, a4 + 0x1E2u, 1u);                       /* 0x08E208 move.w #$1,$1e2(a4) */
    r->a[7] += 4u;                                  /* 0x08E20E rts */
    return 0;
}
