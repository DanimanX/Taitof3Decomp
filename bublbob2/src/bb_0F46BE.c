/* ROM 0x0F46BE: play sound table entry <word arg> once. Looks the entry up in
 * the long table at A5-0x7348 (byte +0 = sound id, +1 = volume), tests the
 * per-id "already playing" flag byte at A5-0x7340 + (id & 0x7F) and, when it
 * is set, replaces the volume slot of the caller's argument (SP+9, only when
 * that byte has bit 7 set) and queues command 0x486 + id + volume into the
 * sound ring at A5-0x72C0 (copy routine 0xF4238). The DPRAM ring pointer at
 * 0xC00480 is advanced by the copied length. */
#include "bb_auto.h"

int Bb_0F46BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0, a1, a2;
    uint16_t d0, d1;

    push_long(m, r, r->a[2]);                  /* 0x0F46BE movem.l d0-d1/a0-a2,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    d0 = rd16(m, sp + 4u);                      /* 0x0F46C2 move.w $18(a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a0 = rd32(m, r->a[5] - 0x7348u);            /* 0x0F46C6 movea.l -$7348(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0F46CA movea.l (a0,d0.w*4),a0 */
    r->a[0] = a0;
    a0 += 1u;                                   /* 0x0F46CE adda.w #$1,a0 */
    d0 = (uint16_t)rd8(m, a0);                  /* 0x0F46D4 move.b (a0),d0 */
    d0 = (uint16_t)(d0 & 0x007Fu);              /* 0x0F46D6 andi.w #$7f,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a1 = r->a[5] - 0x7340u;                     /* 0x0F46DA lea -$7340(a5),a1 */
    if (rd8(m, a1 + d0) == 0u)                  /* 0x0F46DE tst.b (a1,d0.w) ; beq 0x0F4714 */
        goto out;
    a1 = 0xC00000u;                             /* 0x0F46E4 lea $c00000.l,a1 */
    r->a[1] = a1;
    d1 = rd16(m, a1 + 0x480u);                  /* 0x0F46EA move.w $480(a1),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d1 = (uint16_t)(d1 >> 1);                   /* 0x0F46EE lsr.w #$1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (rd8(m, sp + 9u) & 0x80u) {              /* 0x0F46F0 tst.b $1d(a7) ; bpl 0x0F46FC */
        wr8(m, sp + 9u, rd8(m, a0 + 1u));       /* 0x0F46F6 move.b $1(a0),$1d(a7) */
    }
    a2 = r->a[5] - 0x72C0u;                     /* 0x0F46FC lea -$72c0(a5),a2 */
    r->a[2] = a2;
    wr16(m, a2, 0x0486u);                       /* 0x0F4700 move.w #$486,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                     /* 0x0F4704 move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, sp + 7u));                /* 0x0F4706 move.b $1b(a7),(a2)+ */
    a2 += 1u;
    push_long(m, r, 0x0F470Eu);                 /* 0x0F470A bsr.w $f4238 */
    Bb_0F4238(m, r);
    d1 = (uint16_t)r->d[1];                     /* D1 advanced by the copy */
    d1 = (uint16_t)(d1 + d1);                   /* 0x0F470E add.w d1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr16(m, 0xC00000u + 0x480u, d1);            /* 0x0F4710 move.w d1,$480(a1) */
out:
    r->d[0] = rd32(m, sp - 0x14u);              /* 0x0F4714 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[1] = rd32(m, sp - 0x10u);
    r->a[0] = rd32(m, sp - 0x0Cu);
    r->a[1] = rd32(m, sp - 8u);
    r->a[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                          /* 0x0F4718 rts */
    return 0;
}
