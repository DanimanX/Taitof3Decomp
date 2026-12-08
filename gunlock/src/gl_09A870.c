/* ROM 0x09A870: per-frame handler of an object that periodically spawns a
 * 0x03A3B8 sprite slot (A4+0x70 counts 0..0x200 in steps of 8; a spawn happens
 * on the 0x000/0x100 boundaries) and then runs the shared 0x09A78A body. */
#include "gl_auto.h"

/* ROM 0x03A3B8: allocate a free 0x180-byte slot in sprite bank 0x414208
 * (0x30 slots, upward) or 0x418A08 (downward), chosen by flipping the flag
 * A5+0x6209; fill it from D3/D4/D0-D2 and the state table at ROM 0x3904C.
 * Leaves A1 = the slot (0 when the bank is full); D7 is preserved. */
static void sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint8_t b;
    uint16_t i;
    int found = 1;

    push_long(m, r, r->d[7]);                           /* 0x03A3B8 move.l d7,-(a7) */
    b = (uint8_t)~rd8(m, a5 + 0x6209u);                 /* 0x03A3BA not.b $6209(a5) */
    wr8(m, a5 + 0x6209u, b);
    if ((b & 0x80u) != 0u) {                            /* 0x03A3BE bmi.b $3a3de */
        a1 = 0x00418A08u;                               /* 0x03A3DE lea.l $418a08.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3E4 move.w #$2f,d7 */
            a1 -= 0x180u;                               /* 0x03A3E8 lea.l -$180(a1),a1 */
            r->a[1] = a1;
            if (rd16(m, a1) == 0u)                      /* 0x03A3EC tst.w (a1) */
                break;
            if (i == 0x2Fu) {                           /* 0x03A3F0 dbra d7,$3a3e8 */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3F6 suba.l a1,a1 */
            r->a[1] = a1;
        }
    } else {
        a1 = 0x00414208u;                               /* 0x03A3C0 lea.l $414208.l,a1 */
        r->a[1] = a1;
        for (i = 0;; i++) {                             /* 0x03A3C6 move.w #$2f,d7 */
            if (rd16(m, a1) == 0u)                      /* 0x03A3CA tst.w (a1) */
                break;
            a1 += 0x180u;                               /* 0x03A3CE lea.l $180(a1),a1 */
            r->a[1] = a1;
            if (i == 0x2Fu) {                           /* 0x03A3D2 dbra d7,$3a3ca */
                found = 0;
                break;
            }
        }
        if (!found) {
            a1 = 0u;                                    /* 0x03A3D8 suba.l a1,a1 */
            r->a[1] = a1;
        }
    }

    if (found) {
        /* 0x03A3FC move.w d3,(a1) ; move.l $ec4c(a16,d3.w*4),$4(a1) */
        wr16(m, a1, (uint16_t)r->d[3]);
        wr32(m, a1 + 4u,
             rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);                   /* 0x03A406 movem.l d0-d2,$8(a1) */
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);                   /* 0x03A40C move.l d4,$40(a1) */
        wr32(m, a1 + 0x3Cu, 0u);                        /* 0x03A410 clr.l $3c(a1) */
        wr16(m, a1 + 0x34u, 0u);                        /* 0x03A414 clr.w $34(a1) */
        wr16(m, a1 + 0x3Au, 0u);                        /* 0x03A418 clr.w $3a(a1) */
        wr16(m, a1 + 0x24u, 0x07FFu);                   /* 0x03A41C move.w #$7ff,$24(a1) */
        wr16(m, a1 + 0x26u, 0x07FFu);                   /* 0x03A422 move.w #$7ff,$26(a1) */
    }
    r->d[7] = rd32(m, r->a[7]);                         /* 0x03A428 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x03A42C rts */
}

/* ROM 0x09A78A: the shared body this handler falls through into (also a ROM
 * entry point of its own; kept private here because gl_auto.h has no prototype). */
static void sub_09A78A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0009A790u);                       /* 0x09A78A jsr $30798.l */
    Gl_030798(m, r);
    if ((uint16_t)r->d[1] != 0u) {
        /* 0x09A790 bne.w $9a7ce (0x0308B8 not translated) -- the target rts */
        r->a[7] += 4u;
        return;
    }
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));   /* 0x09A794 move.w $46(a4),d3 */
    r->d[0] = rd32(m, a4 + 0x14u);                      /* 0x09A798 move.l $14(a4),d0 */
    r->d[0] -= rd32(m, a5 - 0x2964u);                   /* 0x09A79C sub.l -$2964(a5),d0 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                       /* 0x09A7A0 move.l d0,$c(a4) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x09A7A4 movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->a[0] = rd32(m, a4 + 0x60u);                      /* 0x09A7AA movea.l $60(a4),a0 */
    push_long(m, r, 0x0009A7B4u);                       /* 0x09A7AE jsr ([$64,a4]) */
    Gl_02A454(m, r);
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);             /* 0x09A7B4 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    if ((int16_t)(uint16_t)r->d[1] <= (int16_t)0xFF48) {
        /* 0x09A7BE ble.w $9a7f2 (0x030880 not inlined) -- the target rts */
        r->a[7] += 4u;
        return;
    }
    r->d[4] = 0u;                                       /* 0x09A7C2 moveq #$0,d4 */
    r->d[2] = set_word(r->d[2], 3u);                    /* 0x09A7C4 move.w #$3,d2 */
    Gl_03058A(m, r);                                    /* 0x09A7C8 jmp $3058a.l */
}

int Gl_09A870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x09A870 move.w $70(a4),d4 ; bpl.b $9a8a2 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x70u));
    if ((int16_t)(uint16_t)r->d[4] < 0) {
        /* 0x09A876 cmpi.w #$fffe,d4 ; beq.w $9a78a */
        if ((uint16_t)r->d[4] == 0xFFFEu)
            goto tail;
        /* 0x09A87E move.w $26(a4),d0 ; cmpi.w #$3c,d0 ; bge.w $9a78a */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x26u));
        if ((int16_t)(uint16_t)r->d[0] >= 0x3C)
            goto tail;
        /* 0x09A88A cmpi.w #$ffd0,d0 ; ble.w $9a89e */
        if ((int16_t)(uint16_t)r->d[0] > (int16_t)0xFFD0) {
            /* 0x09A892 move.b $3c(a4),d0 ; or.b $3e(a4),d0 ; beq.w $9a78a */
            uint8_t b = (uint8_t)(rd8(m, a4 + 0x3Cu) | rd8(m, a4 + 0x3Eu));

            r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
            if (b == 0u)
                goto tail;
        }
        /* 0x09A89E clr.w $70(a4) */
        wr16(m, a4 + 0x70u, 0u);
    }

    /* 0x09A8A2 move.w $70(a4),d5 ; cmpi.w #$200,d5 ; bcc.b $9a8f2 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x70u));
    if ((uint16_t)r->d[5] >= 0x200u) {
        wr16(m, a4 + 0x70u, 0xFFFEu);                   /* 0x09A8F2 move.w #$fffe,$70(a4) */
        goto tail;
    }
    /* 0x09A8AC addq.w #$8,$70(a4) ; tst.b d5 ; bne.w $9a78a */
    wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) + 8u));
    if ((uint8_t)r->d[5] != 0u)
        goto tail;

    /* 0x09A8B6 lsr.w #$8,d5 ; 0x09A8B8 move.l #$1800,d6 ; 0x09A8BE lea.l $9a8fc(pc),a0 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] >> 8));
    r->d[6] = 0x00001800u;
    a0 = 0x0009A8FCu;
    /* 0x09A8C2 btst.b #$0,$43(a4) ; beq.b $9a8d0 ; neg.l d6 ; lea.l $9a8fe(pc),a0 */
    if ((rd8(m, a4 + 0x43u) & 1u) != 0u) {
        r->d[6] = 0u - 0x1800u;
        a0 = 0x0009A8FEu;
    }
    /* 0x09A8D0 moveq #$0,d4 ; move.b (a0,d5.w),d4 */
    r->d[4] = 0u;
    r->d[4] = (r->d[4] & 0xFFFFFF00u)
              | rd8(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[5]);
    /* 0x09A8D6 movem.l $8(a4),d0-d2 ; add.l d6,d0 ; addi.l #$100,d2 */
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[0] += r->d[6];
    r->d[2] += 0x100u;
    r->d[3] = set_word(r->d[3], 0x42u);                 /* 0x09A8E4 move.w #$42,d3 */
    r->a[0] = a0;
    push_long(m, r, 0x0009A8EEu);                       /* 0x09A8E8 jsr $3a3b8.l */
    sub_03A3B8(m, r);

tail:
    /* 0x09A8EE / 0x09A8F8 bra.w $9a78a: tail jump, the target's rts pops */
    sub_09A78A(m, r);
    return 0;
}
